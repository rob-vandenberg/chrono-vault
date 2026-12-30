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

#include "chrono_quick/import_export/export_file.h"

#include "chrono_quick/look/ui_theme_file.h"

#include <QCoreApplication>
#include <QDateTime>
#include <QJsonDocument>
#include <QRegularExpression>
#include <QSaveFile>

// --- Version ------------------------------------------------------------
// export_file.cpp 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Taken over from the library made with Qt Widgets

namespace chrono_quick {

namespace {

const QString applicationField = QStringLiteral("Application");
const QString nameField = QStringLiteral("Name");
const QString versionField = QStringLiteral("Version");
const QString backupField = QStringLiteral("Backup");
const QString createdField = QStringLiteral("Created");
const QString programsField = QStringLiteral("Programs");
const QString settingsField = QStringLiteral("Settings");
const QString shortcutsField = QStringLiteral("Keyboard shortcuts");
const QString userLanguagesField = QStringLiteral("User defined languages");
const QString editorThemesField = QStringLiteral("Editor themes");
const QString uiThemeField = QLatin1String(uiThemeSection);
// Of a file with one editor theme.
const QString editorThemeField = QStringLiteral("editor-theme");
// Of a theme.
const QString programField = QStringLiteral("program");
// At the top of the oldest files.
const QString oldSettingsField = QStringLiteral("settings");

// The name is shown to the user: something else than a name is none.
bool isName(const QString &program)
{
    static const QRegularExpression name(QStringLiteral("^[\\w .+-]{1,60}$"), QRegularExpression::UseUnicodePropertiesOption);
    return name.match(program).hasMatch();
}

void put(QJsonObject &object, const QString &key, const QJsonObject &value)
{
    if (value.isEmpty())
        object.remove(key);
    else
        object.insert(key, value);
}

// The parts of a file of before 7.1.103, where they are now.
QJsonObject withPrograms(QJsonObject all)
{
    const bool isOldest = !all.contains(applicationField);
    const QString program = isOldest ? all.take(programField).toString() : all.value(applicationField).toObject().value(nameField).toString();
    const QJsonObject settings = all.take(isOldest ? oldSettingsField : settingsField).toObject();
    QJsonObject shortcuts;
    if (!isOldest) {
        for (const QString &key : all.keys()) {
            if (key != applicationField && key != backupField && key != uiThemeField && key != editorThemesField)
                shortcuts.insert(key, all.take(key));
        }
    }
    QJsonObject own;
    put(own, settingsField, settings);
    put(own, shortcutsField, shortcuts);
    if (!own.isEmpty() && isName(program)) {
        own.insert(versionField, all.value(applicationField).toObject().value(versionField));
        all.insert(programsField, QJsonObject{{program, own}});
    }
    return all;
}

} // namespace

std::optional<ExportFile> ExportFile::read(const QByteArray &content, const QString &baseName)
{
    // An editor can have saved the file with a byte order mark, which the reader of JSON doesn't know.
    const QByteArray mark("\xEF\xBB\xBF");
    ExportFile file;
    file.m_all = QJsonDocument::fromJson(content.startsWith(mark) ? content.mid(mark.size()) : content).object();
    if (const QJsonObject theme = file.m_all.take(editorThemeField).toObject(); !theme.isEmpty()) {
        QJsonObject themes = file.editorThemes();
        themes.insert(baseName, theme);
        file.setEditorThemes(themes);
    }
    if (!file.m_all.contains(programsField))
        file.m_all = withPrograms(file.m_all);
    if (file.programs().isEmpty() && file.uiTheme().isEmpty() && file.editorThemes().isEmpty())
        return std::nullopt;
    return file;
}

QStringList ExportFile::makers() const
{
    QStringList names = programs();
    const auto add = [&names](const QString &name) {
        if (isName(name) && !names.contains(name))
            names.append(name);
    };
    add(m_all.value(applicationField).toObject().value(nameField).toString());
    if (!names.isEmpty())
        return names;
    add(uiTheme().value(programField).toString());
    for (const QJsonValue &theme : editorThemes())
        add(theme.toObject().value(programField).toString());
    return names;
}

QStringList ExportFile::programs() const
{
    QStringList names;
    for (const QString &name : m_all.value(programsField).toObject().keys()) {
        if (isName(name) && (!settings(name).isEmpty() || !shortcuts(name).isEmpty() || !userLanguages(name).isEmpty()))
            names.append(name);
    }
    return names;
}

QJsonObject ExportFile::settings(const QString &program) const
{
    return m_all.value(programsField).toObject().value(program).toObject().value(settingsField).toObject();
}

QJsonObject ExportFile::shortcuts(const QString &program) const
{
    return m_all.value(programsField).toObject().value(program).toObject().value(shortcutsField).toObject();
}

QJsonObject ExportFile::userLanguages(const QString &program) const
{
    return m_all.value(programsField).toObject().value(program).toObject().value(userLanguagesField).toObject();
}

QJsonObject ExportFile::uiTheme() const
{
    return m_all.value(uiThemeField).toObject();
}

QJsonObject ExportFile::editorThemes() const
{
    return m_all.value(editorThemesField).toObject();
}

void ExportFile::setOfProgram(const QString &program, const QString &part, const QJsonObject &content)
{
    QJsonObject all = m_all.value(programsField).toObject();
    QJsonObject own = all.value(program).toObject();
    put(own, part, content);
    put(all, program, own);
    put(m_all, programsField, all);
}

void ExportFile::setSettings(const QString &program, const QJsonObject &settings)
{
    setOfProgram(program, settingsField, settings);
}

void ExportFile::setShortcuts(const QString &program, const QJsonObject &shortcuts)
{
    setOfProgram(program, shortcutsField, shortcuts);
}

void ExportFile::setUserLanguages(const QString &program, const QJsonObject &languages)
{
    setOfProgram(program, userLanguagesField, languages);
}

void ExportFile::setUiTheme(const QJsonObject &theme)
{
    put(m_all, uiThemeField, theme);
}

void ExportFile::setEditorThemes(const QJsonObject &themes)
{
    put(m_all, editorThemesField, themes);
}

void ExportFile::merge(const ExportFile &other)
{
    const auto withAdded = [](QJsonObject all, const QJsonObject &added) {
        for (auto each = added.begin(); each != added.end(); ++each)
            all.insert(each.key(), each.value());
        return all;
    };
    for (const QString &program : other.programs()) {
        if (const QJsonObject own = other.settings(program); !own.isEmpty())
            setSettings(program, own);
        if (const QJsonObject own = other.shortcuts(program); !own.isEmpty())
            setShortcuts(program, own);
        setUserLanguages(program, withAdded(userLanguages(program), other.userLanguages(program)));
    }
    if (const QJsonObject theme = other.uiTheme(); !theme.isEmpty())
        setUiTheme(theme);
    setEditorThemes(withAdded(editorThemes(), other.editorThemes()));
}

QString ExportFile::write(const QString &path, const QString &program) const
{
    const QString version = QCoreApplication::applicationVersion();
    QJsonObject all = m_all;
    all.insert(applicationField, QJsonObject{{nameField, program}, {versionField, version}});
    const QDateTime now = QDateTime::currentDateTime();
    all.insert(backupField, QJsonObject{{createdField, now.toOffsetFromUtc(now.offsetFromUtc()).toString(Qt::ISODate)}});
    QJsonObject programs = all.value(programsField).toObject();
    if (QJsonObject own = programs.value(program).toObject(); !own.isEmpty()) {
        own.insert(versionField, version);
        programs.insert(program, own);
        all.insert(programsField, programs);
    }

    const QByteArray text = QJsonDocument(all).toJson();
    QSaveFile file(path);
    const bool isWritten = file.open(QIODevice::WriteOnly) && file.write(text) == text.size() && file.commit();
    return isWritten ? QString() : file.errorString();
}

} // namespace chrono_quick
