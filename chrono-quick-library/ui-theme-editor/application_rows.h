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

#include <QJsonObject>
#include <QList>
#include <QString>
#include <QStringList>

// --- Version ------------------------------------------------------------
// application_rows.h 0.0.19

// --- Version history ----------------------------------------------------
// v0.0.19: Initial release

// One colour in a row of an application, with the heading above it.
struct ApplicationPatch
{
    QString heading;
    QString colour; // its name in the UI theme file
};

// Several colours of an application side by side, under one name.
struct ApplicationRow
{
    QString name;
    QList<ApplicationPatch> patches;
};

// The part "application-rows" of a UI theme file: {application: [{"name", "colors": [{"heading", "color"}]}]}; empty when it has none. A part
// of another form is told in `mistakes`.
QJsonObject applicationRowsIn(const QString& path, QStringList* mistakes = nullptr);

// The rows of one application, in the order of the file. What is wrong in them is left out, and told in `mistakes`: something that has not the
// right form, a colour that isn't one of `colours`, a row without colours left, and a second row with the same name.
QList<ApplicationRow> rowsOfApplication(const QJsonObject& all, const QString& application, const QStringList& colours, QStringList* mistakes = nullptr);
