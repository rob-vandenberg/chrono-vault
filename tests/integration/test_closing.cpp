// SPDX-License-Identifier: AGPL-3.0-only
//
// Chrono Vault, a password manager.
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

#include "intuitive_fixture.h"

#include "chrono_quick/dialog/c_window_blocker.h"
#include "chrono_quick/program/c_program.h"
#include "chrono_quick/updates/c_updater.h"

#include <QSignalSpy>
#include <QtGui/private/qguiapplication_p.h>
#include <QtQml/QQmlExtensionPlugin>

// --- Version ------------------------------------------------------------
// test_closing.cpp 2.0.151

// --- Version history ----------------------------------------------------
// v2.0.151: Initial release

Q_IMPORT_QML_PLUGIN(ChronoVaultPlugin)

using chrono_quick::CProgram;
using chrono_quick::CWindowBlocker;

// The program ends, or stays, while another of its windows is open.
class TestClosing : public IntuitiveFixture
{
    Q_OBJECT

    // As the title bar and the desktop close a window.
    static void closeByDesktop(QWindow* one)
    {
        QCloseEvent event;
        QSpontaneKeyEvent::setSpontaneous(&event);
        QCoreApplication::sendEvent(one, &event);
    }

private slots:
    // Logging out with a dialog open: what is being typed is stored, nothing is asked.
    void the_end_of_the_session_stores_an_edit_behind_a_dialog()
    {
        QSignalSpy quits(engine.get(), &QQmlEngine::quit);
        QVERIFY(QMetaObject::invokeMethod(page, "newItem", Q_ARG(QVariant, QStringLiteral("login"))));
        auto* editor = window->findChild<QObject*>(QStringLiteral("itemEditor"));
        const QString id = editor->property("itemId").toString();
        editor->findChild<QObject*>(QStringLiteral("titleField"))->setProperty("text", QStringLiteral("Typed"));
        editor->setProperty("changed", true);
        QQuickWindow* generator = dialog("generatorDialog");
        QVERIFY(QMetaObject::invokeMethod(generator, "open"));
        QVERIFY(comesUp(generator));
        closeByDesktop(window);
        QVERIFY(generator->isVisible()); // a person can't close what waits
        QCOMPARE(quits.count(), 0);
        QGuiApplicationPrivate::instance()->is_saving_session = true;
        closeByDesktop(window);
        QGuiApplicationPrivate::instance()->is_saving_session = false;
        QCOMPARE(quits.count(), 1);
        QTRY_VERIFY(controller->isIdle());
        QCOMPARE(controller->item(id).value(QStringLiteral("title")).toString(), QStringLiteral("Typed"));
        QVERIFY(!dialog("unsavedDialog")->isVisible());
    }

    // The window in the tray gets no close when the person logs out; the edit in it is stored all the same.
    void the_end_of_the_session_stores_an_edit_in_the_tray()
    {
        QVERIFY(QMetaObject::invokeMethod(page, "newItem", Q_ARG(QVariant, QStringLiteral("login"))));
        auto* editor = window->findChild<QObject*>(QStringLiteral("itemEditor"));
        const QString id = editor->property("itemId").toString();
        editor->findChild<QObject*>(QStringLiteral("titleField"))->setProperty("text", QStringLiteral("In the tray"));
        editor->setProperty("changed", true);
        window->hide();
        emit controller->sessionEnding();
        QTRY_VERIFY(controller->isIdle());
        QCOMPARE(controller->item(id).value(QStringLiteral("title")).toString(), QStringLiteral("In the tray"));
        QVERIFY(!window->isVisible());
    }

