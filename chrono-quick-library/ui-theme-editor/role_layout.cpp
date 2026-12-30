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

#include "role_layout.h"

// --- Version ------------------------------------------------------------
// role_layout.cpp 0.0.3

// --- Version history ----------------------------------------------------
// v0.0.3: Taken over from the editor made with Qt Widgets

using chrono_quick::ColourRole;

QList<ColourRole> RoleRow::roles() const
{
    return foreground + background + border;
}

QList<ColourRole> RoleGroup::roles() const
{
    QList<ColourRole> all;
    for (const RoleBox& box : boxes) {
        for (const RoleRow& row : box.rows)
            all.append(row.roles());
    }
    return all;
}

const QList<RoleGroup>& roleGroups()
{
    // Each row: its foreground, its background and its border. Every role stands on one row.
    static const QList<RoleGroup> groups{
        {QStringLiteral("Window"),
         {
             {QStringLiteral("Window"),
              {
                  {QStringLiteral("Window"), {}, {ColourRole::WindowBackground}},
                  {QStringLiteral("Sidebar"), {}, {ColourRole::SidebarBackground}},
                  {QStringLiteral("Toolbar"), {}, {ColourRole::ToolbarBackground}},
                  {QStringLiteral("Window separator"), {ColourRole::WindowSeparator}, {}},
              }},
             {QStringLiteral("Tabs"),
              {
                  {QStringLiteral("Tab"), {}, {ColourRole::Tab}},
                  {QStringLiteral("Tab selected"), {}, {ColourRole::SelectedTab}},
              }},
             {QStringLiteral("Splitter"),
              {
                  {QStringLiteral("Splitter"), {ColourRole::SplitterGrip}, {ColourRole::SplitterBar}},
              }},
             {QStringLiteral("Preview panel"),
              {
                  {QStringLiteral("Preview panel"), {}, {ColourRole::PreviewBackground}},
                  {QStringLiteral("Preview tab"), {ColourRole::PreviewTabArrow}, {ColourRole::PreviewTab}},
              }},
         }},
        {QStringLiteral("Settings group"),
         {
             {QStringLiteral("Settings group"),
              {
                  {QStringLiteral("Group title"), {ColourRole::GroupTitle}, {}},
                  {QStringLiteral("Group"), {}, {ColourRole::GroupBackground}, {ColourRole::GroupBorder}},
              }},
         }},
        {QStringLiteral("Text"),
         {
             {QStringLiteral("Text"),
              {
                  {QStringLiteral("Normal text"), {ColourRole::Text}, {}},
                  {QStringLiteral("Secondary text"), {ColourRole::TextSecondary}, {}},
                  {QStringLiteral("Disabled text"), {ColourRole::TextDisabled}, {}},
                  {QStringLiteral("Alarm text"), {ColourRole::TextAlarm}, {}},
                  {QStringLiteral("Warning text"), {ColourRole::MessageDanger}, {}},
              }},
         }},
        {QStringLiteral("Links"),
         {
             {QStringLiteral("Links"),
              {
                  {QStringLiteral("Link"), {ColourRole::TextLink}, {}},
                  {QStringLiteral("Link visited"), {ColourRole::TextVisited}, {}},
              }},
         }},
        {QStringLiteral("Selection and focus"),
         {
             {QStringLiteral("Selection"),
              {
                  {QStringLiteral("Selection"), {ColourRole::SelectionText}, {ColourRole::SelectionBackground}},
              }},
             {QStringLiteral("Focus and hover outline"),
              {
                  {QStringLiteral("Focus and hover outline"), {}, {}, {ColourRole::FocusRing}},
              }},
         }},
        {QStringLiteral("Buttons"),
         {
             {QStringLiteral("Button"),
              {
                  {QStringLiteral("Button"), {ColourRole::ButtonText}, {ColourRole::ButtonTop, ColourRole::ButtonBottom}, {ColourRole::ButtonBorder}},
                  {QStringLiteral("Button pressed"), {}, {ColourRole::ButtonPressed, ColourRole::ButtonPressedBottom}},
                  {QStringLiteral("Button disabled"), {ColourRole::ButtonTextDisabled}, {ColourRole::ButtonDisabledTop, ColourRole::ButtonDisabledBottom}, {ColourRole::DisabledBorder}},
              }},
             {QStringLiteral("Glyphs"),
              {
                  {QStringLiteral("Glyphs"), {ColourRole::Icon}, {}},
              }},
         }},
        {QStringLiteral("Icon buttons"),
         {
             {QStringLiteral("Icon button"),
              {
                  {QStringLiteral("Icon button"), {ColourRole::IconButtonIcon}, {ColourRole::IconButtonBackground}, {ColourRole::IconButtonBorder}},
                  {QStringLiteral("Icon button active"), {ColourRole::IconButtonActiveIcon}, {ColourRole::IconButtonActiveBackground}, {ColourRole::IconButtonActiveBorder}},
                  {QStringLiteral("Icon button hover"), {ColourRole::IconButtonHoverIcon}, {ColourRole::IconButtonHoverBackground}, {ColourRole::IconButtonHoverBorder}},
              }},
         }},
        {QStringLiteral("Fields"),
         {
             {QStringLiteral("Field"),
              {
                  {QStringLiteral("Field"), {ColourRole::FieldText}, {ColourRole::FieldBackground}, {ColourRole::FieldBorder}},
                  {QStringLiteral("Field placeholder"), {ColourRole::TextPlaceholder}, {}},
              }},
         }},
        {QStringLiteral("Lists"),
         {
             {QStringLiteral("List"),
              {
                  {QStringLiteral("List row"), {ColourRole::ListText}, {ColourRole::ListRowBackground}},
                  {QStringLiteral("List row alternate"), {}, {ColourRole::FieldAlternateRow}},
                  {QStringLiteral("List row selected"), {}, {ColourRole::SelectedFill}},
                  {QStringLiteral("List row hover"), {}, {ColourRole::HoverFill}},
                  {QStringLiteral("List group row"), {}, {ColourRole::GroupRowBackground}},
                  {QStringLiteral("List border"), {}, {}, {ColourRole::ListBorder}},
              }},
             {QStringLiteral("List header"),
              {
                  {QStringLiteral("Header"), {ColourRole::HeaderText}, {ColourRole::HeaderTop, ColourRole::HeaderBottom}},
                  {QStringLiteral("Header alternate"), {ColourRole::HeaderAlternateText}, {ColourRole::HeaderAlternateTop, ColourRole::HeaderAlternateBottom}},
                  {QStringLiteral("Header border"), {}, {}, {ColourRole::HeaderBorder}},
              }},
         }},
        {QStringLiteral("Menus and tooltips"),
         {
             {QStringLiteral("Tooltip"),
              {
                  {QStringLiteral("Tooltip"), {ColourRole::TooltipText}, {ColourRole::TooltipBackground}},
              }},
             {QStringLiteral("Menu"),
              {
                  {QStringLiteral("Main menu"), {ColourRole::MenuBarText}, {ColourRole::MenuBarBackground}},
                  {QStringLiteral("Main menu disabled"), {ColourRole::MenuBarTextDisabled}, {}},
                  {QStringLiteral("Menu dropdown"), {ColourRole::MenuText}, {ColourRole::MenuBackground}, {}, true},
                  {QStringLiteral("Menu dropdown disabled"), {ColourRole::MenuTextDisabled}, {}},
              }},
         }},
        {QStringLiteral("Scroll bars"),
         {
             {QStringLiteral("Scroll bar"),
              {
                  {QStringLiteral("Scroll bar"), {}, {ColourRole::ScrollbarGroove}},
                  {QStringLiteral("Scroll bar handle"), {}, {ColourRole::ScrollbarHandle}},
                  {QStringLiteral("Scroll bar handle hover"), {}, {ColourRole::ScrollbarHandleHover}},
              }},
         }},
        {QStringLiteral("Sliders"),
         {
             {QStringLiteral("Slider"),
              {
                  {QStringLiteral("Slider"), {ColourRole::SliderFill}, {ColourRole::SliderGroove}},
                  {QStringLiteral("Slider handle"), {ColourRole::SliderHandle}, {}, {ColourRole::SliderHandleBorder}},
                  {QStringLiteral("Slider tick marks"), {ColourRole::SliderTick}, {}},
                  {QStringLiteral("Slider tick marks alternate"), {ColourRole::SliderTickAlternate}, {}},
              }},
             {QStringLiteral("Slider disabled"),
              {
                  {QStringLiteral("Slider disabled"), {ColourRole::SliderFillDisabled}, {ColourRole::SliderGrooveDisabled}},
                  {QStringLiteral("Slider handle disabled"), {ColourRole::SliderHandleDisabled}, {}, {ColourRole::SliderHandleBorderDisabled}},
                  {QStringLiteral("Slider tick marks disabled"), {ColourRole::SliderTickDisabled}, {}},
                  {QStringLiteral("Slider tick marks alternate disabled"), {ColourRole::SliderTickAlternateDisabled}, {}},
              }},
         }},
        {QStringLiteral("Radio buttons, checkboxes"),
         {
             {QStringLiteral("Radio buttons"),
              {
                  {QStringLiteral("Not selected"), {}, {ColourRole::RadioOffBackground}, {ColourRole::RadioOffBorder}},
                  {QStringLiteral("Selected"), {ColourRole::RadioOnMark}, {ColourRole::RadioOnBackground}, {ColourRole::RadioOnBorder}},
                  {QStringLiteral("Not selected disabled"), {}, {ColourRole::RadioOffDisabledBackground}, {ColourRole::RadioOffDisabledBorder}, true},
                  {QStringLiteral("Selected disabled"), {ColourRole::RadioOnDisabledMark}, {ColourRole::RadioOnDisabledBackground}, {ColourRole::RadioOnDisabledBorder}},
              }},
             {QStringLiteral("Checkboxes"),
              {
                  {QStringLiteral("Not ticked"), {}, {ColourRole::TickOffBackground}, {ColourRole::TickOffBorder}},
                  {QStringLiteral("Ticked"), {ColourRole::TickOnMark}, {ColourRole::TickOnBackground}, {ColourRole::TickOnBorder}},
                  {QStringLiteral("Not ticked disabled"), {}, {ColourRole::TickOffDisabledBackground}, {ColourRole::TickOffDisabledBorder}, true},
                  {QStringLiteral("Ticked disabled"), {ColourRole::TickOnDisabledMark}, {ColourRole::TickOnDisabledBackground}, {ColourRole::TickOnDisabledBorder}},
              }},
         }},
        {QStringLiteral("Keys"),
         {
             {QStringLiteral("Keys"),
              {
                  {QStringLiteral("Key that can be taken"), {ColourRole::KeyFree}, {}},
                  {QStringLiteral("Key in use"), {ColourRole::KeyTaken}, {}},
              }},
         }},
        {QStringLiteral("Frames"),
         {
             {QStringLiteral("Frames"),
              {
                  {QStringLiteral("Frame light side"), {}, {}, {ColourRole::FrameLight}},
                  {QStringLiteral("Frame dark side"), {}, {}, {ColourRole::FrameDark}},
              }},
         }},
    };
    return groups;
}

RoleRow rowOf(ColourRole role)
{
    for (const RoleGroup& group : roleGroups()) {
        for (const RoleBox& box : group.boxes) {
            for (const RoleRow& row : box.rows) {
                if (row.roles().contains(role))
                    return row;
            }
        }
    }
    return {};
}
