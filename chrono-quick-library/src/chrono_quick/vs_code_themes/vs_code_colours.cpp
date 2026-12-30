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

#include "chrono_quick/vs_code_themes/vs_code_colours.h"

#include "chrono_quick/look/contrast.h"
#include "chrono_quick/vs_code_themes/vs_code_table.h"

#include <QJsonObject>

#include <algorithm>

// --- Version ------------------------------------------------------------
// vs_code_colours.cpp 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Taken over from the library made with Qt Widgets

namespace chrono_quick {

namespace {

QColor withOpacity(QColor color, double part)
{
    color.setAlphaF(static_cast<float>(color.alphaF() * part));
    return color;
}

// Lighter by this part of its own lightness, or darker when it is below zero.
QColor shaded(const QColor &color, double part)
{
    const QColor hsl = color.toHsl();
    const double lightness = std::clamp(hsl.lightnessF() * (1 + part), 0.0, 1.0);
    return QColor::fromHslF(std::max(hsl.hslHueF(), 0.0F), hsl.hslSaturationF(), static_cast<float>(lightness), color.alphaF()).toRgb();
}

QColor mixed(const QColor &one, const QColor &other, double share)
{
    const auto part = [share](float from, float to) { return static_cast<float>(from + (to - from) * share); };
    return QColor::fromRgbF(part(one.redF(), other.redF()), part(one.greenF(), other.greenF()), part(one.blueF(), other.blueF()), part(one.alphaF(), other.alphaF()));
}

// So much of the way away from the background, or toward it, that it stands out less than the color itself.
QColor lessThan(const QColor &color, const QColor &background, double part)
{
    const double own = luminance(color);
    const double behind = luminance(background);
    if (own <= 0 && behind <= 0)
        return color;
    return shaded(color, behind < own ? -part * (own - behind) / own : part * (behind - own) / behind);
}

QString keyOf(VsCodeKind kind)
{
    switch (kind) {
    case VsCodeKind::Dark:
        break;
    case VsCodeKind::Light:
        return QStringLiteral("light");
    case VsCodeKind::HighContrastDark:
        return QStringLiteral("hcDark");
    case VsCodeKind::HighContrastLight:
        return QStringLiteral("hcLight");
    }
    return QStringLiteral("dark");
}

} // namespace

std::optional<QColor> VsCodeColours::color(const QString &name) const
{
    if (const auto found = m_theme.colors.find(name); found != m_theme.colors.end())
        return found->second;
    return valueOf(vs_code_table::defaults().value(name).toObject().value(keyOf(m_theme.kind)));
}

std::optional<QColor> VsCodeColours::first(const QStringList &names) const
{
    for (const QString &each : names) {
        const QString name = each.section(QLatin1Char(' '), -1);
        const QString word = each.contains(QLatin1Char(' ')) ? each.section(QLatin1Char(' '), 0, 0).mid(1) : QString();
        std::optional<QColor> found = color(name);
        if (!found)
            continue;
        constexpr double whole = 100;
        if (word.contains(QLatin1Char('%')))
            found = withOpacity(*found, word.section(QLatin1Char('%'), 0, 0).toDouble() / whole);
        return found;
    }
    return std::nullopt;
}

std::optional<QColor> VsCodeColours::valueOf(const QJsonValue &rule) const
{
    if (rule.isString())
        return vs_code_theme::colorIn(rule);
    if (!rule.isObject())
        return std::nullopt;
    if (const QJsonValue followed = rule[QLatin1String("follow")]; followed.isString())
        return color(followed.toString());
    if (const QJsonValue one = rule[QLatin1String("mix")]; !one.isUndefined()) {
        const std::optional<QColor> from = valueOf(one);
        const std::optional<QColor> toward = valueOf(rule[QLatin1String("with")]);
        return from && toward ? std::optional(mixed(*from, *toward, rule[QLatin1String("share")].toDouble())) : std::nullopt;
    }
    std::optional<QColor> found = valueOf(rule[QLatin1String("color")]);
    if (!found)
        return std::nullopt;
    if (const QJsonValue background = rule[QLatin1String("less-than")]; !background.isUndefined()) {
        const std::optional<QColor> behind = valueOf(background);
        if (!behind)
            return std::nullopt;
        found = lessThan(*found, *behind, rule[QLatin1String("part")].toDouble());
    }
    if (const QJsonValue below = rule[QLatin1String("over")]; !below.isUndefined()) {
        const std::optional<QColor> behind = valueOf(below);
        found = behind ? vs_code_theme::over(*found, *behind) : *found;
    }
    if (const QJsonValue lighter = rule[QLatin1String("lighter")]; lighter.isDouble())
        found = shaded(*found, lighter.toDouble());
    if (const QJsonValue darker = rule[QLatin1String("darker")]; darker.isDouble())
        found = shaded(*found, -darker.toDouble());
    if (const QJsonValue opacity = rule[QLatin1String("opacity")]; opacity.isDouble())
        found = withOpacity(*found, opacity.toDouble());
    return found;
}

} // namespace chrono_quick
