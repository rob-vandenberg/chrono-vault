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

#include "chrono_quick/look/colour_table.h"

#include <QByteArray>
#include <QJsonObject>
#include <QString>

#include <optional>

// --- Version ------------------------------------------------------------
// ui_theme_file.h 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Taken over from the library made with Qt Widgets

namespace chrono_quick {

// A UI theme file is a JSON file; the UI theme is in its own section, so the file can hold other sections too, such as
// an editor theme:
//
//   {
//       "ui-theme": {
//           "program": "Chrono UI Theme Editor",       the program that saved it
//           "version": "3.1.50",                       and its version
//           "theme": "dark",                           dark or light
//           "base": { "accent": "#3daee9" },           the base colours
//           "own": { "focus_ring": "#ff0000",          a role's own colour; a role without one follows its base colour
//                    "icon_button_hover_background": "#aabbcc80" },   any colour may have an opacity, last: 80 is 50%
//           "applications": { "chrono-text": {         the colours of each application's own parts, by the name of the application:
//               "toolbar_red": "#ff7b7b",              a colour,
//               "found": "success" } }                 or the base colour that it follows. The other applications leave them alone.
//       }
//   }
//
// Two other formats are read, never written; the content of a file says which it is, not its name (D-043):
//   XML:            <ui-theme program="..." version="..." theme="dark"> with <base name="accent" colour="#3daee9"/>, <own .../>
//                   and <group .../> in it, as the outermost element or inside it;
//                   <group name="chrono-text/found" .../> is a colour of an application, as "group" was in JSON before 7.0.84
//   before 3.1.50:  a text file with the section [ui-theme] and lines as "base.accent = #3daee9"; # and ; are comments
//
// Names the library does not know are left alone, for later versions. A role has an own colour exactly when the file
// names one. Older files hold "role.<name> = #hex" for every role, which becomes an own colour where it differs from
// the role's base colour, or "role.<name> = base +N", which is left alone: the role follows its base colour.
inline constexpr const char* uiThemeSection = "ui-theme";

// The roles a name in a UI theme file gives its colour or its link to: the role of that name; for a name from before 4.0.62 those
// that show it now (D-054); none for a name this version does not know.
QList<ColourRole> rolesNamed(const QString& name);

// Whether a file is from before 4.0.69, whose shades had other names (D-062). `names`: those of its base colours, and those its links
// name. A file of 4.0.69 or later has Secluded.
bool hasOlderShades(const QStringList& names);

// The base colour a name of such a file is now: "subdued" is Secluded, "neutral" Background and "present" Neutral; so are the names from
// before 4.0.51. Nothing for "emphasized" and "prominent", which have no place any more, and for an unknown name.
inline constexpr const char* emphasizedName = "emphasized";
// The shade that is gone since 4.0.71 (D-064). What followed it, or Emphasized, has its colour as its own and follows Featured.
inline constexpr const char* prominentName = "prominent";
std::optional<BaseColour> baseColourOfOlderFile(const QString& name);

// The new shade Subdued in such a file: the middle between its Secluded and its Background.
QColor subduedOfOlderFile(const ColourTable& table);

// Whether `name` is one of the names of an Icon button, new in 4.0.62.
bool isIconButtonName(const QString& name);

// In a file from before 4.0.62 an Icon button had no background of its own and showed the window behind it: these roles get the
// colour and the link of WindowBackground, so it looks the same (D-054).
inline constexpr ColourRole rolesThatShowedTheWindow[] = {
    ColourRole::IconButtonBackground,
    ColourRole::IconButtonBorder,
    ColourRole::IconButtonActiveBackground,
};

// A colour as a UI theme file writes it: "#rrggbb", or "#rrggbbaa" when it is not fully opaque (the opacity last).
QString uiThemeColourText(const QColor& colour);

// Puts the file's colours on the table. False, with the reason in words, for a file that cannot be read or holds no
// UI theme or a wrong value; the table may then be partly changed.
bool readUiTheme(const QString& path, ColourTable& table, QString* problem);

// The UI theme of the file. A base colour the file leaves out is that of the built-in dark or light theme of 4.0.71, a link it leaves out
// the standard one (baseOf): so an older file keeps its look, whatever the built-in themes are now (D-066).
std::optional<ColourTable> loadUiTheme(const QString& path, QString* problem);

// The same from the content of a file; `path` is only for the reason.
std::optional<ColourTable> uiThemeIn(const QByteArray& content, const QString& path, QString* problem);
// The colours of the application's own parts, which come with it: two UI theme files, usually in its resources, with "theme" and
// "applications". Called once, before the first window; ColourTable::colour(application, name) finds them in every theme, and a theme that
// gives one itself wins. Both files name the same colours; a fault in them is the application's own and ends it with a message.
// Two more files have those for high contrast, dark and light; without them they are those of the first two.
void useApplicationColours(const QString& darkPath, const QString& lightPath, const QString& highContrastDarkPath = {}, const QString& highContrastLightPath = {});
// Those that came with the application, for the dark or for the light theme, by "application/name".
const QHash<QString, ApplicationColour>& standardApplicationColours(bool dark);
const QHash<QString, ApplicationColour>& highContrastApplicationColours(bool dark);

// Saves the table as the file's UI theme, in JSON, keeping the other sections of a JSON file. False, with the reason in words, when it
// cannot be written; the file is then as it was.
bool saveUiTheme(const QString& path, const ColourTable& table, const QString& program, const QString& version,
                 QString* problem, const QJsonObject& added = {});

} // namespace chrono_quick
