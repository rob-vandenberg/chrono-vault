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


#include "chrono_quick/look/ui_theme_file.h"

#include "chrono_quick/look/ui_theme_ini.h"
#include "chrono_quick/look/ui_theme_json.h"
#include "chrono_quick/look/ui_theme_xml.h"

#include <QFile>
#include <QRegularExpression>
#include <QSaveFile>
#include <QHash>
#include <QSet>

#include <algorithm>
#include <array>
#include <utility>

// --- Version ------------------------------------------------------------
// ui_theme_file.cpp 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Taken over from the library made with Qt Widgets

namespace chrono_quick {

namespace {

// The key of the one border of tick boxes and radio buttons in a file from before 3.1.46.
constexpr const char* oldIndicatorBorder = "indicator_border";

std::optional<QByteArray> contentOf(const QString& path, QString* problem)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        *problem = QStringLiteral("%1 cannot be read: %2").arg(path, file.errorString());
        return std::nullopt;
    }
    return file.readAll();
}

// The entries of the file's UI theme. The content says what the file is, whatever its name.
std::optional<QList<UiThemeEntry>> entriesIn(const QString& path, QByteArray content, QString* problem)
{
    // Some editors put a mark in front of UTF-8 text.
    if (content.startsWith("\xEF\xBB\xBF"))
        content.remove(0, 3);
    const QByteArray start = content.trimmed().first(qMin<qsizetype>(1, content.trimmed().size()));
    if (start == "{")
        return readUiThemeJson(path, content, problem);
    if (start == "<")
        return readUiThemeXml(path, content, problem);
    return readUiThemeIni(path, content, problem);
}

std::optional<QList<UiThemeEntry>> entriesOf(const QString& path, QString* problem)
{
    const std::optional<QByteArray> content = contentOf(path, problem);
    return content ? entriesIn(path, *content, problem) : std::nullopt;
}

// "#rrggbb", or "#rrggbbaa" with the opacity last (Qt's own order is #aarrggbb).
std::optional<QColor> colourOf(const QString& value)
{
    static const QRegularExpression hex(QStringLiteral("^#[0-9a-fA-F]{6}([0-9a-fA-F]{2})?$"));
    if (!hex.match(value).hasMatch())
        return std::nullopt;
    QColor colour(value.left(7));
    if (value.size() == 9)
        colour.setAlpha(value.mid(7).toInt(nullptr, 16));
    return colour;
}

// The shade of an older file: "raised", "raised +9", "accent -50", "black".
bool isOldShade(const QString& value)
{
    static const QRegularExpression shade(QStringLiteral("^([a-z_]+)( [+-]?[0-9]{1,2})?$"));
    const QRegularExpressionMatch match = shade.match(value);
    return match.hasMatch()
        && (baseColourOfOlderFile(match.captured(1)).has_value() || match.captured(1) == QLatin1String("black"));
}

// The roles a key of the file names: one, or none for a key this version does not know. Before 3.1.44 one role,
// text_in_fields, gave its colour to the text of fields and of lists both; it still does (D-033).
QList<ColourRole> rolesOfKey(const QString& key)
{
    if (key == QLatin1String("text_in_fields"))
        return {ColourRole::FieldText, ColourRole::ListText};
    // Before 3.1.46 every state of a tick box and a radio button had one background, one mark and one border (D-035).
    if (key == QLatin1String("indicator_inside"))
        return {ColourRole::RadioOffBackground, ColourRole::RadioOnBackground, ColourRole::RadioOffDisabledBackground,
                ColourRole::RadioOnDisabledBackground, ColourRole::TickOffBackground, ColourRole::TickOnBackground,
                ColourRole::TickOffDisabledBackground, ColourRole::TickOnDisabledBackground};
    if (key == QLatin1String("indicator_mark"))
        return {ColourRole::RadioOnMark, ColourRole::TickOnMark};
    if (key == QLatin1String(oldIndicatorBorder))
        return {ColourRole::RadioOffBorder, ColourRole::RadioOnBorder, ColourRole::RadioOffDisabledBorder,
                ColourRole::RadioOnDisabledBorder, ColourRole::TickOffBorder, ColourRole::TickOnBorder,
                ColourRole::TickOffDisabledBorder, ColourRole::TickOnDisabledBorder};
    // Before 3.1.49 a pressed button had one colour. A file of a later version names the bottom after it (D-042).
    if (key == QLatin1String("button_pressed"))
        return {ColourRole::ButtonPressed, ColourRole::ButtonPressedBottom};
    return rolesNamed(key);
}

