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


#include "chrono_quick/look/ui_theme_json.h"

#include "chrono_quick/look/application_colour_places.h"
#include "chrono_quick/look/colour_table.h"
#include "chrono_quick/look/ui_theme_file.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QUuid>

#include <algorithm>

// --- Version ------------------------------------------------------------
// ui_theme_json.cpp 0.0.19

// --- Version history ----------------------------------------------------
// v0.0.19: The rows of an application stay in a file that is saved over
// v0.0.18: The colours of applications keep the order of the file, at reading and at writing
// v0.0.2: Taken over from the library made with Qt Widgets

namespace chrono_quick {

namespace {

// The text of a value; one that is no text keeps a form a person recognises, and is refused as a colour.
QString textOf(const QJsonValue& value)
{
    if (value.isObject())
        return QStringLiteral("{...}");
    if (value.isArray())
        return QStringLiteral("[...]");
    return value.isNull() ? QStringLiteral("null") : value.toVariant().toString();
}

// The colours of applications in the order in which they stand in the file. The name of an entry is that of its part, a dot, and its key.
void putInOrderOfTheFile(QList<UiThemeEntry>& entries, const QByteArray& content)
{
    if (entries.size() < 2)
        return;
    QHash<QString, qsizetype> turns;
    for (const ApplicationColourPlace& place : applicationColourPlaces(content))
        turns.insert(place.key, turns.size());
    const auto turnOf = [&turns](const UiThemeEntry& entry) { return turns.value(entry.key.section(QLatin1Char('.'), 1), turns.size()); };
    std::stable_sort(entries.begin(), entries.end(), [&](const UiThemeEntry& one, const UiThemeEntry& other) { return turnOf(one) < turnOf(other); });
}

// A text as JSON writes it, with its quotes.
QByteArray quoted(const QString& text)
{
    const QByteArray list = QJsonDocument(QJsonArray{text}).toJson(QJsonDocument::Compact);
    return list.sliced(1, list.size() - 2);
}

// The part "applications" as it stands in the file, in the order of the table: a QJsonObject would sort it.
QByteArray applicationsText(const ColourTable& table)
{
    QStringList applications;
    QHash<QString, QByteArrayList> lines;
    for (const QString& key : table.applicationColourNames()) {
        const ApplicationColour colour = table.applicationColours().value(key);
        const qsizetype slash = key.indexOf(QLatin1Char('/'));
        const QString application = key.left(slash);
        if (!lines.contains(application))
            applications.append(application);
        lines[application].append(QByteArray(16, ' ') + quoted(key.mid(slash + 1)) + ": "
                                  + quoted(colour.followed ? baseColourKey(*colour.followed) : uiThemeColourText(colour.own)));
    }
    QByteArrayList parts;
    for (const QString& application : std::as_const(applications))
        parts.append(QByteArray(12, ' ') + quoted(application) + ": {\n" + lines.value(application).join(",\n") + '\n' + QByteArray(12, ' ') + '}');
    return "{\n" + parts.join(",\n") + '\n' + QByteArray(8, ' ') + '}';
}

} // namespace

std::optional<QList<UiThemeEntry>> readUiThemeJson(const QString& path, const QByteArray& content, QString* problem)
{
    QJsonParseError error;
    const QJsonDocument document = QJsonDocument::fromJson(content, &error);
    if (error.error != QJsonParseError::NoError) {
        const auto line = content.first(qBound(0, error.offset, content.size())).count('\n') + 1;
        *problem = QStringLiteral("%1, line %2: this JSON cannot be read: %3.").arg(path).arg(line).arg(error.errorString());
        return std::nullopt;
    }
    const QJsonValue theme = document.object().value(QLatin1String(uiThemeSection));
    if (!theme.isObject()) {
        *problem = QStringLiteral("%1 holds no UI theme: it has no \"%2\".").arg(path, QLatin1String(uiThemeSection));
        return std::nullopt;
    }
    QList<UiThemeEntry> entries;
    QList<UiThemeEntry> ofApplications;
    const QJsonObject parts = theme.toObject();
    for (auto part = parts.begin(); part != parts.end(); ++part) {
        if (!part.value().isObject()) {
            for (const char* colours : {"base", "own", "group", "applications"}) {
                if (part.key() == QLatin1String(colours)) {
                    *problem = QStringLiteral("%1: \"%2 = %3\" is not a UI theme value.").arg(path, part.key(), textOf(part.value()));
                    return std::nullopt;
                }
            }
            entries.append({0, part.key(), textOf(part.value())});
            continue;
        }
        const QJsonObject colours = part.value().toObject();
        for (auto colour = colours.begin(); colour != colours.end(); ++colour) {
            const QString key = part.key() + QLatin1Char('.') + colour.key();
            const bool isOfApplication = part.key() == QLatin1String("applications") || part.key() == QLatin1String("group");
            if (part.key() != QLatin1String("applications") || !colour.value().isObject()) {
                (isOfApplication ? ofApplications : entries).append({0, key, textOf(colour.value())});
                continue;
            }
            const QJsonObject ofApplication = colour.value().toObject();
            for (auto own = ofApplication.begin(); own != ofApplication.end(); ++own)
                ofApplications.append({0, key + QLatin1Char('/') + own.key(), textOf(own.value())});
        }
    }
    putInOrderOfTheFile(ofApplications, content);
    return entries + ofApplications;
}

QByteArray uiThemeJson(const QByteArray& existing, const ColourTable& table, const QString& program, const QString& version,
                       const QJsonObject& added)
{
    QJsonObject bases;
    for (int i = 0; i < baseColourCount; ++i) {
        const auto base = static_cast<BaseColour>(i);
        bases.insert(baseColourKey(base), uiThemeColourText(table.base(base)));
    }
    QJsonObject own;
    // Every link, so that the theme keeps its look when a standard link changes (D-045).
    QJsonObject follow;
    for (int i = 0; i < colourRoleCount; ++i) {
        const auto role = static_cast<ColourRole>(i);
        // Only the roles with an own colour; the others follow their base colour.
        if (table.ownColour(role).isValid())
            own.insert(colourRoleKey(role), uiThemeColourText(table.ownColour(role)));
        follow.insert(colourRoleKey(role), baseColourKey(table.followed(role)));
    }
    // Those of every application, also of the ones this program knows nothing of. A mark holds their place until all is text.
    const QString mark = QUuid::createUuid().toString();

    QJsonObject theme{{QStringLiteral("program"), program},
                      {QStringLiteral("version"), version},
                      {QStringLiteral("theme"), table.isDark() ? QStringLiteral("dark") : QStringLiteral("light")},
                      {QStringLiteral("base"), bases},
                      {QStringLiteral("follow"), follow},
                      {QStringLiteral("own"), own}};
    if (!table.applicationColourNames().isEmpty())
        theme.insert(QStringLiteral("applications"), mark);
    // Reading leaves these parts alone; none takes the place of one of the theme's own.
    for (auto part = added.begin(); part != added.end(); ++part) {
        if (!theme.contains(part.key()))
            theme.insert(part.key(), part.value());
    }
    QJsonObject sections = QJsonDocument::fromJson(existing).object();
    // How an application puts its colours in rows is no part of the table: it stays, letter by letter, in the file that has it.
    const QLatin1String rowsPart(applicationRowsPart);
    const QString rowsMark = QUuid::createUuid().toString();
    const bool hasRows = sections.value(QLatin1String(uiThemeSection)).toObject().contains(rowsPart);
    if (hasRows)
        theme.insert(rowsPart, rowsMark);
    sections.insert(QLatin1String(uiThemeSection), theme);
    QByteArray text = QJsonDocument(sections).toJson(QJsonDocument::Indented);
    if (!table.applicationColourNames().isEmpty())
        text.replace(quoted(mark), applicationsText(table));
    if (hasRows)
        text.replace(quoted(rowsMark), applicationRowsText(existing));
    return text;
}

} // namespace chrono_quick
