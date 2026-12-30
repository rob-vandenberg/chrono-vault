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

#include "editor_settings.h"
#include "theme_editor.h"

#include "chrono_quick/program/c_program.h"

#include <QGuiApplication>
#include <QProcess>
#include <QQmlApplicationEngine>
#include <QQmlComponent>
#include <QQmlExtensionPlugin>
#include <QQuickWindow>
#include <QRegularExpression>
#include <QSettings>
#include <QTemporaryDir>
#include <QtTest>

// --- Version ------------------------------------------------------------
// test_window_order.cpp 0.0.15

// --- Version history ----------------------------------------------------
// v0.0.15: Initial release

Q_IMPORT_QML_PLUGIN(Chrono_QuickPlugin)
Q_IMPORT_QML_PLUGIN(Chrono_UiThemeEditorPlugin)

using namespace chrono_quick;

// On a closed screen with a real KWin on X11 (under_kwin.sh): no window of the UI Theme Editor stays in front of the others.
class TestWindowOrder : public QObject
{
    Q_OBJECT

private slots:
    void eachWindowComesInFrontOfAllOthers()
    {
        const QTemporaryDir folder;
        QSettings settings(folder.filePath(QStringLiteral("editor.ini")), QSettings::IniFormat);
        CProgram::start({.name = QStringLiteral("UI Theme Editor"), .version = QStringLiteral("1.0.0"), .repository = {}, .firstReleaseYear = 2026,
                         .icon = QStringLiteral(":/ui-theme-editor/chrono-ui-theme-editor.svg"), .licenseFile = QStringLiteral(":/ui-theme-editor/LICENSE"),
                         .settings = &settings, .translations = {}, .hasLanguages = false});
        ThemeEditor themes(&settings);
        ThemeEditor::use(&themes);
        // Settled: it doesn't ask for a theme first.
        themes.setSettled(true, true);
        themes.setSettled(false, true);
        EditorSettings own(settings, themes);
        QQmlApplicationEngine engine;
        engine.loadFromModule("Chrono.UiThemeEditor", "EditorWindow");
        QVERIFY(!engine.rootObjects().isEmpty());
        auto* editor = qobject_cast<QQuickWindow*>(engine.rootObjects().constFirst());
        QQmlComponent component(&engine);
        component.setData("import Chrono.Quick\nCWindow { title: \"Window of the program\"; placeKey: \"own\"; firstSize: Qt.size(600, 400) }", QUrl());
        const std::unique_ptr<QQuickWindow> program(qobject_cast<QQuickWindow*>(component.create()));
        QVERIFY2(program, qPrintable(component.errorString()));
        editor->setProperty("ownWindows", QVariantList{QVariantMap{{QStringLiteral("name"), QStringLiteral("Program")}, {QStringLiteral("window"), QVariant::fromValue<QObject*>(program.get())}}});

        const QList<QQuickWindow*> windows{editor, sample(editor, "main"), sample(editor, "preferences"), sample(editor, "about"), program.get()};
        // They are all there before the first one is asked for.
        program->show();
        for (QQuickWindow* window : windows) {
            QVERIFY(window != nullptr);
            QVERIFY(QTest::qWaitForWindowExposed(window));
            QTRY_VERIFY2(stacked().contains(window->winId()), qPrintable(window->title()));
            QTRY_VERIFY(window->frameMargins().top() > 0);
        }
        // Twice: each comes after every other one.
        for (const int step : {1, 2}) {
            for (int count = 0, at = 0; count < windows.size(); ++count, at = (at + step) % int(windows.size())) {
                QQuickWindow* window = windows[at];
                QVERIFY(window != nullptr);
                QMetaObject::invokeMethod(editor, "bringBack", Q_ARG(QVariant, QVariant::fromValue<QObject*>(window)));
                QTRY_VERIFY2(front() == window->winId(), qPrintable(window->title() + QStringLiteral(" is behind ") + titleOf(windows, front())));
                QTRY_VERIFY2(window->isActive(), qPrintable(window->title()));
            }
        }
        // From closed and from minimized as well.
        for (qsizetype index = 1; index < windows.size(); ++index) {
            for (const bool isMinimized : {false, true}) {
                isMinimized ? windows[index]->showMinimized() : windows[index]->hide();
                QTest::qWait(200);
                QMetaObject::invokeMethod(editor, "bringBack", Q_ARG(QVariant, QVariant::fromValue<QObject*>(windows[index])));
                QTRY_VERIFY2(front() == windows[index]->winId(), qPrintable(windows[index]->title()));
                QVERIFY(windows[index]->visibility() != QWindow::Minimized);
            }
        }
        // One that was maximized comes back maximized.
        for (QQuickWindow* window : {windows[1], windows[2], windows[4]}) {
            window->showMaximized();
            QTRY_COMPARE(window->visibility(), QWindow::Maximized);
            QTest::qWait(200);
            window->setWindowStates(window->windowStates() | Qt::WindowMinimized);
            QTRY_COMPARE(window->visibility(), QWindow::Minimized);
            QTest::qWait(200);
            QMetaObject::invokeMethod(editor, "bringBack", Q_ARG(QVariant, QVariant::fromValue<QObject*>(window)));
            QTRY_VERIFY2(front() == window->winId(), qPrintable(window->title()));
            QTRY_COMPARE(window->visibility(), QWindow::Maximized);
        }
        for (QQuickWindow* window : windows)
            window->hide();
    }

private:
    static QQuickWindow* sample(QQuickWindow* editor, const char* name)
    {
        QVariant shown;
        QMetaObject::invokeMethod(editor, "forPicture", Q_RETURN_ARG(QVariant, shown), Q_ARG(QVariant, QString::fromLatin1(name)));
        return qobject_cast<QQuickWindow*>(shown.value<QObject*>());
    }
    static QString titleOf(const QList<QQuickWindow*>& windows, WId id)
    {
        for (const QQuickWindow* each : windows) {
            if (each->winId() == id)
                return each->title();
        }
        return QStringLiteral("another window");
    }
    // The windows as the window manager has them, the one in front last.
    static QList<WId> stacked()
    {
        QProcess tool;
        tool.start(QStringLiteral("xprop"), {QStringLiteral("-root"), QStringLiteral("_NET_CLIENT_LIST_STACKING")});
        tool.waitForFinished();
        const QString said = QString::fromLatin1(tool.readAllStandardOutput());
        static const QRegularExpression number(QStringLiteral("0x([0-9a-f]+)"));
        QList<WId> found;
        for (const QRegularExpressionMatch& each : number.globalMatch(said))
            found << each.captured(1).toULongLong(nullptr, 16);
        return found;
    }
    static WId front()
    {
        const QList<WId> all = stacked();
        return all.isEmpty() ? 0 : all.last();
    }
};

int main(int argc, char* argv[])
{
    QGuiApplication application(argc, argv);
    TestWindowOrder test;
    return QTest::qExec(&test, argc, argv);
}

#include "test_window_order.moc"