// The names of the base colours that are new in 4.0.51.
bool isNewIn4(const QString& name)
{
    static const QSet<QString> names{
        QStringLiteral("subdued"),
        QStringLiteral("neutral"),
        QStringLiteral("present"),
        QStringLiteral("featured"),
        QStringLiteral("prominent"),
        QStringLiteral("highlight"),
        QStringLiteral("emphasized"),
        QStringLiteral("gradient_pressed_top"),
        QStringLiteral("gradient_pressed_bottom"),
        QStringLiteral("gradient_disabled_top"),
        QStringLiteral("gradient_disabled_bottom"),
    };
    return names.contains(name);
}

// A file from before 4.0.51 keeps its look (D-044). It has the shades Secluded, Background and Neutral under older names;
// what followed Raised or Accent follows a base colour of its own now, which gets that colour.
void completeOlderBases(const QSet<BaseColour>& named, ColourTable& table)
{
    const std::pair<BaseColour, BaseColour> sources[] = {
        {BaseColour::Featured, BaseColour::Neutral},
        {BaseColour::Highlight, BaseColour::Neutral},
        {BaseColour::GradientPressedTop, BaseColour::Accent},
        {BaseColour::GradientPressedBottom, BaseColour::Accent},
    };
    for (const auto& [base, source] : sources) {
        if (!named.contains(base))
            table.setBase(base, table.base(source));
    }
}

// The roles that follow another colour than before get the one they followed as their own, except those the file
// names itself. A disabled button followed the button, its own colours too.
void completeOlderRoles(const QSet<ColourRole>& named, ColourTable& table)
{
    const std::pair<ColourRole, BaseColour> followed[] = {
        {ColourRole::PreviewBackground, BaseColour::GradientBottom},
        {ColourRole::WindowSeparator, BaseColour::Line},
        {ColourRole::FieldBackground, BaseColour::Neutral},
        {ColourRole::SliderHandle, BaseColour::GradientTop},
        {ColourRole::FrameLight, BaseColour::GradientTop},
    };
    for (const auto& [role, base] : followed) {
        if (!named.contains(role) && table.colour(role) != table.base(base))
            table.setColour(role, table.base(base));
    }
    table.setBase(BaseColour::GradientDisabledTop, table.colour(ColourRole::ButtonTop));
    table.setBase(BaseColour::GradientDisabledBottom, table.colour(ColourRole::ButtonBottom));
}

// The role a role followed in a file from before 4.0.52, which has no links: its colour was that of the other role, an
// own colour of that one too (D-045).
std::optional<ColourRole> roleFollowedBefore(ColourRole role)
{
    switch (role) {
    case ColourRole::GroupTitle: return ColourRole::Text;
    case ColourRole::GroupBackground: return ColourRole::WindowBackground;
    case ColourRole::ButtonTextDisabled: return ColourRole::TextDisabled;
    case ColourRole::MenuBarTextDisabled: return ColourRole::TextDisabled;
    case ColourRole::MenuTextDisabled: return ColourRole::TextDisabled;
    case ColourRole::SliderTickAlternate: return ColourRole::SliderTick;
    case ColourRole::SliderGrooveDisabled: return ColourRole::SliderGroove;
    case ColourRole::SliderFillDisabled: return ColourRole::SliderGrooveDisabled;
    case ColourRole::SliderHandleDisabled: return ColourRole::SliderHandle;
    case ColourRole::SliderHandleBorderDisabled: return ColourRole::SliderHandleBorder;
    case ColourRole::SliderTickDisabled: return ColourRole::SliderTick;
    case ColourRole::SliderTickAlternateDisabled: return ColourRole::SliderTickDisabled;
    default: return std::nullopt;
    }
}

// In a file without links, a role that showed the own colour of the role it followed gets that colour as its own.
void completeRolesThatFollowedRoles(ColourTable& table)
{
    for (int i = 0; i < colourRoleCount; ++i) {
        const auto role = static_cast<ColourRole>(i);
        std::optional<ColourRole> source = role;
        while (source && !table.ownColour(*source).isValid())
            source = roleFollowedBefore(*source);
        if (source && *source != role)
            table.setColour(role, table.ownColour(*source));
    }
}

