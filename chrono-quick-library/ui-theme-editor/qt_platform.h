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


#pragma once

#include <QByteArray>


// --- Version ------------------------------------------------------------
// qt_platform.h 0.0.3

// --- Version history ----------------------------------------------------
// v0.0.3: Taken over from the editor made with Qt Widgets

// The Qt platform the editor asks for, from its environment: "xcb" (Xwayland) in a Wayland session that has an X
// display, because native Wayland lets no program place its own windows, and the editor opens its three windows in a
// layout and keeps their places. Empty means Qt's own choice: on X11, without Xwayland, or when the person chose a
// platform with QT_QPA_PLATFORM.
QByteArray qtPlatformFor(const QByteArray& waylandDisplay, const QByteArray& sessionType, const QByteArray& display,
                         const QByteArray& chosenPlatform);

// Asks Qt for that platform. Called before the QApplication is made.
void choosePlatform();
