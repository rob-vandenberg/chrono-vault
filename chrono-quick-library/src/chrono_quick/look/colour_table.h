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
#include <QHash>
#include <QList>
#include <QPalette>
#include <QString>
#include <QStringList>

#include <array>
#include <optional>

// --- Version ------------------------------------------------------------
// colour_table.h 0.0.18

// --- Version history ----------------------------------------------------
// v0.0.18: The order of the colours of applications
// v0.0.2: Taken over from the library made with Qt Widgets

namespace chrono_quick {

// The colours a theme starts from, each group dark to light. Every role below follows one of them unless it has an
// own colour, so changing a base colour changes every role that follows it.
enum class BaseColour {
    // The darkest colour, no shade
    Shadow,
    // The shades of the backgrounds, from the least to the most attention
    Secluded,
    Subdued,
    Background,
    Neutral,
    Featured,
    Highlight,
    // The gradients, only for what has a gradient: buttons and column headers
    GradientTop,
    GradientBottom,
    GradientPressedTop,
    GradientPressedBottom,
    GradientDisabledTop,
    GradientDisabledBottom,
    LineSoft,
    Line,
    LineStrong,
    TextDisabled,
    TextMuted,
    Text,
    Accent,
    Link,
    Visited,
    Warning,
    Critical,
    Information,
    Question,
    Success,
};
inline constexpr int baseColourCount = static_cast<int>(BaseColour::Success) + 1;

// One entry per role, never one per place (UI-COLOURS-AND-UI-EDITOR.md, section 2). In groups, as a person sees them.
enum class ColourRole {
    // Window
    WindowBackground,
    SidebarBackground,
    PreviewBackground,
    WindowSeparator,
    SplitterBar,
    SplitterGrip,
    PreviewTab,
    PreviewTabArrow,
    // The toolbar, flat; a tab and the selected tab, flat
    ToolbarBackground,
    Tab,
    SelectedTab,
    // Settings group
    GroupTitle,
    GroupBackground,
    GroupBorder,
    // Text
    Text,
    FieldText,
    ListText,
    TextPlaceholder,
    TextSecondary,
    TextDisabled,
    TextAlarm,
    TextLink,
    TextVisited,
    // Selection and focus
    SelectionBackground,
    SelectionText,
    FocusRing,
    // Button
    ButtonTop,
    ButtonBottom,
    // The gradient of a pressed button or one that is on, and that of a disabled button
    ButtonPressed,
    ButtonPressedBottom,
    ButtonDisabledTop,
    ButtonDisabledBottom,
    ButtonBorder,
    // The border of a disabled button or dropdown
    DisabledBorder,
    ButtonText,
    ButtonTextDisabled,
    // An Icon button (CIconButton): its icon, its circle and the border of that; active is pressed or switched on
    IconButtonIcon,
    IconButtonBackground,
    IconButtonBorder,
    IconButtonActiveIcon,
    IconButtonActiveBackground,
    IconButtonActiveBorder,
    IconButtonHoverIcon,
    IconButtonHoverBackground,
    IconButtonHoverBorder,
    // Field and list
    FieldBackground,
    ListRowBackground,
    FieldAlternateRow,
    FieldBorder,
    ListBorder,
    GroupRowBackground,
    // A selected row that is not the focused row: grey, as on Windows; the focused row keeps SelectionBackground
    SelectedFill,
    // A grey selected row under the mouse: a slightly lighter grey, over the whole row
    HoverFill,
    // List header: its text and its gradient, and the same for a part of a header that is switched on
    HeaderText,
    HeaderTop,
    HeaderBottom,
    HeaderAlternateText,
    HeaderAlternateTop,
    HeaderAlternateBottom,
    HeaderBorder,
    // Tooltip and menu
    TooltipBackground,
    TooltipText,
    MenuBarText,
    MenuBarBackground,
    MenuBarTextDisabled,
    MenuText,
    MenuBackground,
    MenuTextDisabled,
    // Scroll bar
    ScrollbarGroove,
    ScrollbarHandle,
    ScrollbarHandleHover,
    // Slider
    SliderGroove,
    SliderFill,
    SliderHandle,
    SliderHandleBorder,
    SliderTick,
    SliderTickAlternate,
    SliderGrooveDisabled,
    SliderFillDisabled,
    SliderHandleDisabled,
    SliderHandleBorderDisabled,
    SliderTickDisabled,
    SliderTickAlternateDisabled,
    // Tick box and radio button: the mark, the background and the border of each state. A partly ticked box is On.
    RadioOffBackground,
    RadioOffBorder,
    RadioOnMark,
    RadioOnBackground,
    RadioOnBorder,
    RadioOffDisabledBackground,
    RadioOffDisabledBorder,
    RadioOnDisabledMark,
    RadioOnDisabledBackground,
    RadioOnDisabledBorder,
    TickOffBackground,
    TickOffBorder,
    TickOnMark,
    TickOnBackground,
    TickOnBorder,
    TickOffDisabledBackground,
    TickOffDisabledBorder,
    TickOnDisabledMark,
    TickOnDisabledBackground,
    TickOnDisabledBorder,
    // Icon
    Icon,
    // Messages
    MessageDanger,
    // Keyboard shortcut buttons: a key that can be taken, and one that is in use
    KeyFree,
    KeyTaken,
    // Sunken and raised frames: the light side and the dark side
    FrameLight,
    FrameDark,
};
inline constexpr int colourRoleCount = static_cast<int>(ColourRole::FrameDark) + 1;

// The base colour a role follows when a UI theme file names no other: the standard link (D-045). It never changes, so that older files
// keep their look; the built-in themes name links of their own (D-066).
BaseColour baseOf(ColourRole role);
// Whether a theme may link the role to the base colour. Only a role with a gradient follows a gradient, and nothing
// else: its top a top, its bottom a bottom (D-044).
bool canFollow(ColourRole role, BaseColour base);

// The names in a UI theme file: "text_muted", "window_separator". Nothing for a name that is none of them. For the shades of a file from
// before 4.0.69: baseColourOfOlderFile (ui_theme_file.h).
QString baseColourKey(BaseColour base);
std::optional<BaseColour> baseColourFromKey(const QString& key);
QString colourRoleKey(ColourRole role);
std::optional<ColourRole> colourRoleFromKey(const QString& key);

// The look of a colour that belongs to one application alone: a base colour that it follows, or a colour of its own. It comes from a UI
// theme file, never from the code: see useApplicationColours() in ui_theme_file.h.
struct ApplicationColour {
    std::optional<BaseColour> followed;
    QColor own;

