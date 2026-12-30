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
#include "chrono_quick/look/program_font.h"

#include <QFontMetricsF>
#include <QGuiApplication>
#include <QScreen>

#include <algorithm>
#include <cmath>

// --- Version ------------------------------------------------------------
// program_font.cpp 0.0.14

// --- Version history ----------------------------------------------------
// v0.0.14: Initial release

namespace chrono_quick {

namespace {

// Noto Sans 10 pt, never the desktop's font or size; the library holds the files.
constexpr int standardPoints = 10;

int scalingInUse = 0;
TextSizes sizesInUse;

QFont fontOf(int scaling)
{
    QFont font(QStringLiteral("Noto Sans"));
    font.setPointSizeF(standardPoints + scaling);
    return font;
}

TextSizes measured(int scaling)
{
    TextSizes sizes;
    if (scaling == 0)
        return sizes;
    constexpr double pointsPerInch = 72.0;
    constexpr double standardDots = 96.0;
    const QScreen* screen = QGuiApplication::primaryScreen();
    sizes.pixels = qRound(scaling * (screen != nullptr ? screen->logicalDotsPerInchY() : standardDots) / pointsPerInch);
    const QFontMetricsF standard(fontOf(0));
    const QFontMetricsF now(fontOf(scaling));
    sizes.lineChange = std::ceil(now.height()) - std::ceil(standard.height());
    // A font comes in whole pixels, so its text can grow a little more than its points say.
    const QString sample = QStringLiteral("The quick brown fox jumps over the lazy dog 0123456789 -:/");
    sizes.growth = std::max({1.0, static_cast<double>(standardPoints + scaling) / standardPoints,
                             now.horizontalAdvance(sample) / standard.horizontalAdvance(sample)});
    return sizes;
}

} // namespace

int validFontScaling(int points)
{
    return std::clamp(points, smallestFontScaling, largestFontScaling);
}

void setProgramFontScaling(int points)
{
    const int valid = validFontScaling(points);
    if (valid == scalingInUse)
        return;
    emit ProgramFontNotifier::instance().aboutToChange();
    scalingInUse = valid;
    useProgramFont();
    emit ProgramFontNotifier::instance().changed();
}

int programFontScaling()
{
    return scalingInUse;
}

QFont programFont()
{
    return fontOf(scalingInUse);
}

void useProgramFont()
{
    sizesInUse = measured(scalingInUse);
    QGuiApplication::setFont(programFont());
}

const TextSizes& programTextSizes()
{
    return sizesInUse;
}

ProgramFontNotifier& ProgramFontNotifier::instance()
{
    static ProgramFontNotifier* const notifier = new ProgramFontNotifier;
    return *notifier;
}

} // namespace chrono_quick
