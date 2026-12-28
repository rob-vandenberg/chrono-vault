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

#include "chrono_quick/program_restart/c_program_restart.h"
#include "program_shortcuts.h"

#include <QDataStream>
#include <QJSValue>
#include <QtQml/QQmlExtensionPlugin>

// --- Version ------------------------------------------------------------
// test_library_windows.cpp 2.0.151

// --- Version history ----------------------------------------------------
// v2.0.151: Initial release

Q_IMPORT_QML_PLUGIN(ChronoVaultPlugin)

using chrono_quick::CProgram;
using chrono_quick::CProgramRestart;

// What Chrono Vault gets from the Chrono Quick Library: the settings of
// version 1 taken over, the page General, the themes, the About box, the
// shortcuts window and the factory reset.
class TestLibraryWindows : public IntuitiveFixture
{
    Q_OBJECT

private slots:
    // Runs first: the fixture's own start would have taken them over already.
    void the_settings_of_version_1_are_taken_over()
    {
        static SettingsFile settings; // the program goes on with it
        settings.setValue(QStringLiteral("view/theme"), QStringLiteral("light"));
        settings.setValue(QStringLiteral("view/scale"), 130);
        settings.setValue(QStringLiteral("updates/frequency"), 2);
        settings.setValue(QStringLiteral("updates/skipped"), QStringLiteral("1.9.9"));
        settings.setValue(QStringLiteral("security/autoLockMinutes"), 17);
        settings.setValue(QStringLiteral("shortcuts/lock"), QStringList{QStringLiteral("Shift+Ctrl+K")});
        settings.setValue(QStringLiteral("windows/main/geometry"), QRect(40, 50, 700, 500));
        settings.setValue(QStringLiteral("windows/settings/geometry"), QRect(60, 70, 1040, 780));
        settings.setValue(QStringLiteral("windows/settings/scale"), 130);
        // As version 1 wrote it for a window for files of 1100 by 800 at 125%.
        QByteArray kept;
        QDataStream stream(&kept, QIODevice::WriteOnly);
        stream.setVersion(QDataStream::Qt_4_0);
        stream << quint32(0x1D9D0CB) << quint16(3) << quint16(0) << QRect(100, 90, 1100, 830) << QRect(100, 120, 1100, 800) << qint32(0)
               << quint8(0) << quint8(0) << qint32(1920) << QRect(100, 120, 1100, 800);
        settings.setValue(QStringLiteral("fileDialogs/WelcomePage.openFileDialog"), kept);
        settings.setValue(QStringLiteral("fileDialogScales/WelcomePage.openFileDialog"), 125);
        settings.setValue(QStringLiteral("fileDialogs/IconPicker.addDialog"), QByteArray("not a place"));
        startProgram(settings);
        CProgram* program = CProgram::instance();
        QCOMPARE(program->theme(), CProgram::Light);
        QCOMPARE(settings.value(QStringLiteral("windows/WelcomePage.openFileDialog-size")).toSizeF(), QSizeF(880, 640));
        QCOMPARE(settings.value(QStringLiteral("windows/WelcomePage.openFileDialog-position")).toPoint(), QPoint(100, 120));
        QVERIFY(!settings.contains(QStringLiteral("windows/IconPicker.addDialog-size")));
        QCOMPARE(program->scale(), 130);
        QCOMPARE(program->howOften(), 2);
        QCOMPARE(settings.value(QStringLiteral("update/the_skipped_version")).toString(), QStringLiteral("1.9.9"));
        QCOMPARE(settings.value(QStringLiteral("windows/main-size")).toSizeF(), QSizeF(700, 500));
        QCOMPARE(settings.value(QStringLiteral("windows/main-position")).toPoint(), QPoint(40, 50));
        QCOMPARE(settings.value(QStringLiteral("windows/settings-size")).toSizeF(), QSizeF(800, 600));
        QCOMPARE(ProgramShortcuts(&settings).keys(QStringLiteral("lock")), QList<QKeySequence>{QKeySequence(QStringLiteral("Ctrl+Shift+K"))});
        QCOMPARE(VaultController().autoLockMinutes(), 17);
        // Version 1 on the same computer still finds its own.
        QCOMPARE(settings.value(QStringLiteral("view/theme")).toString(), QStringLiteral("light"));
        QCOMPARE(settings.value(QStringLiteral("view/scale")).toInt(), 130);

        // Once only: what is chosen in version 2 stays.
        settings.setValue(QStringLiteral("program/scale"), 90);
        startProgram(settings);
        QCOMPARE(CProgram::instance()->scale(), 90);
        settings.clear();
        startProgram(settings);
    }

