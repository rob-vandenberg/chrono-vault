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

#include <optional>

// --- Version ------------------------------------------------------------
// ui_theme_xml.h 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Taken over from the library made with Qt Widgets

namespace chrono_quick {

// UI themes in XML, only read, see ui_theme_file.h.

// The entries of the content's UI theme; nothing, with the reason in words, when it is damaged or holds none.
std::optional<QList<UiThemeEntry>> readUiThemeXml(const QString& path, const QByteArray& content, QString* problem);

} // namespace chrono_quick
