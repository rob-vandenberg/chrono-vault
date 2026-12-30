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
#include "ui_themes_of_4.0.71.h"

#include <QPalette>
#include <QSet>
#include <QTest>

// --- Version ------------------------------------------------------------
// test_colour_table.cpp 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Taken over from the library made with Qt Widgets

using namespace chrono_quick;

namespace {

const QColor unusual(0x12, 0x34, 0x56);

QList<ColourRole> everyRole()
{
    QList<ColourRole> roles;
    for (int i = 0; i < colourRoleCount; ++i)
        roles.append(static_cast<ColourRole>(i));
    return roles;
}

QList<BaseColour> everyBase()
{
    QList<BaseColour> bases;
    for (int i = 0; i < baseColourCount; ++i)
        bases.append(static_cast<BaseColour>(i));
    return bases;
}

} // namespace

class TestColourTable : public QObject
{
    Q_OBJECT

private slots:
    void everyRoleIsItsBaseOrItsOwnColour_data();
    void everyRoleIsItsBaseOrItsOwnColour();
    void changingABaseChangesExactlyItsRoles_data();
    void changingABaseChangesExactlyItsRoles();
    void aRoleAloneChangesOnlyItself();
    void darkAndLightAreComplete();
    void theMergedColoursAreOne();
    void thePaletteTakesItsEdgesFromTheBaseColours();
    void onlyButtonsAndHeadersFollowAGradient();
    void theSevenShades();
    void aThemeHasLinksOfItsOwn();
    void theMessageColoursStartAsLinkAndAccent();
    void aSelectedRowStartsGreyInItsOwnColours();
    void theToolbarAndTheTabsStartOnTodaysColours();
    void theFourBackgroundsStartDifferent_data();
    void theFourBackgroundsStartDifferent();
    void theGroupBackgroundFollowsTheWindowBackground();
    void theRolesFollowTheBasesOfTheirKind();
    void thePaletteBaseIsTheListRowBackground();
    void everyStateOfATickBoxFollowsTheSameColours();
    void thePartsOfASliderFollowEachOther();
    void menusHaveTextColoursOfTheirOwn();
};

void TestColourTable::theFourBackgroundsStartDifferent_data()
{
    QTest::addColumn<bool>("dark");
    QTest::newRow("dark") << true;
    QTest::newRow("light") << false;
}

void TestColourTable::theFourBackgroundsStartDifferent()
{
    // Fields, list rows, the sidebar and the details panel each start in a colour of their own; the menu bar is not
    // the window.
    QFETCH(bool, dark);
    const ColourTable table = dark ? themeOf4071(true) : themeOf4071(false);
    const QList<ColourRole> four{ColourRole::FieldBackground, ColourRole::ListRowBackground, ColourRole::SidebarBackground,
                                 ColourRole::PreviewBackground};
    QSet<QRgb> seen;
    for (const ColourRole role : four) {
        seen.insert(table.colour(role).rgb());
    }
    QCOMPARE(seen.size(), four.size());
    QCOMPARE(baseOf(ColourRole::FieldBackground), BaseColour::Secluded);
    QCOMPARE(baseOf(ColourRole::ListRowBackground), BaseColour::Secluded);
    QCOMPARE(baseOf(ColourRole::SidebarBackground), BaseColour::Background);
    QCOMPARE(baseOf(ColourRole::PreviewBackground), BaseColour::Background);
    QCOMPARE(baseOf(ColourRole::MenuBarBackground), BaseColour::Neutral);
    // The disabled border starts softer than the border of an enabled button (D-026).
    QCOMPARE(baseOf(ColourRole::DisabledBorder), BaseColour::LineSoft);
    QCOMPARE(baseOf(ColourRole::ButtonBorder), BaseColour::Line);
    QVERIFY(themeOf4071(true).colour(ColourRole::DisabledBorder) != themeOf4071(true).colour(ColourRole::ButtonBorder));
    QVERIFY(themeOf4071(false).colour(ColourRole::DisabledBorder) != themeOf4071(false).colour(ColourRole::ButtonBorder));
    QVERIFY(table.colour(ColourRole::MenuBarBackground) != table.colour(ColourRole::WindowBackground));
}

