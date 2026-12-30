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

#include "application_rows.h"

#include "chrono_quick/look/application_colour_places.h"
#include "chrono_quick/look/ui_theme_file.h"

#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>

#include <algorithm>

// --- Version ------------------------------------------------------------
// application_rows.cpp 0.0.19

// --- Version history ----------------------------------------------------
// v0.0.19: Initial release

namespace {

void tell(QStringList* mistakes, const QString& mistake)
{
    if (mistakes != nullptr)
        mistakes->append(mistake);
}

} // namespace

QJsonObject applicationRowsIn(const QString& path, QStringList* mistakes)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly))
        return {};
    QByteArray content = file.readAll();
    // Some editors put a mark in front of UTF-8 text.
    if (content.startsWith("\xEF\xBB\xBF"))
        content.remove(0, 3);
    const QJsonObject theme = QJsonDocument::fromJson(content).object().value(QLatin1String(chrono_quick::uiThemeSection)).toObject();
    const QJsonValue rows = theme.value(QLatin1String(chrono_quick::applicationRowsPart));
    if (!rows.isUndefined() && !rows.isObject())
        tell(mistakes, QStringLiteral("\"application-rows\" is not an object with the names of applications."));
    return rows.toObject();
}

QList<ApplicationRow> rowsOfApplication(const QJsonObject& all, const QString& application, const QStringList& colours, QStringList* mistakes)
{
    const QJsonValue given = all.value(application);
    if (given.isUndefined())
        return {};
    if (!given.isArray()) {
        tell(mistakes, QStringLiteral("%1: its rows are not a list.").arg(application));
        return {};
    }
    QList<ApplicationRow> rows;
    const QJsonArray list = given.toArray();
    for (qsizetype i = 0; i < list.size(); ++i) {
        const QJsonObject one = list.at(i).toObject();
        ApplicationRow row{one.value(QStringLiteral("name")).toString(), {}};
        const QJsonValue patches = one.value(QStringLiteral("colors"));
        if (row.name.isEmpty() || !patches.isArray()) {
            tell(mistakes, QStringLiteral("%1, row %2: it needs a \"name\" and a list of \"colors\".").arg(application).arg(i + 1));
            continue;
        }
        if (std::any_of(rows.begin(), rows.end(), [&row](const ApplicationRow& other) { return other.name == row.name; })) {
            tell(mistakes, QStringLiteral("%1: a second row has the name \"%2\".").arg(application, row.name));
            continue;
        }
        const QJsonArray places = patches.toArray();
        for (qsizetype place = 0; place < places.size(); ++place) {
            const QJsonValue heading = places.at(place).toObject().value(QStringLiteral("heading"));
            const QJsonValue colour = places.at(place).toObject().value(QStringLiteral("color"));
            if (!heading.isString() || !colour.isString())
                tell(mistakes, QStringLiteral("%1, row \"%2\", color %3: it needs a \"heading\" and a \"color\", both a text.").arg(application, row.name).arg(place + 1));
            else if (!colours.contains(colour.toString()))
                tell(mistakes, QStringLiteral("%1, row \"%2\": the application has no color \"%3\".").arg(application, row.name, colour.toString()));
            else
                row.patches.append({heading.toString(), colour.toString()});
        }
        if (row.patches.isEmpty())
            tell(mistakes, QStringLiteral("%1: the row \"%2\" has no colors left.").arg(application, row.name));
        else
            rows.append(row);
    }
    return rows;
}
