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

#include <QObject>

#include <functional>

// --- Version ------------------------------------------------------------
// program_scale.h 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Taken over from the library made with Qt Widgets

namespace chrono_quick {

// How large the program draws itself, in percent of the size the desktop uses.
inline constexpr int smallestProgramScale = 50;
inline constexpr int largestProgramScale = 200;
inline constexpr int programScaleStep = 5;

// Within the limits and on a step.
int validProgramScale(int percent);
// Puts it in use at once, on every window.
void setProgramScale(int percent);
int programScale();
// The same as a factor: 1.0 at 100%.
double programScaleFactor();

// A size at 100%, as large as the scale in use draws it: rounded once, and never less than one pixel where it was
// something at all.
int scaledSize(double size);

// Tells that the scale changed.
class ProgramScaleNotifier : public QObject
{
    Q_OBJECT

public:
    static ProgramScaleNotifier& instance();

signals:
    void changed();
};

// Runs apply now, and again at every change of the scale for as long as owner lives.
void whenScaled(QObject* owner, const std::function<void()>& apply);

} // namespace chrono_quick