    // Before Settings was ever opened it holds the settings in use, which an export from Keyboard Shortcuts writes.
    void an_export_without_opening_the_settings_holds_the_real_ones()
    {
        QObject* settings = window->findChild<QObject*>(QStringLiteral("settingsWindow"));
        QVERIFY(!settings->property("visible").toBool());
        QVariant all;
        QVERIFY(QMetaObject::invokeMethod(settings, "values", Q_RETURN_ARG(QVariant, all)));
        const QVariantMap values = all.value<QJSValue>().toVariant().toMap();
        QCOMPARE(values.value(QStringLiteral("chrono-vault/autoLockMinutes")).toInt(), controller->autoLockMinutes());
        QCOMPARE(values.value(QStringLiteral("chrono-vault/clipboardClearSeconds")).toInt(), controller->clipboardClearSeconds());
        QCOMPARE(values.value(QStringLiteral("chrono-vault/keepInTray")).toBool(), controller->keepInTray());
        QVERIFY(!settings->property("hasChanges").toBool());
    }

    void general_has_the_themes_and_keeps_them_with_ok()
    {
        QObject* settings = window->findChild<QObject*>(QStringLiteral("settingsWindow"));
        QVERIFY(QMetaObject::invokeMethod(settings, "showWindow"));
        QVERIFY(comesUp(qobject_cast<QQuickWindow*>(settings)));
        CProgram* program = CProgram::instance();
        for (const CProgram::ThemeChoice theme : {CProgram::HighContrastDark, CProgram::Light, CProgram::Dark}) {
            program->setTheme(theme);
            QCOMPARE(program->theme(), theme); // at once
        }
        QVERIFY(QMetaObject::invokeMethod(settings, "accept"));
        QTRY_VERIFY(!settings->property("visible").toBool());
        QCOMPARE(SettingsFile().value(QStringLiteral("program/theme")).toInt(), int(CProgram::Dark));
    }

    void the_about_box_and_the_shortcuts_open_and_esc_closes_them()
    {
        for (const char* name : {"aboutWindow", "shortcutsWindow"}) {
            QQuickWindow* one = dialog(name);
            QVERIFY2(one, name);
            QVERIFY(QMetaObject::invokeMethod(one, "open"));
            QVERIFY2(comesUp(one), name);
            QTRY_VERIFY2(one->activeFocusItem(), name);
            QTest::keyClick(one, Qt::Key_Escape);
            QTRY_VERIFY2(!one->isVisible(), name);
        }
    }

    // With only icons in the sidebar, the name of an entry stands in its tooltip.
    void a_collapsed_sidebar_names_its_entries()
    {
        controller->setSidebarCollapsed(true);
        const auto back = qScopeGuard([this]() { controller->setSidebarCollapsed(false); });
        QStringList said;
        for (QObject* one : page->findChildren<QObject*>()) {
            if (QByteArray(one->metaObject()->className()).startsWith("CToolTip") && one->parent() && one->parent()->property("sideEntry").toBool()) {
                said << one->property("text").toString();
            }
        }
        QVERIFY(said.contains(QStringLiteral("Home")));
        QVERIFY(!said.contains(QString()));
    }

