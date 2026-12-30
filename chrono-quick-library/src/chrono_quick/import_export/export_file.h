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
#include <QJsonObject>
#include <QString>
#include <QStringList>

#include <optional>

// --- Version ------------------------------------------------------------
// export_file.h 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Taken over from the library made with Qt Widgets

namespace chrono_quick {

// What a program can export and import, in the order in which it is shown.
enum class FilePart { Settings, UiTheme, EditorThemes, Shortcuts, UserLanguages };

// The file of Export and Import of every Chrono program, as JSON text. It holds values only; nothing in it can make a program do something:
//
//   {
//       "Application": { "Name": "Chrono Text", "Version": "1.3.187" },     the program that wrote it last
//       "Backup": { "Created": "2026-12-25T13:00:00+01:00" },
//       "Programs": { "Chrono Text": { "Version": "1.3.187",                for each program
//                                      "Settings": { ... },
//                                      "Keyboard shortcuts": { ... },      the parts that the program writes in it
//                                      "User defined languages": { "Mine": "..." } } },  by their names; each the text of its file
//       "Editor themes": { "Mine": { ... } },                               by their names; each as in a file with one theme
//       "ui-theme": { ... }                                                 as in a UI theme file (ui_theme_file.h)
//   }
//
// So one file can hold several programs. Read as the same are: a file with one editor theme ("editor-theme"), a UI theme file, and the files
// of before 7.1.103, with one program, whose parts stood at the top, or all together under "settings". What a later version adds stays in it.
class ExportFile
{
public:
    // Nothing when the content is no such file. `baseName` is the name of the file without its extension: that of its one editor theme.
    static std::optional<ExportFile> read(const QByteArray &content, const QString &baseName);

    // The programs that wrote it, by the names that they show; empty when it doesn't say it.
    QStringList makers() const;
    // Those with settings, shortcuts or languages in it.
    QStringList programs() const;

    // A part that isn't there is empty; an empty one takes it away.
    QJsonObject settings(const QString &program) const;
    QJsonObject shortcuts(const QString &program) const;
    // Those that the user defined, for coloring texts.
    QJsonObject userLanguages(const QString &program) const;
    QJsonObject uiTheme() const;
    QJsonObject editorThemes() const;
    void setSettings(const QString &program, const QJsonObject &settings);
    void setShortcuts(const QString &program, const QJsonObject &shortcuts);
    void setUserLanguages(const QString &program, const QJsonObject &languages);
    void setUiTheme(const QJsonObject &theme);
    void setEditorThemes(const QJsonObject &themes);

    // Takes every part of the other file, each in the place of its own; of the editor themes and the languages of the user each one by its name. Everything else stays.
    void merge(const ExportFile &other);

    // Written by this program, now. The new file replaces an old one when it is whole. Returns why it can't be written, and then the old one
    // stays; empty when it is.
    QString write(const QString &path, const QString &program) const;

private:
    void setOfProgram(const QString &program, const QString &part, const QJsonObject &content);

    QJsonObject m_all;
};

} // namespace chrono_quick
