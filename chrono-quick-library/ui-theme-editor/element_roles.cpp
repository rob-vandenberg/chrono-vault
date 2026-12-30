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
#include "element_roles.h"

#include "colour_names.h"
#include "role_layout.h"

#include <QHash>
#include <QJSValue>
#include <QQuickItem>
#include <QQuickWindow>
#include <QVariantMap>

#include <algorithm>

// --- Version ------------------------------------------------------------
// element_roles.cpp 0.0.19

// --- Version history ----------------------------------------------------
// v0.0.19: An element of a program names a row of colours, and the colour it has now
// v0.0.18: An element of a program names the colours of its own
// v0.0.3: Initial release

using chrono_quick::BaseColour;
using enum chrono_quick::ColourRole;

namespace {

using Roles = QList<chrono_quick::ColourRole>;

const Roles buttonRoles{ButtonTop, ButtonBottom, ButtonPressed, ButtonPressedBottom, ButtonBorder, ButtonText, FocusRing};
const Roles fieldRoles{FieldBackground, FieldText, TextPlaceholder, FieldBorder, FocusRing, SelectionBackground, SelectionText};
// The menu bar, the menus and the opened dropdown lists: a click on any of them shows this one list.
const Roles menuColours{MenuBarText, MenuBarBackground, MenuBarTextDisabled, MenuText, MenuBackground, MenuTextDisabled,
                        SelectionBackground, SelectionText, HoverFill, WindowSeparator, Icon};
const Roles iconButtonRoles{IconButtonIcon, IconButtonBackground, IconButtonBorder, IconButtonActiveIcon, IconButtonActiveBackground,
                            IconButtonActiveBorder, IconButtonHoverIcon, IconButtonHoverBackground, IconButtonHoverBorder};
// Every state of a radio button and of a tick box.
const Roles radioRoles{RadioOffBackground, RadioOffBorder, RadioOnMark, RadioOnBackground, RadioOnBorder, RadioOffDisabledBackground,
                       RadioOffDisabledBorder, RadioOnDisabledMark, RadioOnDisabledBackground, RadioOnDisabledBorder};
const Roles tickRoles{TickOffBackground, TickOffBorder, TickOnMark, TickOnBackground, TickOnBorder, TickOffDisabledBackground,
                      TickOffDisabledBorder, TickOnDisabledMark, TickOnDisabledBackground, TickOnDisabledBorder};

struct Clicked
{
    const QQuickItem* item;
    QPointF place; // in the item
    bool isEnabled;
};

QVariant of(const QQuickItem* item, const char* property)
{
    return item->property(property);
}

// The names of the library's types the item is one of, the nearest first: "CSearchField", "CTextField".
QStringList kindsOf(const QObject* item)
{
    QStringList kinds;
    for (const QMetaObject* type = item->metaObject(); type != nullptr; type = type->superClass()) {
        const QString name = QString::fromLatin1(type->className()).section(QLatin1String("_QML"), 0, 0);
        if (name.size() > 1 && name.at(0) == QLatin1Char('C') && name.at(1).isUpper() && !kinds.contains(name))
            kinds.append(name);
    }
    return kinds;
}

void add(Roles& roles, const Roles& more)
{
    for (const chrono_quick::ColourRole role : more) {
        if (!roles.contains(role))
            roles.append(role);
    }
}

// The colours of a radio button or a tick box in one state; a partly ticked box is on.
Roles indicatorState(bool radio, bool on, bool enabled)
{
    if (radio && enabled)
        return on ? Roles{RadioOnMark, RadioOnBackground, RadioOnBorder} : Roles{RadioOffBackground, RadioOffBorder};
    if (radio)
        return on ? Roles{RadioOnDisabledMark, RadioOnDisabledBackground, RadioOnDisabledBorder} : Roles{RadioOffDisabledBackground, RadioOffDisabledBorder};
    if (enabled)
        return on ? Roles{TickOnMark, TickOnBackground, TickOnBorder} : Roles{TickOffBackground, TickOffBorder};
    return on ? Roles{TickOnDisabledMark, TickOnDisabledBackground, TickOnDisabledBorder} : Roles{TickOffDisabledBackground, TickOffDisabledBorder};
}

// A disabled button or dropdown: its disabled background, text and border in place of its own.
void useDisabledColours(Roles& roles)
{
    for (chrono_quick::ColourRole& role : roles) {
        switch (role) {
        case ButtonTop: role = ButtonDisabledTop; break;
        case ButtonBottom: role = ButtonDisabledBottom; break;
        case ButtonText: role = ButtonTextDisabled; break;
        case ButtonBorder:
        case FieldBorder: role = DisabledBorder; break;
        default: break;
        }
    }
}

// The part of a progress bar that was clicked.
Roles progressPart(const Clicked& clicked)
{
    const double from = of(clicked.item, "from").toDouble();
    const double to = of(clicked.item, "to").toDouble();
    if (of(clicked.item, "indeterminate").toBool() || to <= from)
        return {SelectionBackground};
    if (clicked.place.x() < 1 || clicked.place.y() < 1 || clicked.place.x() > clicked.item->width() - 1 || clicked.place.y() > clicked.item->height() - 1)
        return {FieldBorder};
    const double share = (of(clicked.item, "value").toDouble() - from) / (to - from);
    return {clicked.place.x() < clicked.item->width() * share ? SelectionBackground : FieldBackground};
}

ClickedElement tableElement(const Clicked& clicked)
{
    const double row = of(clicked.item, "rowHeight").toDouble();
    if (clicked.place.y() < row)
        return {QStringLiteral("Header"), {HeaderText, HeaderTop, HeaderBottom, HeaderBorder}, {}};
    ClickedElement element{QStringLiteral("Table row"),
                           {ListRowBackground, ListText, ListBorder, HoverFill, SelectedFill, SelectionBackground, SelectionText},
                           {SelectionBackground, SelectionText}};
    if (of(clicked.item, "hasAlternateRows").toBool())
        add(element.roles, {FieldAlternateRow});
    if (clicked.place.y() > row * (of(clicked.item, "count").toInt() + 1))
        element.part = {ListRowBackground};
    return element;
}

// The element of its kind; no roles for a kind that is only a part of another, or that has no colours.
ClickedElement kindElement(const QString& kind, const Clicked& clicked)
{
    const QQuickItem* item = clicked.item;
    const bool isDisabled = !clicked.isEnabled;
    ClickedElement found;
    if (kind == QLatin1String("CSplitHandle")) {
        found = {QStringLiteral("Splitter bar"), {SplitterBar, SplitterGrip}, {}};
    } else if (kind == QLatin1String("CPreviewPanel")) {
        // Its tab stands in the margin; the rest are the list and the panel.
        if (clicked.place.x() >= of(item, "room").toDouble())
            found = {QStringLiteral("Details panel tab"), {PreviewTab, PreviewTabArrow}, {}};
    } else if (kind == QLatin1String("CScrollBar")) {
        found = {QStringLiteral("Scroll bar"), {ScrollbarGroove, ScrollbarHandle, ScrollbarHandleHover}, {}};
    } else if (kind == QLatin1String("CTable")) {
        found = tableElement(clicked);
    } else if (kind == QLatin1String("CSlider")) {
        found.name = QStringLiteral("Slider");
        found.roles = isDisabled ? Roles{SliderGrooveDisabled, SliderFillDisabled, SliderHandleDisabled, SliderHandleBorderDisabled, SliderTickDisabled, SliderTickAlternateDisabled}
                                 : Roles{SliderGroove, SliderFill, SliderHandle, SliderHandleBorder, SliderTick, SliderTickAlternate, FocusRing};
    } else if (kind == QLatin1String("CSwitch")) {
        found.name = QStringLiteral("Switch");
        found.roles = isDisabled ? Roles{SliderGrooveDisabled, SliderHandleDisabled}
                                 : Roles{SliderGroove, SliderFill, SliderHandle, SliderHandleBorder, SelectionText, Text, FocusRing};
        if (!isDisabled)
            found.part = of(item, "checked").toBool() ? Roles{SliderGroove, SliderHandle, SliderHandleBorder} : Roles{SliderFill, SelectionText};
    } else if (kind == QLatin1String("CBusyIndicator")) {
        found = {QStringLiteral("Busy ring"), {SliderFill}, {}};
    } else if (kind == QLatin1String("CTickBox")) {
        // The part is its state after the click; partly ticked goes on to ticked, a disabled one stays as it is.
        const auto now = static_cast<Qt::CheckState>(of(item, "checkState").toInt());
        const bool on = isDisabled ? now != Qt::Unchecked : of(item, "tristate").toBool() ? now != Qt::Checked : !of(item, "checked").toBool();
        found = {QStringLiteral("Tick box"), tickRoles, indicatorState(false, on, !isDisabled)};
        add(found.roles, {Text, FocusRing});
    } else if (kind == QLatin1String("CRadioButton")) {
        found = {QStringLiteral("Choice button"), radioRoles, indicatorState(true, !isDisabled || of(item, "checked").toBool(), !isDisabled)};
        add(found.roles, {Text, FocusRing});
    } else if (kind == QLatin1String("CNumberField")) {
        found = {QStringLiteral("Number box"), fieldRoles, {}};
        add(found.roles, {Icon});
    } else if (kind == QLatin1String("CDropDown")) {
        const bool isEditable = of(item, "editable").toBool();
        found = {isEditable ? QStringLiteral("Editable dropdown") : QStringLiteral("Dropdown"), isEditable ? fieldRoles : buttonRoles, {}};
        add(found.roles, {Icon, MenuBackground, MenuText});
        if (isDisabled)
            useDisabledColours(found.roles);
    } else if (kind == QLatin1String("CTextField") || kind == QLatin1String("CTextArea")) {
        found = {QStringLiteral("Field"), fieldRoles, {}};
    } else if (kind == QLatin1String("CIconButton")) {
        // The mouse is still on it after the click: hover, with the active border when the click switched it on.
        const bool isOn = of(item, "checkable").toBool() && !of(item, "checked").toBool();
        found = {QStringLiteral("Icon button"), iconButtonRoles, {IconButtonHoverIcon, IconButtonHoverBackground, isOn ? IconButtonActiveBorder : IconButtonHoverBorder}};
        if (of(item, "opensMenu").toBool())
            add(found.roles, {MenuBackground, MenuText});
    } else if (kind == QLatin1String("CButton")) {
        const bool isFlat = of(item, "flat").toBool();
        found = {isFlat ? QStringLiteral("Toolbar button") : QStringLiteral("Button"),
                 isFlat ? Roles{ButtonTop, ButtonBottom, ButtonBorder, ButtonText} : buttonRoles, {}};
        const QObject* icon = of(item, "icon").value<QObject*>();
        Q_UNUSED(icon)
        if (of(item, "hasSampleIcon").toBool())
            add(found.roles, {Icon});
        if (of(item, "opensMenu").toBool())
            add(found.roles, {MenuBackground, MenuText});
        if (isDisabled)
            useDisabledColours(found.roles);
    } else if (kind == QLatin1String("CListRow")) {
        found = {QStringLiteral("Sidebar"), {SidebarBackground, ListText, ListBorder, HoverFill, SelectedFill, SelectionBackground, SelectionText},
                 {SelectionBackground, SelectionText}};
        if (isDisabled)
            return {QStringLiteral("Sidebar divider"), {WindowSeparator, SidebarBackground}, {WindowSeparator}};
    } else if (kind == QLatin1String("CTabButton")) {
        // A click selects it, so Selected tab is its state after the click.
        found = {QStringLiteral("Tab"), {Tab, SelectedTab, Text, GroupBorder}, {SelectedTab, Text}};
    } else if (kind == QLatin1String("CTabBar")) {
        found = {QStringLiteral("Tab"), {Tab, SelectedTab, Text, GroupBorder}, {}};
    } else if (kind == QLatin1String("CProgressBar")) {
        found = {QStringLiteral("Progress bar"), {FieldBorder, FieldBackground, SelectionBackground, SelectionText, Text}, progressPart(clicked)};
    } else if (kind == QLatin1String("CMenuBarItem")) {
        return isDisabled ? ClickedElement{QStringLiteral("Disabled main menu item"), menuColours, {MenuBarTextDisabled}}
                          : ClickedElement{QStringLiteral("Main menu item"), menuColours, {SelectionBackground, SelectionText}};
    } else if (kind == QLatin1String("CMenuBar")) {
        return {QStringLiteral("Main menu"), menuColours, {MenuBarBackground, WindowSeparator}};
    } else if (kind == QLatin1String("CMenuItem")) {
        // A row of the opened list of a dropdown is in no menu.
        const bool isInMenu = of(item, "menu").value<QObject*>() != nullptr;
        if (isDisabled)
            return {isInMenu ? QStringLiteral("Disabled menu item") : QStringLiteral("Disabled dropdown list row"), menuColours, {MenuTextDisabled}};
        return {isInMenu ? QStringLiteral("Menu") : QStringLiteral("Dropdown list row"), menuColours,
                isInMenu ? Roles{MenuBackground, MenuText, SelectionBackground, SelectionText, WindowSeparator, Icon} : Roles{SelectionBackground, SelectionText}};
    } else if (kind == QLatin1String("CPopupPanel") || kind == QLatin1String("CMenuSeparator")) {
        return {QStringLiteral("Menu"), menuColours, {MenuBackground, MenuText, SelectionBackground, SelectionText, WindowSeparator, Icon}};
    } else if (kind == QLatin1String("CGroupBox")) {
        const auto* label = of(item, "label").value<QQuickItem*>();
        const bool isTitle = label != nullptr && clicked.place.y() < label->y() + label->height();
        found = isTitle ? ClickedElement{QStringLiteral("Group title"), {isDisabled ? TextDisabled : GroupTitle}, {}}
                        : ClickedElement{QStringLiteral("Settings group"), {GroupTitle, GroupBackground, GroupBorder}, {}};
    } else if (kind == QLatin1String("CSection")) {
        found = {QStringLiteral("Preferences page"), {WindowBackground, GroupBorder, Text}, {}};
    }
    if (isDisabled && !found.roles.isEmpty()) {
        if (kind != QLatin1String("CSlider") && kind != QLatin1String("CSwitch") && !found.roles.contains(ButtonTextDisabled))
            add(found.roles, {TextDisabled});
        found.name = QStringLiteral("Disabled ") + found.name.left(1).toLower() + found.name.mid(1);
    }
    return found;
}

// Controls that hold controls of other kinds as parts of themselves.
bool isWhole(const QString& kind)
{
    static const QStringList kinds{QStringLiteral("CNumberField"), QStringLiteral("CDropDown"), QStringLiteral("CTextField"), QStringLiteral("CTextArea"),
                                   QStringLiteral("CListRow"), QStringLiteral("CMenuItem"), QStringLiteral("CTickBox"), QStringLiteral("CRadioButton")};
    return kinds.contains(kind);
}

// Room that holds elements; a text or an icon in it is one of its own.
bool isRoom(const QString& kind)
{
    static const QStringList kinds{QStringLiteral("CPreviewPanel"), QStringLiteral("CGroupBox"), QStringLiteral("CSection"), QStringLiteral("CTabBar"),
                                   QStringLiteral("CMenuBar"), QStringLiteral("CPopupPanel")};
    return kinds.contains(kind);
}

const QHash<QString, chrono_quick::ColourRole>& rolesByCodeName()
{
    static const QHash<QString, chrono_quick::ColourRole> roles = [] {
        QHash<QString, chrono_quick::ColourRole> all;
        for (const RoleGroup& group : roleGroups()) {
            for (const chrono_quick::ColourRole role : group.roles())
                all.insert(roleCodeName(role), role);
        }
        return all;
    }();
    return roles;
}

Roles rolesIn(const QVariant& names)
{
    Roles roles;
    for (const QString& name : names.toStringList()) {
        if (const auto role = rolesByCodeName().constFind(name); role != rolesByCodeName().cend())
            roles.append(*role);
    }
    return roles;
}

ClickedElement ownElement(const QVariantMap& own)
{
    ClickedElement element{own.value(QStringLiteral("name")).toString(), rolesIn(own.value(QStringLiteral("roles"))), rolesIn(own.value(QStringLiteral("part")))};
    if (const QString base = own.value(QStringLiteral("base")).toString(); !base.isEmpty())
        element.base = chrono_quick::baseColourFromKey(base);
    return element;
}

// A picture of a message shows a base colour.
std::optional<BaseColour> messageColourOf(const QQuickItem* item)
{
    static const QHash<QString, BaseColour> colours{{QStringLiteral("message-information"), BaseColour::Information},
                                                    {QStringLiteral("message-question"), BaseColour::Question},
                                                    {QStringLiteral("message-success"), BaseColour::Success},
                                                    {QStringLiteral("message-warning"), BaseColour::Warning},
                                                    {QStringLiteral("message-critical"), BaseColour::Critical}};
    const auto colour = colours.constFind(of(item, "name").toString());
    return colour == colours.cend() ? std::nullopt : std::optional(*colour);
}

// The colours of a program that the item names.
NamedByElement namedBy(const QQuickItem* item)
{
    QVariant names = item->property("applicationColours");
    if (names.metaType() == QMetaType::fromType<QJSValue>())
        names = names.value<QJSValue>().toVariant();
    QStringList list = names.toStringList();
    list.removeAll(QString());
    return {list, item->property("applicationRow").toString(), item->property("applicationColourNow").toString()};
}

// Those of the element clicked: the nearest item that names some. A control or a group in it that names none is an element of its own.
NamedByElement namedIn(const QList<Clicked>& chain)
{
    bool isInAnother = false;
    for (const Clicked& clicked : chain) {
        const QStringList kinds = kindsOf(clicked.item);
        if (const NamedByElement names = namedBy(clicked.item); !names.isEmpty())
            return !isInAnother || std::any_of(kinds.begin(), kinds.end(), isWhole) ? names : NamedByElement();
        isInAnother = isInAnother || !clicked.item->property("sampleElement").toMap().isEmpty()
                      || std::any_of(kinds.begin(), kinds.end(), [&](const QString& kind) { return !kindElement(kind, clicked).roles.isEmpty(); });
    }
    return {};
}

// From the item on top at the place up to the window.
void collect(QQuickItem* item, const QPointF& place, bool isEnabled, QList<Clicked>& chain)
{
    chain.prepend({item, place, isEnabled});
    QList<QQuickItem*> children = item->childItems();
    std::stable_sort(children.begin(), children.end(), [](const QQuickItem* a, const QQuickItem* b) { return a->z() < b->z(); });
    for (auto child = children.crbegin(); child != children.crend(); ++child) {
        if (!(*child)->isVisible() || (*child)->opacity() == 0)
            continue;
        const QPointF inChild = (*child)->mapFromItem(item, place);
        const bool isOn = (*child)->contains(inChild);
        // What stands outside an item is only there when the item cuts nothing off.
        if (!isOn && ((*child)->clip() || (*child)->childItems().isEmpty()))
            continue;
        QList<Clicked> below = chain;
        collect(*child, inChild, isEnabled && (*child)->isEnabled(), below);
        const Clicked& top = below.constFirst();
        // Room without a colour of its own lets what is behind it through.
        const bool shows = !kindsOf(top.item).isEmpty() || top.item->property("sampleElement").isValid() || !namedBy(top.item).isEmpty() || below.size() > chain.size() + 1;
        if (top.item->contains(top.place) && shows) {
            chain = below;
            return;
        }
    }
}

} // namespace