// The roles whose top and bottom are one gradient, and so follow the top and the bottom of one and the same.
const std::pair<ColourRole, ColourRole> gradientRoles[] = {
    {ColourRole::ButtonTop, ColourRole::ButtonBottom},
    {ColourRole::ButtonPressed, ColourRole::ButtonPressedBottom},
    {ColourRole::ButtonDisabledTop, ColourRole::ButtonDisabledBottom},
    {ColourRole::HeaderTop, ColourRole::HeaderBottom},
    {ColourRole::HeaderAlternateTop, ColourRole::HeaderAlternateBottom},
};

bool areOneGradient(BaseColour top, BaseColour bottom)
{
    return (top == BaseColour::GradientTop && bottom == BaseColour::GradientBottom)
        || (top == BaseColour::GradientPressedTop && bottom == BaseColour::GradientPressedBottom)
        || (top == BaseColour::GradientDisabledTop && bottom == BaseColour::GradientDisabledBottom);
}

// A shade of an older file that is gone: whether the file names it, the colour it had, and the roles that followed it.
struct GoneShade {
    QString name;
    bool isNamed = false;
    QColor colour;
    QSet<ColourRole> followers;
};

// The shades that are gone, with the roles whose standard link they were. Before 4.0.69 the selected fill followed Emphasized (D-062),
// after it Prominent, which is gone since 4.0.71 (D-064). Without a colour in the file each was as Featured in the built-in themes.
std::array<GoneShade, 2> goneShades(bool isFrom4068, const QColor& featured)
{
    const QSet<ColourRole> selected{ColourRole::SelectedFill};
    const QSet<ColourRole> group{ColourRole::GroupRowBackground};
    return {GoneShade{QLatin1String(emphasizedName), false, featured, isFrom4068 ? selected : QSet<ColourRole>()},
            GoneShade{QLatin1String(prominentName), false, featured, isFrom4068 ? group : group + selected}};
}

// Such a file keeps its look: what followed a shade that is gone gets that colour as its own. A file that names none and shows no
// difference is left alone.
void completeGoneShades(const std::array<GoneShade, 2>& shades, ColourTable& table)
{
    const QColor featured = table.base(BaseColour::Featured);
    for (const GoneShade& shade : shades) {
        for (const ColourRole role : shade.followers) {
            if (!table.ownColour(role).isValid() && (shade.isNamed || shade.colour != featured))
                table.setColour(role, shade.colour);
        }
    }
}

// The standard link of a file from before 4.0.69.
BaseColour olderBaseOf(ColourRole role)
{
    return baseOf(role) == BaseColour::Subdued ? BaseColour::Secluded : baseOf(role);
}

// Whether the entries are those of a file from before 4.0.69.
bool haveOlderShades(const QList<UiThemeEntry>& entries)
{
    QStringList names;
    for (const UiThemeEntry& entry : entries) {
        if (entry.key.startsWith(QLatin1String("base.")))
            names.append(entry.key.mid(5));
        else if (entry.key.startsWith(QLatin1String("follow.")))
            names.append(entry.value);
    }
    return hasOlderShades(names);
}

