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

#include <QColor>
#include <QList>

// --- Version ------------------------------------------------------------
// contrast.h 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Taken over from the library made with Qt Widgets

namespace chrono_quick {

// From 1 (the same) to 21 (black and white), as the Web Content Accessibility Guidelines define it. Both without opacity.
double contrast(const QColor& one, const QColor& other);
// How light a colour is to the eye: 0 for black, 1 for white.
double luminance(const QColor& colour);

// A text, an icon or a mark of a UI theme, and what can be behind it.
struct TextOnBackgrounds {
    ColourRole text;
    QList<ColourRole> backgrounds;
    bool isDisabled = false;
};
// Every one there is.
const QList<TextOnBackgrounds>& textsOnBackgrounds();

// The colour itself when it has this contrast with every background; else the nearest one, lighter or darker, that has it. Where none has
// it with all of them: black or white, the one that is read best.
QColor readable(const QColor& text, const QList<QColor>& backgrounds, double least);

// The first shade on the way from this colour to another that has this contrast with it; the other colour when none has.
QColor standingOut(const QColor& from, const QColor& to, double least);

// Gives each text of the theme that can't be read an own colour that can; those of disabled things stay as they are. Where a text has dark and
// light backgrounds, so that no colour can be read on all of them, those that differ from its first one come nearer to that.
void makeTextsReadable(ColourTable& colours, double least);

} // namespace chrono_quick
