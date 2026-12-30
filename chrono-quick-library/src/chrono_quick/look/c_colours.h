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

#include "chrono_quick/look/colour_table.h"

#include <QColor>
#include <QObject>
#include <QtQml/qqmlregistration.h>

// --- Version ------------------------------------------------------------
// c_colours.h 0.0.11

// --- Version history ----------------------------------------------------
// v0.0.11: The stripes of a busy progress bar (D-032)
// v0.0.2: Initial release

namespace chrono_quick {

// A colour table as the controls see it: one property for every role. Every control takes its colours from here, through CStyle.colours.
class CColours : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("The colours come from CStyle.colours")

    Q_PROPERTY(bool isDark READ isDark NOTIFY changed)
    Q_PROPERTY(bool isHighContrast READ isHighContrast NOTIFY changed)
    // The stripes over the selection color of a busy progress bar.
    Q_PROPERTY(QColor busyStripe READ busyStripe NOTIFY changed)
    Q_PROPERTY(QColor windowBackground READ windowBackground NOTIFY changed)
    Q_PROPERTY(QColor sidebarBackground READ sidebarBackground NOTIFY changed)
    Q_PROPERTY(QColor previewBackground READ previewBackground NOTIFY changed)
    Q_PROPERTY(QColor windowSeparator READ windowSeparator NOTIFY changed)
    Q_PROPERTY(QColor splitterBar READ splitterBar NOTIFY changed)
    Q_PROPERTY(QColor splitterGrip READ splitterGrip NOTIFY changed)
    Q_PROPERTY(QColor previewTab READ previewTab NOTIFY changed)
    Q_PROPERTY(QColor previewTabArrow READ previewTabArrow NOTIFY changed)
    Q_PROPERTY(QColor toolbarBackground READ toolbarBackground NOTIFY changed)
    Q_PROPERTY(QColor tab READ tab NOTIFY changed)
    Q_PROPERTY(QColor selectedTab READ selectedTab NOTIFY changed)
    Q_PROPERTY(QColor groupTitle READ groupTitle NOTIFY changed)
    Q_PROPERTY(QColor groupBackground READ groupBackground NOTIFY changed)
    Q_PROPERTY(QColor groupBorder READ groupBorder NOTIFY changed)
    Q_PROPERTY(QColor text READ text NOTIFY changed)
    Q_PROPERTY(QColor fieldText READ fieldText NOTIFY changed)
    Q_PROPERTY(QColor listText READ listText NOTIFY changed)
    Q_PROPERTY(QColor textPlaceholder READ textPlaceholder NOTIFY changed)
    Q_PROPERTY(QColor textSecondary READ textSecondary NOTIFY changed)
    Q_PROPERTY(QColor textDisabled READ textDisabled NOTIFY changed)
    Q_PROPERTY(QColor textAlarm READ textAlarm NOTIFY changed)
    Q_PROPERTY(QColor textLink READ textLink NOTIFY changed)
    Q_PROPERTY(QColor textVisited READ textVisited NOTIFY changed)
    Q_PROPERTY(QColor selectionBackground READ selectionBackground NOTIFY changed)
    Q_PROPERTY(QColor selectionText READ selectionText NOTIFY changed)
    Q_PROPERTY(QColor focusRing READ focusRing NOTIFY changed)
    Q_PROPERTY(QColor buttonTop READ buttonTop NOTIFY changed)
    Q_PROPERTY(QColor buttonBottom READ buttonBottom NOTIFY changed)
    Q_PROPERTY(QColor buttonPressed READ buttonPressed NOTIFY changed)
    Q_PROPERTY(QColor buttonPressedBottom READ buttonPressedBottom NOTIFY changed)
    Q_PROPERTY(QColor buttonDisabledTop READ buttonDisabledTop NOTIFY changed)
    Q_PROPERTY(QColor buttonDisabledBottom READ buttonDisabledBottom NOTIFY changed)
    Q_PROPERTY(QColor buttonBorder READ buttonBorder NOTIFY changed)
    Q_PROPERTY(QColor disabledBorder READ disabledBorder NOTIFY changed)
    Q_PROPERTY(QColor buttonText READ buttonText NOTIFY changed)
    Q_PROPERTY(QColor buttonTextDisabled READ buttonTextDisabled NOTIFY changed)
    Q_PROPERTY(QColor iconButtonIcon READ iconButtonIcon NOTIFY changed)
    Q_PROPERTY(QColor iconButtonBackground READ iconButtonBackground NOTIFY changed)
    Q_PROPERTY(QColor iconButtonBorder READ iconButtonBorder NOTIFY changed)
    Q_PROPERTY(QColor iconButtonActiveIcon READ iconButtonActiveIcon NOTIFY changed)
    Q_PROPERTY(QColor iconButtonActiveBackground READ iconButtonActiveBackground NOTIFY changed)
    Q_PROPERTY(QColor iconButtonActiveBorder READ iconButtonActiveBorder NOTIFY changed)
    Q_PROPERTY(QColor iconButtonHoverIcon READ iconButtonHoverIcon NOTIFY changed)
    Q_PROPERTY(QColor iconButtonHoverBackground READ iconButtonHoverBackground NOTIFY changed)
    Q_PROPERTY(QColor iconButtonHoverBorder READ iconButtonHoverBorder NOTIFY changed)
    Q_PROPERTY(QColor fieldBackground READ fieldBackground NOTIFY changed)
    Q_PROPERTY(QColor listRowBackground READ listRowBackground NOTIFY changed)
    Q_PROPERTY(QColor fieldAlternateRow READ fieldAlternateRow NOTIFY changed)
    Q_PROPERTY(QColor fieldBorder READ fieldBorder NOTIFY changed)
    Q_PROPERTY(QColor listBorder READ listBorder NOTIFY changed)
    Q_PROPERTY(QColor groupRowBackground READ groupRowBackground NOTIFY changed)
    Q_PROPERTY(QColor selectedFill READ selectedFill NOTIFY changed)
    Q_PROPERTY(QColor hoverFill READ hoverFill NOTIFY changed)
    Q_PROPERTY(QColor headerText READ headerText NOTIFY changed)
    Q_PROPERTY(QColor headerTop READ headerTop NOTIFY changed)
    Q_PROPERTY(QColor headerBottom READ headerBottom NOTIFY changed)
    Q_PROPERTY(QColor headerAlternateText READ headerAlternateText NOTIFY changed)
    Q_PROPERTY(QColor headerAlternateTop READ headerAlternateTop NOTIFY changed)
    Q_PROPERTY(QColor headerAlternateBottom READ headerAlternateBottom NOTIFY changed)
    Q_PROPERTY(QColor headerBorder READ headerBorder NOTIFY changed)
    Q_PROPERTY(QColor tooltipBackground READ tooltipBackground NOTIFY changed)
    Q_PROPERTY(QColor tooltipText READ tooltipText NOTIFY changed)
    Q_PROPERTY(QColor menuBarText READ menuBarText NOTIFY changed)
    Q_PROPERTY(QColor menuBarBackground READ menuBarBackground NOTIFY changed)
    Q_PROPERTY(QColor menuBarTextDisabled READ menuBarTextDisabled NOTIFY changed)
    Q_PROPERTY(QColor menuText READ menuText NOTIFY changed)
    Q_PROPERTY(QColor menuBackground READ menuBackground NOTIFY changed)
    Q_PROPERTY(QColor menuTextDisabled READ menuTextDisabled NOTIFY changed)
    Q_PROPERTY(QColor scrollbarGroove READ scrollbarGroove NOTIFY changed)
    Q_PROPERTY(QColor scrollbarHandle READ scrollbarHandle NOTIFY changed)
    Q_PROPERTY(QColor scrollbarHandleHover READ scrollbarHandleHover NOTIFY changed)
    Q_PROPERTY(QColor sliderGroove READ sliderGroove NOTIFY changed)
    Q_PROPERTY(QColor sliderFill READ sliderFill NOTIFY changed)
    Q_PROPERTY(QColor sliderHandle READ sliderHandle NOTIFY changed)
    Q_PROPERTY(QColor sliderHandleBorder READ sliderHandleBorder NOTIFY changed)
    Q_PROPERTY(QColor sliderTick READ sliderTick NOTIFY changed)
    Q_PROPERTY(QColor sliderTickAlternate READ sliderTickAlternate NOTIFY changed)
    Q_PROPERTY(QColor sliderGrooveDisabled READ sliderGrooveDisabled NOTIFY changed)
    Q_PROPERTY(QColor sliderFillDisabled READ sliderFillDisabled NOTIFY changed)
    Q_PROPERTY(QColor sliderHandleDisabled READ sliderHandleDisabled NOTIFY changed)
    Q_PROPERTY(QColor sliderHandleBorderDisabled READ sliderHandleBorderDisabled NOTIFY changed)
    Q_PROPERTY(QColor sliderTickDisabled READ sliderTickDisabled NOTIFY changed)
    Q_PROPERTY(QColor sliderTickAlternateDisabled READ sliderTickAlternateDisabled NOTIFY changed)
    Q_PROPERTY(QColor radioOffBackground READ radioOffBackground NOTIFY changed)
    Q_PROPERTY(QColor radioOffBorder READ radioOffBorder NOTIFY changed)
    Q_PROPERTY(QColor radioOnMark READ radioOnMark NOTIFY changed)
    Q_PROPERTY(QColor radioOnBackground READ radioOnBackground NOTIFY changed)
    Q_PROPERTY(QColor radioOnBorder READ radioOnBorder NOTIFY changed)
    Q_PROPERTY(QColor radioOffDisabledBackground READ radioOffDisabledBackground NOTIFY changed)
    Q_PROPERTY(QColor radioOffDisabledBorder READ radioOffDisabledBorder NOTIFY changed)
    Q_PROPERTY(QColor radioOnDisabledMark READ radioOnDisabledMark NOTIFY changed)
    Q_PROPERTY(QColor radioOnDisabledBackground READ radioOnDisabledBackground NOTIFY changed)
    Q_PROPERTY(QColor radioOnDisabledBorder READ radioOnDisabledBorder NOTIFY changed)
    Q_PROPERTY(QColor tickOffBackground READ tickOffBackground NOTIFY changed)
    Q_PROPERTY(QColor tickOffBorder READ tickOffBorder NOTIFY changed)
    Q_PROPERTY(QColor tickOnMark READ tickOnMark NOTIFY changed)
    Q_PROPERTY(QColor tickOnBackground READ tickOnBackground NOTIFY changed)
    Q_PROPERTY(QColor tickOnBorder READ tickOnBorder NOTIFY changed)
    Q_PROPERTY(QColor tickOffDisabledBackground READ tickOffDisabledBackground NOTIFY changed)
    Q_PROPERTY(QColor tickOffDisabledBorder READ tickOffDisabledBorder NOTIFY changed)
    Q_PROPERTY(QColor tickOnDisabledMark READ tickOnDisabledMark NOTIFY changed)
    Q_PROPERTY(QColor tickOnDisabledBackground READ tickOnDisabledBackground NOTIFY changed)
    Q_PROPERTY(QColor tickOnDisabledBorder READ tickOnDisabledBorder NOTIFY changed)
    Q_PROPERTY(QColor icon READ icon NOTIFY changed)
    Q_PROPERTY(QColor messageDanger READ messageDanger NOTIFY changed)
    Q_PROPERTY(QColor keyFree READ keyFree NOTIFY changed)
    Q_PROPERTY(QColor keyTaken READ keyTaken NOTIFY changed)
    // Behind the words a search found.
    Q_PROPERTY(QColor foundWords READ foundWords NOTIFY changed)
    Q_PROPERTY(QColor frameLight READ frameLight NOTIFY changed)
    Q_PROPERTY(QColor frameDark READ frameDark NOTIFY changed)

public:
    explicit CColours(const ColourTable& table, QObject* parent = nullptr);