// Puts the entries on the table. False, with the reason in words, at a wrong value.
bool applyEntries(const QString& path, const QList<UiThemeEntry>& entries, ColourTable& table, QString* problem)
{
    const auto wrong = [&](const UiThemeEntry& entry) {
        const QString place = entry.line > 0 ? QStringLiteral("%1, line %2").arg(path).arg(entry.line) : path;
        *problem = QStringLiteral("%1: \"%2 = %3\" is not a UI theme value.").arg(place, entry.key, entry.value);
        return false;
    };
    const bool hasOlder = haveOlderShades(entries);
    std::array<GoneShade, 2> gone = goneShades(hasOlder, table.base(BaseColour::Featured));
    const auto goneNamed = [&gone, hasOlder](const QString& name) -> GoneShade* {
        for (GoneShade& shade : gone) {
            if (shade.name == name && (hasOlder || name != QLatin1String(emphasizedName)))
                return &shade;
        }
        return nullptr;
    };
    const auto baseNamed = [hasOlder](const QString& name) { return hasOlder ? baseColourOfOlderFile(name) : baseColourFromKey(name); };
    // The file says which roles have an own colour: none but the ones it names. A link it leaves out is the standard one.
    for (int i = 0; i < colourRoleCount; ++i) {
        const auto role = static_cast<ColourRole>(i);
        table.setColour(role, QColor());
        table.setFollowed(role, hasOlder ? olderBaseOf(role) : baseOf(role));
    }
    // A file from before 4.0.52 has no links at all.
    bool hasLinks = false;
    QHash<ColourRole, UiThemeEntry> links;
    // An older file names one colour for a pressed button; the bottom's own entry wins, wherever it stands (D-042).
    const bool hasPressedBottom = std::any_of(entries.begin(), entries.end(), [](const UiThemeEntry& entry) {
        return entry.key == QLatin1String("own.button_pressed_bottom");
    });
    // An older file's role colours, set once every base colour is read, where they differ from their base.
    QList<std::pair<ColourRole, QColor>> roleColours;
    QSet<BaseColour> namedBases;
    QSet<ColourRole> namedRoles;
    // A file from before 4.0.51 names none of the base colours that are new in it.
    bool isOlder = hasOlder;
    // A file from before 4.0.62 names no Icon button (D-054).
    bool hasIconButton = false;
    for (const UiThemeEntry& entry : entries) {
        // A colour is "kind.name"; program, version and theme have no dot.
        const qsizetype dot = entry.key.indexOf(QLatin1Char('.'));
        const QString kind = dot < 0 ? QString() : entry.key.left(dot);
        const QString name = dot < 0 ? QString() : entry.key.mid(dot + 1);
        hasIconButton = hasIconButton || isIconButtonName(name);
        if (kind == QLatin1String("base")) {
            const std::optional<BaseColour> base = baseNamed(name);
            const std::optional<QColor> colour = colourOf(entry.value);
            if (!colour)
                return wrong(entry);
            if (base) {
                table.setBase(*base, *colour);
                namedBases.insert(*base);
                isOlder = isOlder && !isNewIn4(name);
            } else if (GoneShade* shade = goneNamed(name)) {
                shade->colour = *colour;
                shade->isNamed = true;
                isOlder = false;
            }
        } else if (kind == QLatin1String("role")) {
            // An older file: a plain colour, or a shade of a base colour, which is left alone.
            const std::optional<QColor> colour = colourOf(entry.value);
            if (!colour && !isOldShade(entry.value))
                return wrong(entry);
            if (colour) {
                for (const ColourRole role : rolesOfKey(name)) {
                    roleColours.append({role, *colour});
                    namedRoles.insert(role);
                }
            }
        } else if (kind == QLatin1String("own")) {
            const std::optional<QColor> colour = colourOf(entry.value);
            if (!colour)
                return wrong(entry);
            for (const ColourRole role : rolesOfKey(name)) {
                namedRoles.insert(role);
                // Every older file saved from a built-in theme names the border, also when nobody chose it: it becomes
                // an own colour only where it differs from Line, strong, like an older file's role colours.
                if (name == QLatin1String(oldIndicatorBorder))
                    roleColours.append({role, *colour});
                else if (role != ColourRole::ButtonPressedBottom || name != QLatin1String("button_pressed") || !hasPressedBottom)
                    table.setColour(role, *colour);
            }
        } else if (kind == QLatin1String("follow")) {
            hasLinks = true;
            GoneShade* const goneShade = goneNamed(entry.value);
            const std::optional<BaseColour> base = goneShade != nullptr ? BaseColour::Featured : baseNamed(entry.value);
            if (!base)
                return wrong(entry);
            for (const ColourRole role : rolesNamed(name)) {
                if (!canFollow(role, *base))
                    return wrong(entry);
                table.setFollowed(role, *base);
                links.insert(role, entry);
                for (GoneShade& shade : gone)
                    shade.followers.remove(role);
                if (goneShade != nullptr) {
                    goneShade->followers.insert(role);
                    goneShade->isNamed = true;
                }
            }
        } else if (kind == QLatin1String("applications") || kind == QLatin1String("group")) {
            const qsizetype slash = name.indexOf(QLatin1Char('/'));
            const std::optional<BaseColour> followed = baseColourFromKey(entry.value);
            const std::optional<QColor> colour = colourOf(entry.value);
            if (slash <= 0 || (!followed && !colour))
                return wrong(entry);
            table.setColour(name.left(slash), name.mid(slash + 1), {followed, followed ? QColor() : *colour});
        } else if (entry.key == QLatin1String("theme")) {
            if (entry.value != QLatin1String("dark") && entry.value != QLatin1String("light"))
                return wrong(entry);
        }
    }
    for (const auto& [top, bottom] : gradientRoles) {
        // Standard links are one gradient, so where the two differ the file names at least one of them.
        if (!areOneGradient(table.followed(top), table.followed(bottom)))
            return wrong(links.contains(bottom) ? links.value(bottom) : links.value(top));
    }
    if (isOlder) {
        completeOlderBases(namedBases, table);
        for (GoneShade& shade : gone)
            shade.colour = table.base(BaseColour::Featured);
    }
    for (const auto& [role, colour] : roleColours) {
        if (!table.ownColour(role).isValid() && colour != table.base(table.followed(role)))
            table.setColour(role, colour);
    }
    if (isOlder && !hasLinks)
        completeOlderRoles(namedRoles, table);
    if (!hasLinks)
        completeRolesThatFollowedRoles(table);
    if (hasOlder)
        table.setBase(BaseColour::Subdued, subduedOfOlderFile(table));
    if (hasOlder || std::any_of(gone.begin(), gone.end(), [](const GoneShade& shade) { return shade.isNamed; }))
        completeGoneShades(gone, table);
    if (!hasIconButton) {
        for (const ColourRole role : rolesThatShowedTheWindow) {
            table.setFollowed(role, table.followed(ColourRole::WindowBackground));
            table.setColour(role, table.ownColour(ColourRole::WindowBackground));
        }
    }
    return true;
}

} // namespace

