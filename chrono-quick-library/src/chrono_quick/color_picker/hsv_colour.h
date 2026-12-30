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

#include <QColor>
#include <QString>
#include <QVariantMap>

#include <optional>

// --- Version ------------------------------------------------------------
// hsv_colour.h 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

namespace chrono_quick {

// What a colour is worked with: Hue, Sat and Val, from which RGB is calculated, or RGB itself.
enum class ColourSpace { Hsv, Rgb };

// "HSV" or "RGB", as a window shows it.
QString colourSpaceName(ColourSpace space);

// A colour as the numbers entered for it: Hue 0 to 359, Sat and Val 0 to 255, and its alpha. A colour that comes from RGB has whole numbers
// where they give it exactly, and one decimal where they do not: with one decimal, each of the 16,777,216 colours comes back exactly.
struct HsvColour
{
    double hue = 0;
    double saturation = 0;
    double value = 0;
    int alpha = 255;

    static HsvColour of(const QColor& colour);
    // In QML it is {hue, saturation, value, alpha}.
    static HsvColour of(const QVariantMap& numbers);
    QVariantMap map() const;
    QColor colour() const;

    // "216, 41, 31", with a fourth number for a colour that is partly see-through.
    QString text() const;
    static std::optional<HsvColour> fromText(const QString& text);

    bool operator==(const HsvColour& other) const = default;
};

} // namespace chrono_quick
