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

#include "chrono_quick/import_export/c_program_parts.h"
#include "chrono_quick/look/c_custom_ui_theme.h"
#include "chrono_quick/program/c_program.h"

#include <QObject>
#include <QVariantMap>
#include <QtQml/qqmlregistration.h>

#include <memory>

// --- Version ------------------------------------------------------------
// c_exchange.h 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

namespace chrono_quick {

// The files of the import and the export (CImportExport), and what goes in and out of them; the windows are in QML.
class CExchange : public QObject
{
    Q_OBJECT
    QML_ELEMENT

public:
    // The numbers of FilePart.
    enum Part { Settings, UiTheme, EditorThemes, Shortcuts, UserLanguages };
    Q_ENUM(Part)

    explicit CExchange(QObject* parent = nullptr);
    ~CExchange() override;

    // For every exchange of the program, before its first import or export.
    static void setParts(std::unique_ptr<CProgramParts> parts);

    // As a tick box says it; `isOne` counts for editor themes.
    Q_INVOKABLE static QString nameOf(int part, bool isOne = false);

    // Looks what is in the file: {problem} when nothing can come in, a sentence; {made, unusable, parts: [{part, name}], themes: [those that
    // can be shown first]}.
    Q_INVOKABLE QVariantMap look(const QString& path, bool hasSettings, bool hasShortcuts);
    // The values of the settings or the shortcuts in the file that was looked at: {values, skipped, notes}.
    Q_INVOKABLE QVariantMap valuesIn(int part) const;
    // Shows these themes in all windows, without keeping anything; none ends it.
    Q_INVOKABLE void preview(const QVariantList& parts);
    // The UI theme of the file as Custom. `waits`: shown now, and kept by Apply. Else kept at once, and `chooses` says whether it is in use
    // from now on. What could not be done, as a sentence; empty when all is well.
    Q_INVOKABLE QString takeTheme(bool waits, bool chooses);
    // The parts that only this program has: {notes, failed}.
    Q_INVOKABLE QVariantMap takeOwn(int part);
    Q_INVOKABLE QStringList activateOwn();
    // Whether what was just kept is really in the settings file; if not, a sentence.
    Q_INVOKABLE static QString settingsProblem(int part);
    // How many of `given` are not, or not with that value, in `taken`.
    Q_INVOKABLE static int countMissing(const QVariantMap& given, const QVariantMap& taken);

    // An export begins, with what the windows have: values by their names, and the shortcuts as their page writes them.
    Q_INVOKABLE QVariantMap collect(const QVariantMap& settings, const QVariantMap& shortcuts);
    // Only these parts go in the file.
    Q_INVOKABLE QStringList choose(const QVariantList& parts);
    Q_INVOKABLE static QString proposedName();
    // The file that is there already: {text, canMerge}.
    Q_INVOKABLE QVariantMap present(const QString& path);
    // Why it can't be written; empty when it is.
    Q_INVOKABLE QString write(const QString& path, bool merges);

private:
    CFoundFile find(const QString& path) const;
    std::optional<ColourTable> coloursInFile() const;
    ExportFile exported(const QList<FilePart>& parts, QStringList& notes) const;

    CFoundFile m_file;
    struct BeforePreview
    {
        CProgram::ThemeChoice theme;
        CCustomUiTheme::State custom;
    };
    std::optional<BeforePreview> m_before;
    QVariantMap m_settings;
    QVariantMap m_shortcuts;
    ExportFile m_toWrite;
};

} // namespace chrono_quick
