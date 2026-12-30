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

#include <QByteArray>
#include <QList>
#include <QString>

// --- Version ------------------------------------------------------------
// application_colour_places.h 0.0.19

// --- Version history ----------------------------------------------------
// v0.0.19: The part with the rows of an application
// v0.0.18: Initial release, from the editor's application_theme.cpp

namespace chrono_quick {

// Where the value of an application's colour stands in the JSON text of a UI theme file, quotes included.
struct ApplicationColourPlace {
    QString key;  // "application/name"
    qsizetype from = 0;
    qsizetype to = 0;
};

// Those of a valid JSON text, in the order of the text: Qt's own JSON objects sort their names. A name that stands there twice has
// its first turn and its last place, as Qt reads the last one.
QList<ApplicationColourPlace> applicationColourPlaces(const QByteArray& text);

// The part of the UI theme that says how the UI Theme Editor puts the colours of an application in rows. Only the application's own file has
// it, and a theme that is saved over that file leaves it as it is.
inline constexpr const char* applicationRowsPart = "application-rows";

// That part of a valid JSON text as it stands there; empty when it has none.
QByteArray applicationRowsText(const QByteArray& text);

} // namespace chrono_quick
