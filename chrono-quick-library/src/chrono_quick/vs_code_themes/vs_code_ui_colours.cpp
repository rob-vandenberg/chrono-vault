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

#include "chrono_quick/vs_code_themes/vs_code_ui_colours.h"

#include "chrono_quick/look/contrast.h"
#include "chrono_quick/vs_code_themes/vs_code_colours.h"
#include "chrono_quick/vs_code_themes/vs_code_table.h"

#include <algorithm>
#include <functional>
#include <map>

// --- Version ------------------------------------------------------------
// vs_code_ui_colours.cpp 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Taken over from the library made with Qt Widgets

namespace chrono_quick {

namespace {

constexpr double leastContrast = 3;

bool isWritten(const QString &name)
{
    // A border around everything is for high contrast: no color of a Chrono program is one.
    return !name.startsWith(QLatin1Char('=')) && !name.startsWith(QLatin1String("contrast"));
}

} // namespace

namespace vs_code_ui_colours {

bool areIn(const VsCodeTheme &theme)
{
    static const QStringList others{QStringLiteral("charts."), QStringLiteral("terminal."), QStringLiteral("minimap.")};
    return std::any_of(theme.colors.begin(), theme.colors.end(), [](const auto &each) {
        const QString &name = each.first;
        return vs_code_table::defaults().contains(name) && !vs_code_theme::isOfTextArea(name)
               && std::none_of(others.begin(), others.end(), [&name](const QString &other) { return name.startsWith(other); });
    });
}

ColourTable from(const VsCodeTheme &theme)
{
    ColourTable result = theme.isDark() ? ColourTable::dark() : ColourTable::light();
    const VsCodeColours colors(theme);
    const QString backgroundOfText = QStringLiteral("editor.background");
    const QColor last = vs_code_theme::over(colors.color(backgroundOfText).value_or(result.colour(ColourRole::WindowBackground)), result.colour(ColourRole::WindowBackground));
    std::map<ColourRole, QColor> found;
    // The color of a role over what is behind it, which can be another role with an opacity.
    const std::function<QColor(ColourRole)> colorOf = [&](ColourRole role) {
        if (const auto known = found.find(role); known != found.end())
            return known->second;
        const auto &rows = vs_code_table::roleColours();
        const auto row = std::find_if(rows.begin(), rows.end(), [role](const auto &each) { return each.role == role; });
        if (row == rows.end())
            return result.colour(role);
        const QColor behind = row->behind == role ? last : colorOf(row->behind);
        const std::optional<QColor> color = colors.first(row->names);
        return found[role] = color ? vs_code_theme::over(*color, behind) : behind;
    };
    for (const vs_code_table::BaseRow &each : vs_code_table::baseColours()) {
        if (const std::optional<QColor> color = colors.color(each.name))
            result.setBase(each.base, vs_code_theme::over(*color, colorOf(ColourRole::WindowBackground)));
    }
    for (const vs_code_table::RoleRow &each : vs_code_table::roleColours())
        result.setColour(each.role, colorOf(each.role));
    makeTextsReadable(result, leastContrast);
    return result;
}

void addTo(VsCodeTheme &result, const ColourTable &colors)
{
    for (const vs_code_table::RoleRow &each : vs_code_table::roleColours()) {
        // More roles of a Chrono program can have one name: the first of them is written.
        if (const auto name = std::find_if(each.names.begin(), each.names.end(), isWritten); name != each.names.end())
            result.colors.emplace(*name, colors.colour(each.role));
    }
    result.colors.emplace(QStringLiteral("editorInfo.foreground"), colors.base(BaseColour::Information));
}

} // namespace vs_code_ui_colours

} // namespace chrono_quick