void TestColourTable::theGroupBackgroundFollowsTheWindowBackground()
{
    // Both follow Background. An own colour of the window is the window's alone (D-045).
    ColourTable table = themeOf4071(true);
    QCOMPARE(baseOf(ColourRole::GroupBackground), baseOf(ColourRole::WindowBackground));
    QCOMPARE(table.colour(ColourRole::GroupBackground), table.colour(ColourRole::WindowBackground));
    table.setColour(ColourRole::WindowBackground, unusual);
    QCOMPARE(table.colour(ColourRole::GroupBackground), table.base(BaseColour::Background));
}

void TestColourTable::theRolesFollowTheBasesOfTheirKind()
{
    QCOMPARE(baseOf(ColourRole::HeaderTop), BaseColour::GradientTop);
    QCOMPARE(baseOf(ColourRole::HeaderBottom), BaseColour::GradientBottom);
    // The alternate header follows the same gradient, and both texts the text; no built-in theme ticks them (D-034).
    QCOMPARE(baseOf(ColourRole::HeaderAlternateTop), BaseColour::GradientTop);
    QCOMPARE(baseOf(ColourRole::HeaderAlternateBottom), BaseColour::GradientBottom);
    QCOMPARE(baseOf(ColourRole::HeaderText), BaseColour::Text);
    QCOMPARE(baseOf(ColourRole::HeaderAlternateText), BaseColour::Text);
    QCOMPARE(colourRoleKey(ColourRole::HeaderText), QStringLiteral("header_text"));
    QCOMPARE(colourRoleKey(ColourRole::HeaderAlternateText), QStringLiteral("header_alternate_text"));
    QCOMPARE(colourRoleKey(ColourRole::HeaderAlternateTop), QStringLiteral("header_alternate_top"));
    QCOMPARE(colourRoleKey(ColourRole::HeaderAlternateBottom), QStringLiteral("header_alternate_bottom"));
    for (const ColourTable& table : {themeOf4071(true), themeOf4071(false)}) {
        for (const ColourRole role : {ColourRole::HeaderText, ColourRole::HeaderTop, ColourRole::HeaderBottom,
                                      ColourRole::HeaderAlternateText, ColourRole::HeaderAlternateTop,
                                      ColourRole::HeaderAlternateBottom})
            QVERIFY(!table.ownColour(role).isValid());
    }
    QCOMPARE(baseOf(ColourRole::WindowSeparator), BaseColour::LineSoft);
    QCOMPARE(baseOf(ColourRole::FrameLight), BaseColour::LineSoft);
    QCOMPARE(baseOf(ColourRole::Tab), BaseColour::Neutral);
    QCOMPARE(baseOf(ColourRole::SelectedTab), BaseColour::Featured);
    QCOMPARE(baseOf(ColourRole::GroupRowBackground), BaseColour::Featured);
    QCOMPARE(baseOf(ColourRole::HoverFill), BaseColour::Highlight);
    QCOMPARE(baseOf(ColourRole::SelectedFill), BaseColour::Featured);
    QCOMPARE(baseOf(ColourRole::FieldAlternateRow), baseOf(ColourRole::ListRowBackground));
    QCOMPARE(baseOf(ColourRole::ListBorder), BaseColour::Line);
    QCOMPARE(baseOf(ColourRole::FrameDark), BaseColour::Shadow);
    QCOMPARE(baseOf(ColourRole::PreviewTab), BaseColour::Neutral);
    QCOMPARE(baseOf(ColourRole::SliderHandle), BaseColour::Featured);
    QCOMPARE(baseOf(ColourRole::KeyFree), BaseColour::Warning);
    // Unticked, the header is the gradient of the base colours.
    ColourTable table = themeOf4071(true);
    table.setColour(ColourRole::HeaderTop, QColor());
    table.setColour(ColourRole::HeaderBottom, QColor());
    QCOMPARE(table.colour(ColourRole::HeaderTop), table.base(BaseColour::GradientTop));
    QCOMPARE(table.colour(ColourRole::HeaderBottom), table.base(BaseColour::GradientBottom));
}

