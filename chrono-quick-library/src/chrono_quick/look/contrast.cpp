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


#include "chrono_quick/look/contrast.h"

#include <algorithm>
#include <cmath>
#include <map>

// --- Version ------------------------------------------------------------
// contrast.cpp 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Taken over from the library made with Qt Widgets

namespace chrono_quick {

namespace {

double leastContrast(const QColor& text, const QList<QColor>& backgrounds)
{
    double least = 21;
    for (const QColor& background : backgrounds)
        least = std::min(least, contrast(text, background));
    return least;
}

QColor mixed(const QColor& one, const QColor& other, float share)
{
    const auto part = [share](float first, float second) { return first + (second - first) * share; };
    return QColor(QColor::fromRgbF(part(one.redF(), other.redF()), part(one.greenF(), other.greenF()), part(one.blueF(), other.blueF())).rgb());
}

constexpr int steps = 50;  // from one colour to another, 2% each

// The first shade between a background and another one on which the text can be read.
QColor nearestBehind(const QColor& text, const QColor& background, const QColor& other, double least)
{
    for (int step = 1; step < steps; ++step) {
        const QColor tried = mixed(background, other, static_cast<float>(step) / steps);
        if (contrast(text, tried) >= least)
            return tried;
    }
    return other;
}

} // namespace

QColor standingOut(const QColor& from, const QColor& to, double least)
{
    return nearestBehind(from, from, to, least);
}

double luminance(const QColor& colour)
{
    const auto part = [](double value) { return value <= 0.04045 ? value / 12.92 : std::pow((value + 0.055) / 1.055, 2.4); };
    return 0.2126 * part(colour.redF()) + 0.7152 * part(colour.greenF()) + 0.0722 * part(colour.blueF());
}

double contrast(const QColor& one, const QColor& other)
{
    const double first = luminance(one);
    const double second = luminance(other);
    return (std::max(first, second) + 0.05) / (std::min(first, second) + 0.05);
}

const QList<TextOnBackgrounds>& textsOnBackgrounds()
{
    using enum ColourRole;
    static const QList<TextOnBackgrounds> texts{
        {Text, {WindowBackground, SidebarBackground, PreviewBackground, GroupBackground, ToolbarBackground, Tab, SelectedTab, GroupRowBackground, FieldBackground}},
        {GroupTitle, {WindowBackground, GroupBackground}},
        {FieldText, {FieldBackground, ListRowBackground}},
        {ListText, {ListRowBackground, FieldAlternateRow, SidebarBackground, GroupRowBackground, SelectedFill, HoverFill}},
        {TextPlaceholder, {FieldBackground}},
        {TextSecondary, {WindowBackground, GroupBackground, PreviewBackground, ListRowBackground}},
        {TextAlarm, {WindowBackground, GroupBackground, FieldBackground, ListRowBackground}},
        {TextLink, {WindowBackground, GroupBackground, PreviewBackground, FieldBackground}},
        {TextVisited, {WindowBackground, GroupBackground, PreviewBackground, FieldBackground}},
        {SelectionText, {SelectionBackground}},
        {ButtonText, {ButtonTop, ButtonBottom, ButtonPressed, ButtonPressedBottom}},
        {IconButtonIcon, {IconButtonBackground}},
        {IconButtonActiveIcon, {IconButtonActiveBackground}},
        {IconButtonHoverIcon, {IconButtonHoverBackground}},
        {HeaderText, {HeaderTop, HeaderBottom}},
        {HeaderAlternateText, {HeaderAlternateTop, HeaderAlternateBottom}},
        {TooltipText, {TooltipBackground}},
        {MenuBarText, {MenuBarBackground, HoverFill}},
        {MenuText, {MenuBackground}},
        {Icon, {WindowBackground, GroupBackground, ToolbarBackground, FieldBackground}},
        {MessageDanger, {WindowBackground, GroupBackground}},
        {KeyFree, {WindowBackground, GroupBackground}},
        {KeyTaken, {WindowBackground, GroupBackground}},
        {PreviewTabArrow, {PreviewTab}},
        {RadioOnMark, {RadioOnBackground}},
        {TickOnMark, {TickOnBackground}},
        {TextDisabled, {WindowBackground, GroupBackground, FieldBackground, ListRowBackground}, true},
        {ButtonTextDisabled, {ButtonDisabledTop, ButtonDisabledBottom}, true},
        {MenuBarTextDisabled, {MenuBarBackground}, true},
        {MenuTextDisabled, {MenuBackground}, true},
        {RadioOnDisabledMark, {RadioOnDisabledBackground}, true},
        {TickOnDisabledMark, {TickOnDisabledBackground}, true},
    };
    return texts;
}

QColor readable(const QColor& text, const QList<QColor>& backgrounds, double least)
{
    if (leastContrast(text, backgrounds) >= least)
        return text;
    // To white and to black, those of the dark high contrast theme, at the same pace: the first that can be read is the nearest one.
    const ColourTable highContrast = ColourTable::highContrastDark();
    const QList<QColor> ends{highContrast.colour(ColourRole::Text), highContrast.colour(ColourRole::WindowBackground)};
    QColor best = text;
    for (int step = 1; step <= steps; ++step) {
        for (const QColor& end : ends) {
            const QColor tried = mixed(text, end, static_cast<float>(step) / steps);
            const double reached = leastContrast(tried, backgrounds);
            if (reached >= least)
                return tried;
            if (step == steps && reached > leastContrast(best, backgrounds))
                best = tried;
        }
    }
    return best;
}

void makeTextsReadable(ColourTable& colours, double least)
{
    // A background can change for one text and then be behind another one, so everything is looked at again until nothing changes. Where a text has dark
    // and light backgrounds together, those on which it can't be read come as near to its first one as is needed. When two texts keep pulling at a
    // background, all backgrounds of both get one colour, and stay together: that comes to an end, because there are ever fewer colours.
    constexpr int roundsOfShades = 3;
    std::map<ColourRole, int> group;
    for (const TextOnBackgrounds& each : textsOnBackgrounds()) {
        for (const ColourRole background : each.backgrounds)
            group.try_emplace(background, static_cast<int>(group.size()));
    }
    for (int round = 0;; ++round) {
        bool isChanged = false;  // also when two texts undo each other's change
        for (const TextOnBackgrounds& each : textsOnBackgrounds()) {
            if (each.isDisabled)
                continue;
            const auto behind = [&] {
                QList<QColor> backgrounds;
                for (const ColourRole background : each.backgrounds)
                    backgrounds.append(colours.colour(background));
                return backgrounds;
            };
            const QColor text = colours.colour(each.text);
            QColor after = readable(text, behind(), least);
            if (leastContrast(after, behind()) < least) {
                isChanged = true;
                const QColor first = colours.colour(each.backgrounds.first());
                after = readable(text, {first}, least);
                for (const ColourRole background : each.backgrounds) {
                    if (contrast(after, colours.colour(background)) >= least)
                        continue;
                    if (round < roundsOfShades) {
                        colours.setColour(background, nearestBehind(after, colours.colour(background), first, least));
                        continue;
                    }
                    const int joined = group.at(background);
                    for (auto& [role, number] : group) {
                        if (number == joined) {
                            number = group.at(each.backgrounds.first());
                            colours.setColour(role, first);
                        }
                    }
                }
            }
            if (after != text) {
                isChanged = true;
                colours.setColour(each.text, after);
            }
        }
        if (!isChanged)
            return;
    }
}

} // namespace chrono_quick
