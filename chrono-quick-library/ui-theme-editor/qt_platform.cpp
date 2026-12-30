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


#include "qt_platform.h"

#include <QtGlobal>


// --- Version ------------------------------------------------------------
// qt_platform.cpp 0.0.3

// --- Version history ----------------------------------------------------
// v0.0.3: Taken over from the editor made with Qt Widgets

QByteArray qtPlatformFor(const QByteArray& waylandDisplay, const QByteArray& sessionType, const QByteArray& display,
                         const QByteArray& chosenPlatform)
{
    if (!chosenPlatform.isEmpty() || display.isEmpty())
        return {};
    if (waylandDisplay.isEmpty() && sessionType.toLower() != "wayland")
        return {};
    return QByteArrayLiteral("xcb");
}

void choosePlatform()
{
    const QByteArray platform = qtPlatformFor(qgetenv("WAYLAND_DISPLAY"), qgetenv("XDG_SESSION_TYPE"),
                                              qgetenv("DISPLAY"), qgetenv("QT_QPA_PLATFORM"));
    if (!platform.isEmpty())
        qputenv("QT_QPA_PLATFORM", platform);
}
