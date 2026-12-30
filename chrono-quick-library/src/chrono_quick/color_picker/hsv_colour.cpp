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
#include "chrono_quick/color_picker/hsv_colour.h"

#include <QStringList>

#include <algorithm>
#include <cmath>

// --- Version ------------------------------------------------------------
// hsv_colour.cpp 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

namespace chrono_quick {

namespace {

double oneDecimal(double number)
{
    return std::round(number * 10) / 10;
}

QString numberText(double number)
{
    return number == std::floor(number) ? QString::number(static_cast<int>(number)) : QString::number(number, 'f', 1);
}

} // namespace

QString colourSpaceName(ColourSpace space)
{
    return space == ColourSpace::Hsv ? QStringLiteral("HSV") : QStringLiteral("RGB");
}

HsvColour HsvColour::of(const QColor& colour)
{
    const QColor rgb = colour.toRgb();
    // A grey has no hue: hue 0.
    const HsvColour whole{static_cast<double>(std::max(0, rgb.hsvHue())), static_cast<double>(rgb.hsvSaturation()),
                          static_cast<double>(rgb.value()), rgb.alpha()};
    if (whole.colour().rgba() == rgb.rgba())
        return whole;
    const double red = rgb.red();
    const double green = rgb.green();
    const double blue = rgb.blue();
    const double most = std::max({red, green, blue});
    const double spread = most - std::min({red, green, blue});
    double hue = 0;
    if (spread > 0) {
        if (most == red)
            hue = 60 * std::fmod((green - blue) / spread + 6, 6);
        else if (most == green)
            hue = 60 * ((blue - red) / spread + 2);
        else
            hue = 60 * ((red - green) / spread + 4);
    }
    hue = oneDecimal(hue);
    return {hue >= 360 ? hue - 360 : hue, oneDecimal(most > 0 ? 255 * spread / most : 0), most, rgb.alpha()};
}

QColor HsvColour::colour() const
{
    const QColor exact = QColor::fromHsvF(static_cast<float>(hue / 360), static_cast<float>(saturation / 255),
                                          static_cast<float>(value / 255));
    // As red, green and blue in whole numbers, as a UI theme file has them.
    QColor rgb = QColor::fromRgb(exact.rgb());
    rgb.setAlpha(alpha);
    return rgb;
}

QString HsvColour::text() const
{
    QStringList numbers{numberText(hue), numberText(saturation), numberText(value)};
    if (alpha < 255)
        numbers.append(QString::number(alpha));
    return numbers.join(QStringLiteral(", "));
}

std::optional<HsvColour> HsvColour::fromText(const QString& text)
{
    const QStringList numbers = text.split(QLatin1Char(','));
    if (numbers.size() != 3 && numbers.size() != 4)
        return std::nullopt;
    bool isHue = false;
    bool isSaturation = false;
    bool isValue = false;
    bool isAlpha = true;
    HsvColour colour{numbers.at(0).trimmed().toDouble(&isHue), numbers.at(1).trimmed().toDouble(&isSaturation),
                     numbers.at(2).trimmed().toDouble(&isValue),
                     numbers.size() == 4 ? numbers.at(3).trimmed().toInt(&isAlpha) : 255};
    // Written so that "nan" is out of range too.
    const auto isWithin = [](double number, double highest) { return number >= 0 && number <= highest; };
    if (!isHue || !isSaturation || !isValue || !isAlpha || !isWithin(colour.hue, 360) || colour.hue == 360
        || !isWithin(colour.saturation, 255) || !isWithin(colour.value, 255) || !isWithin(colour.alpha, 255))
        return std::nullopt;
    return colour;
}

HsvColour HsvColour::of(const QVariantMap& numbers)
{
    return {numbers.value(QStringLiteral("hue")).toDouble(), numbers.value(QStringLiteral("saturation")).toDouble(),
            numbers.value(QStringLiteral("value")).toDouble(), numbers.value(QStringLiteral("alpha"), 255).toInt()};
}

QVariantMap HsvColour::map() const
{
    return {{QStringLiteral("hue"), hue}, {QStringLiteral("saturation"), saturation}, {QStringLiteral("value"), value}, {QStringLiteral("alpha"), alpha}};
}

} // namespace chrono_quick
