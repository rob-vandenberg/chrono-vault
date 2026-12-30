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

#include "chrono_quick/look/ui_theme_entries.h"

#include <QByteArray>
#include <QJsonObject>

#include <optional>

// --- Version ------------------------------------------------------------
// ui_theme_json.h 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Taken over from the library made with Qt Widgets

namespace chrono_quick {

class ColourTable;

// UI themes in JSON: the format a UI theme is saved in, see ui_theme_file.h.

// The entries of the content's UI theme; nothing, with the reason in words, when it is damaged or holds none.
std::optional<QList<UiThemeEntry>> readUiThemeJson(const QString& path, const QByteArray& content, QString* problem);

// The table as JSON. The other sections of `existing` are kept when it is readable JSON.
QByteArray uiThemeJson(const QByteArray& existing, const ColourTable& table, const QString& program, const QString& version,
                       const QJsonObject& added = {});

} // namespace chrono_quick