static ClickedElement elementIn(const QList<Clicked>& chain);

ClickedElement elementAt(const QQuickWindow* window, const QPointF& place)
{
    QList<Clicked> chain;
    collect(window->contentItem(), place, true, chain);
    ClickedElement element = elementIn(chain);
    element.application = namedIn(chain);
    return element;
}

ClickedElement elementIn(const QList<Clicked>& chain)
{
    ClickedElement text;
    ClickedElement best;
    for (const Clicked& clicked : chain) {
        if (const QVariantMap own = clicked.item->property("sampleElement").toMap(); !own.isEmpty() && best.roles.isEmpty()) {
            ClickedElement element = ownElement(own);
            if (!clicked.isEnabled)
                useDisabledColours(element.roles);
            return text.roles.isEmpty() || own.value(QStringLiteral("isWhole")).toBool() ? element : text;
        }
        for (const QString& kind : kindsOf(clicked.item)) {
            if (kind == QLatin1String("CIcon") && best.roles.isEmpty()) {
                if (const std::optional<BaseColour> base = messageColourOf(clicked.item))
                    return {QString(), {}, {}, base};
            }
            if (kind == QLatin1String("CText") && text.roles.isEmpty() && best.roles.isEmpty()) {
                const bool isLink = of(clicked.item, "text").toString().contains(QLatin1String("<a "));
                text = {isLink ? QStringLiteral("Link") : QStringLiteral("Text"), {isLink ? TextLink : Text}, {}};
                if (!clicked.isEnabled)
                    text = {QStringLiteral("Disabled text"), {Text, TextDisabled}, {TextDisabled}};
            }
            if (!best.roles.isEmpty() && !isWhole(kind))
                continue;
            const ClickedElement found = kindElement(kind, clicked);
            if (found.roles.isEmpty())
                continue;
            if (isRoom(kind) && found.name != QLatin1String("Group title")) {
                if (best.roles.isEmpty())
                    return text.roles.isEmpty() ? found : text;
                continue;
            }
            best = found;
            break;
        }
    }
    if (!best.roles.isEmpty())
        return best;
    return text.roles.isEmpty() ? ClickedElement{QStringLiteral("Window"), {WindowBackground, Text}, {}} : text;
}