void TestColourTable::thePaletteBaseIsTheListRowBackground()
{
    ColourTable table = ColourTable::dark();
    table.setColour(ColourRole::ListRowBackground, unusual);
    QCOMPARE(table.palette().color(QPalette::Base), unusual);
    table.setColour(ColourRole::FieldBackground, Qt::white);
    QCOMPARE(table.palette().color(QPalette::Base), unusual);
}

void TestColourTable::everyRoleIsItsBaseOrItsOwnColour_data()
{
    QTest::addColumn<bool>("dark");
    QTest::newRow("dark") << true;
    QTest::newRow("light") << false;
}

void TestColourTable::everyRoleIsItsBaseOrItsOwnColour()
{
    QFETCH(bool, dark);
    const ColourTable table = dark ? ColourTable::dark() : ColourTable::light();
    for (const ColourRole role : everyRole()) {
        const QColor own = table.ownColour(role);
        QCOMPARE(table.colour(role), own.isValid() ? own : table.base(table.followed(role)));
    }
}

void TestColourTable::changingABaseChangesExactlyItsRoles_data()
{
    everyRoleIsItsBaseOrItsOwnColour_data();
}

void TestColourTable::changingABaseChangesExactlyItsRoles()
{
    QFETCH(bool, dark);
    const ColourTable before = dark ? ColourTable::dark() : ColourTable::light();
    for (const BaseColour base : everyBase()) {
        ColourTable changed = before;
        changed.setBase(base, unusual);
        QCOMPARE(changed.base(base), unusual);
        for (const ColourRole role : everyRole()) {
            const bool madeFromIt = before.followed(role) == base && !before.ownColour(role).isValid();
            QCOMPARE(changed.colour(role) != before.colour(role), madeFromIt);
        }
    }
}

void TestColourTable::aRoleAloneChangesOnlyItself()
{
    const ColourTable before = ColourTable::dark();
    for (const ColourRole role : everyRole()) {
        ColourTable changed = before;
        changed.setColour(role, unusual);
        // Only the role itself changes: none follows another one (D-045).
        for (const ColourRole other : everyRole())
            QCOMPARE(changed.colour(other), other == role ? unusual : before.colour(other));
        // The role keeps its own colour when its base changes, and follows its base again once given none.
        changed.setBase(before.followed(role), Qt::white);
        QCOMPARE(changed.colour(role), unusual);
        changed.setColour(role, QColor());
        QCOMPARE(changed.colour(role), QColor(Qt::white));
    }
}

void TestColourTable::darkAndLightAreComplete()
{
    for (const ColourTable& table : {ColourTable::dark(), ColourTable::light()}) {
        for (const BaseColour base : everyBase())
            QVERIFY(table.base(base).isValid());
        for (const ColourRole role : everyRole())
            QVERIFY(table.colour(role).isValid());
    }
    QVERIFY(ColourTable::dark().isDark());
    QVERIFY(!ColourTable::light().isDark());
    QVERIFY(ColourTable::dark().colour(ColourRole::WindowBackground).lightness()
            < ColourTable::light().colour(ColourRole::WindowBackground).lightness());
}

void TestColourTable::theMergedColoursAreOne()
{
    // The alarm text is the danger red, and in the dark theme the scroll bar handle, the slider groove and its tick
    // marks are the line colour.
    for (const ColourTable& table : {themeOf4071(true), themeOf4071(false)})
        QCOMPARE(table.colour(ColourRole::TextAlarm), table.base(BaseColour::Critical));
    const ColourTable dark = themeOf4071(true);
    for (const ColourRole role : {ColourRole::ScrollbarHandle, ColourRole::SliderGroove, ColourRole::SliderTick})
        QCOMPARE(dark.colour(role), dark.base(BaseColour::Line));
}

void TestColourTable::theMessageColoursStartAsLinkAndAccent()
{
    for (const ColourTable& table : {themeOf4071(true), themeOf4071(false)}) {
        QCOMPARE(table.base(BaseColour::Information), table.base(BaseColour::Link));
        QCOMPARE(table.base(BaseColour::Question), table.base(BaseColour::Accent));
        QCOMPARE(table.base(BaseColour::Critical), QColor(0xd9, 0x30, 0x2c));
    }
    QCOMPARE(baseColourKey(BaseColour::Critical), QStringLiteral("critical"));
    QCOMPARE(baseColourFromKey(QStringLiteral("danger")), BaseColour::Critical);
}

