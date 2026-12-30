// SPDX-License-Identifier: AGPL-3.0-only
//
// WebNameLookup, asks for the address of a website without anybody having to wait for it.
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

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <netdb.h>
#endif

#include "chrono_quick/web/web_name_lookup.h"

#include <QHostAddress>

#include <mutex>
#include <string>
#include <thread>

// --- Version ------------------------------------------------------------
// web_name_lookup.cpp 0.0.12

// --- Version history ----------------------------------------------------
// v0.0.12: Initial release

namespace chrono_quick {

namespace {

constexpr int kStaysFound = 50 * 1000;  // milliseconds; Qt keeps an address for a minute

// Only the system is asked here, nothing of Qt: the program may be gone when the answer comes.
bool isKnown(const std::string &host)
{
#ifdef _WIN32
    WSADATA data;
    if (WSAStartup(MAKEWORD(2, 2), &data) != 0)
        return false;
#endif
    addrinfo *addresses = nullptr;
    const bool isFound = getaddrinfo(host.c_str(), nullptr, nullptr, &addresses) == 0 && addresses;
    if (addresses)
        freeaddrinfo(addresses);
#ifdef _WIN32
    WSACleanup();
#endif
    return isFound;
}

} // namespace

// Between the thread that asks and the one that waits; it lives as long as one of the two.
struct WebNameLookup::Line {
    std::mutex mutex;
    QObject *owner = nullptr;  // null when nobody waits any more
};

WebNameLookup::WebNameLookup(QObject *owner)
    : m_line(std::make_shared<Line>())
{
    m_line->owner = owner;
}

WebNameLookup::~WebNameLookup()
{
    const std::lock_guard<std::mutex> lock(m_line->mutex);
    m_line->owner = nullptr;
}

void WebNameLookup::find(const QString &host, const std::function<void(bool)> &answered)
{
    const auto found = m_found.constFind(host);
    if (!QHostAddress(host).isNull() || (found != m_found.cend() && !found->hasExpired(kStaysFound))) {
        answered(true);
        return;
    }
    std::thread([this, line = m_line, name = host.toStdString(), host, answered] {
        const bool isFound = isKnown(name);
        const std::lock_guard<std::mutex> lock(line->mutex);
        if (!line->owner)
            return;
        QMetaObject::invokeMethod(line->owner, [this, host, answered, isFound] {
            if (isFound)
                m_found[host].start();
            answered(isFound);
        }, Qt::QueuedConnection);
    }).detach();
}

} // namespace chrono_quick
