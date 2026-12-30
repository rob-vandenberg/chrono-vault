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

#include "hsv_table_file.h"

#include "edited_theme.h"
#include "chrono_quick/look/ui_theme_file.h"

#include <QFile>
#include <QHash>
#include <QJsonDocument>

#include <algorithm>
#include <cstdlib>

// --- Version ------------------------------------------------------------
// hsv_table_file.cpp 0.0.18

// --- Version history ----------------------------------------------------
// v0.0.18: The numbers of the colours of applications
// v0.0.3: Taken over from the editor made with Qt Widgets

using chrono_quick::BaseColour;
using chrono_quick::ColourRole;

namespace {

const QLatin1String hsvPart("hsv");
const QLatin1String spaceField("color-space");

// The file's "ui-theme"; empty for a file that is no JSON or cannot be read.
QJsonObject themeIn(const QString& path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly))
        return {};
    QByteArray content = file.readAll();
    // Some editors put a mark in front of UTF-8 text.
    if (content.startsWith("\xEF\xBB\xBF"))
        content.remove(0, 3);
    return QJsonDocument::fromJson(content).object().value(QLatin1String(chrono_quick::uiThemeSection)).toObject();
}

// Whether the numbers give the colour; saved with one decimal they can be one step off.
bool isAlmost(const QColor& one, const QColor& other)
{
    return std::abs(one.red() - other.red()) <= 1 && std::abs(one.green() - other.green()) <= 1 && std::abs(one.blue() - other.blue()) <= 1
           && one.alpha() == other.alpha();
}

} // namespace

ThemeFileSpaces spacesOf(const QString& path)
{
    const QJsonObject theme = themeIn(path);
    ThemeFileSpaces spaces;
    spaces.hasHsvTable = theme.value(hsvPart).isObject();
    const QString savedIn = theme.value(spaceField).toString();
    if (savedIn == QLatin1String("hsv"))
        spaces.savedIn = ColourSpace::Hsv;
    else if (savedIn == QLatin1String("rgb"))
        spaces.savedIn = ColourSpace::Rgb;
    return spaces;
}

