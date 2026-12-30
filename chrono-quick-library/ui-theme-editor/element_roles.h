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
#include <QString>
#include <QStringList>

#include <optional>

// --- Version ------------------------------------------------------------
// element_roles.h 0.0.19

// --- Version history ----------------------------------------------------
// v0.0.19: An element of a program names a row of colours, and the colour it has now
// v0.0.18: An element of a program names the colours of its own
// v0.0.3: Initial release

class QPointF;
class QQuickItem;
class QQuickWindow;

// What an element of a program names of that program, by the names in its UI theme file: colours, a row of them, and the colour it has at the
// moment of the click.
struct NamedByElement
{
    QStringList colours;
    QString row;
    QString colourNow;

    bool isEmpty() const { return colours.isEmpty() && row.isEmpty() && colourNow.isEmpty(); }
};

// What a click on an element of the sample windows found: its name in plain words, every colour (role) it uses, and the colours of the
// part clicked, which the editor frames; with no part named, all of them are framed. An element that shows a base colour has that too.
struct ClickedElement
{
    QString name;
    QList<chrono_quick::ColourRole> roles;
    QList<chrono_quick::ColourRole> part;
    std::optional<chrono_quick::BaseColour> base = {};
    NamedByElement application = {};
};

// The element at `place` in the window. A control of the library is known by its type. An item that a sample window draws itself says its
// colours in "sampleElement": {name, roles, part, base, isWhole}, with the names of the roles in the code; "isWhole" when the texts in it
// belong to it. An item in a window of a program names colours of that program in "applicationColours", one name or a list, as in its UI
// theme file: "gauge_blue", or "chrono-example/gauge_blue"; or a row of colours in "applicationRow", as "Load". "applicationColourNow" is the colour it has now. All count for the texts and pictures in it too, not for the controls in it.
ClickedElement elementAt(const QQuickWindow* window, const QPointF& place);
