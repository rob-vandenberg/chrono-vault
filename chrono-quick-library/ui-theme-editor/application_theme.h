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

#include "edited_theme.h"

#include <QString>
#include <QStringList>

#include <optional>

// --- Version ------------------------------------------------------------
// application_theme.h 0.0.18

// --- Version history ----------------------------------------------------
// v0.0.18: The colours in the order of the file
// v0.0.3: Taken over from the editor made with Qt Widgets

// The UI theme files that come with an application stand in one fixed folder, below the application's root folder.
QString applicationThemeFolder(const QString& applicationFolder);
// The dark or the light one of them. Whether it is there is not looked at.
QString applicationThemeFile(const QString& applicationFolder, bool dark);

// The application's own colours of the file, on the library's built-in theme; none, with the reason in words, when the file can't be
// read, is damaged or is a theme of the other kind.
std::optional<EditedTheme> loadApplicationTheme(const QString& path, bool dark, QString* problem);

// Writes the own colours of these applications back to the file they came from. Only the values that changed are written: every
// other character of the file stays. False, with the reason in words, when that can't be done; the file is then as it was.
bool saveApplicationColours(const QString& path, const EditedTheme& theme, const QStringList& applications, QString* problem);

// The applications a theme gives colours to, and the names of the colours of one of them, in the order of the file.
QStringList applicationsIn(const EditedTheme& theme);
QStringList coloursOfApplication(const EditedTheme& theme, const QString& application);

// The name of an application or of a colour in a file, in words: "chrono-text" is "Chrono Text", "toolbar_red" is "Toolbar red".
QString applicationInWords(const QString& application);
QString applicationColourInWords(const QString& name);