bool readHsvTable(const QString& path, ColourSpace chosen, EditedTheme& theme, QString* problem)
{
    const QJsonObject file = themeIn(path);
    const QJsonValue part = file.value(hsvPart);
    if (!part.isObject())
        return true;
    const QJsonObject bases = part.toObject().value(QLatin1String("base")).toObject();
    const QJsonObject own = part.toObject().value(QLatin1String("own")).toObject();
    const bool isChosen = chosen == ColourSpace::Hsv;
    const auto wrong = [&](const char* kind, const QString& name, const QJsonValue& value) {
        *problem = QStringLiteral("%1: \"hsv.%2.%3 = %4\" is not a UI theme value.")
                       .arg(path, QLatin1String(kind), name, value.toVariant().toString());
        return false;
    };
    // The shades of a file from before 4.0.69 had other names (D-062).
    const QJsonObject follow = file.value(QLatin1String("follow")).toObject();
    QStringList names = file.value(QLatin1String("base")).toObject().keys();
    for (const QJsonValue& link : follow)
        names.append(link.toString());
    const bool isOlder = chrono_quick::hasOlderShades(names);
    // Emphasized and Prominent are gone: their numbers are those of the own colour now of what followed them (D-062, D-064).
    struct GoneShade {
        QString name;
        std::optional<HsvColour> numbers;
        QList<ColourRole> followers;
    };
    GoneShade emphasized{QLatin1String(chrono_quick::emphasizedName), std::nullopt, {}};
    GoneShade prominent{QLatin1String(chrono_quick::prominentName), std::nullopt, {}};
    const bool hasProminent = isOlder || names.contains(prominent.name);
    const auto standardShade = [&](ColourRole role) -> GoneShade* {
        if (role == ColourRole::SelectedFill && isOlder)
            return &emphasized;
        const bool isOfProminent = role == ColourRole::SelectedFill || role == ColourRole::GroupRowBackground;
        return isOfProminent && hasProminent ? &prominent : nullptr;
    };
    const auto goneNamed = [&](const QString& name) -> GoneShade* {
        if (name == prominent.name)
            return &prominent;
        return isOlder && name == emphasized.name ? &emphasized : nullptr;
    };
    for (int i = 0; i < chrono_quick::colourRoleCount; ++i) {
        const auto role = static_cast<ColourRole>(i);
        const QString name = chrono_quick::colourRoleKey(role);
        GoneShade* const shade = follow.contains(name) ? goneNamed(follow.value(name).toString()) : standardShade(role);
        if (shade != nullptr && theme.ownColour(role).isValid() && !own.contains(name))
            shade->followers.append(role);
    }
    for (auto entry = bases.begin(); entry != bases.end(); ++entry) {
        GoneShade* const goneShade = goneNamed(entry.key());
        const std::optional<BaseColour> base = isOlder ? chrono_quick::baseColourOfOlderFile(entry.key()) : chrono_quick::baseColourFromKey(entry.key());
        if (!base && goneShade == nullptr)
            continue;
        const std::optional<HsvColour> colour = HsvColour::fromText(entry.value().toString());
        if (!colour && isChosen)
            return wrong("base", entry.key(), entry.value());
        if (goneShade != nullptr) {
            goneShade->numbers = colour;
            continue;
        }
        if (colour && (isChosen || colour->colour() == theme.base(*base)))
            theme.setBase(*base, *colour);
    }
    if (isChosen && isOlder)
        theme.setBase(BaseColour::Subdued, HsvColour::of(chrono_quick::subduedOfOlderFile(theme)));
    // Without its numbers: those of the colour it has.
    QHash<ColourRole, HsvColour> numbersOf;
    for (const GoneShade* shade : {&emphasized, &prominent}) {
        for (const ColourRole role : shade->followers) {
            const bool hasNumbers = shade->numbers && (isChosen || shade->numbers->colour() == theme.ownColour(role));
            numbersOf.insert(role, hasNumbers ? *shade->numbers : theme.roleHsv(role));
        }
    }
    if (isChosen) {
        for (int i = 0; i < chrono_quick::colourRoleCount; ++i)
            theme.clearColour(static_cast<ColourRole>(i));
    }
    for (auto role = numbersOf.begin(); role != numbersOf.end(); ++role)
        theme.setColour(role.key(), role.value());
    for (auto entry = own.begin(); entry != own.end(); ++entry) {
        const QList<ColourRole> roles = chrono_quick::rolesNamed(entry.key());
        if (roles.isEmpty())
            continue;
        const std::optional<HsvColour> colour = HsvColour::fromText(entry.value().toString());
        if (!colour && isChosen)
            return wrong("own", entry.key(), entry.value());
        for (const ColourRole role : roles) {
            if (colour && (isChosen || colour->colour() == theme.ownColour(role)))
                theme.setColour(role, *colour);
        }
    }
    const QJsonObject applications = part.toObject().value(QLatin1String("applications")).toObject();
    for (const QString& key : QStringList(theme.applicationColourNames())) {
        const QString application = key.section(QLatin1Char('/'), 0, 0);
        const QString name = key.section(QLatin1Char('/'), 1);
        const QJsonValue numbers = applications.value(application).toObject().value(name);
        const chrono_quick::ApplicationColour now = theme.applicationColours().value(key);
        if (numbers.isUndefined() || now.followed)
            continue;
        const std::optional<HsvColour> colour = HsvColour::fromText(numbers.toString());
        if (!colour && isChosen)
            return wrong("applications", key, numbers);
        if (colour && (isChosen ? isAlmost(colour->colour(), now.own) : colour->colour() == now.own))
            theme.setApplicationColour(application, name, *colour);
    }
    // A file from before 4.0.62 names no Icon button in its links, of which it names every one (D-054).
    const QStringList links = follow.keys();
    if (std::none_of(links.begin(), links.end(), chrono_quick::isIconButtonName) && theme.ownColour(ColourRole::WindowBackground).isValid()) {
        for (const ColourRole role : chrono_quick::rolesThatShowedTheWindow)
            theme.setColour(role, theme.roleHsv(ColourRole::WindowBackground));
    }
    return true;
}

EditedTheme builtInTheme(bool dark)
{
    EditedTheme theme(dark ? chrono_quick::ColourTable::dark() : chrono_quick::ColourTable::light());
    // With RGB chosen the colours stay those of the RGB table, and a number that does not fit its colour is left out.
    QString problem;
    readHsvTable(dark ? QStringLiteral(":/chrono_quick/ui-themes/ui-theme-dark.json") : QStringLiteral(":/chrono_quick/ui-themes/ui-theme-light.json"), ColourSpace::Rgb,
                 theme, &problem);
    return theme;
}

QJsonObject hsvParts(const EditedTheme& theme, ColourSpace savedIn)
{
    QJsonObject bases;
    for (int i = 0; i < chrono_quick::baseColourCount; ++i) {
        const auto base = static_cast<BaseColour>(i);
        bases.insert(chrono_quick::baseColourKey(base), theme.baseHsv(base).text());
    }
    QJsonObject own;
    for (int i = 0; i < chrono_quick::colourRoleCount; ++i) {
        const auto role = static_cast<ColourRole>(i);
        if (theme.ownColour(role).isValid())
            own.insert(chrono_quick::colourRoleKey(role), theme.roleHsv(role).text());
    }
    QJsonObject numbers{{QStringLiteral("base"), bases}, {QStringLiteral("own"), own}};
    QJsonObject applications;
    for (const QString& key : theme.applicationColourNames()) {
        if (theme.applicationColours().value(key).followed)
            continue;
        const QString application = key.section(QLatin1Char('/'), 0, 0);
        const QString name = key.section(QLatin1Char('/'), 1);
        QJsonObject ofApplication = applications.value(application).toObject();
        ofApplication.insert(name, theme.applicationHsv(application, name).text());
        applications.insert(application, ofApplication);
    }
    if (!applications.isEmpty())
        numbers.insert(QStringLiteral("applications"), applications);
    return {{spaceField, savedIn == ColourSpace::Hsv ? QStringLiteral("hsv") : QStringLiteral("rgb")}, {hsvPart, numbers}};
}
