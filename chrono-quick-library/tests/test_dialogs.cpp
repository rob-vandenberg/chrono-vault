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
#include "chrono_quick/dialog/c_standard_button.h"
#include "chrono_quick/dialog/c_window_blocker.h"
#include "chrono_quick/look/library_look.h"
#include "chrono_quick/look/c_window_place.h"
#include "chrono_quick/look/program_scale.h"
#include "chrono_quick/program/program_settings.h"

#include <QClipboard>
#include <QGuiApplication>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QSettings>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QTimer>
#include <QTest>
#include <QtGui/private/qguiapplication_p.h>
#include <QtQml/QQmlExtensionPlugin>

// --- Version ------------------------------------------------------------
// test_dialogs.cpp 0.0.6

// --- Version history ----------------------------------------------------
// v0.0.6: A shortcut that works behind a dialog
// v0.0.4: A kept place on no screen
// v0.0.2: Initial release

Q_IMPORT_QML_PLUGIN(Chrono_QuickPlugin)

using chrono_quick::CStandardButton;
using chrono_quick::CWindowBlocker;

// The dialog box, the dialog window, their keys, the blocking of the windows behind them, and the kept places.
class TestDialogs : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase()
    {
        chrono_quick::useLibraryLook();
        m_settings = std::make_unique<QSettings>(m_folder.filePath(QStringLiteral("settings.ini")), QSettings::IniFormat);
        chrono_quick::setProgramSettings(m_settings.get());
    }

    void init()
    {
        m_settings->clear();
        chrono_quick::setProgramScale(100);
        QQmlComponent component(&m_engine);
        component.setData(R"(
import QtQuick
import Chrono.Quick
CWindow {
    id: main
    property int clicks: 0
    property alias box: box
    property alias asking: asking
    property alias beside: beside
    property alias behind: behind
    firstSize: Qt.size(700, 500)
    CButton { id: behind; objectName: "behind"; text: "Behind"; onClicked: ++main.clicks }
    Shortcut { sequence: "F5"; onActivated: ++main.clicks }
    property int quits: 0
    Shortcut { property bool worksBehind: true; sequence: "Ctrl+Q"; context: Qt.ApplicationShortcut; onActivated: ++main.quits }
    CDialogBox {
        id: box
        transientParent: main
        title: "A title"
        text: "Save the file?"
        type: CDialogBox.Confirmation
        leftButtons: [CStandardButton.Discard]
        buttons: [CStandardButton.Save, CStandardButton.Cancel]
    }
    CDialogWindow {
        id: asking
        transientParent: main
        title: "With a field"
        isBlocking: true
        buttons: ["Skip", CStandardButton.Ok, CStandardButton.Cancel]
        CTextField { objectName: "field" }
    }
    CDialogWindow {
        id: beside
        transientParent: main
        title: "Beside"
        placeKey: "beside"
        firstSize: Qt.size(400, 300)
        CText { text: "Words" }
    }
})", QUrl());
        QVERIFY2(component.isReady(), qPrintable(component.errorString()));
        m_main.reset(qobject_cast<QQuickWindow*>(component.create()));
        QVERIFY(m_main);
        QMetaObject::invokeMethod(m_main.get(), "open");
        QVERIFY(QTest::qWaitForWindowExposed(m_main.get()));
    }

    void cleanup() { m_main.reset(); }

    void enterSaysYesAndEscSaysNo()
    {
        QQuickWindow* box = open("box");
        QTest::keyClick(box, Qt::Key_Return);
        QTRY_VERIFY(!box->isVisible());
        QCOMPARE(box->property("clickedButton").toInt(), int(CStandardButton::Save));
        open("box");
        QTest::keyClick(box, Qt::Key_Escape);
        QTRY_VERIFY(!box->isVisible());
        QCOMPARE(box->property("clickedButton").toInt(), int(CStandardButton::Cancel));
        // The close button in the title bar is Esc.
        open("box");
        box->close();
        QTRY_VERIFY(!box->isVisible());
        QCOMPARE(box->property("clickedButton").toInt(), int(CStandardButton::Cancel));
    }

    void theWindowsBehindWait()
    {
        auto* behind = m_main->property("behind").value<QQuickItem*>();
        const QPoint middle = behind->mapToScene(QPointF(behind->width() / 2, behind->height() / 2)).toPoint();
        QTest::mouseClick(m_main.get(), Qt::LeftButton, {}, middle);
        QCOMPARE(m_main->property("clicks").toInt(), 1);
        QQuickWindow* box = open("box");
        QVERIFY(CWindowBlocker::instance()->isBlocked(m_main.get()));
        QVERIFY(!CWindowBlocker::instance()->isBlocked(box));
        QTest::mouseClick(m_main.get(), Qt::LeftButton, {}, middle);
        QTest::keyClick(m_main.get(), Qt::Key_F5);
        QCOMPARE(m_main->property("clicks").toInt(), 1);
        QTest::keyClick(box, Qt::Key_Escape);
        QTRY_VERIFY(!box->isVisible());
        // The keyboard is back where it was.
        QTRY_COMPARE(QGuiApplication::focusWindow(), m_main.get());
        QTest::mouseClick(m_main.get(), Qt::LeftButton, {}, middle);
        QCOMPARE(m_main->property("clicks").toInt(), 2);
    }

    void theBoxCopiesItsWords()
    {
        QQuickWindow* box = open("box");
        QTest::keySequence(box, QKeySequence::Copy);
        QCOMPARE(QGuiApplication::clipboard()->text(), QStringLiteral("A title\n\nSave the file?\n\nDiscard   Save   Cancel"));
        QTest::keyClick(box, Qt::Key_Escape);
    }

    void aFieldHasTheKeyboardFirst()
    {
        QQuickWindow* asking = open("asking");
        QTest::keyClick(asking, Qt::Key_A);
        QCOMPARE(asking->findChild<QObject*>(QStringLiteral("field"))->property("text").toString(), QStringLiteral("a"));
        QTest::keyClick(asking, Qt::Key_Return);
        QTRY_VERIFY(!asking->isVisible());
        QCOMPARE(asking->property("clickedButton").toInt(), int(CStandardButton::Ok));
    }

    void theBoxIsAsHighAsItsText()
    {
        QQuickWindow* box = open("box");
        const int low = box->height();
        QCOMPARE(box->width(), 440);
        box->setProperty("text", QStringLiteral("A long text that has to wrap. ").repeated(12));
        QTRY_VERIFY(box->height() > low + 20);
        QCOMPARE(box->width(), 440);
        QTest::keyClick(box, Qt::Key_Escape);
        chrono_quick::setProgramScale(150);
        open("box");
        QTRY_COMPARE(box->width(), 660);
        QTest::keyClick(box, Qt::Key_Escape);
    }

    void aWindowBesideKeepsItsPlace()
    {
        QQuickWindow* beside = open("beside");
        QVERIFY(!CWindowBlocker::instance()->isBlocked(m_main.get()));
        QCOMPARE(beside->size(), QSize(400, 300));
        beside->resize(460, 340);
        beside->setPosition(30, 40);
        QCoreApplication::processEvents();
        beside->close();
        QTRY_VERIFY(!beside->isVisible());
        QCOMPARE(m_settings->value(QStringLiteral("beside-size")).toSizeF(), QSizeF(460, 340));
        // At another scale its size follows, its place stays.
        chrono_quick::setProgramScale(125);
        open("beside");
        QCOMPARE(beside->size(), QSize(575, 425));
        QCOMPARE(beside->position(), QPoint(30, 40));
        beside->close();
        // Made smaller for the screen, it still keeps the size the user gave it.
        chrono_quick::setProgramScale(100);
        open("beside");
        beside->resize(1200, 900);
        QCoreApplication::processEvents();
        beside->close();
        chrono_quick::setProgramScale(200);
        open("beside");
        QVERIFY(beside->width() <= 1920);
        beside->close();
        QCOMPARE(m_settings->value(QStringLiteral("beside-size")).toSizeF(), QSizeF(1200, 900));
        chrono_quick::setProgramScale(100);
        open("beside");
        beside->setWindowStates(Qt::WindowMaximized);
        QCoreApplication::processEvents();
        beside->close();
        open("beside");
        QCOMPARE(beside->windowStates(), Qt::WindowStates(Qt::WindowMaximized));
        beside->close();
    }

    // A box that can't be closed by hand holds up no logout.
    void theEndOfTheSessionClosesEveryDialog()
    {
        QQuickWindow* asking = open("asking");
        asking->setProperty("isClosable", false);
        QVERIFY(!asking->close());
        QVERIFY(asking->isVisible());
        QSignalSpy accepted(asking, SIGNAL(accepted()));
        QSignalSpy rejected(asking, SIGNAL(rejected()));
        QGuiApplicationPrivate::instance()->is_saving_session = true;
        const bool isClosed = asking->close();
        QGuiApplicationPrivate::instance()->is_saving_session = false;
        QVERIFY(isClosed);
        QVERIFY(!asking->isVisible());
        QCOMPARE(accepted.count(), 0); // never taken for a yes
        QCOMPARE(rejected.count(), 1);
    }

    // Behind a dialog no shortcut works, but the one that says it does.
    void oneShortcutGoesOnWorkingBehindADialog()
    {
        QQuickWindow* asking = open("asking");
        QTest::keyClick(asking, Qt::Key_F5);
        QCOMPARE(m_main->property("clicks").toInt(), 0);
        QTest::keyClick(asking, Qt::Key_Q, Qt::ControlModifier);
        QTRY_COMPARE(m_main->property("quits").toInt(), 1);
        QTest::keyClick(asking, Qt::Key_Escape);
    }

    // A place kept on a screen that is gone, or past the edge: whole on a screen that is there.
    void aKeptPlaceIsMovedOntoAScreen()
    {
        const QRect screen = QGuiApplication::primaryScreen()->availableGeometry();
        const QRect fine(screen.topLeft() + QPoint(10, 10), QSize(200, 150));
        QCOMPARE(chrono_quick::CWindowPlace::wholeOnScreen(fine), fine);
        const QRect past(screen.right() - 300, screen.bottom() - 200, 555, 440);
        const QRect inside = chrono_quick::CWindowPlace::wholeOnScreen(past);
        QCOMPARE(inside.size(), past.size());
        QVERIFY(screen.contains(inside));
        QVERIFY(!chrono_quick::CWindowPlace::wholeOnScreen(QRect(screen.right() + 5000, screen.bottom() + 5000, 300, 200)).isValid());
        m_settings->setValue(QStringLiteral("beside-size"), QSizeF(300, 200));
        m_settings->setValue(QStringLiteral("beside-position"), screen.bottomRight() + QPoint(5000, 5000));
        QQuickWindow* beside = open("beside");
        QVERIFY(screen.contains(beside->geometry()));
        beside->close();
    }

    void aGrowingWindowStaysOnTheScreen()
    {
        chrono_quick::setProgramScale(100);
        QQuickWindow* beside = open("beside");
        beside->setWindowStates(Qt::WindowNoState);
        beside->resize(400, 300);
        beside->setPosition(380, 480);
        QCoreApplication::processEvents();
        chrono_quick::setProgramScale(150);
        QTRY_COMPARE(beside->size(), QSize(600, 450));
        QTRY_COMPARE(beside->frameGeometry().right() + 1, m_main->screen()->availableGeometry().width());
        QCOMPARE(beside->frameGeometry().bottom() + 1, m_main->screen()->availableGeometry().height());
        beside->close();
        chrono_quick::setProgramScale(100);
    }

    void aDialogThatStaysKeepsTheMainWindowOpen()
    {
        QQuickWindow* asking = open("asking");
        asking->setProperty("isClosable", false);
        QVERIFY(!m_main->close());
        QVERIFY(m_main->isVisible() && asking->isVisible());
        asking->setProperty("isClosable", true);
        QTest::keyClick(asking, Qt::Key_Escape);
        QTRY_VERIFY(!asking->isVisible());
    }

    void theProgramEndsWithItsMainWindow()
    {
        QQuickWindow* beside = open("beside");
        QTimer::singleShot(0, m_main.get(), [this] { m_main->close(); });
        QTimer::singleShot(3000, qApp, [] { QCoreApplication::exit(7); });
        QCOMPARE(QGuiApplication::exec(), 0);
        QVERIFY(!beside->isVisible());
    }

private:
    QQuickWindow* open(const char* name)
    {
        auto* window = m_main->property(name).value<QQuickWindow*>();
        QMetaObject::invokeMethod(window, "open");
        // Qt calls a window active as soon as the one it belongs to has the keyboard, so ask who really has it.
        if (!QTest::qWaitFor([window] { return QGuiApplication::focusWindow() == window; }))
            qWarning("%s has no keyboard", name);
        return window;
    }

    QTemporaryDir m_folder;
    std::unique_ptr<QSettings> m_settings;
    QQmlEngine m_engine;
    std::unique_ptr<QQuickWindow> m_main;
};

QTEST_MAIN(TestDialogs)
#include "test_dialogs.moc"
