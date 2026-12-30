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

#include "chrono_quick/vs_code_themes/vs_code_table.h"

#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>

#include <optional>

// --- Version ------------------------------------------------------------
// vs_code_table.cpp 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Taken over from the library made with Qt Widgets

namespace chrono_quick {

namespace {

struct Table {
    QJsonObject defaults;
    std::vector<vs_code_table::RoleRow> roles;
    std::vector<vs_code_table::BaseRow> bases;
};

QStringList namesIn(const QJsonValue &row)
{
    QStringList names;
    for (const QJsonValue &each : row[QLatin1String("names")].toArray())
        names += each.toString();
    return names;
}

std::optional<ColourRole> roleNamed(const QString &key)
{
    for (int index = 0; index < colourRoleCount; ++index) {
        if (const auto role = static_cast<ColourRole>(index); colourRoleKey(role) == key)
            return role;
    }
    return std::nullopt;
}

Table readTable()
{
    Table table;
    QFile file(QStringLiteral(":/chrono_quick/vs_code_themes/vs-code-ui-colours.json"));
    if (!file.open(QIODevice::ReadOnly))
        return table;
    const QJsonObject written = QJsonDocument::fromJson(file.readAll()).object();
    table.defaults = written.value(QLatin1String("defaults")).toObject();
    for (const QJsonValue &row : written.value(QLatin1String("ui")).toArray()) {
        const std::optional<ColourRole> role = roleNamed(row[QLatin1String("role")].toString());
        const std::optional<ColourRole> behind = roleNamed(row[QLatin1String("behind")].toString());
        if (role && behind)
            table.roles.push_back({*role, namesIn(row), *behind});
    }
    for (const QJsonValue &row : written.value(QLatin1String("base")).toArray()) {
        if (const auto base = baseColourFromKey(row[QLatin1String("base")].toString()))
            table.bases.push_back({*base, row[QLatin1String("name")].toString()});
    }
    return table;
}

const Table &table()
{
    static const Table read = readTable();
    return read;
}

} // namespace

namespace vs_code_table {

const QJsonObject &defaults()
{
    return table().defaults;
}

const std::vector<RoleRow> &roleColours()
{
    return table().roles;
}

const std::vector<BaseRow> &baseColours()
{
    return table().bases;
}

} // namespace vs_code_table

} // namespace chrono_quick
