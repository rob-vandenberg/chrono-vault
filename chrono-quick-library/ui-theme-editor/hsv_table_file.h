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

#include "chrono_quick/color_picker/hsv_colour.h"

#include <QJsonObject>
#include <QString>

#include <optional>

// --- Version ------------------------------------------------------------
// hsv_table_file.h 0.0.18

// --- Version history ----------------------------------------------------
// v0.0.18: The numbers of the colours of applications
// v0.0.3: Taken over from the editor made with Qt Widgets

using chrono_quick::ColourSpace;
using chrono_quick::HsvColour;

class EditedTheme;

// What a UI theme file says for the UI Theme Editor alone (D-046); the library leaves it alone.
struct ThemeFileSpaces {
    bool hasHsvTable = false;
    // The color space it was saved in; none in a file that does not say so.
    std::optional<ColourSpace> savedIn;
};
ThemeFileSpaces spacesOf(const QString& path);

// Completes a theme loaded from the file's RGB table with its HSV table, if it has one. With HSV chosen, that table says
// the colours, and which roles have one of their own; a base colour it leaves out stays as it is. With RGB chosen, only
// numbers that give the colour the theme has are taken. False, with the reason in words, at a wrong number in the table
// chosen. The numbers of an application's colour count in both cases only when they give the colour of the RGB table: that one can be
// written by hand, or alone by Load application theme.
bool readHsvTable(const QString& path, ColourSpace chosen, EditedTheme& theme, QString* problem);

// The parts to save beside the RGB table: the HSV table, and the color space the theme is saved in.
QJsonObject hsvParts(const EditedTheme& theme, ColourSpace savedIn);

// The built-in dark or light theme, with the HSV numbers of its file (D-066).
EditedTheme builtInTheme(bool dark);
