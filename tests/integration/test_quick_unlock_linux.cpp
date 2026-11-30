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

#include <QDBusMetaType>
#include <QMap>
#include <QString>
#include <QtTest>

// --- Version ------------------------------------------------------------
// test_quick_unlock_linux.cpp 0.8.132

// --- Version history ----------------------------------------------------
// v0.8.132: Initial release: the keyring's search attributes can be sent over D-Bus

using namespace chrono_vault;

class TestQuickUnlockLinux : public QObject
{
    Q_OBJECT

private slots:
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
};

QTEST_GUILESS_MAIN(TestQuickUnlockLinux)
#include "test_quick_unlock_linux.moc"