void TestColourTable::aSelectedRowStartsGreyInItsOwnColours()
{
    // The grey of a selected row that is not the focused row, its own colour in both themes.
    QCOMPARE(themeOf4071(true).colour(ColourRole::SelectedFill), QColor(0x23, 0x30, 0x35));
    QCOMPARE(themeOf4071(false).colour(ColourRole::SelectedFill), QColor(0xdd, 0xe4, 0xe8));
    for (const ColourTable& table : {themeOf4071(true), themeOf4071(false)}) {
        QVERIFY(table.ownColour(ColourRole::SelectedFill).isValid());
    }
    QCOMPARE(colourRoleKey(ColourRole::SelectedFill), QStringLiteral("selected_fill"));
    // No border around either (D-034).
    QVERIFY(!chrono_quick::colourRoleFromKey(QStringLiteral("selected_border")));
    QVERIFY(!chrono_quick::colourRoleFromKey(QStringLiteral("hover_border")));
    // The slightly lighter grey of a selected row under the mouse, also its own colour.
    QCOMPARE(themeOf4071(true).colour(ColourRole::HoverFill), QColor(0x2a, 0x2d, 0x31));
    QCOMPARE(themeOf4071(false).colour(ColourRole::HoverFill), QColor(0xe8, 0xec, 0xef));
    for (const ColourTable& table : {themeOf4071(true), themeOf4071(false)}) {
        QVERIFY(table.ownColour(ColourRole::HoverFill).isValid());
    }
}

void TestColourTable::everyStateOfATickBoxFollowsTheSameColours()
{
    // Of a tick box and a radio button, in each state: the background, the border and the mark (D-035).
    for (const char* kind : {"radio", "tick"}) {
        for (const char* state : {"off", "on", "off_disabled", "on_disabled"}) {
            const QString start = QStringLiteral("%1_%2_").arg(QLatin1String(kind), QLatin1String(state));
            const std::optional<ColourRole> background = chrono_quick::colourRoleFromKey(start + QStringLiteral("background"));
            const std::optional<ColourRole> border = chrono_quick::colourRoleFromKey(start + QStringLiteral("border"));
            const std::optional<ColourRole> mark = chrono_quick::colourRoleFromKey(start + QStringLiteral("mark"));
            QVERIFY(background && border);
            QCOMPARE(baseOf(*background), BaseColour::Subdued);
            QCOMPARE(baseOf(*border), BaseColour::LineStrong);
            QCOMPARE(mark.has_value(), QByteArray(state).startsWith("on"));
            if (mark)
                QCOMPARE(baseOf(*mark), QByteArray(state) == "on" ? BaseColour::Accent : BaseColour::TextDisabled);
            for (const ColourTable& table : {themeOf4071(true), themeOf4071(false)}) {
                QVERIFY(!table.ownColour(*background).isValid() && !table.ownColour(*border).isValid());
                QVERIFY(!mark || !table.ownColour(*mark).isValid());
            }
        }
    }
    QCOMPARE(baseColourKey(BaseColour::LineStrong), QStringLiteral("line_strong"));
    QCOMPARE(themeOf4071(true).base(BaseColour::LineStrong), QColor(0x8d, 0x8f, 0x92));
    QCOMPARE(themeOf4071(false).base(BaseColour::LineStrong), QColor(0x90, 0x91, 0x93));
    for (const char* old : {"indicator_border", "indicator_inside", "indicator_mark"})
        QVERIFY(!chrono_quick::colourRoleFromKey(QLatin1String(old)));
}

