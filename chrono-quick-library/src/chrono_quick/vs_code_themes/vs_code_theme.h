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
#include <QColor>
#include <QJsonValue>
#include <QString>
#include <QStringList>

#include <functional>
#include <map>
#include <optional>
#include <vector>

// --- Version ------------------------------------------------------------
// vs_code_theme.h 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Taken over from the library made with Qt Widgets

namespace chrono_quick {

// The look that a color theme of VS Code gives to the texts with a scope, such as "comment" or "source.css entity.name.tag".
struct VsCodeTokenRow {
    QStringList scopes;  // empty: every text
    std::optional<QColor> text;
    std::optional<int> style;  // bits: 1 bold, 2 italic, 4 underline
};

enum class VsCodeKind { Dark, Light, HighContrastDark, HighContrastLight };

// A color theme of VS Code as its file has it: a JSON file, with comments, that has "type", "colors" and "tokenColors".
struct VsCodeTheme {
    VsCodeKind kind = VsCodeKind::Dark;
    std::map<QString, QColor> colors;  // by their names, such as "editor.background"; each can have an opacity
    std::vector<VsCodeTokenRow> rows;

    // Whether it goes with the dark mode of a Chrono program.
    bool isDark() const { return kind == VsCodeKind::Dark || kind == VsCodeKind::HighContrastDark; }
};

namespace vs_code_theme {

// Nothing when the text is something else; a theme of a Chrono program, for example.
// The file can name another one with "include": `beside` gives the text of the file with that name in the same folder, and what the theme says itself
// goes above it.
std::optional<VsCodeTheme> read(const QByteArray &text, const std::function<QByteArray(const QString &)> &beside = {});
// The theme in a file, with those that it includes when they lie beside it; nothing when it is something else, or can't be read.
std::optional<VsCodeTheme> in(const QString &path);
// Whether a color with this name is one of the text area.
bool isOfTextArea(const QString &name);
// Whether the theme says anything about the text area.
bool hasEditorColours(const VsCodeTheme &theme);
QByteArray write(const VsCodeTheme &theme);
// "#rgb", "#rgba", "#rrggbb" or "#rrggbbaa": the opacity is the last part.
std::optional<QColor> colorIn(const QJsonValue &value);
// What it looks like over a background without opacity.
QColor over(const QColor &color, const QColor &background);

} // namespace vs_code_theme

} // namespace chrono_quick
