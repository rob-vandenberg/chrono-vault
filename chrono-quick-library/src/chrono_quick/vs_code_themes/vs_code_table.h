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

#include "chrono_quick/look/colour_table.h"

#include <QJsonObject>
#include <QString>
#include <QStringList>

#include <vector>

// --- Version ------------------------------------------------------------
// vs_code_table.h 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Taken over from the library made with Qt Widgets

namespace chrono_quick {

// What vs-code-ui-colours.json says of the colors of VS Code. In a list of names the first one that gives a color counts, and a name can have a word
// in front of it (VsCodeColours::first).
namespace vs_code_table {

struct RoleRow {
    ColourRole role = ColourRole::Text;
    QStringList names;
    ColourRole behind = ColourRole::WindowBackground;
};

struct BaseRow {
    BaseColour base = BaseColour::Text;
    QString name;
};

// What VS Code shows for a color that a theme lacks, by its name, for each kind of theme.
const QJsonObject &defaults();
const std::vector<RoleRow> &roleColours();
const std::vector<BaseRow> &baseColours();

} // namespace vs_code_table

} // namespace chrono_quick
