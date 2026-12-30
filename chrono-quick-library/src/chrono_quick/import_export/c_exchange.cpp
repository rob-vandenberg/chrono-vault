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
#include "chrono_quick/import_export/c_exchange.h"

#include "chrono_quick/import_export/import_sentences.h"
#include "chrono_quick/look/ui_theme_file.h"
#include "chrono_quick/look/ui_theme_json.h"
#include "chrono_quick/program/program_settings.h"
#include "chrono_quick/vs_code_themes/vs_code_theme.h"
#include "chrono_quick/vs_code_themes/vs_code_ui_colours.h"

#include <QDate>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QSettings>

// --- Version ------------------------------------------------------------
// c_exchange.cpp 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

namespace chrono_quick {

namespace {

constexpr qint64 largestFile = 100 * 1024 * 1024; // bytes; a file with many themes is a few percent of this
const QList<FilePart> allParts{FilePart::Settings, FilePart::UiTheme, FilePart::EditorThemes, FilePart::Shortcuts, FilePart::UserLanguages};

std::unique_ptr<CProgramParts>& ownParts()
{
    static std::unique_ptr<CProgramParts> parts;
    return parts;
}

bool hasOwn(FilePart part)
{
    return ownParts() != nullptr && ownParts()->has(part);
}

QString programName()
{
    return CProgram::instance()->name();
}

QJsonObject written(const ColourTable& colours, const QString& program)
{
    const QByteArray text = uiThemeJson({}, colours, program, QString());
    return QJsonDocument::fromJson(text).object().value(QLatin1String(uiThemeSection)).toObject();
}

std::optional<QByteArray> contentOf(const QString& path)
{
    QFile file(path);
    // A folder or a device is no file to read.
    if (!QFileInfo(path).isFile() || !file.open(QIODevice::ReadOnly))
        return std::nullopt;
    if (file.size() > largestFile)
        return QByteArray();
    const QByteArray content = file.readAll();
    return file.error() == QFileDevice::NoError ? std::optional(content) : std::nullopt;
}

QList<FilePart> partsFrom(const QVariantList& numbers)
{
    QList<FilePart> parts;
    for (const QVariant& each : numbers)
        parts.append(static_cast<FilePart>(each.toInt()));
    return parts;
}

QJsonObject jsonOf(const QVariantMap& values)
{
    QJsonObject object;
    for (auto each = values.begin(); each != values.end(); ++each)
        object.insert(each.key(), QJsonValue::fromVariant(each.value()));
    return object;
}

// The parts of a file, one in each line.
QStringList linesOf(const ExportFile& file)
{
    QStringList lines;
    for (const QString& program : file.programs()) {
        if (!file.settings(program).isEmpty())
            lines.append(CExchange::tr("Settings of %1").arg(program));
        if (!file.shortcuts(program).isEmpty())
            lines.append(CExchange::tr("Keyboard shortcuts of %1").arg(program));
        if (const QStringList languages = file.userLanguages(program).keys(); !languages.isEmpty())
            lines.append(QStringLiteral("%1: %2").arg(CExchange::nameOf(CExchange::UserLanguages), languages.join(QStringLiteral(", "))));
    }
    if (!file.uiTheme().isEmpty())
        lines.append(CExchange::nameOf(CExchange::UiTheme));
    if (const QStringList themes = file.editorThemes().keys(); !themes.isEmpty())
        lines.append(QStringLiteral("%1: %2").arg(CExchange::nameOf(CExchange::EditorThemes, themes.size() == 1), themes.join(QStringLiteral(", "))));
    return lines;
}

QString notWritten(const QString& part, const QString& file)
{
    return CExchange::tr("%1: the file %2 can't be written").arg(part, QDir::toNativeSeparators(file));
}

} // namespace

CExchange::CExchange(QObject* parent) : QObject(parent) {}
CExchange::~CExchange() = default;

void CExchange::setParts(std::unique_ptr<CProgramParts> parts)
{
    ownParts() = std::move(parts);
}

QString CExchange::nameOf(int part, bool isOne)
{
    switch (static_cast<Part>(part)) {
    case UiTheme: return tr("User-interface theme");
    case EditorThemes: return isOne ? tr("Editor theme") : tr("Editor themes");
    case Shortcuts: return tr("Keyboard shortcuts");
    case UserLanguages: return tr("User Defined Languages");
    case Settings: break;
    }
    return tr("Settings");
}

CFoundFile CExchange::find(const QString& path) const
{
    const std::optional<QByteArray> content = contentOf(path);
    if (!content)
        return {.kind = CFoundFile::Kind::Unreadable};
    if (ownParts() != nullptr) {
        if (std::optional<CFoundFile> other = ownParts()->findOther(path, *content))
            return *other;
    }
    CFoundFile found;
    const QString name = QFileInfo(path).completeBaseName();
    if (const std::optional<VsCodeTheme> theme = vs_code_theme::in(path)) {
        found.kind = CFoundFile::Kind::VsCodeTheme;
        if (vs_code_ui_colours::areIn(*theme))
            found.content.setUiTheme(written(vs_code_ui_colours::from(*theme), programName()));
        if (hasOwn(FilePart::EditorThemes)) {
            if (const QJsonObject own = ownParts()->editorThemeOf(*theme); !own.isEmpty())
                found.content.setEditorThemes({{name, own}});
        } else if (vs_code_theme::hasEditorColours(*theme)) {
            found.content.setEditorThemes({{name, QJsonObject()}});
        }
        return found;
    }
    if (const std::optional<ExportFile> file = ExportFile::read(*content, name)) {
        found.content = *file;
        if (ownParts() != nullptr) {
            ownParts()->update(found.content);
            ownParts()->leaveOutDamaged(found.content);
        }
    }
    // A UI theme that can't be read is none; one of an older file, which is no JSON, has the same form as the others.
    QString problem;
    const std::optional<ColourTable> colours = uiThemeIn(*content, path, &problem);
    if (colours && found.content.uiTheme().isEmpty())
        found.content.setUiTheme(written(*colours, QString()));
    else if (!colours)
        found.content.setUiTheme({});
    if (!found.content.programs().isEmpty() || !found.content.uiTheme().isEmpty() || !found.content.editorThemes().isEmpty())
        found.kind = CFoundFile::Kind::ChronoFile;
    return found;
}

QVariantMap CExchange::look(const QString& path, bool hasSettings, bool hasShortcuts)
{
    m_file = find(path);
    const QString shown = QDir::toNativeSeparators(path);
    if (m_file.kind == CFoundFile::Kind::Unreadable)
        return {{QStringLiteral("problem"), tr("The file can't be read.\n\n%1").arg(shown)}};
    if (m_file.kind == CFoundFile::Kind::Nothing)
        return {{QStringLiteral("problem"), tr("This file has nothing that %1 can import, or it is damaged.\n\n%2").arg(programName(), shown)}};
    QVariantList parts;
    QVariantList themes;
    for (const FilePart part : allParts) {
        bool isThere = false;
        switch (part) {
        case FilePart::Settings: isThere = hasSettings && !m_file.content.settings(programName()).isEmpty(); break;
        case FilePart::UiTheme: isThere = !m_file.content.uiTheme().isEmpty(); break;
        case FilePart::EditorThemes: isThere = hasOwn(part) && !m_file.content.editorThemes().isEmpty(); break;
        case FilePart::Shortcuts: isThere = hasShortcuts && (m_file.shortcuts || !m_file.content.shortcuts(programName()).isEmpty()); break;
        case FilePart::UserLanguages: isThere = hasOwn(part) && !m_file.content.userLanguages(programName()).isEmpty(); break;
        }
        if (!isThere)
            continue;
        const int number = static_cast<int>(part);
        parts.append(QVariantMap{{QStringLiteral("part"), number}, {QStringLiteral("name"), nameOf(number, m_file.content.editorThemes().size() == 1)}});
        if (part == FilePart::UiTheme || (ownParts() != nullptr && ownParts()->canPreview(part)))
            themes.append(number);
    }
    const QString made = import_sentences::whatItIs(m_file);
    const QString unusable = import_sentences::unusable(m_file, programName(), hasOwn(FilePart::EditorThemes), hasOwn(FilePart::UserLanguages));
    if (parts.isEmpty())
        return {{QStringLiteral("nothing"), QStringList({made, unusable}).join(QLatin1Char(' ')).trimmed()}};
    return {{QStringLiteral("made"), made}, {QStringLiteral("unusable"), unusable}, {QStringLiteral("parts"), parts}, {QStringLiteral("themes"), themes}};
}

QVariantMap CExchange::valuesIn(int part) const
{
    CImportedSettings given;
    if (part == Shortcuts && m_file.shortcuts)
        given = m_file.shortcuts();
    else if (part == Shortcuts)
        given.values = m_file.content.shortcuts(programName()).toVariantMap();
    else
        given.values = CSettingsFile::values(m_file.content.settings(programName()), given.skipped);
    return {{QStringLiteral("values"), given.values}, {QStringLiteral("skipped"), given.skipped}, {QStringLiteral("notes"), given.notes}};
}

std::optional<ColourTable> CExchange::coloursInFile() const
{
    QString problem;
    return uiThemeIn(QJsonDocument(QJsonObject{{QLatin1String(uiThemeSection), m_file.content.uiTheme()}}).toJson(), QString(), &problem);
}

void CExchange::preview(const QVariantList& parts)
{
    const QList<FilePart> wanted = partsFrom(parts);
    CProgram* program = CProgram::instance();
    const bool isWanted = wanted.contains(FilePart::UiTheme);
    if (isWanted && !m_before) {
        if (const std::optional<ColourTable> colours = coloursInFile()) {
            m_before = BeforePreview{program->theme(), program->customTheme().state()};
            program->showImportedTheme(*colours);
        }
    } else if (!isWanted && m_before) {
        program->customTheme().setState(m_before->custom);
        program->setTheme(m_before->theme);
        m_before.reset();
    }
    if (ownParts() != nullptr)
        ownParts()->preview(m_file, wanted);
}

QString CExchange::takeTheme(bool waits, bool chooses)
{
    const std::optional<ColourTable> colours = coloursInFile();
    if (!colours)
        return {};
    CProgram* program = CProgram::instance();
    if (waits) {
        program->showImportedTheme(*colours);
        return {};
    }
    CCustomUiTheme& custom = program->customTheme();
    custom.use(*colours);
    if (!custom.keep()) {
        custom.putBack();
        return notWritten(nameOf(UiTheme), custom.file());
    }
    // There is one Custom: while it is in use its new colours show, however they came in.
    if (chooses)
        program->setTheme(CProgram::Custom);
    else
        program->showTheme();
    if (chooses)
        program->save();
    return {};
}

QVariantMap CExchange::takeOwn(int part)
{
    if (ownParts() == nullptr)
        return {};
    QStringList failed;
    const QStringList notes = ownParts()->take(static_cast<FilePart>(part), m_file, failed);
    return {{QStringLiteral("notes"), notes}, {QStringLiteral("failed"), failed}};
}

QStringList CExchange::activateOwn()
{
    QStringList failed;
    if (ownParts() != nullptr)
        ownParts()->activate(failed);
    return failed;
}

QString CExchange::settingsProblem(int part)
{
    const QString file = CProgram::instance()->settingsNotWritten();
    return file.isEmpty() ? QString() : notWritten(nameOf(part), file);
}

int CExchange::countMissing(const QVariantMap& given, const QVariantMap& taken)
{
    CPassingSettings asked;
    CPassingSettings used;
    CSettingsFile::putAll(given, asked.settings());
    CSettingsFile::putAll(taken, used.settings());
    return CSettingsFile::countMissing(asked.settings(), used.settings());
}

ExportFile CExchange::exported(const QList<FilePart>& parts, QStringList& notes) const
{
    ExportFile file;
    const CCustomUiTheme& custom = CProgram::instance()->customTheme();
    for (const FilePart part : parts) {
        if (part == FilePart::Settings)
            file.setSettings(programName(), jsonOf(m_settings));
        else if (part == FilePart::Shortcuts)
            file.setShortcuts(programName(), jsonOf(m_shortcuts));
        else if (part == FilePart::UiTheme && custom.isThere())
            file.setUiTheme(QJsonDocument::fromJson(uiThemeJson({}, *custom.colours(), programName(), CProgram::instance()->version())).object()
                                .value(QLatin1String(uiThemeSection)).toObject());
        else if (hasOwn(part))
            notes += ownParts()->exportTo(file, part);
    }
    return file;
}

QVariantMap CExchange::collect(const QVariantMap& settings, const QVariantMap& shortcuts)
{
    m_settings = settings;
    m_shortcuts = shortcuts;
    QStringList unused;
    const ExportFile all = exported(allParts, unused);
    QVariantList parts;
    const auto offer = [&parts](Part part, const QJsonObject& content) {
        if (!content.isEmpty())
            parts.append(QVariantMap{{QStringLiteral("part"), static_cast<int>(part)}, {QStringLiteral("name"), nameOf(part)}});
    };
    offer(Settings, all.settings(programName()));
    offer(UiTheme, all.uiTheme());
    offer(EditorThemes, all.editorThemes());
    offer(Shortcuts, all.shortcuts(programName()));
    offer(UserLanguages, all.userLanguages(programName()));
    return {{QStringLiteral("parts"), parts}};
}

QStringList CExchange::choose(const QVariantList& parts)
{
    QStringList notes;
    m_toWrite = exported(partsFrom(parts), notes);
    return notes;
}

QString CExchange::proposedName()
{
    //: The name of a file: program and date.
    return tr("%1 %2").arg(programName(), QDate::currentDate().toString(Qt::ISODate)) + QStringLiteral(".json");
}

QVariantMap CExchange::present(const QString& path)
{
    const std::optional<QByteArray> content = contentOf(path);
    std::optional<ExportFile> present = content ? ExportFile::read(*content, QFileInfo(path).completeBaseName()) : std::nullopt;
    if (present && ownParts() != nullptr)
        ownParts()->update(*present);
    const QString indent = QStringLiteral("    ");
    const auto withParts = [&indent](const QString& sentence, const ExportFile& file) {
        return sentence + QLatin1Char('\n') + indent + linesOf(file).join(QLatin1Char('\n') + indent);
    };
    QStringList paragraphs{tr("There is already a file \"%1\".").arg(QFileInfo(path).fileName())};
    paragraphs.append(present ? withParts(tr("The file has:"), *present)
                              : tr("It isn't a file of a Chrono program, or it can't be read, so nothing can be added to it."));
    paragraphs.append(withParts(tr("You export:"), m_toWrite));
    if (present)
        paragraphs.append(tr("Merge adds what you export to the file, in the place of the same parts. Everything else in the file stays."));
    return {{QStringLiteral("text"), paragraphs.join(QStringLiteral("\n\n"))}, {QStringLiteral("canMerge"), present.has_value()}};
}

QString CExchange::write(const QString& path, bool merges)
{
    ExportFile file = m_toWrite;
    if (merges) {
        const std::optional<QByteArray> content = contentOf(path);
        std::optional<ExportFile> present = content ? ExportFile::read(*content, QFileInfo(path).completeBaseName()) : std::nullopt;
        if (!present)
            return tr("It isn't a file of a Chrono program, or it can't be read, so nothing can be added to it.");
        if (ownParts() != nullptr)
            ownParts()->update(*present);
        present->merge(file);
        file = *present;
    }
    return file.write(path, programName());
}

} // namespace chrono_quick
