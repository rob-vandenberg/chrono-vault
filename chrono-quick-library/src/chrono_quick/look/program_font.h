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

#include <QFont>
#include <QObject>

// --- Version ------------------------------------------------------------
// program_font.h 0.0.14

// --- Version history ----------------------------------------------------
// v0.0.14: Initial release

namespace chrono_quick {

// The font scaling: whole points more or less than the 10 points of the program's text, in use at once in every window.
inline constexpr int smallestFontScaling = -4;
inline constexpr int largestFontScaling = 8;

// Within the limits.
int validFontScaling(int points);
void setProgramFontScaling(int points);
int programFontScaling();
// The font of the program's text now; that of the application is the same.
QFont programFont();
// Puts it in use when the program starts.
void useProgramFont();

// What the text needs now, against the text of 10 points; all of it at 100% UI scaling.
struct TextSizes
{
    int pixels = 0;         // more or less, for a text with a size of its own in pixels
    double lineChange = 0;  // how much higher, or lower, a line is
    double growth = 1;      // how many times as wide the text is, never less than 1
};
const TextSizes& programTextSizes();

// Tells that the font scaling changed.
class ProgramFontNotifier : public QObject
{
    Q_OBJECT

public:
    static ProgramFontNotifier& instance();

signals:
    // Before anything has changed: a window that must keep its size notes it.
    void aboutToChange();
    void changed();
};

} // namespace chrono_quick
