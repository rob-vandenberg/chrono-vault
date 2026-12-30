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

#include <QList>
#include <QString>

// --- Version ------------------------------------------------------------
// ui_theme_entries.h 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Taken over from the library made with Qt Widgets

namespace chrono_quick {

// One name and value of a UI theme file, whatever its format. The names are the same in every format: "program",
// "version", "theme", and "<kind>.<name>" for a colour, e.g. "base.accent" or "own.focus_ring".
struct UiThemeEntry {
    int line;  // in the file, from 1; 0 when the format's reader does not tell it
    QString key;
    QString value;
};

} // namespace chrono_quick