QList<ColourRole> rolesNamed(const QString& name)
{
    // The circle under the mouse had no border; now its border has a colour too. The circle's border was that of a button
    // switched on.
    if (name == QLatin1String("circle_background"))
        return {ColourRole::IconButtonHoverBackground, ColourRole::IconButtonHoverBorder};
    if (name == QLatin1String("circle_border"))
        return {ColourRole::IconButtonActiveBorder};
    if (const std::optional<ColourRole> role = colourRoleFromKey(name))
        return {*role};
    return {};
}

bool hasOlderShades(const QStringList& names)
{
    return !names.contains(baseColourKey(BaseColour::Secluded));
}

std::optional<BaseColour> baseColourOfOlderFile(const QString& name)
{
    static const QHash<QString, BaseColour> shades{
        {QStringLiteral("subdued"), BaseColour::Secluded},
        {QStringLiteral("neutral"), BaseColour::Background},
        {QStringLiteral("present"), BaseColour::Neutral},
        // From before 4.0.51.
        {QStringLiteral("surface"), BaseColour::Secluded},
        {QStringLiteral("background"), BaseColour::Background},
        {QStringLiteral("raised"), BaseColour::Neutral},
    };
    if (const auto shade = shades.constFind(name); shade != shades.constEnd())
        return *shade;
    return baseColourFromKey(name);
}

QColor subduedOfOlderFile(const ColourTable& table)
{
    const QColor one = table.base(BaseColour::Secluded);
    const QColor other = table.base(BaseColour::Background);
    const auto middle = [](int first, int second) { return (first + second + 1) / 2; };
    return {middle(one.red(), other.red()), middle(one.green(), other.green()), middle(one.blue(), other.blue()), middle(one.alpha(), other.alpha())};
}

bool isIconButtonName(const QString& name)
{
    return name.startsWith(QLatin1String("icon_button_"));
}

QString uiThemeColourText(const QColor& colour)
{
    const QString rgb = colour.name(QColor::HexRgb);
    return colour.alpha() == 255 ? rgb : rgb + QStringLiteral("%1").arg(colour.alpha(), 2, 16, QLatin1Char('0'));
}

namespace {

// The built-in themes of 4.0.71, which every UI theme file is read onto; they never change (D-066).
const ColourTable& startOfFiles(bool dark)
{
    const auto read = [](bool isDark) {
        const QString path = isDark ? QStringLiteral(":/chrono_quick/ui-themes/ui-theme-dark-4.0.71.json")
                                    : QStringLiteral(":/chrono_quick/ui-themes/ui-theme-light-4.0.71.json");
        ColourTable table(isDark);
        QString problem;
        if (!readUiTheme(path, table, &problem))
            qFatal("The UI theme %s cannot be read: %s", qPrintable(path), qPrintable(problem));
        return table;
    };
    static const ColourTable darkStart = read(true);
    static const ColourTable lightStart = read(false);
    return dark ? darkStart : lightStart;
}

} // namespace

