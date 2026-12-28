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

#include "app_setup.h"
#include "start_for_tests.h"
#include "vault_controller.h"
#include "version.h"

#include <QFont>
#include <QList>
#include <QQmlApplicationEngine>
#include <QQmlError>
#include <QQuickItem>
#include <QQuickWindow>
#include <QRect>
#include "settings_files.h"
#include <QStandardPaths>
#include <QtQml/QQmlExtensionPlugin>
#include <QtTest>

// --- Version ------------------------------------------------------------
// test_main_window.cpp 2.0.151

// --- Version history ----------------------------------------------------
// v2.0.151: With the windows of the Chrono Quick Library
// v1.2.144: The About box at 689 by 496 (section 6); its layout and colours tested in test_about_box
// v1.2.143: The About box shows only the text of our licence file, as plain text (the owner, D-021)
// v0.1.42: Tests of Esc through the menu bar and the About box (D-052)
// v0.0.39: Tests of the settings tidied, the scroll bars and Esc in the About box (D-049)
// v0.0.38: The settings in chrono-vault.ini, the vaults in chrono-vault.conf (D-026)
// v0.0.11: The About box at 555 by 440, never smaller
// v0.0.9: The About box's name, copyright and link lined up with the icon
// v0.0.8: The About box shows every licence, ours first, Check for update at the bottom left; the tray text
// v0.0.4: Chrono Vault's own style and fonts; the version in the title
// v0.0.3: Settings of the test's own, never the person's
// v0.0.1: Initial release

Q_IMPORT_QML_PLUGIN(ChronoVaultPlugin)

class TestMainWindow : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void the_main_window_loads_without_qml_errors_and_is_titled_chrono_vault();
    void the_tray_setting_says_keep_chrono_vault_running();
    void esc_closes_the_about_box_and_only_the_about_box();
};

void TestMainWindow::initTestCase()
{
    QStandardPaths::setTestModeEnabled(true);
    QCoreApplication::setOrganizationName(QStringLiteral("Chrono Vault Tests"));
    QCoreApplication::setApplicationName(QStringLiteral("test_main_window"));
    startForTests();
}

void TestMainWindow::the_main_window_loads_without_qml_errors_and_is_titled_chrono_vault()
{
    QList<QQmlError> qmlWarnings;
    QQmlApplicationEngine engine;
    QObject::connect(&engine, &QQmlEngine::warnings, &engine,
                     [&qmlWarnings](const QList<QQmlError>& warnings) { qmlWarnings.append(warnings); });

    engine.loadFromModule("ChronoVault", "Main");

    QString warningText;
    for (const QQmlError& warning : std::as_const(qmlWarnings)) {
        warningText += warning.toString() + QLatin1Char('\n');
    }
    QVERIFY2(qmlWarnings.isEmpty(), qPrintable(warningText));
    QCOMPARE(engine.rootObjects().size(), 1);

    auto* window = qobject_cast<QQuickWindow*>(engine.rootObjects().constFirst());
    QVERIFY(window != nullptr);
    QCOMPARE(window->title(), QStringLiteral("Chrono Vault ") + chrono_vault::programVersion());

    // The Noto fonts, carried inside the program (D-017).
    QCOMPARE(QGuiApplication::font().family(), QStringLiteral("Noto Sans"));
    auto* masterPassword = window->findChild<QObject*>(QStringLiteral("masterPasswordField"));
    QVERIFY(masterPassword != nullptr);
    // The placeholder in the normal font, a typed password in the monospaced one (the owner, 0.3.65).
    masterPassword->setProperty("text", QStringLiteral("typed"));
    QCOMPARE(masterPassword->property("font").value<QFont>().family(), QStringLiteral("Noto Sans Mono"));
    masterPassword->setProperty("text", QString());

    // Leave nothing behind (OR-11): the window goes with the engine.
    window->close();
}

void TestMainWindow::the_tray_setting_says_keep_chrono_vault_running()
{
    QQmlApplicationEngine engine;
    engine.loadFromModule("ChronoVault", "Main");
    QVERIFY(!engine.rootObjects().isEmpty());
    QObject* box = engine.rootObjects().constFirst()->findChild<QObject*>(QStringLiteral("keepInTrayBox"));
    QVERIFY(box);
    QCOMPARE(box->property("text").toString(), QStringLiteral("Keep Chrono Vault running in the system tray"));
}

// Esc closes the About box also with "Use the Esc key to exit the program"
// ticked for the main window, which then stays (D-048, D-049).
void TestMainWindow::esc_closes_the_about_box_and_only_the_about_box()
{
    QQmlApplicationEngine engine;
    engine.loadFromModule("ChronoVault", "Main");
    QVERIFY(!engine.rootObjects().isEmpty());
    auto* mainWindow = qobject_cast<QQuickWindow*>(engine.rootObjects().constFirst());
    QVERIFY(mainWindow);
    auto* controller = engine.singletonInstance<chrono_vault::VaultController*>("ChronoVault", "VaultController");
    QVERIFY(controller);
    controller->setTrayAvailable(true);
    controller->setEscapeExits(true);
    mainWindow->show();
    QVERIFY(QTest::qWaitForWindowExposed(mainWindow));
    auto* about = qobject_cast<QQuickWindow*>(mainWindow->findChild<QObject*>(QStringLiteral("aboutWindow")));
    QVERIFY(about);
    // Opened as you do: Help in the menu bar, then About (D-052).
    QObject* helpMenu = mainWindow->findChild<QObject*>(QStringLiteral("helpMenu"));
    QVERIFY(helpMenu);
    QVERIFY(QMetaObject::invokeMethod(helpMenu, "open"));
    QTRY_VERIFY(helpMenu->property("opened").toBool());
    QObject* aboutAction = nullptr;
    for (QObject* action : mainWindow->findChildren<QObject*>()) {
        if (action->property("actionId").toString() == QStringLiteral("about")) {
            aboutAction = action;
        }
    }
    QVERIFY(aboutAction);
    QVERIFY(QMetaObject::invokeMethod(aboutAction, "trigger"));
    QVERIFY(QMetaObject::invokeMethod(helpMenu, "close"));
    QTRY_VERIFY(about->isVisible());
    about->requestActivate();
    QTRY_COMPARE(QGuiApplication::focusWindow(), static_cast<QWindow*>(about));
    QTest::keyClick(about, Qt::Key_Escape);
    QTRY_VERIFY(!about->isVisible());
    QVERIFY(mainWindow->isVisible());
    controller->setEscapeExits(false);
}

QTEST_MAIN(TestMainWindow)
#include "test_main_window.moc"
