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


#include "chrono_quick/look/theme.h"
#include "chrono_quick/look/colour_table.h"
#include "chrono_quick/look/c_colours.h"

#include <QGuiApplication>
#include <QStyleHints>

// --- Version ------------------------------------------------------------
// theme.cpp 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Taken over from the library made with Qt Widgets

namespace chrono_quick {

namespace {

std::optional<ColourTable>& keptCustomColours()
{
    static std::optional<ColourTable> colours;
    return colours;
}

} // namespace

QString themeName(Theme theme)
{
    return theme == Theme::Light ? QStringLiteral("light")
         : theme == Theme::Dark  ? QStringLiteral("dark")
         : theme == Theme::HighContrastLight ? QStringLiteral("high-contrast-light")
         : theme == Theme::HighContrastDark  ? QStringLiteral("high-contrast-dark")
         : theme == Theme::Custom       ? QStringLiteral("custom")
                                        : QStringLiteral("system");
}

Theme themeFromName(const QString& name)
{
    return name == QLatin1String("light") ? Theme::Light
         : name == QLatin1String("dark")  ? Theme::Dark
         : name == QLatin1String("high-contrast-light") ? Theme::HighContrastLight
         : name == QLatin1String("high-contrast-dark")  ? Theme::HighContrastDark
         : name == QLatin1String("custom")        ? Theme::Custom
                                                  : Theme::System;
}

bool isDark(Theme theme)
{
    if (theme == Theme::Custom && customColours())
        return customColours()->isDark();
    if (theme == Theme::System || theme == Theme::Custom)
        return QGuiApplication::styleHints()->colorScheme() == Qt::ColorScheme::Dark;
    return theme != Theme::Light && theme != Theme::HighContrastLight;
}

ColourTable coloursOf(Theme theme)
{
    if (theme == Theme::HighContrastLight)
        return ColourTable::highContrastLight();
    if (theme == Theme::HighContrastDark)
        return ColourTable::highContrastDark();
    if (theme == Theme::Custom && customColours())
        return *customColours();
    return isDark(theme) ? ColourTable::dark() : ColourTable::light();
}

void setCustomColours(const std::optional<ColourTable>& colours)
{
    keptCustomColours() = colours;
}

const std::optional<ColourTable>& customColours()
{
    return keptCustomColours();
}

QPalette lightPalette()
{
    return ColourTable::light().palette();
}

QPalette darkPalette()
{
    return ColourTable::dark().palette();
}

void useTheme(Theme theme)
{
    useColours(coloursOf(theme));
}

void useColours(const ColourTable& colours)
{
    // The palette first: what still asks Qt for a colour is right when the controls are painted again.
    QGuiApplication::setPalette(colours.palette());
    CColours::ofProgram()->setTable(colours);
}

} // namespace chrono_quick