    // An item being edited is asked about first; Cancel keeps the settings.
    void a_factory_reset_asks_about_an_edit_first_and_keeps_the_vaults()
    {
        QSignalSpy restart(CProgram::instance(), &CProgram::restartRequested);
        SettingsFile().setValue(QStringLiteral("security/autoLockMinutes"), 17);
        const int vaults = int(controller->vaults().size());
        QVERIFY(vaults > 0);
        QVERIFY(QMetaObject::invokeMethod(page, "newLogin"));
        window->findChild<QObject*>(QStringLiteral("itemEditor"))->setProperty("changed", true);
        QObject* general = window->findChild<QObject*>(QStringLiteral("settingsWindow"))->property("general").value<QObject*>();
        QVERIFY(general);
        QQuickWindow* unsaved = dialog("unsavedDialog");
        QVERIFY(QMetaObject::invokeMethod(general, "askFactoryReset"));
        QVERIFY(pressIn(QStringLiteral("Factory reset"), QStringLiteral("Reset")));
        QTRY_VERIFY(unsaved->isVisible());
        QVERIFY(QMetaObject::invokeMethod(unsaved, "reject"));
        QTRY_VERIFY(!unsaved->isVisible());
        QCOMPARE(restart.count(), 0);
        QCOMPARE(SettingsFile().value(QStringLiteral("security/autoLockMinutes")).toInt(), 17);

        QVERIFY(QMetaObject::invokeMethod(general, "askFactoryReset"));
        QVERIFY(pressIn(QStringLiteral("Factory reset"), QStringLiteral("Reset")));
        QTRY_VERIFY(unsaved->isVisible());
        QVERIFY(QMetaObject::invokeMethod(unsaved, "discard"));
        QTRY_COMPARE(restart.count(), 1);
        QVERIFY(!SettingsFile().contains(QStringLiteral("security/autoLockMinutes")));
        QCOMPARE(VaultController().vaults().size(), vaults);
    }

    // Cancel at the end of the program: a restart that was asked for does not
    // come at a later, ordinary end.
    void a_quit_that_is_cancelled_takes_the_restart_back()
    {
        QVERIFY(QMetaObject::invokeMethod(page, "newLogin"));
        window->findChild<QObject*>(QStringLiteral("itemEditor"))->setProperty("changed", true);
        CProgramRestart::ask();
        QVERIFY(QMetaObject::invokeMethod(window, "requestQuit"));
        QQuickWindow* unsaved = dialog("unsavedDialog");
        QTRY_VERIFY(unsaved->isVisible());
        QVERIFY(QMetaObject::invokeMethod(unsaved, "reject"));
        QTRY_VERIFY(!CProgramRestart::isAsked());
        QVERIFY(window->isVisible());
    }

    // A "&" in a person's own name is a sign, never the mark of a key.
    void a_name_with_an_ampersand_is_shown_as_it_is()
    {
        const QString id = controller->saveCategory(QString(), QStringLiteral("R&D"));
        QVERIFY(!id.isEmpty());
        const auto* menu = window->findChild<QObject*>(QStringLiteral("listMenuCategory"));
        QVERIFY(menu);
        const auto shown = [menu, &id] {
            for (int at = 0; at < menu->property("count").toInt(); ++at) {
                QQuickItem* one = nullptr;
                QMetaObject::invokeMethod(const_cast<QObject*>(menu), "itemAt", Q_RETURN_ARG(QQuickItem*, one), Q_ARG(int, at));
                if (one && one->objectName() == QStringLiteral("toCategory_") + id)
                    return one->property("text").toString();
            }
            return QString();
        };
        QTRY_COMPARE(shown(), QStringLiteral("R&&D"));
        QVERIFY(controller->deleteCategory(id));
    }

    // Collapsed: every picture whole, and in the middle of the room left of the scroll bar.
    void the_collapsed_sidebar_stands_in_the_middle()
    {
        controller->setSidebarCollapsed(true);
        const auto back = qScopeGuard([this]() { controller->setSidebarCollapsed(false); });
        QTest::qWait(300);
        auto* column = window->findChild<QQuickItem*>(QStringLiteral("vaultColumn"));
        QQuickItem* bar = nullptr;
        for (QQuickItem* one : column->findChildren<QQuickItem*>()) {
            if (QByteArray(one->metaObject()->className()).startsWith("CScrollBar") && one->isVisible() && one->height() > one->width())
                bar = one;
        }
        QVERIFY(bar);
        const double room = bar->mapToItem(column, QPointF(0, 0)).x();
        for (const char* name : {"sidebarToggle", "vaultPicture", "foldButton_categories"}) {
            const auto* one = column->findChild<QQuickItem*>(QString::fromLatin1(name));
            QVERIFY2(one, name);
            const double left = one->mapToItem(column, QPointF(0, 0)).x();
            QVERIFY2(left >= 0 && left + one->width() <= room, name);
            QVERIFY2(qAbs(left + one->width() / 2 - room / 2) <= 1, name);
        }
    }

