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

#pragma once

#include <QAtomicInt>
#include <QDBusConnection>
#include <QString>

// --- Version ------------------------------------------------------------
// own_bus_linux.h 2.0.156

// --- Version history ----------------------------------------------------
// v2.0.156: Initial release

namespace chrono_vault {

// A connection to the session's or the system's message bus for one task in a
// thread of its own, closed when the task ends. Qt keeps the last error of a
// connection without a lock and writes it at every call that waits, so two
// threads that wait on the shared connection at one moment damage the
// program's memory. A session of the keyring belongs to the connection that
// opened it: one task uses one OwnBus from its first call to its last.
class OwnBus
{
public:
    explicit OwnBus(QDBusConnection::BusType type)
        : name(QStringLiteral("chrono-vault-%1").arg(next())), bus(QDBusConnection::connectToBus(type, name))
    {
    }
    ~OwnBus()
    {
        if (!staysOpen) {
            QDBusConnection::disconnectFromBus(name);
        }
    }
    OwnBus(const OwnBus&) = delete;
    OwnBus& operator=(const OwnBus&) = delete;

    [[nodiscard]] const QDBusConnection& connection() const { return bus; }
    // A question of the desktop, such as for the keyring's password, may go
    // away with the connection that asked: it stays open until the program ends.
    void keepOpen() { staysOpen = true; }

private:
    static int next()
    {
        static QAtomicInt last;
        return last.fetchAndAddRelaxed(1);
    }

    QString name;
    QDBusConnection bus;
    bool staysOpen = false;
};

} // namespace chrono_vault
