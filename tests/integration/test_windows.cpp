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

#include "single_instance.h"

#include <QFile>
#include <QGuiApplication>
#include <QScreen>
#include "settings_files.h"
#include <QSignalSpy>
#include <QStandardPaths>
#include <QThread>
#include <QWindow>
#include <QtTest>

// --- Version ------------------------------------------------------------
// test_windows.cpp 2.0.151

// --- Version history ----------------------------------------------------
// v2.0.151: The Chrono Quick Library's test helpers
// v0.0.38: The settings in chrono-vault.ini, the vaults in chrono-vault.conf (D-026)
// v0.0.11: A window past its screen's edge is moved back inside
// v0.0.4: Initial release

using namespace chrono_vault;

// One Chrono Vault per person, and windows that remember (D-020).
class TestWindows : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    void a_second_start_is_turned_away_and_asks_the_first_to_come_forward();
    void a_name_left_behind_does_not_block_a_new_start();

private:
    const QString name = QStringLiteral("chrono-vault-test-windows");
};

void TestWindows::initTestCase()
{
    QStandardPaths::setTestModeEnabled(true);
    QCoreApplication::setOrganizationName(QStringLiteral("Chrono Vault Tests"));
    QCoreApplication::setApplicationName(QStringLiteral("test_windows"));
    SettingsFile().clear();
    VaultsFile().clear();
}

void TestWindows::cleanupTestCase()
{
    SettingsFile settings;
    settings.clear();
    settings.sync();
    QFile::remove(settings.fileName());
    QFile::remove(VaultsFile().fileName());
}

void TestWindows::a_second_start_is_turned_away_and_asks_the_first_to_come_forward()
{
    // The running Chrono Vault answers on a thread of its own, as a separate
    // program would, so the later start's waiting cannot block it.
    QThread running;
    auto* first = new SingleInstance(name);
    QVERIFY(first->becomeTheOnlyOne());
    int asked = 0;
    connect(first, &SingleInstance::showRequested, this, [&asked]() { ++asked; }, Qt::QueuedConnection);
    first->moveToThread(&running);
    running.start();

    SingleInstance second(name);
    QVERIFY(!second.becomeTheOnlyOne());
    QTRY_COMPARE(asked, 1);

    // Gone before this test ends, its connection closed (OR-11).
    QMetaObject::invokeMethod(first, [first]() { delete first; }, Qt::BlockingQueuedConnection);
    running.quit();
    QVERIFY(running.wait(5000));
}

void TestWindows::a_name_left_behind_does_not_block_a_new_start()
{
    {
        SingleInstance gone(name);
        QVERIFY(gone.becomeTheOnlyOne());
    }
    SingleInstance next(name);
    QVERIFY(next.becomeTheOnlyOne());
}

QTEST_MAIN(TestWindows)
#include "test_windows.moc"
