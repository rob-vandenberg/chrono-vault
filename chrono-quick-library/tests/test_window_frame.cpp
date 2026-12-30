// SPDX-License-Identifier: AGPL-3.0-only
//
// The Chrono Quick library, shared by every Chrono program.
// Copyright (C) 2026 Rob Vandenberg <RobVandenberg64@gmail.com>
//
// This program is free software: you can redistribute it and/or modify it
// under the terms of the GNU Affero General Public License version 3 as
// published by the Free Software Foundation.
//
// This program is distributed in the hope that it will be useful, but
// WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero
// General Public License for more details.
//
// You should have received a copy of the GNU Affero General Public License
// along with this program. If not, see <https://www.gnu.org/licenses/>.

#include "chrono_quick/look/c_window_place.h"
#include "chrono_quick/look/library_look.h"
#include "chrono_quick/program/program_settings.h"

#include <QGuiApplication>
#include <QProcess>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QQuickWindow>
#include <QScreen>
#include <QSettings>
#include <QTemporaryDir>
#include <QTest>
#include <QtQml/QQmlExtensionPlugin>

#include <csignal>

// --- Version ------------------------------------------------------------
// test_window_frame.cpp 0.0.11

// --- Version history ----------------------------------------------------
// v0.0.11: Initial release

Q_IMPORT_QML_PLUGIN(Chrono_QuickPlugin)

// On a closed screen (under_kwin.sh): a window comes with its title bar on the screen, also when the window manager tells of that bar late, as
// on a busy computer. "x11" has a real KWin, which moves such a window itself; "bare" plays one that only tells how high its title bar is.
class TestWindowFrame : public QObject
{
    Q_OBJECT

private slots:
    void theTitleBarIsOnTheScreen_data()
    {
        QTest::addColumn<int>("late");
        QTest::newRow("at once") << 0;
        QTest::newRow("late") << 700;
    }

    void theTitleBarIsOnTheScreen()
    {
        QFETCH(const int, late);
        const int manager = qEnvironmentVariableIntValue("WINDOW_MANAGER");
        const QTemporaryDir folder;
        QSettings settings(folder.filePath(QStringLiteral("settings.ini")), QSettings::IniFormat);
        // Kept by a desktop without a title bar: here that would be above the screen.
        settings.setValue(QStringLiteral("window/place-position"), QPoint(200, 0));
        settings.setValue(QStringLiteral("window/place-size"), QSizeF(500, 400));
        chrono_quick::setProgramSettings(&settings);
        QQmlEngine engine;
        QQmlComponent component(&engine);
        component.setData("import Chrono.Quick\nCWindow { placeKey: \"window/place\"; firstSize: Qt.size(500, 400) }", QUrl());
        const std::unique_ptr<QQuickWindow> window(qobject_cast<QQuickWindow*>(component.create()));
        QVERIFY2(window, qPrintable(component.errorString()));
        if (late > 0 && manager > 1)
            QCOMPARE(::kill(manager, SIGSTOP), 0);
        QMetaObject::invokeMethod(window.get(), "open") || QMetaObject::invokeMethod(window.get(), "show");
        QTest::qWait(late);
        if (manager > 1)
            QCOMPARE(::kill(manager, SIGCONT), 0);
        else
            QCOMPARE(QProcess::execute(QStringLiteral("xprop"), {QStringLiteral("-id"), QString::number(window->winId()), QStringLiteral("-f"), QStringLiteral("_NET_FRAME_EXTENTS"),
                                       QStringLiteral("32c"), QStringLiteral("-set"), QStringLiteral("_NET_FRAME_EXTENTS"), QStringLiteral("0,0,36,0")}), 0);
        QTRY_VERIFY(window->frameMargins().top() > 0);
        QTRY_VERIFY2(window->frameGeometry().top() >= window->screen()->availableGeometry().top(), qPrintable(QString::number(window->frameGeometry().top())));
        QTRY_COMPARE(window->geometry().top(), window->screen()->availableGeometry().top() + window->frameMargins().top());
        QCOMPARE(window->size(), QSize(500, 400));
        window->hide();
        chrono_quick::setProgramSettings(nullptr);
    }
};

int main(int argc, char* argv[])
{
    QGuiApplication application(argc, argv);
    chrono_quick::useLibraryLook();
    TestWindowFrame test;
    return QTest::qExec(&test, argc, argv);
}

#include "test_window_frame.moc"
