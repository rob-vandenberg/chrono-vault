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
#include "quick_unlock.h"
#include "secret_store.h"

#include <QDBusConnection>
#include <QDBusError>
#include <QDBusMetaType>
#include <QMap>
#include <QString>
#include <QtTest>

// --- Version ------------------------------------------------------------
// test_quick_unlock_linux.cpp 2.0.156

// --- Version history ----------------------------------------------------
// v2.0.156: Never the shared connection to a message bus
// v0.8.132: Initial release: the keyring's search attributes can be sent over D-Bus

using namespace chrono_vault;

class TestQuickUnlockLinux : public QObject
{
    Q_OBJECT

private slots:
    // No bus at all: this test reaches no keyring and no reader.
    void initTestCase()
    {
        qputenv("DBUS_SESSION_BUS_ADDRESS", "unix:path=/nonexistent/session");
        qputenv("DBUS_SYSTEM_BUS_ADDRESS", "unix:path=/nonexistent/system");
    }
    // The keyring is searched with a map of text to text. Qt sends that map
    // over D-Bus only once its type is registered; the fingerprint code must
    // register it itself, never rely on another part of the program.
    void the_search_attributes_can_be_sent_once_the_unlocker_is_made()
    {
        const QMetaType map = QMetaType::fromType<QMap<QString, QString>>();
        QVERIFY2(QDBusMetaType::typeToSignature(map) == nullptr,
                 "nothing in this test may register the map before the unlocker does");
        const std::unique_ptr<QuickUnlock> unlocker = makeQuickUnlock();
        QVERIFY(unlocker != nullptr);
        QCOMPARE(QByteArray(QDBusMetaType::typeToSignature(map)), QByteArray("a{ss}"));
    }

    // They run in threads of their own. Qt keeps the last error of a
    // connection without a lock, so a call that waits there must never go
    // over the shared connection: two at one moment damaged the memory.
    void what_runs_in_another_thread_leaves_the_shared_connections_alone()
    {
        const QString session = QDBusConnection::sessionBus().lastError().message();
        const QString system = QDBusConnection::systemBus().lastError().message();
        QVERIFY(!makeQuickUnlock()->available());
        const auto store = makeSecretStore();
        QVERIFY(!store->keep(QStringLiteral("test"), "secret"));
        QCOMPARE(store->find(QStringLiteral("test")).first, SecretStore::Result::Unavailable);
        QVERIFY(!store->remove(QStringLiteral("test")));
        QCOMPARE(QDBusConnection::sessionBus().lastError().message(), session);
        QCOMPARE(QDBusConnection::systemBus().lastError().message(), system);
    }
};

QTEST_GUILESS_MAIN(TestQuickUnlockLinux)
#include "test_quick_unlock_linux.moc"