bool readUiTheme(const QString& path, ColourTable& table, QString* problem)
{
    const std::optional<QList<UiThemeEntry>> entries = entriesOf(path, problem);
    return entries && applyEntries(path, *entries, table, problem);
}

std::optional<ColourTable> loadUiTheme(const QString& path, QString* problem)
{
    const std::optional<QByteArray> content = contentOf(path, problem);
    return content ? uiThemeIn(*content, path, problem) : std::nullopt;
}

std::optional<ColourTable> uiThemeIn(const QByteArray& content, const QString& path, QString* problem)
{
    const std::optional<QList<UiThemeEntry>> entries = entriesIn(path, content, problem);
    if (!entries)
        return std::nullopt;
    std::optional<bool> dark;
    for (const UiThemeEntry& entry : *entries) {
        if (entry.key == QLatin1String("theme"))
            dark = entry.value == QLatin1String("dark");
    }
    if (!dark) {
        *problem = QStringLiteral("%1 does not say whether its UI theme is dark or light (theme = dark or light).").arg(path);
        return std::nullopt;
    }
    ColourTable table = startOfFiles(*dark);
    if (!applyEntries(path, *entries, table, problem))
        return std::nullopt;
    return table;
}

namespace {

struct StandardApplicationColours {
    QHash<QString, ApplicationColour> dark;
    QHash<QString, ApplicationColour> light;
    QHash<QString, ApplicationColour> highContrastDark;
    QHash<QString, ApplicationColour> highContrastLight;
};

StandardApplicationColours& standardColours()
{
    static StandardApplicationColours colours;
    return colours;
}

} // namespace

void useApplicationColours(const QString& darkPath, const QString& lightPath, const QString& highContrastDarkPath, const QString& highContrastLightPath)
{
    const auto read = [](const QString& path, bool isDark) {
        QString problem;
        const std::optional<ColourTable> theme = loadUiTheme(path, &problem);
        if (!theme)
            qFatal("The colours of the application cannot be read: %s", qPrintable(problem));
        if (theme->isDark() != isDark)
            qFatal("%s is not a %s UI theme.", qPrintable(path), isDark ? "dark" : "light");
        return theme->applicationColours();
    };
    const QHash<QString, ApplicationColour> dark = read(darkPath, true);
    const QHash<QString, ApplicationColour> light = read(lightPath, false);
    const QHash<QString, ApplicationColour> highContrastDark = highContrastDarkPath.isEmpty() ? dark : read(highContrastDarkPath, true);
    const QHash<QString, ApplicationColour> highContrastLight = highContrastLightPath.isEmpty() ? light : read(highContrastLightPath, false);
    const auto names = [](const QHash<QString, ApplicationColour>& colours) { return QSet<QString>(colours.keyBegin(), colours.keyEnd()); };
    if (names(dark) != names(light))
        qFatal("%s and %s name different colours.", qPrintable(darkPath), qPrintable(lightPath));
    for (const auto& [path, colours] : {std::pair(highContrastDarkPath, &highContrastDark), std::pair(highContrastLightPath, &highContrastLight)}) {
        if (names(dark) != names(*colours))
            qFatal("%s and %s name different colours.", qPrintable(darkPath), qPrintable(path));
    }
    standardColours().dark.insert(dark);
    standardColours().light.insert(light);
    standardColours().highContrastDark.insert(highContrastDark);
    standardColours().highContrastLight.insert(highContrastLight);
}

const QHash<QString, ApplicationColour>& standardApplicationColours(bool dark)
{
    return dark ? standardColours().dark : standardColours().light;
}

const QHash<QString, ApplicationColour>& highContrastApplicationColours(bool dark)
{
    return dark ? standardColours().highContrastDark : standardColours().highContrastLight;
}

bool saveUiTheme(const QString& path, const ColourTable& table, const QString& program, const QString& version,
                 QString* problem, const QJsonObject& added)
{
    // The file's other sections stay as they are; the UI theme takes the place of the old one.
    QByteArray existing;
    if (QFile::exists(path)) {
        const std::optional<QByteArray> content = contentOf(path, problem);
        if (!content)
            return false;
        existing = *content;
    }
    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly) || file.write(uiThemeJson(existing, table, program, version, added)) < 0 || !file.commit()) {
        *problem = QStringLiteral("%1 cannot be written: %2").arg(path, file.errorString());
        return false;
    }
    return true;
}

} // namespace chrono_quick
