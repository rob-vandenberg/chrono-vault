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


#include "chrono_quick/look/colour_table.h"
#include "chrono_quick/look/ui_theme_file.h"

#include <utility>

// --- Version ------------------------------------------------------------
// colour_table.cpp 0.0.18

// --- Version history ----------------------------------------------------
// v0.0.18: The order of the colours of applications
// v0.0.2: Taken over from the library made with Qt Widgets

namespace chrono_quick {

namespace {

// The names of the base colours and the roles in a UI theme file, in the order of their enums.
constexpr std::array<const char*, baseColourCount> baseKeys{
    "shadow",
    "secluded",
    "subdued",
    "background",
    "neutral",
    "featured",
    "highlight",
    "gradient_top",
    "gradient_bottom",
    "gradient_pressed_top",
    "gradient_pressed_bottom",
    "gradient_disabled_top",
    "gradient_disabled_bottom",
    "line_soft",
    "line",
    "line_strong",
    "text_disabled",
    "text_muted",
    "text",
    "accent",
    "link",
    "visited",
    "warning",
    "critical",
    "information",
    "question",
    "success",
};

constexpr std::array<const char*, colourRoleCount> roleKeys{
    "window_background",
    "sidebar_background",
    "preview_background",
    "window_separator",
    "splitter_bar",
    "splitter_grip",
    "preview_tab",
    "preview_tab_arrow",
    "toolbar_background",
    "tab",
    "selected_tab",
    "group_title",
    "group_background",
    "group_border",
    "text",
    "field_text",
    "list_text",
    "text_placeholder",
    "text_secondary",
    "text_disabled",
    "text_alarm",
    "text_link",
    "text_visited",
    "selection_background",
    "selection_text",
    "focus_ring",
    "button_top",
    "button_bottom",
    "button_pressed",
    "button_pressed_bottom",
    "button_disabled_top",
    "button_disabled_bottom",
    "button_border",
    "disabled_border",
    "button_text",
    "button_text_disabled",
    "icon_button_icon",
    "icon_button_background",
    "icon_button_border",
    "icon_button_active_icon",
    "icon_button_active_background",
    "icon_button_active_border",
    "icon_button_hover_icon",
    "icon_button_hover_background",
    "icon_button_hover_border",
    "field_background",
    "list_row_background",
    "field_alternate_row",
    "field_border",
    "list_border",
    "group_row_background",
    "selected_fill",
    "hover_fill",
    "header_text",
    "header_top",
    "header_bottom",
    "header_alternate_text",
    "header_alternate_top",
    "header_alternate_bottom",
    "header_border",
    "tooltip_background",
    "tooltip_text",
    "menu_bar_text",
    "menu_bar_background",
    "menu_bar_text_disabled",
    "menu_text",
    "menu_background",
    "menu_text_disabled",
    "scrollbar_groove",
    "scrollbar_handle",
    "scrollbar_handle_hover",
    "slider_groove",
    "slider_fill",
    "slider_handle",
    "slider_handle_border",
    "slider_tick",
    "slider_tick_alternate",
    "slider_groove_disabled",
    "slider_fill_disabled",
    "slider_handle_disabled",
    "slider_handle_border_disabled",
    "slider_tick_disabled",
    "slider_tick_alternate_disabled",
    "radio_off_background",
    "radio_off_border",
    "radio_on_mark",
    "radio_on_background",
    "radio_on_border",
    "radio_off_disabled_background",
    "radio_off_disabled_border",
    "radio_on_disabled_mark",
    "radio_on_disabled_background",
    "radio_on_disabled_border",
    "tick_off_background",
    "tick_off_border",
    "tick_on_mark",
    "tick_on_background",
    "tick_on_border",
    "tick_off_disabled_background",
    "tick_off_disabled_border",
    "tick_on_disabled_mark",
    "tick_on_disabled_background",
    "tick_on_disabled_border",
    "icon",
    "message_danger",
    "key_free",
    "key_taken",
    "frame_light",
    "frame_dark",
};

// The base colour each role follows, in the order of its enum; the same in every theme.
constexpr std::array<BaseColour, colourRoleCount> roleBases{
    BaseColour::Background,
    BaseColour::Background,
    BaseColour::Background,
    BaseColour::LineSoft,
    BaseColour::Background,
    BaseColour::TextMuted,
    BaseColour::Neutral,
    BaseColour::TextMuted,
    BaseColour::Background,
    BaseColour::Neutral,
    BaseColour::Featured,
    BaseColour::Text,
    BaseColour::Background,
    BaseColour::LineSoft,
    BaseColour::Text,
    BaseColour::Text,
    BaseColour::Text,
    BaseColour::TextMuted,
    BaseColour::TextMuted,
    BaseColour::TextDisabled,
    BaseColour::Critical,
    BaseColour::Link,
    BaseColour::Visited,
    BaseColour::Accent,
    BaseColour::Text,
    BaseColour::Accent,
    BaseColour::GradientTop,
    BaseColour::GradientBottom,
    BaseColour::GradientPressedTop,
    BaseColour::GradientPressedBottom,
    BaseColour::GradientDisabledTop,
    BaseColour::GradientDisabledBottom,
    BaseColour::Line,
    BaseColour::LineSoft,
    BaseColour::Text,
    BaseColour::TextDisabled,
    BaseColour::Text,
    BaseColour::Background,
    BaseColour::Background,
    BaseColour::Text,
    BaseColour::Background,
    BaseColour::Line,
    BaseColour::Text,
    BaseColour::Neutral,
    BaseColour::Neutral,
    BaseColour::Secluded,
    BaseColour::Secluded,
    BaseColour::Secluded,
    BaseColour::Line,
    BaseColour::Line,
    BaseColour::Featured,
    BaseColour::Featured,
    BaseColour::Highlight,
    BaseColour::Text,
    BaseColour::GradientTop,
    BaseColour::GradientBottom,
    BaseColour::Text,
    BaseColour::GradientTop,
    BaseColour::GradientBottom,
    BaseColour::Line,
    BaseColour::Neutral,
    BaseColour::Text,
    BaseColour::Text,
    BaseColour::Neutral,
    BaseColour::TextDisabled,
    BaseColour::Text,
    BaseColour::Neutral,
    BaseColour::TextDisabled,
    BaseColour::Secluded,
    BaseColour::Line,
    BaseColour::Accent,
    BaseColour::Line,
    BaseColour::Accent,
    BaseColour::Featured,
    BaseColour::Line,
    BaseColour::Line,
    BaseColour::Line,
    BaseColour::Line,
    BaseColour::Line,
    BaseColour::Featured,
    BaseColour::Line,
    BaseColour::Line,
    BaseColour::Line,
    BaseColour::Subdued,
    BaseColour::LineStrong,
    BaseColour::Accent,
    BaseColour::Subdued,
    BaseColour::LineStrong,
    BaseColour::Subdued,
    BaseColour::LineStrong,
    BaseColour::TextDisabled,
    BaseColour::Subdued,
    BaseColour::LineStrong,
    BaseColour::Subdued,
    BaseColour::LineStrong,
    BaseColour::Accent,
    BaseColour::Subdued,
    BaseColour::LineStrong,
    BaseColour::Subdued,
    BaseColour::LineStrong,
    BaseColour::TextDisabled,
    BaseColour::Subdued,
    BaseColour::LineStrong,
    BaseColour::Text,
    BaseColour::Critical,
    BaseColour::Warning,
    BaseColour::Critical,
    BaseColour::LineSoft,
    BaseColour::Shadow,
};

// A built-in theme from its file; the file is part of the library, so a fault in it is the library's.
ColourTable builtIn(bool dark, const QString& name)
{
    const QString path = QStringLiteral(":/chrono_quick/ui-themes/ui-theme-%1.json").arg(name);
    ColourTable table(dark);
    QString problem;
    if (!readUiTheme(path, table, &problem))
        qFatal("The built-in UI theme %s cannot be read: %s", qPrintable(path), qPrintable(problem));
    return table;
}

QString applicationKey(const QString& application, const QString& name)
{
    return application + QLatin1Char('/') + name;
}

std::size_t indexOf(ColourRole role)
{
    return static_cast<std::size_t>(role);
}

std::size_t indexOf(BaseColour base)
{
    return static_cast<std::size_t>(base);
}

} // namespace

BaseColour baseOf(ColourRole role)
{
    return roleBases.at(indexOf(role));
}

bool canFollow(ColourRole role, BaseColour base)
{
    enum class Kind { Plain, Top, Bottom };
    const auto kindOf = [](BaseColour one) {
        switch (one) {
        case BaseColour::GradientTop:
        case BaseColour::GradientPressedTop:
        case BaseColour::GradientDisabledTop:
            return Kind::Top;
        case BaseColour::GradientBottom:
        case BaseColour::GradientPressedBottom:
        case BaseColour::GradientDisabledBottom:
            return Kind::Bottom;
        default:
            return Kind::Plain;
        }
    };
    return kindOf(baseOf(role)) == kindOf(base);
}

QString baseColourKey(BaseColour base)
{
    return QLatin1String(baseKeys.at(indexOf(base)));
}

std::optional<BaseColour> baseColourFromKey(const QString& key)
{
    for (std::size_t i = 0; i < baseKeys.size(); ++i) {
        if (key == QLatin1String(baseKeys.at(i)))
            return static_cast<BaseColour>(i);
    }
    // The name in older files.
    if (key == QLatin1String("danger"))
        return BaseColour::Critical;
    return std::nullopt;
}

QString colourRoleKey(ColourRole role)
{
    return QLatin1String(roleKeys.at(indexOf(role)));
}

std::optional<ColourRole> colourRoleFromKey(const QString& key)
{
    for (std::size_t i = 0; i < roleKeys.size(); ++i) {
        if (key == QLatin1String(roleKeys.at(i)))
            return static_cast<ColourRole>(i);
    }
    return std::nullopt;
}

ColourTable::ColourTable(bool dark)
    : m_dark(dark)
    , m_followed(roleBases)
{
    m_bases.fill(QColor(Qt::black));  // until the theme is read, which gives every one its colour
}

ColourTable ColourTable::dark()
{
    static const ColourTable table = builtIn(true, QStringLiteral("dark"));
    return table;
}

ColourTable ColourTable::light()
{
    static const ColourTable table = builtIn(false, QStringLiteral("light"));
    return table;
}

ColourTable ColourTable::highContrastDark()
{
    static const ColourTable table = builtInHighContrast(true);
    return table;
}

ColourTable ColourTable::highContrastLight()
{
    static const ColourTable table = builtInHighContrast(false);
    return table;
}

ColourTable ColourTable::builtInHighContrast(bool dark)
{
    ColourTable table = builtIn(dark, dark ? QStringLiteral("high-contrast-dark") : QStringLiteral("high-contrast-light"));
    table.m_isHighContrast = true;
    return table;
}

bool ColourTable::isDark() const
{
    return m_dark;
}

QColor ColourTable::base(BaseColour base) const
{
    return m_bases.at(indexOf(base));
}

void ColourTable::setBase(BaseColour base, const QColor& colour)
{
    m_bases.at(indexOf(base)) = colour;
}

BaseColour ColourTable::followed(ColourRole role) const
{
    return m_followed.at(indexOf(role));
}

void ColourTable::setFollowed(ColourRole role, BaseColour base)
{
    if (canFollow(role, base))
        m_followed.at(indexOf(role)) = base;
}

QColor ColourTable::colour(ColourRole role) const
{
    const QColor& own = m_ownColours.at(indexOf(role));
    if (own.isValid())
        return own;
    return base(followed(role));
}

QColor ColourTable::ownColour(ColourRole role) const
{
    return m_ownColours.at(indexOf(role));
}

void ColourTable::setColour(ColourRole role, const QColor& colour)
{
    m_ownColours.at(indexOf(role)) = colour;
}

QColor ColourTable::colour(const QString& application, const QString& name) const
{
    const QString key = applicationKey(application, name);
    const QHash<QString, ApplicationColour>& standard = m_isHighContrast ? highContrastApplicationColours(m_dark) : standardApplicationColours(m_dark);
    auto found = m_applicationColours.constFind(key);
    if (found == m_applicationColours.constEnd()) {
        found = standard.constFind(key);
        if (found == standard.constEnd())
            return {};
    }
    return found->followed ? base(*found->followed) : found->own;
}

void ColourTable::setColour(const QString& application, const QString& name, const ApplicationColour& colour)
{
    const QString key = applicationKey(application, name);
    if (!m_applicationColours.contains(key))
        m_applicationOrder.names.append(key);
    m_applicationColours.insert(key, colour);
}

void ColourTable::putApplicationColoursFirst(const QStringList& names)
{
    QStringList ordered;
    for (const QString& key : names) {
        if (m_applicationColours.contains(key))
            ordered.append(key);
    }
    ordered.append(m_applicationOrder.names);
    ordered.removeDuplicates();
    m_applicationOrder.names = ordered;
}

const QHash<QString, ApplicationColour>& ColourTable::applicationColours() const
{
    return m_applicationColours;
}

QPalette ColourTable::palette() const
{
    QPalette palette;
    const std::pair<QPalette::ColorRole, ColourRole> roles[] = {
        {QPalette::Window, ColourRole::WindowBackground},
        {QPalette::WindowText, ColourRole::Text},
        {QPalette::Base, ColourRole::ListRowBackground},
        {QPalette::AlternateBase, ColourRole::FieldAlternateRow},
        {QPalette::Text, ColourRole::FieldText},
        {QPalette::PlaceholderText, ColourRole::TextPlaceholder},
        {QPalette::ButtonText, ColourRole::ButtonText},
        {QPalette::BrightText, ColourRole::TextAlarm},
        {QPalette::Highlight, ColourRole::SelectionBackground},
        {QPalette::HighlightedText, ColourRole::SelectionText},
        {QPalette::Link, ColourRole::TextLink},
        {QPalette::LinkVisited, ColourRole::TextVisited},
        {QPalette::ToolTipBase, ColourRole::TooltipBackground},
        {QPalette::ToolTipText, ColourRole::TooltipText},
        {QPalette::Accent, ColourRole::SelectionBackground},
    };
    for (const auto& [paletteRole, role] : roles)
        palette.setColor(paletteRole, colour(role));
    // Qt's own button colour: no role, for nothing the library draws uses it; from the base colour of menus and tabs.
    palette.setColor(QPalette::Button, base(BaseColour::Neutral));
    // Qt's 3D edges, from the base colours.
    const std::pair<QPalette::ColorRole, BaseColour> edges[] = {
        {QPalette::Light, BaseColour::LineSoft},
        {QPalette::Midlight, BaseColour::LineSoft},
        {QPalette::Mid, BaseColour::Background},
        {QPalette::Dark, BaseColour::Secluded},
        {QPalette::Shadow, BaseColour::Shadow},
    };
    for (const auto& [paletteRole, edge] : edges)
        palette.setColor(paletteRole, base(edge));
    for (const QPalette::ColorRole paletteRole : {QPalette::WindowText, QPalette::Text, QPalette::ButtonText})
        palette.setColor(QPalette::Disabled, paletteRole, colour(ColourRole::TextDisabled));
    return palette;
}

QPalette ColourTable::listPalette() const
{
    QPalette lists = palette();
    lists.setColor(QPalette::Active, QPalette::Text, colour(ColourRole::ListText));
    lists.setColor(QPalette::Inactive, QPalette::Text, colour(ColourRole::ListText));
    return lists;
}

QPalette ColourTable::textBoxPalette() const
{
    QPalette texts = palette();
    texts.setColor(QPalette::Base, colour(ColourRole::FieldBackground));
    return texts;
}

QPalette ColourTable::menuPalette() const
{
    // Every menu and every dropdown list has the menu background and the menu text, in both themes.
    QPalette menus = palette();
    for (const QPalette::ColorRole paletteRole : {QPalette::Window, QPalette::Base, QPalette::Button})
        menus.setColor(paletteRole, colour(ColourRole::MenuBackground));
    for (const QPalette::ColorRole paletteRole : {QPalette::WindowText, QPalette::Text, QPalette::ButtonText}) {
        menus.setColor(QPalette::Active, paletteRole, colour(ColourRole::MenuText));
        menus.setColor(QPalette::Inactive, paletteRole, colour(ColourRole::MenuText));
        menus.setColor(QPalette::Disabled, paletteRole, colour(ColourRole::MenuTextDisabled));
    }
    return menus;
}

} // namespace chrono_quick
