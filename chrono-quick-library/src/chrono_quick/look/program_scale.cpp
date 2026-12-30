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


#include "chrono_quick/look/program_scale.h"

#include <QCoreApplication>

#include <algorithm>
#include <cmath>

// --- Version ------------------------------------------------------------
// program_scale.cpp 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Taken over from the library made with Qt Widgets

namespace chrono_quick {

namespace {

int scaleInUse = 100;

} // namespace

int validProgramScale(int percent)
{
    const int limited = std::clamp(percent, smallestProgramScale, largestProgramScale);
    return (limited + programScaleStep / 2) / programScaleStep * programScaleStep;
}

void setProgramScale(int percent)
{
    const int valid = validProgramScale(percent);
    if (valid == scaleInUse)
        return;
    scaleInUse = valid;
    emit ProgramScaleNotifier::instance().changed();
}

int programScale()
{
    return scaleInUse;
}

double programScaleFactor()
{
    return scaleInUse / 100.0;
}

int scaledSize(double size)
{
    const double scaled = size * programScaleFactor();
    return size <= 0 ? qRound(scaled) : std::max(1, qRound(scaled));
}

ProgramScaleNotifier& ProgramScaleNotifier::instance()
{
    static ProgramScaleNotifier* const notifier = new ProgramScaleNotifier;
    return *notifier;
}

void whenScaled(QObject* owner, const std::function<void()>& apply)
{
    apply();
    QObject::connect(&ProgramScaleNotifier::instance(), &ProgramScaleNotifier::changed, owner, apply);
}

} // namespace chrono_quick