void TestColourTable::thePartsOfASliderFollowEachOther()
{
    using enum ColourRole;
    QCOMPARE(baseOf(SliderHandleBorder), BaseColour::Line);
    // Each follows the base colour of the part it belongs to; none follows another row (D-045).
    const std::pair<ColourRole, ColourRole> sameBase[] = {
        {SliderTickAlternate, SliderTick},
        {SliderGrooveDisabled, SliderGroove},
        {SliderFillDisabled, SliderGrooveDisabled},
        {SliderHandleDisabled, SliderHandle},
        {SliderHandleBorderDisabled, SliderHandleBorder},
        {SliderTickDisabled, SliderTick},
        {SliderTickAlternateDisabled, SliderTickDisabled},
    };
    for (const auto& [role, other] : sameBase)
        QCOMPARE(baseOf(role), baseOf(other));
    QCOMPARE(colourRoleKey(SliderHandleBorder), QStringLiteral("slider_handle_border"));
    QCOMPARE(colourRoleKey(SliderTickAlternate), QStringLiteral("slider_tick_alternate"));
    QCOMPARE(colourRoleKey(SliderTickAlternateDisabled), QStringLiteral("slider_tick_alternate_disabled"));
    // The light theme's Slider row has both its colours, the filled part the one of Accent.
    QCOMPARE(themeOf4071(false).ownColour(SliderFill), themeOf4071(false).base(BaseColour::Accent));
    QVERIFY(themeOf4071(false).ownColour(SliderGroove).isValid());
    QVERIFY(!themeOf4071(true).ownColour(SliderFill).isValid() && !themeOf4071(true).ownColour(SliderGroove).isValid());
}

void TestColourTable::menusHaveTextColoursOfTheirOwn()
{
    using enum ColourRole;
    for (const ColourRole role : {MenuBarText, MenuText, GroupTitle})
        QCOMPARE(baseOf(role), BaseColour::Text);
    for (const ColourRole role : {MenuBarTextDisabled, MenuTextDisabled, ButtonTextDisabled}) {
        QCOMPARE(baseOf(role), BaseColour::TextDisabled);
        QVERIFY(!themeOf4071(true).ownColour(role).isValid() && !themeOf4071(false).ownColour(role).isValid());
    }
    // Unticked in both built-in themes (D-041, D-042).
    QVERIFY(!themeOf4071(true).ownColour(GroupTitle).isValid() && !themeOf4071(false).ownColour(GroupTitle).isValid());
    QCOMPARE(colourRoleKey(GroupTitle), QStringLiteral("group_title"));
    QCOMPARE(colourRoleKey(ButtonTextDisabled), QStringLiteral("button_text_disabled"));
    // The background of a disabled button has base colours of its own (D-044).
    QCOMPARE(baseOf(ButtonDisabledTop), BaseColour::GradientDisabledTop);
    QCOMPARE(baseOf(ButtonDisabledBottom), BaseColour::GradientDisabledBottom);
    QCOMPARE(colourRoleKey(ButtonDisabledTop), QStringLiteral("button_disabled_top"));
    QCOMPARE(colourRoleKey(ButtonDisabledBottom), QStringLiteral("button_disabled_bottom"));
    // The bottom of a pressed button: the colour a pressed button had.
    QCOMPARE(colourRoleKey(ButtonPressedBottom), QStringLiteral("button_pressed_bottom"));
    QCOMPARE(themeOf4071(true).ownColour(ButtonPressedBottom), themeOf4071(true).ownColour(ButtonPressed));
    QCOMPARE(themeOf4071(false).ownColour(ButtonPressedBottom), themeOf4071(false).ownColour(ButtonPressed));
    QCOMPARE(colourRoleKey(MenuBarText), QStringLiteral("menu_bar_text"));
    QCOMPARE(colourRoleKey(MenuText), QStringLiteral("menu_text"));
    QCOMPARE(colourRoleKey(MenuBarTextDisabled), QStringLiteral("menu_bar_text_disabled"));
    QCOMPARE(colourRoleKey(MenuTextDisabled), QStringLiteral("menu_text_disabled"));
    // The light theme's Menu dropdown row has both its colours, the text the one of Text.
    QCOMPARE(themeOf4071(false).ownColour(MenuText), themeOf4071(false).base(BaseColour::Text));
    QVERIFY(!themeOf4071(true).ownColour(MenuText).isValid() && !themeOf4071(true).ownColour(MenuBarText).isValid());
    QVERIFY(!themeOf4071(false).ownColour(MenuBarText).isValid());
    // The palette of menus and dropdown lists.
    ColourTable table = themeOf4071(true);
    table.setColour(MenuText, QColor(1, 2, 3));
    table.setColour(MenuTextDisabled, QColor(4, 5, 6));
    const QPalette menus = table.menuPalette();
    for (const QPalette::ColorRole role : {QPalette::WindowText, QPalette::Text, QPalette::ButtonText}) {
        QCOMPARE(menus.color(QPalette::Active, role), QColor(1, 2, 3));
        QCOMPARE(menus.color(QPalette::Inactive, role), QColor(1, 2, 3));
        QCOMPARE(menus.color(QPalette::Disabled, role), QColor(4, 5, 6));
    }
}