    // Pasted with the right mouse button: a change as much as a typed one.
    void a_text_pasted_with_the_mouse_is_a_change()
    {
        QVERIFY(QMetaObject::invokeMethod(page, "newItem", Q_ARG(QVariant, QStringLiteral("login"))));
        auto* editor = window->findChild<QObject*>(QStringLiteral("itemEditor"));
        QGuiApplication::clipboard()->setText(QStringLiteral("From elsewhere"));
        for (const char* name : {"titleField", "noteArea"}) {
            auto* box = editor->findChild<QQuickItem*>(QString::fromLatin1(name));
            QVERIFY(box);
            box->setProperty("text", QString());
            box->forceActiveFocus();
            QTest::qWait(100);
            editor->setProperty("changed", false);
            QTest::mouseClick(window, Qt::RightButton, {}, box->mapToScene(QPointF(30, 12)).toPoint());
            QQuickItem* paste = nullptr;
            const auto find = [this, &paste]() {
                for (QObject* one : window->findChildren<QObject*>(QStringLiteral("textPaste"))) {
                    auto* item = qobject_cast<QQuickItem*>(one);
                    if (item && item->isVisible() && item->window() && item->isEnabled())
                        paste = item;
                }
                return paste != nullptr;
            };
            QTRY_VERIFY2(find(), name);
            QTest::qWait(100);
            QTest::mouseClick(paste->window(), Qt::LeftButton, {}, paste->mapToScene(QPointF(20, paste->height() / 2)).toPoint());
            QTRY_COMPARE(box->property("text").toString(), QStringLiteral("From elsewhere"));
            QVERIFY2(editor->property("changed").toBool(), name);
            QTRY_VERIFY(!paste->isVisible());
        }
    }

    // Settings with changes, closed first by the desktop: no question holds the logout up.
    void the_end_of_the_session_asks_nothing_about_settings()
    {
        auto* settings = dialog("settingsWindow");
        QVERIFY(QMetaObject::invokeMethod(settings, "showWindow"));
        QVERIFY(comesUp(settings));
        const auto parts = settings->findChildren<QObject*>();
        const auto own = std::find_if(parts.begin(), parts.end(), [](const QObject* one) {
            return one->metaObject()->indexOfProperty("autoLockMinutes") >= 0;
        });
        QVERIFY(own != parts.end());
        (*own)->setProperty("autoLockMinutes", controller->autoLockMinutes() + 3);
        QTRY_VERIFY(settings->property("hasChanges").toBool());
        QGuiApplicationPrivate::instance()->is_saving_session = true;
        closeByDesktop(settings);
        QGuiApplicationPrivate::instance()->is_saving_session = false;
        QVERIFY(!settings->isVisible());
        QVERIFY(!CWindowBlocker::instance()->current());
    }

    // A download is broken off by Quit; an installation is not.
    void quit_ends_a_download_and_waits_for_an_installation()
    {
        QSignalSpy quits(engine.get(), &QQmlEngine::quit);
        QSignalSpy exits(engine.get(), &QQmlEngine::exit);
        auto* updater = CProgram::instance()->updater();
        updater->installingForTests();
        emit updater->offered(true); // brings the box of the step
        QTRY_VERIFY(CWindowBlocker::instance()->current());
        QVERIFY(QMetaObject::invokeMethod(window, "requestQuit"));
        QVERIFY(window->isVisible());
        QVERIFY(!window->property("quitting").toBool());
        QCOMPARE(quits.count() + exits.count(), 0);
        updater->downloadingForTests(0.3);
        QTRY_VERIFY(CWindowBlocker::instance()->current());
        QVERIFY(QMetaObject::invokeMethod(window, "requestQuit"));
        QCOMPARE(quits.count() + exits.count(), 1);
        QVERIFY(!window->isVisible());
    }

    // Sync Conflicts stands beside the program, which stays in use (D-061).
    void the_program_works_beside_the_sync_conflicts()
    {
        QQuickWindow* conflicts = dialog("syncConflictsWindow");
        QVERIFY(conflicts);
        QVERIFY(QMetaObject::invokeMethod(conflicts, "open"));
        QVERIFY(comesUp(conflicts));
        QVERIFY(!CWindowBlocker::instance()->isBlocked(window));
        click(row(3));
        QTRY_COMPARE(current(), 3);
        QVERIFY(conflicts->isVisible());
    }
};

QTEST_MAIN(TestClosing)
#include "test_closing.moc"