    bool operator==(const ApplicationColour& other) const = default;
};

// The colours of one theme: its base colours, and every role from its base unless the role has an own colour.
class ColourTable
{
public:
    // The built-in themes, read from their UI theme files (ui_theme_file.h).
    static ColourTable dark();
    static ColourTable light();
    // Light text on black and black text on white, every text at least 7:1.
    static ColourTable highContrastDark();
    static ColourTable highContrastLight();

    // A table with every base black and every role on its standard link, to be filled from a UI theme file.
    explicit ColourTable(bool dark);

    bool isDark() const;
    // Whether this is one of the two built-in themes of high contrast: the focus has a thicker line there, and applications can have colours for it.
    bool isHighContrast() const { return m_isHighContrast; }

    QColor base(BaseColour base) const;
    // Every role that follows this base follows, except a role with an own colour.
    void setBase(BaseColour base, const QColor& colour);

    // The base colour the role follows in this theme while it has no own colour (D-045). setFollowed links it to
    // another one; a base colour the role cannot follow (canFollow) changes nothing.
    BaseColour followed(ColourRole role) const;
    void setFollowed(ColourRole role, BaseColour base);

    QColor colour(ColourRole role) const;
    // The role's own colour; an invalid colour when it follows its base.
    QColor ownColour(ColourRole role) const;
    // This role alone; nothing else changes. An invalid colour makes it follow its base again.
    void setColour(ColourRole role, const QColor& colour);

    // A colour of an application's own: the one this theme gives, else the one that came with the application (useApplicationColours).
    // An invalid colour when neither has it.
    QColor colour(const QString& application, const QString& name) const;
    void setColour(const QString& application, const QString& name, const ApplicationColour& colour);
    // What this theme itself gives to applications, whichever they are, by "application/name".
    const QHash<QString, ApplicationColour>& applicationColours() const;
    // Their names, "application/name", in the order in which they were given: that of the file.
    const QStringList& applicationColourNames() const { return m_applicationOrder.names; }

    // The palette of a window in these colours, and that of its menus and dropdown lists.
    QPalette palette() const;
    QPalette menuPalette() const;
    // The palette of a list, a tree or a table: the window's, with the text of lists (D-033).
    QPalette listPalette() const;
    // The palette of a text box of several lines: the window's, with the background of fields (D-065).
    QPalette textBoxPalette() const;

    bool operator==(const ColourTable& other) const = default;

protected:
    // These names come first, in this order; the others after them, in the order they have.
    void putApplicationColoursFirst(const QStringList& names);

private:
    static ColourTable builtInHighContrast(bool dark);

    bool m_dark;
    bool m_isHighContrast = false;
    std::array<QColor, baseColourCount> m_bases;
    std::array<QColor, colourRoleCount> m_ownColours;
    std::array<BaseColour, colourRoleCount> m_followed;
    QHash<QString, ApplicationColour> m_applicationColours;
    // Two tables with the same colours are the same, whatever the order of the file they came from.
    struct Order {
        QStringList names;
        bool operator==(const Order&) const { return true; }
    };
    Order m_applicationOrder;
};

} // namespace chrono_quick
