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

#include "application_theme.h"

#include "hsv_table_file.h"
#include "chrono_quick/look/application_colour_places.h"
#include "chrono_quick/look/ui_theme_file.h"

#include <QDir>
#include <QFile>
#include <QSaveFile>

#include <algorithm>
#include <utility>

// --- Version ------------------------------------------------------------
// application_theme.cpp 0.0.18

// --- Version history ----------------------------------------------------
// v0.0.18: The colours in the order of the file; where they stand in it is found by the library
// v0.0.3: Taken over from the editor made with Qt Widgets

using chrono_quick::ApplicationColour;
using chrono_quick::ApplicationColourPlace;
using chrono_quick::ColourTable;

namespace {

// {application, name}
std::pair<QString, QString> partsOf(const QString& key)
{
    const qsizetype slash = key.indexOf(QLatin1Char('/'));
    return {key.left(slash), key.mid(slash + 1)};
}

QString inWords(QString name)
{
    name.replace(QLatin1Char('_'), QLatin1Char(' ')).replace(QLatin1Char('-'), QLatin1Char(' '));
    return name.simplified();
}

} // namespace

QString applicationThemeFolder(const QString& applicationFolder)
{
    return QDir(applicationFolder).absoluteFilePath(QStringLiteral("src/ui-themes"));
}

QString applicationThemeFile(const QString& applicationFolder, bool dark)
{
    return applicationThemeFolder(applicationFolder) + (dark ? QStringLiteral("/ui-theme-dark.json") : QStringLiteral("/ui-theme-light.json"));
}

std::optional<EditedTheme> loadApplicationTheme(const QString& path, bool dark, QString* problem)
{
    const std::optional<ColourTable> file = chrono_quick::loadUiTheme(path, problem);
    if (!file)
        return {};
    if (file->isDark() != dark) {
        *problem = dark ? QStringLiteral("%1 is a light UI theme, not a dark one.").arg(path) : QStringLiteral("%1 is a dark UI theme, not a light one.").arg(path);
        return {};
    }
    EditedTheme theme = builtInTheme(dark);
    for (const QString& key : file->applicationColourNames()) {
        const auto [application, name] = partsOf(key);
        theme.takeApplicationColour(application, name, file->applicationColours().value(key));
    }
    return theme;
}

bool saveApplicationColours(const QString& path, const EditedTheme& theme, const QStringList& applications, QString* problem)
{
    // The file as it is now: something else in it may have changed since it was loaded.
    const std::optional<ColourTable> now = chrono_quick::loadUiTheme(path, problem);
    if (!now)
        return false;
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        *problem = QStringLiteral("%1 cannot be read: %2").arg(path, file.errorString());
        return false;
    }
    QByteArray text = file.readAll();
    file.close();
    const QList<ApplicationColourPlace> places = chrono_quick::applicationColourPlaces(text);
    QList<std::pair<ApplicationColourPlace, QByteArray>> changes;
    for (const QString& key : theme.applicationColourNames()) {
        const ApplicationColour colour = theme.applicationColours().value(key);
        // Colours of an application whose files these are not are only shown.
        if (!applications.contains(partsOf(key).first) || (now->applicationColours().contains(key) && now->applicationColours().value(key) == colour))
            continue;
        const auto place = std::find_if(places.begin(), places.end(), [&key](const ApplicationColourPlace& one) { return one.key == key; });
        if (place == places.end()) {
            *problem = QStringLiteral("%1 no longer has the colour \"%2\".").arg(path, key);
            return false;
        }
        const QString value = colour.followed ? QString(chrono_quick::baseColourKey(*colour.followed)) : chrono_quick::uiThemeColourText(colour.own);
        changes.append({*place, '"' + value.toUtf8() + '"'});
    }
    if (changes.isEmpty())
        return true;
    // From the last on, so that the places before it stay right.
    std::sort(changes.begin(), changes.end(), [](const auto& one, const auto& other) { return one.first.from > other.first.from; });
    for (const auto& [place, value] : std::as_const(changes))
        text.replace(place.from, place.to - place.from, value);
    QSaveFile saved(path);
    if (!saved.open(QIODevice::WriteOnly) || saved.write(text) != text.size() || !saved.commit()) {
        *problem = QStringLiteral("%1 cannot be written: %2").arg(path, saved.errorString());
        return false;
    }
    return true;
}

QStringList applicationsIn(const EditedTheme& theme)
{
    QStringList applications;
    for (const QString& key : theme.applicationColourNames())
        applications.append(partsOf(key).first);
    applications.removeDuplicates();
    return applications;
}

QStringList coloursOfApplication(const EditedTheme& theme, const QString& application)
{
    QStringList names;
    for (const QString& key : theme.applicationColourNames()) {
        if (const auto [of, name] = partsOf(key); of == application)
            names.append(name);
    }
    return names;
}

QString applicationInWords(const QString& application)
{
    QStringList words = inWords(application).split(QLatin1Char(' '));
    for (QString& word : words)
        word = word.left(1).toUpper() + word.mid(1);
    return words.join(QLatin1Char(' '));
}

QString applicationColourInWords(const QString& name)
{
    const QString words = inWords(name);
    return words.left(1).toUpper() + words.mid(1);
}