    // Quit answers in every window, also with a dialog in front (D-016); while a new key is asked for, it is a key.
    void the_quit_key_works_behind_a_dialog()
    {
        QSignalSpy quits(qmlEngine(window), &QQmlEngine::quit);
        controller->setKeepInTray(false);
        QVERIFY(QMetaObject::invokeMethod(page, "newLogin"));
        window->findChild<QObject*>(QStringLiteral("itemEditor"))->setProperty("changed", true);
        QQuickWindow* unsaved = dialog("unsavedDialog");
        QQuickWindow* shortcuts = dialog("shortcutsWindow");
        QVERIFY(QMetaObject::invokeMethod(shortcuts, "open"));
        QVERIFY(comesUp(shortcuts));
        QQuickWindow* generator = dialog("generatorDialog");
        QVERIFY(generator);
        QVERIFY(QMetaObject::invokeMethod(generator, "open"));
        QVERIFY(comesUp(generator));
        QTest::keyClick(generator, Qt::Key_Q, Qt::ControlModifier);
        QVERIFY(!unsaved->isVisible());
        QVERIFY(QMetaObject::invokeMethod(shortcuts, "closeWithoutAsking"));
        QTRY_VERIFY(!shortcuts->isVisible());
        QTest::keyClick(generator, Qt::Key_Q, Qt::ControlModifier);
        QTRY_VERIFY(unsaved->isVisible()); // the question about the item, as for every quit
        QVERIFY(QMetaObject::invokeMethod(unsaved, "reject"));
        QTRY_VERIFY(!unsaved->isVisible());
        QCOMPARE(quits.count(), 0);
        QVERIFY(QMetaObject::invokeMethod(generator, "reject"));
        window->findChild<QObject*>(QStringLiteral("itemEditor"))->setProperty("changed", false);
        QVERIFY(QMetaObject::invokeMethod(page, "closeEditor"));
        controller->setKeepInTray(true);
    }

    // Hide Sensitive in the View menu while Settings is open: no change of Settings, and OK leaves it.
    void a_setting_changed_in_the_main_window_is_followed()
    {
        auto* settings = dialog("settingsWindow");
        QVERIFY(QMetaObject::invokeMethod(settings, "showWindow"));
        QVERIFY(comesUp(settings));
        const bool hides = controller->hideSensitive();
        const int minutes = controller->autoLockMinutes();
        controller->setHideSensitive(!hides);
        QCOMPARE(ownSettings(settings)->property("hideSensitive").toBool(), !hides);
        QVERIFY(!settings->property("hasChanges").toBool());
        // One the person changed here stays as they set it.
        ownSettings(settings)->setProperty("autoLockMinutes", minutes + 2);
        controller->setHideSensitive(hides);
        QCOMPARE(ownSettings(settings)->property("autoLockMinutes").toInt(), minutes + 2);
        QVERIFY(QMetaObject::invokeMethod(settings, "accept"));
        QTRY_VERIFY(!settings->isVisible());
        QCOMPARE(controller->hideSensitive(), hides);
        QCOMPARE(controller->autoLockMinutes(), minutes + 2);
        controller->setAutoLockMinutes(minutes);
    }

    // Changes in Settings: quitting asks; Cancel stays, Discard goes on.
    void a_quit_asks_about_changes_in_the_settings()
    {
        auto* settings = dialog("settingsWindow");
        QVERIFY(QMetaObject::invokeMethod(settings, "showWindow"));
        QVERIFY(comesUp(settings));
        const int before = controller->autoLockMinutes();
        ownSettings(settings)->setProperty("autoLockMinutes", before + 4);
        CProgramRestart::ask();
        QVERIFY(QMetaObject::invokeMethod(window, "requestQuit"));
        QVERIFY(pressIn(QStringLiteral("Unsaved changes"), QStringLiteral("Cancel")));
        QTRY_VERIFY(!CProgramRestart::isAsked());
        QVERIFY(window->isVisible() && settings->isVisible());
        controller->setKeepInTray(false);
        QVERIFY(QMetaObject::invokeMethod(window, "close"));
        QVERIFY(pressIn(QStringLiteral("Unsaved changes"), QStringLiteral("Save")));
        QTRY_VERIFY(!settings->isVisible());
        QTRY_VERIFY(!window->isVisible());
        QCOMPARE(controller->autoLockMinutes(), before + 4);
    }
};

QTEST_MAIN(TestLibraryWindows)
#include "test_library_windows.moc"
