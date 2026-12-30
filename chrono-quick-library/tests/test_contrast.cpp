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
#include "chrono_quick/look/theme.h"

#include <QSet>
#include <QTest>

// --- Version ------------------------------------------------------------
// test_contrast.cpp 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Taken over from the library made with Qt Widgets

using namespace chrono_quick;

class TestContrast : public QObject
{
    Q_OBJECT

private slots:
    // Every test runs for the dark and for the light one.
    void initTestCase_data()
    {
        QTest::addColumn<ColourTable>("table");
        QTest::newRow("dark") << ColourTable::highContrastDark();
        QTest::newRow("light") << ColourTable::highContrastLight();
    }
    void theContrastOfTwoColours();
    void everyRoleIsATextALineOrABackground();
    void everyTextOfHighContrastIsReadAtSevenToOne();
    void everyLineOfHighContrastIsSeen();
    void everyMarkOfHighContrastIsSeen();
    void aTextThatCannotBeReadGetsTheNearestColourThatCan();
    void aThemeWithUnreadableTextsIsMadeReadable();
    void aThemeWithDarkAndLightBackgroundsIsMadeReadable();
};

namespace {

struct Line {
    ColourRole line;
    QList<ColourRole> beside;
};

const QList<Line>& lines()
{
    using enum ColourRole;
    static const QList<Line> all{
        {WindowSeparator, {WindowBackground, ToolbarBackground, MenuBarBackground, MenuBackground}},
        {SplitterGrip, {SplitterBar, WindowBackground}},
        {GroupBorder, {WindowBackground, GroupBackground, MenuBackground}},
        {FocusRing, {WindowBackground, GroupBackground, ButtonTop, ButtonBottom, FieldBackground}},
        {ButtonBorder, {WindowBackground, GroupBackground, ButtonTop, ButtonBottom}},
        {DisabledBorder, {WindowBackground, GroupBackground, ButtonDisabledTop}},
        {IconButtonBorder, {WindowBackground, IconButtonBackground}},
        {IconButtonActiveBorder, {WindowBackground, IconButtonActiveBackground}},
        {IconButtonHoverBorder, {WindowBackground, IconButtonHoverBackground}},
        // The outline of what is selected and doesn't have the focus: a row, a tab.
        {IconButtonActiveBorder, {ListRowBackground, SidebarBackground, SelectedFill, HoverFill, FieldAlternateRow, ToolbarBackground, Tab, SelectedTab}},
        {FieldBorder, {WindowBackground, GroupBackground, FieldBackground}},
        {ListBorder, {WindowBackground, GroupBackground, ListRowBackground}},
        {HeaderBorder, {HeaderTop, HeaderBottom}},
        {ScrollbarHandle, {ScrollbarGroove}},
        {ScrollbarHandleHover, {ScrollbarGroove}},
        {SliderGroove, {WindowBackground, GroupBackground}},
        {SliderFill, {WindowBackground, GroupBackground}},
        {SliderHandleBorder, {SliderHandle, GroupBackground}},
        {SliderTick, {WindowBackground, GroupBackground}},
        {SliderTickAlternate, {WindowBackground, GroupBackground}},
        {SliderFillDisabled, {WindowBackground, GroupBackground}},
        {SliderHandleBorderDisabled, {SliderHandleDisabled, GroupBackground}},
        {SliderTickDisabled, {WindowBackground, GroupBackground}},
        {SliderTickAlternateDisabled, {WindowBackground, GroupBackground}},
        {RadioOffBorder, {RadioOffBackground, GroupBackground}},
        {RadioOnBorder, {RadioOnBackground, GroupBackground}},
        {RadioOffDisabledBorder, {RadioOffDisabledBackground, GroupBackground}},
        {RadioOnDisabledBorder, {RadioOnDisabledBackground, GroupBackground}},
        {TickOffBorder, {TickOffBackground, GroupBackground}},
        {TickOnBorder, {TickOnBackground, GroupBackground}},
        {TickOffDisabledBorder, {TickOffDisabledBackground, GroupBackground}},
        {TickOnDisabledBorder, {TickOnDisabledBackground, GroupBackground}},
        {FrameLight, {WindowBackground}},
        {FrameDark, {WindowBackground}},
    };
    return all;
}

QString words(ColourRole role, ColourRole background, double reached)
{
    return QStringLiteral("%1 on %2: %3").arg(colourRoleKey(role), colourRoleKey(background)).arg(reached);
}

} // namespace

void TestContrast::theContrastOfTwoColours()
{
    QCOMPARE(contrast(QColor(0, 0, 0), QColor(255, 255, 255)), 21.0);
    QCOMPARE(contrast(QColor(9, 9, 9), QColor(9, 9, 9)), 1.0);
    // The gray that the guidelines name as just enough on white.
    QVERIFY(contrast(QColor(0x76, 0x76, 0x76), QColor(255, 255, 255)) >= 4.5);
    QVERIFY(contrast(QColor(0x77, 0x77, 0x77), QColor(255, 255, 255)) < 4.5);
}