void TestColourTable::theToolbarAndTheTabsStartOnTodaysColours()
{
    // The toolbar on the window colour, the tabs on the colours shown before they were flat; each its own colour.
    for (const ColourTable& table : {themeOf4071(true), themeOf4071(false)}) {
        QCOMPARE(table.colour(ColourRole::ToolbarBackground), table.colour(ColourRole::WindowBackground));
        for (const ColourRole role : {ColourRole::ToolbarBackground, ColourRole::Tab, ColourRole::SelectedTab})
            QVERIFY(table.ownColour(role).isValid());
    }
    QCOMPARE(themeOf4071(true).colour(ColourRole::Tab), QColor(0x33, 0x35, 0x39));
    QCOMPARE(themeOf4071(true).colour(ColourRole::SelectedTab), QColor(0x38, 0x3b, 0x3f));
    QCOMPARE(themeOf4071(false).colour(ColourRole::Tab), QColor(0xec, 0xec, 0xec));
    QCOMPARE(themeOf4071(false).colour(ColourRole::SelectedTab), QColor(0xff, 0xff, 0xff));
    QCOMPARE(colourRoleKey(ColourRole::ToolbarBackground), QStringLiteral("toolbar_background"));
    QCOMPARE(colourRoleKey(ColourRole::Tab), QStringLiteral("tab"));
    QCOMPARE(colourRoleKey(ColourRole::SelectedTab), QStringLiteral("selected_tab"));
}

void TestColourTable::thePaletteTakesItsEdgesFromTheBaseColours()
{
    for (const ColourTable& table : {themeOf4071(true), themeOf4071(false)}) {
        const QPalette palette = table.palette();
        QCOMPARE(palette.color(QPalette::Shadow), table.base(BaseColour::Shadow));
        QCOMPARE(palette.color(QPalette::Dark), table.base(BaseColour::Secluded));
        QCOMPARE(palette.color(QPalette::Mid), table.base(BaseColour::Background));
        QCOMPARE(palette.color(QPalette::Button), table.base(BaseColour::Neutral));
        QCOMPARE(palette.color(QPalette::Midlight), table.base(BaseColour::LineSoft));
        QCOMPARE(palette.color(QPalette::Light), table.base(BaseColour::LineSoft));
        // The buttons follow the gradient.
        QCOMPARE(table.colour(ColourRole::ButtonTop), table.base(BaseColour::GradientTop));
        QCOMPARE(table.colour(ColourRole::ButtonBottom), table.base(BaseColour::GradientBottom));
    }
    QCOMPARE(themeOf4071(true).base(BaseColour::Shadow), QColor(0x00, 0x00, 0x00));
    QCOMPARE(themeOf4071(true).base(BaseColour::GradientTop), QColor(0x3c, 0x3f, 0x43));
    QCOMPARE(themeOf4071(true).base(BaseColour::GradientBottom), QColor(0x34, 0x37, 0x3a));
    QCOMPARE(themeOf4071(false).base(BaseColour::GradientTop), QColor(0xfc, 0xfc, 0xfc));
    QCOMPARE(themeOf4071(false).base(BaseColour::GradientBottom), QColor(0xf2, 0xf2, 0xf2));
}

