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

#include <QList>
#include <optional>
#include <QString>

// --- Version ------------------------------------------------------------
// colour_names.h 0.0.3

// --- Version history ----------------------------------------------------
// v0.0.3: Taken over from the editor made with Qt Widgets

// The name of a colour, for the title of the colour picker: its row, and which colour of the row: "Button border".
QString roleName(chrono_quick::ColourRole role);
QString baseColourName(chrono_quick::BaseColour base);
// The name of its row in the Base colours section: a gradient's top without the word "top".
QString baseRowName(chrono_quick::BaseColour base);

// A group box of the Base colours section. A gradient is one row: its top stands for both.
struct BaseGroup {
    QString name;
    QList<chrono_quick::BaseColour> bases;
};
QList<BaseGroup> baseGroups();
// The bottom of a gradient shown on one row with its top; none for any other base colour.
std::optional<chrono_quick::BaseColour> pairedBase(chrono_quick::BaseColour top);
// The role's name in the code (chrono_quick::ColourRole), as the colour editor shows it after the name.
QString roleCodeName(chrono_quick::ColourRole role);
// The background a text role is drawn on, for its preview; none for a role that is no text.
std::optional<chrono_quick::ColourRole> backgroundOfText(chrono_quick::ColourRole role);
