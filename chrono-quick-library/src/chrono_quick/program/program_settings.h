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

// --- Version ------------------------------------------------------------
// program_settings.h 0.0.3

// --- Version history ----------------------------------------------------
// v0.0.3: After a factory reset no window writes its place
// v0.0.2: Initial release

class QSettings;

namespace chrono_quick {

// Where the library keeps what belongs to the user: places of windows, the choices of its pages. The program gives its own QSettings
// before its first window and keeps it alive; without one nothing is kept.
void setProgramSettings(QSettings* settings);
QSettings* programSettings();
// After a factory reset no window keeps its place: the windows that close then would bring them back.
void setSettingsDeleted();
bool areSettingsDeleted();

} // namespace chrono_quick