void TestColourTable::onlyButtonsAndHeadersFollowAGradient()
{
    using enum ColourRole;
    // The gradients are for what has a gradient (D-044). Every base colour gets a colour no other has: what shows a
    // gradient's colour follows it.
    ColourTable table = themeOf4071(true);
    for (int i = 0; i < colourRoleCount; ++i)
        table.setColour(static_cast<ColourRole>(i), QColor());
    for (int i = 0; i < baseColourCount; ++i)
        table.setBase(static_cast<BaseColour>(i), QColor(200, 100, i + 1));
    const QList<std::pair<ColourRole, BaseColour>> gradients{
        {ButtonTop, BaseColour::GradientTop},
        {ButtonBottom, BaseColour::GradientBottom},
        {ButtonPressed, BaseColour::GradientPressedTop},
        {ButtonPressedBottom, BaseColour::GradientPressedBottom},
        {ButtonDisabledTop, BaseColour::GradientDisabledTop},
        {ButtonDisabledBottom, BaseColour::GradientDisabledBottom},
        {HeaderTop, BaseColour::GradientTop},
        {HeaderBottom, BaseColour::GradientBottom},
        {HeaderAlternateTop, BaseColour::GradientTop},
        {HeaderAlternateBottom, BaseColour::GradientBottom},
    };
    QList<QColor> colours;
    QList<ColourRole> roles;
    for (const auto& [role, base] : gradients) {
        QCOMPARE(table.colour(role), table.base(base));
        colours.append(table.base(base));
        roles.append(role);
    }
    for (int i = 0; i < colourRoleCount; ++i) {
        const auto role = static_cast<ColourRole>(i);
        if (!roles.contains(role))
            QVERIFY2(!colours.contains(table.colour(role)), qPrintable(colourRoleKey(role)));
    }
    for (const QPalette& palette : {table.palette(), table.listPalette(), table.menuPalette()}) {
        for (const QPalette::ColorGroup group : {QPalette::Active, QPalette::Inactive, QPalette::Disabled}) {
            for (int place = 0; place < QPalette::NColorRoles; ++place)
                QVERIFY2(!colours.contains(palette.color(group, static_cast<QPalette::ColorRole>(place))), qPrintable(QString::number(place)));
        }
    }
}

void TestColourTable::aThemeHasLinksOfItsOwn()
{
    using enum ColourRole;
    // Another link shows at once, in this table alone, and stays while the role has an own colour (D-045).
    ColourTable table = themeOf4071(true);
    table.setBase(BaseColour::Critical, unusual);
    ColourTable linked = table;
    QVERIFY(linked == table);
    linked.setFollowed(TextLink, BaseColour::Critical);
    QVERIFY(linked != table);
    QCOMPARE(linked.colour(TextLink), unusual);
    QCOMPARE(linked.palette().color(QPalette::Link), unusual);
    QCOMPARE(table.followed(TextLink), baseOf(TextLink));
    linked.setColour(TextLink, Qt::white);
    QCOMPARE(linked.followed(TextLink), BaseColour::Critical);
    linked.setColour(TextLink, QColor());
    QCOMPARE(linked.colour(TextLink), unusual);
    // A gradient is for a gradient, a top for a top (D-044); every other link leaves the table as it was.
    linked = table;
    linked.setFollowed(ButtonTop, BaseColour::GradientPressedTop);
    QCOMPARE(linked.followed(ButtonTop), BaseColour::GradientPressedTop);
    linked = table;
    linked.setFollowed(ButtonTop, BaseColour::GradientBottom);
    linked.setFollowed(ButtonTop, BaseColour::Accent);
    linked.setFollowed(TextLink, BaseColour::GradientTop);
    QVERIFY(linked == table);
    for (const ColourRole role : everyRole())
        QVERIFY(chrono_quick::canFollow(role, baseOf(role)));
}

