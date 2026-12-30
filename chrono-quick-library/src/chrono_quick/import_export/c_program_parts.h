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

#include "chrono_quick/import_export/export_file.h"
#include "chrono_quick/sections_window/c_settings_file.h"

#include <functional>
#include <optional>

// --- Version ------------------------------------------------------------
// c_program_parts.h 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

namespace chrono_quick {

struct VsCodeTheme;

// What a file from anywhere holds, recognized by its content and never by its name.
struct CFoundFile
{
    enum class Kind { Nothing, Unreadable, ChronoFile, VsCodeTheme, OtherTheme, OtherShortcuts, OtherLanguages };
    Kind kind = Kind::Nothing;
    ExportFile content{};
    // The shortcuts of another program, for this one: what to load, made when it is used, because it depends on the shortcuts in use then.
    std::function<CImportedSettings()> shortcuts{};
    // The name of the program that an OtherTheme is for, or that OtherShortcuts or OtherLanguages are of, as the user knows it.
    QString program{};
};

// What a program has besides settings, a UI theme and keyboard shortcuts, for the import and the export: editor themes, the languages
// that the user defines, and the files of other programs it knows. A program with such parts derives from it (CExchange::setParts).
class CProgramParts
{
public:
    virtual ~CProgramParts() = default;

    // FilePart::EditorThemes and FilePart::UserLanguages.
    virtual bool has(FilePart part) const = 0;
    // Puts everything in the file that there is of this part. Without anything the part isn't offered. Returns what the user has to know.
    virtual QStringList exportTo(ExportFile& file, FilePart part) = 0;

    // Puts what an older version of this program wrote where it is now.
    virtual void update(ExportFile&) const {}
    // Takes away the parts that can't be imported because they are damaged.
    virtual void leaveOutDamaged(ExportFile&) const {}
    // A file that no Chrono program wrote and that this program knows.
    virtual std::optional<CFoundFile> findOther(const QString&, const QByteArray&) const { return std::nullopt; }
    // The editor theme in a theme of VS Code, as a file of a Chrono program has it; empty when there is none.
    virtual QJsonObject editorThemeOf(const VsCodeTheme&) const { return {}; }

    virtual bool canPreview(FilePart) const { return false; }
    // Shows these parts in all windows, without keeping anything; a part that was shown and is not among them is as it was again.
    virtual void preview(const CFoundFile&, const QList<FilePart>&) {}

    // Takes one part over. Returns what the user has to know; adds to `failed` what could not be done, and then that is as it was.
    virtual QStringList take(FilePart part, const CFoundFile& file, QStringList& failed) = 0;
    // Puts the themes in use that take() just took over.
    virtual void activate(QStringList&) {}
};

} // namespace chrono_quick