    // Those of the program: every window has them that was not given its own.
    static CColours* ofProgram();

    const ColourTable& table() const { return m_table; }
    void setTable(const ColourTable& table);

    bool isDark() const { return m_table.isDark(); }
    bool isHighContrast() const { return m_table.isHighContrast(); }
    QColor busyStripe() const;
    // A colour that only one application has (useApplicationColours).
    Q_INVOKABLE QColor ofApplication(const QString& application, const QString& name) const;

    QColor windowBackground() const { return m_table.colour(ColourRole::WindowBackground); }
    QColor sidebarBackground() const { return m_table.colour(ColourRole::SidebarBackground); }
    QColor previewBackground() const { return m_table.colour(ColourRole::PreviewBackground); }
    QColor windowSeparator() const { return m_table.colour(ColourRole::WindowSeparator); }
    QColor splitterBar() const { return m_table.colour(ColourRole::SplitterBar); }
    QColor splitterGrip() const { return m_table.colour(ColourRole::SplitterGrip); }
    QColor previewTab() const { return m_table.colour(ColourRole::PreviewTab); }
    QColor previewTabArrow() const { return m_table.colour(ColourRole::PreviewTabArrow); }
    QColor toolbarBackground() const { return m_table.colour(ColourRole::ToolbarBackground); }
    QColor tab() const { return m_table.colour(ColourRole::Tab); }
    QColor selectedTab() const { return m_table.colour(ColourRole::SelectedTab); }
    QColor groupTitle() const { return m_table.colour(ColourRole::GroupTitle); }
    QColor groupBackground() const { return m_table.colour(ColourRole::GroupBackground); }
    QColor groupBorder() const { return m_table.colour(ColourRole::GroupBorder); }
    QColor text() const { return m_table.colour(ColourRole::Text); }
    QColor fieldText() const { return m_table.colour(ColourRole::FieldText); }
    QColor listText() const { return m_table.colour(ColourRole::ListText); }
    QColor textPlaceholder() const { return m_table.colour(ColourRole::TextPlaceholder); }
    QColor textSecondary() const { return m_table.colour(ColourRole::TextSecondary); }
    QColor textDisabled() const { return m_table.colour(ColourRole::TextDisabled); }
    QColor textAlarm() const { return m_table.colour(ColourRole::TextAlarm); }
    QColor textLink() const { return m_table.colour(ColourRole::TextLink); }
    QColor textVisited() const { return m_table.colour(ColourRole::TextVisited); }
    QColor selectionBackground() const { return m_table.colour(ColourRole::SelectionBackground); }
    QColor selectionText() const { return m_table.colour(ColourRole::SelectionText); }
    QColor focusRing() const { return m_table.colour(ColourRole::FocusRing); }
    QColor buttonTop() const { return m_table.colour(ColourRole::ButtonTop); }
    QColor buttonBottom() const { return m_table.colour(ColourRole::ButtonBottom); }
    QColor buttonPressed() const { return m_table.colour(ColourRole::ButtonPressed); }
    QColor buttonPressedBottom() const { return m_table.colour(ColourRole::ButtonPressedBottom); }
    QColor buttonDisabledTop() const { return m_table.colour(ColourRole::ButtonDisabledTop); }
    QColor buttonDisabledBottom() const { return m_table.colour(ColourRole::ButtonDisabledBottom); }
    QColor buttonBorder() const { return m_table.colour(ColourRole::ButtonBorder); }
    QColor disabledBorder() const { return m_table.colour(ColourRole::DisabledBorder); }
    QColor buttonText() const { return m_table.colour(ColourRole::ButtonText); }
    QColor buttonTextDisabled() const { return m_table.colour(ColourRole::ButtonTextDisabled); }
    QColor iconButtonIcon() const { return m_table.colour(ColourRole::IconButtonIcon); }
    QColor iconButtonBackground() const { return m_table.colour(ColourRole::IconButtonBackground); }
    QColor iconButtonBorder() const { return m_table.colour(ColourRole::IconButtonBorder); }
    QColor iconButtonActiveIcon() const { return m_table.colour(ColourRole::IconButtonActiveIcon); }
    QColor iconButtonActiveBackground() const { return m_table.colour(ColourRole::IconButtonActiveBackground); }
    QColor iconButtonActiveBorder() const { return m_table.colour(ColourRole::IconButtonActiveBorder); }
    QColor iconButtonHoverIcon() const { return m_table.colour(ColourRole::IconButtonHoverIcon); }
    QColor iconButtonHoverBackground() const { return m_table.colour(ColourRole::IconButtonHoverBackground); }
    QColor iconButtonHoverBorder() const { return m_table.colour(ColourRole::IconButtonHoverBorder); }
    QColor fieldBackground() const { return m_table.colour(ColourRole::FieldBackground); }
    QColor listRowBackground() const { return m_table.colour(ColourRole::ListRowBackground); }
    QColor fieldAlternateRow() const { return m_table.colour(ColourRole::FieldAlternateRow); }
    QColor fieldBorder() const { return m_table.colour(ColourRole::FieldBorder); }
    QColor listBorder() const { return m_table.colour(ColourRole::ListBorder); }
    QColor groupRowBackground() const { return m_table.colour(ColourRole::GroupRowBackground); }
    QColor selectedFill() const { return m_table.colour(ColourRole::SelectedFill); }
    QColor hoverFill() const { return m_table.colour(ColourRole::HoverFill); }
    QColor headerText() const { return m_table.colour(ColourRole::HeaderText); }
    QColor headerTop() const { return m_table.colour(ColourRole::HeaderTop); }
    QColor headerBottom() const { return m_table.colour(ColourRole::HeaderBottom); }
    QColor headerAlternateText() const { return m_table.colour(ColourRole::HeaderAlternateText); }
    QColor headerAlternateTop() const { return m_table.colour(ColourRole::HeaderAlternateTop); }
    QColor headerAlternateBottom() const { return m_table.colour(ColourRole::HeaderAlternateBottom); }
    QColor headerBorder() const { return m_table.colour(ColourRole::HeaderBorder); }
    QColor tooltipBackground() const { return m_table.colour(ColourRole::TooltipBackground); }
    QColor tooltipText() const { return m_table.colour(ColourRole::TooltipText); }
    QColor menuBarText() const { return m_table.colour(ColourRole::MenuBarText); }
    QColor menuBarBackground() const { return m_table.colour(ColourRole::MenuBarBackground); }
    QColor menuBarTextDisabled() const { return m_table.colour(ColourRole::MenuBarTextDisabled); }
    QColor menuText() const { return m_table.colour(ColourRole::MenuText); }
    QColor menuBackground() const { return m_table.colour(ColourRole::MenuBackground); }
    QColor menuTextDisabled() const { return m_table.colour(ColourRole::MenuTextDisabled); }
    QColor scrollbarGroove() const { return m_table.colour(ColourRole::ScrollbarGroove); }
    QColor scrollbarHandle() const { return m_table.colour(ColourRole::ScrollbarHandle); }
    QColor scrollbarHandleHover() const { return m_table.colour(ColourRole::ScrollbarHandleHover); }
    QColor sliderGroove() const { return m_table.colour(ColourRole::SliderGroove); }
    QColor sliderFill() const { return m_table.colour(ColourRole::SliderFill); }
    QColor sliderHandle() const { return m_table.colour(ColourRole::SliderHandle); }
    QColor sliderHandleBorder() const { return m_table.colour(ColourRole::SliderHandleBorder); }
    QColor sliderTick() const { return m_table.colour(ColourRole::SliderTick); }
    QColor sliderTickAlternate() const { return m_table.colour(ColourRole::SliderTickAlternate); }
    QColor sliderGrooveDisabled() const { return m_table.colour(ColourRole::SliderGrooveDisabled); }
    QColor sliderFillDisabled() const { return m_table.colour(ColourRole::SliderFillDisabled); }
    QColor sliderHandleDisabled() const { return m_table.colour(ColourRole::SliderHandleDisabled); }
    QColor sliderHandleBorderDisabled() const { return m_table.colour(ColourRole::SliderHandleBorderDisabled); }
    QColor sliderTickDisabled() const { return m_table.colour(ColourRole::SliderTickDisabled); }
    QColor sliderTickAlternateDisabled() const { return m_table.colour(ColourRole::SliderTickAlternateDisabled); }
    QColor radioOffBackground() const { return m_table.colour(ColourRole::RadioOffBackground); }
    QColor radioOffBorder() const { return m_table.colour(ColourRole::RadioOffBorder); }
    QColor radioOnMark() const { return m_table.colour(ColourRole::RadioOnMark); }
    QColor radioOnBackground() const { return m_table.colour(ColourRole::RadioOnBackground); }
    QColor radioOnBorder() const { return m_table.colour(ColourRole::RadioOnBorder); }
    QColor radioOffDisabledBackground() const { return m_table.colour(ColourRole::RadioOffDisabledBackground); }
    QColor radioOffDisabledBorder() const { return m_table.colour(ColourRole::RadioOffDisabledBorder); }
    QColor radioOnDisabledMark() const { return m_table.colour(ColourRole::RadioOnDisabledMark); }
    QColor radioOnDisabledBackground() const { return m_table.colour(ColourRole::RadioOnDisabledBackground); }
    QColor radioOnDisabledBorder() const { return m_table.colour(ColourRole::RadioOnDisabledBorder); }
    QColor tickOffBackground() const { return m_table.colour(ColourRole::TickOffBackground); }
    QColor tickOffBorder() const { return m_table.colour(ColourRole::TickOffBorder); }
    QColor tickOnMark() const { return m_table.colour(ColourRole::TickOnMark); }
    QColor tickOnBackground() const { return m_table.colour(ColourRole::TickOnBackground); }
    QColor tickOnBorder() const { return m_table.colour(ColourRole::TickOnBorder); }
    QColor tickOffDisabledBackground() const { return m_table.colour(ColourRole::TickOffDisabledBackground); }
    QColor tickOffDisabledBorder() const { return m_table.colour(ColourRole::TickOffDisabledBorder); }
    QColor tickOnDisabledMark() const { return m_table.colour(ColourRole::TickOnDisabledMark); }
    QColor tickOnDisabledBackground() const { return m_table.colour(ColourRole::TickOnDisabledBackground); }
    QColor tickOnDisabledBorder() const { return m_table.colour(ColourRole::TickOnDisabledBorder); }
    QColor icon() const { return m_table.colour(ColourRole::Icon); }
    QColor messageDanger() const { return m_table.colour(ColourRole::MessageDanger); }
    QColor keyFree() const { return m_table.colour(ColourRole::KeyFree); }
    QColor keyTaken() const { return m_table.colour(ColourRole::KeyTaken); }
    QColor foundWords() const;
    QColor frameLight() const { return m_table.colour(ColourRole::FrameLight); }
    QColor frameDark() const { return m_table.colour(ColourRole::FrameDark); }

signals:
    void changed();

private:
    ColourTable m_table;
};

} // namespace chrono_quick