void TestContrast::everyRoleIsATextALineOrABackground()
{
    QSet<ColourRole> named{ColourRole::SliderGrooveDisabled};  // the end of a disabled slider says nothing that its handle doesn't
    for (const TextOnBackgrounds& each : textsOnBackgrounds()) {
        QVERIFY2(!named.contains(each.text), qPrintable(colourRoleKey(each.text)));
        named.insert(each.text);
        for (const ColourRole background : each.backgrounds)
            named.insert(background);
    }
    for (const Line& each : lines()) {
        named.insert(each.line);
        for (const ColourRole background : each.beside)
            named.insert(background);
    }
    for (int i = 0; i < colourRoleCount; ++i)
        QVERIFY2(named.contains(static_cast<ColourRole>(i)), qPrintable(colourRoleKey(static_cast<ColourRole>(i))));
}

void TestContrast::everyTextOfHighContrastIsReadAtSevenToOne()
{
    QFETCH_GLOBAL(const ColourTable, table);
    QVERIFY(table.isHighContrast());
    for (const TextOnBackgrounds& each : textsOnBackgrounds()) {
        for (const ColourRole background : each.backgrounds) {
            const double reached = contrast(table.colour(each.text), table.colour(background));
            QVERIFY2(reached >= 7, qPrintable(words(each.text, background, reached)));
        }
    }
    // Disabled is read too, and is seen to be another one than enabled.
    using enum ColourRole;
    for (const auto& [on, off] : {std::pair(Text, TextDisabled), std::pair(ButtonText, ButtonTextDisabled), std::pair(MenuText, MenuTextDisabled),
                                  std::pair(MenuBarText, MenuBarTextDisabled), std::pair(TickOnMark, TickOnDisabledMark), std::pair(RadioOnMark, RadioOnDisabledMark)}) {
        const double apart = contrast(table.colour(on), table.colour(off));
        QVERIFY2(apart >= 2, qPrintable(words(on, off, apart)));
    }
}

void TestContrast::everyLineOfHighContrastIsSeen()
{
    QFETCH_GLOBAL(const ColourTable, table);
    for (const Line& each : lines()) {
        for (const ColourRole background : each.beside) {
            const double reached = contrast(table.colour(each.line), table.colour(background));
            QVERIFY2(reached >= 3, qPrintable(words(each.line, background, reached)));
        }
    }
}

void TestContrast::everyMarkOfHighContrastIsSeen()
{
    using enum ColourRole;
    QFETCH_GLOBAL(const ColourTable, table);
    // A row with the focus beside the others, and the message icons on a window with their sign.
    QVERIFY(contrast(table.colour(SelectionBackground), table.colour(ListRowBackground)) >= 3);
    QVERIFY(contrast(table.colour(SelectionBackground), table.colour(MenuBackground)) >= 3);
    for (const BaseColour colour : {BaseColour::Information, BaseColour::Question, BaseColour::Success, BaseColour::Warning, BaseColour::Critical})
        QVERIFY(contrast(table.base(colour), table.colour(WindowBackground)) >= 7);
    // The arrows of dropdowns and menus have the colours of the texts.
    QVERIFY(contrast(table.colour(ButtonText), table.colour(ButtonTop)) >= 7);
    QVERIFY(contrast(table.colour(SelectionText), table.colour(SelectionBackground)) >= 7);
}

void TestContrast::aTextThatCannotBeReadGetsTheNearestColourThatCan()
{
    const QColor black(0, 0, 0);
    const QColor white(255, 255, 255);
    const QColor blue(0, 0, 160);
    QCOMPARE(readable(blue, {white}, 4.5), blue);
    const QColor lighter = readable(blue, {black}, 4.5);
    QVERIFY(contrast(lighter, black) >= 4.5);
    QVERIFY(contrast(lighter, black) < 6);
    QVERIFY(lighter.blue() > lighter.red());
    // On black and on white at once 7:1 doesn't exist: the best there is.
    QVERIFY(readable(blue, {black, white}, 7).isValid());
}

void TestContrast::aThemeWithUnreadableTextsIsMadeReadable()
{
    ColourTable table = ColourTable::dark();
    table.setBase(BaseColour::Text, table.base(BaseColour::Background));
    makeTextsReadable(table, 4.5);
    for (const TextOnBackgrounds& each : textsOnBackgrounds()) {
        if (each.isDisabled)
            continue;
        for (const ColourRole background : each.backgrounds) {
            const double reached = contrast(table.colour(each.text), table.colour(background));
            QVERIFY2(reached >= 4.5, qPrintable(words(each.text, background, reached)));
        }
    }
}

void TestContrast::aThemeWithDarkAndLightBackgroundsIsMadeReadable()
{
    ColourTable colours = ColourTable::light();
    // The list is light and the menu bar dark, and both have the same colour under the mouse.
    colours.setColour(ColourRole::SidebarBackground, QColor(0x202020U));
    colours.setColour(ColourRole::MenuBarBackground, QColor(0x300030U));
    colours.setColour(ColourRole::MenuBarText, QColor(0xF0F0F0U));
    colours.setColour(ColourRole::SelectedTab, QColor(0x000000U));
    colours.setColour(ColourRole::FieldBackground, QColor(0x101010U));
    makeTextsReadable(colours, 4.5);
    for (const TextOnBackgrounds& each : textsOnBackgrounds()) {
        for (const ColourRole background : each.isDisabled ? QList<ColourRole>() : each.backgrounds)
            QVERIFY2(contrast(colours.colour(each.text), colours.colour(background)) >= 4.5, qPrintable(colourRoleKey(each.text) + " on " + colourRoleKey(background)));
    }
}

QTEST_GUILESS_MAIN(TestContrast)
#include "test_contrast.moc"