void TestColourTable::theSevenShades()
{
    // In this order, with these names in a file; no Present, no Emphasized (D-062) and no Prominent (D-064).
    const QStringList names{QStringLiteral("shadow"),     QStringLiteral("secluded"), QStringLiteral("subdued"),   QStringLiteral("background"),
                            QStringLiteral("neutral"),    QStringLiteral("featured"), QStringLiteral("highlight")};
    for (int i = 0; i < names.size(); ++i)
        QCOMPARE(baseColourKey(static_cast<BaseColour>(i)), names.at(i));
    for (const char* gone : {"present", "emphasized", "prominent", "surface", "raised"})
        QVERIFY(!baseColourFromKey(QLatin1String(gone)).has_value());
    // The colours of 4.0.71, and which roles follow each shade.
    const auto coloursOfShades = [](const ColourTable& table) {
        QStringList colours;
        for (int i = 0; i < 7; ++i)
            colours.append(table.base(static_cast<BaseColour>(i)).name());
        return colours.join(QLatin1Char(' '));
    };
    QCOMPARE(coloursOfShades(themeOf4071(true)), QStringLiteral("#000000 #1a1c1f #1d2023 #202326 #292c30 #292c30 #292c30"));
    QCOMPARE(coloursOfShades(themeOf4071(false)), QStringLiteral("#46494b #ffffff #f7f8f8 #eff0f1 #fcfcfc #fcfcfc #fcfcfc"));
    const std::pair<BaseColour, QStringList> followers[] = {
        {BaseColour::Shadow, {QStringLiteral("frame_dark")}},
        {BaseColour::Secluded, {QStringLiteral("field_background"), QStringLiteral("field_alternate_row"), QStringLiteral("list_row_background"),
                                QStringLiteral("scrollbar_groove")}},
        {BaseColour::Subdued, {QStringLiteral("radio_off_background"), QStringLiteral("radio_on_background"), QStringLiteral("radio_off_disabled_background"),
                               QStringLiteral("radio_on_disabled_background"), QStringLiteral("tick_off_background"), QStringLiteral("tick_on_background"),
                               QStringLiteral("tick_off_disabled_background"), QStringLiteral("tick_on_disabled_background")}},
        {BaseColour::Background, {QStringLiteral("window_background"), QStringLiteral("toolbar_background"), QStringLiteral("sidebar_background"),
                                  QStringLiteral("group_background"), QStringLiteral("preview_background"), QStringLiteral("splitter_bar"),
                                  QStringLiteral("icon_button_background"), QStringLiteral("icon_button_active_background"), QStringLiteral("icon_button_border")}},
        {BaseColour::Neutral, {QStringLiteral("menu_background"), QStringLiteral("menu_bar_background"), QStringLiteral("tooltip_background"),
                               QStringLiteral("tab"), QStringLiteral("preview_tab"), QStringLiteral("icon_button_hover_background"),
                               QStringLiteral("icon_button_hover_border")}},
        {BaseColour::Featured, {QStringLiteral("selected_tab"), QStringLiteral("slider_handle"), QStringLiteral("slider_handle_disabled"),
                                QStringLiteral("selected_fill"), QStringLiteral("group_row_background")}},
        {BaseColour::Highlight, {QStringLiteral("hover_fill")}},
    };
    for (const auto& [base, wanted] : followers) {
        QSet<QString> found;
        for (int i = 0; i < chrono_quick::colourRoleCount; ++i) {
            const auto role = static_cast<ColourRole>(i);
            if (baseOf(role) == base)
                found.insert(chrono_quick::colourRoleKey(role));
            // The themes of 4.0.71 have the standard links.
            QCOMPARE(themeOf4071(true).followed(role), baseOf(role));
            QCOMPARE(themeOf4071(false).followed(role), baseOf(role));
        }
        QCOMPARE(found, QSet<QString>(wanted.begin(), wanted.end()));
    }
    QCOMPARE(baseColourCount, 27);
    // Success is there, and no role follows it.
    QCOMPARE(baseColourKey(BaseColour::Success), QStringLiteral("success"));
    QCOMPARE(themeOf4071(true).base(BaseColour::Success), QColor(0x27, 0xae, 0x60));
    QCOMPARE(themeOf4071(false).base(BaseColour::Success), QColor(0x1e, 0x84, 0x49));
    for (int i = 0; i < chrono_quick::colourRoleCount; ++i)
        QVERIFY(chrono_quick::baseOf(static_cast<ColourRole>(i)) != BaseColour::Success);
    for (int i = 0; i < baseColourCount; ++i)
        QCOMPARE(baseColourFromKey(baseColourKey(static_cast<BaseColour>(i))), static_cast<BaseColour>(i));
}

QTEST_GUILESS_MAIN(TestColourTable)
#include "test_colour_table.moc"
