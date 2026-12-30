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
#include "chrono_quick/program/c_program.h"

#include "chrono_quick/look/library_look.h"
#include "chrono_quick/look/program_font.h"
#include "chrono_quick/look/program_scale.h"
#include "chrono_quick/program/program_settings.h"
#include "chrono_quick/program_restart/c_program_restart.h"
#include "chrono_quick/regional_formats/c_regional_formats.h"
#include "chrono_quick/updates/c_updater.h"

#include <QDesktopServices>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QGuiApplication>
#include <QIcon>
#include <QLibraryInfo>
#include <QQmlEngine>
#include <QSettings>
#include <QStandardPaths>
#include <QStyleHints>

#include <algorithm>

// --- Version ------------------------------------------------------------
// c_program.cpp 0.0.14

// --- Version history ----------------------------------------------------
// v0.0.14: fontScaling
// v0.0.11: The first start and Restore Defaults take the language of the computer
// v0.0.10: A text of C++ shown in QML follows a change of language at once
// v0.0.4: A restart taken back when the program stays
// v0.0.3: After a factory reset no window writes its place
// v0.0.2: Initial release

namespace chrono_quick {

namespace {

const QString english = QStringLiteral("en_US");
constexpr int standardScale = 100;

struct Language
{
    QString code;
    QString name; // in the language itself, never translated
};

const QList<Language>& allLanguages()
{
    static const QList<Language> all{{QStringLiteral("da"), QStringLiteral("Dansk")},
                                     {QStringLiteral("de"), QStringLiteral("Deutsch")},
                                     {QStringLiteral("en_GB"), QStringLiteral("English (United Kingdom)")},
                                     {english, QStringLiteral("English (United States)")},
                                     {QStringLiteral("es"), QStringLiteral("Español")},
                                     {QStringLiteral("fr"), QStringLiteral("Français")},
                                     {QStringLiteral("it"), QStringLiteral("Italiano")},
                                     {QStringLiteral("nl"), QStringLiteral("Nederlands")},
                                     {QStringLiteral("nb"), QStringLiteral("Norsk bokmål")},
                                     {QStringLiteral("pt_PT"), QStringLiteral("Português (Portugal)")},
                                     {QStringLiteral("fi"), QStringLiteral("Suomi")},
                                     {QStringLiteral("sv"), QStringLiteral("Svenska")},
                                     {QStringLiteral("ja"), QStringLiteral("日本語")}};
    return all;
}

// The file of the theme Custom, named like that of the settings.
QString besideSettings(const QSettings* settings)
{
    if (settings == nullptr)
        return {};
#ifdef Q_OS_WIN
    // In the registry there is no file to stand beside.
    if (settings->format() == QSettings::NativeFormat) {
        return QStringLiteral("%1/%2/%3-custom-theme.json").arg(QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation),
                                                               settings->organizationName(), settings->applicationName());
    }
#endif
    const QFileInfo file(settings->fileName());
    return file.dir().filePath(file.completeBaseName() + QStringLiteral("-custom-theme.json"));
}

} // namespace

CProgram::CProgram() : m_custom(std::make_unique<CCustomUiTheme>()), m_colours(new CColours(ColourTable(coloursOf(::chrono_quick::Theme::System)), this)) {}

CProgram* CProgram::instance()
{
    static CProgram* const program = new CProgram;
    return program;
}

CProgram* CProgram::create(QQmlEngine* engine, QJSEngine* script)
{
    Q_UNUSED(script);
    QQmlEngine::setObjectOwnership(instance(), QQmlEngine::CppOwnership);
    follow(engine);
    return instance();
}

void CProgram::follow(QQmlEngine* engine)
{
    if (!instance()->m_engines.contains(engine))
        instance()->m_engines.append(engine);
}

void CProgram::start(const ProgramFacts& facts)
{
    CProgram* program = instance();
    program->m_facts = facts;
    setProgramSettings(facts.settings);
    useLibraryLook();
    if (!facts.icon.isEmpty())
        QGuiApplication::setWindowIcon(QIcon(facts.icon));
    program->m_custom = facts.settings != nullptr ? std::make_unique<CCustomUiTheme>(besideSettings(facts.settings), facts.name)
                                                  : std::make_unique<CCustomUiTheme>();
    if (facts.hasUpdater && !facts.repository.isEmpty() && facts.settings != nullptr && program->m_updater == nullptr) {
        program->m_updater = new CUpdater({facts.name, facts.repository, facts.version}, *facts.settings, program);
        connect(program->m_updater, &CUpdater::restartRequested, program, &CProgram::restartRequested);
        connect(program, &CProgram::textsChanged, program->m_updater, &CUpdater::textsChanged);
    }
    program->read();
    // With System the program follows the desktop when it switches between light and dark.
    connect(QGuiApplication::styleHints(), &QStyleHints::colorSchemeChanged, program, [program] {
        if (program->theme() == System)
            program->showTheme();
    });
}

QString CProgram::key(const char* what) const
{
    return m_facts.settingsGroup + QLatin1Char('/') + QLatin1String(what);
}

void CProgram::read()
{
    Values kept;
    kept.language = firstLanguage();
    if (m_facts.settings != nullptr) {
        const QSettings& settings = *m_facts.settings;
        if (const QString language = settings.value(key("language")).toString(); isLanguage(language))
            kept.language = language;
        const int theme = settings.value(key("theme"), static_cast<int>(System)).toInt();
        if (theme >= Light && (theme < Custom || (theme == Custom && hasCustomTheme())))
            kept.theme = static_cast<ThemeChoice>(theme);
        kept.scale = validProgramScale(settings.value(key("scale"), standardScale).toInt());
        kept.fontScaling = validFontScaling(settings.value(key("fontScaling"), 0).toInt());
    }
    if (m_updater != nullptr)
        kept.howOften = static_cast<int>(m_updater->howOften());
    m_inUse = kept;
    m_saved = kept;
    showTheme();
    setProgramScale(kept.scale);
    setProgramFontScaling(kept.fontScaling);
    useLanguage();
}

// That of the computer, by its exact name or, for one that has a single form here, by its language alone: "nl_BE" is Dutch, but Brazilian
// Portuguese and Australian English are not one of ours.
QString CProgram::firstLanguage() const
{
    if (!m_facts.hasLanguages || m_facts.translations.isEmpty())
        return english;
    // The one of its windows, which can be another than that of its dates and numbers.
    const QStringList shown = QLocale::system().uiLanguages();
    const QString computer = shown.isEmpty() ? QString() : QLocale(shown.first()).name();
    if (isLanguage(computer))
        return computer;
    const QString alone = computer.section(QLatin1Char('_'), 0, 0);
    // "no" is the older name of "nb".
    const QString code = alone == QLatin1String("no") || alone == QLatin1String("nn") ? QStringLiteral("nb") : alone;
    return isLanguage(code) ? code : english;
}

bool CProgram::isLanguage(const QString& code) const
{
    return m_facts.hasLanguages
           && std::any_of(allLanguages().cbegin(), allLanguages().cend(), [&code](const Language& each) { return each.code == code; });
}

QString CProgram::repositoryUrl() const
{
    return m_facts.repository.isEmpty() ? QString() : QStringLiteral("https://github.com/") + m_facts.repository;
}

QUrl CProgram::icon() const
{
    return m_facts.icon.startsWith(QLatin1Char(':')) ? QUrl(QStringLiteral("qrc") + m_facts.icon) : QUrl(m_facts.icon);
}

QString CProgram::licenseText() const
{
    QFile file(m_facts.licenseFile);
    return file.open(QIODevice::ReadOnly) ? QString::fromUtf8(file.readAll()).replace(QLatin1String("\r\n"), QLatin1String("\n")) : QString();
}

QVariantList CProgram::languages() const
{
    if (!m_facts.hasLanguages)
        return {};
    QList<Language> all = allLanguages();
    std::sort(all.begin(), all.end(), [this](const Language& a, const Language& b) {
        if ((a.code == language()) != (b.code == language()))
            return a.code == language();
        return QString::localeAwareCompare(a.name, b.name) < 0;
    });
    QVariantList list;
    for (const Language& each : std::as_const(all))
        list.append(QVariantMap{{QStringLiteral("code"), each.code}, {QStringLiteral("name"), each.name}});
    return list;
}

void CProgram::setLanguage(const QString& code)
{
    if (code == m_inUse.language || !isLanguage(code))
        return;
    m_inUse.language = code;
    useLanguage();
    emit textsChanged();
    emit changed();
}

void CProgram::useLanguage()
{
    CRegionalFormats::setProgramLanguage(m_inUse.language);
    for (QTranslator* each : {&m_qtTexts, &m_libraryTexts, &m_ownTexts})
        QCoreApplication::removeTranslator(each);
    // US English is written in the code.
    if (m_inUse.language != english) {
        // The program's own texts last: they are asked first.
        if (m_qtTexts.load(QStringLiteral("qtbase_%1").arg(m_inUse.language), QLibraryInfo::path(QLibraryInfo::TranslationsPath)))
            QCoreApplication::installTranslator(&m_qtTexts);
        if (m_libraryTexts.load(QStringLiteral(":/chrono_quick/i18n/chrono-quick-library_%1").arg(m_inUse.language)))
            QCoreApplication::installTranslator(&m_libraryTexts);
        if (!m_facts.translations.isEmpty() && m_ownTexts.load(m_facts.translations + m_inUse.language))
            QCoreApplication::installTranslator(&m_ownTexts);
    }
    for (const QPointer<QQmlEngine>& engine : std::as_const(m_engines)) {
        if (engine != nullptr)
            engine->retranslate();
    }
}

void CProgram::setTheme(ThemeChoice theme)
{
    if (theme == Custom && !hasCustomTheme())
        return;
    m_inUse.theme = theme;
    showTheme();
}

::chrono_quick::Theme CProgram::look() const
{
    switch (m_inUse.theme) {
    case Light: return ::chrono_quick::Theme::Light;
    case Dark: return ::chrono_quick::Theme::Dark;
    case HighContrastLight: return ::chrono_quick::Theme::HighContrastLight;
    case HighContrastDark: return ::chrono_quick::Theme::HighContrastDark;
    case Custom: return ::chrono_quick::Theme::Custom;
    case System: break;
    }
    return ::chrono_quick::Theme::System;
}

void CProgram::showTheme()
{
    setCustomColours(m_custom->colours());
    const ColourTable colours = coloursOf(look());
    m_colours->setTable(colours);
    if (m_facts.isThemeOfAll)
        useColours(colours);
    emit changed();
}

void CProgram::showImportedTheme(const ColourTable& colours)
{
    m_custom->use(colours);
    m_inUse.theme = Custom;
    showTheme();
}

void CProgram::setScale(int percent)
{
    setProgramScale(percent);
    if (m_inUse.scale == programScale())
        return;
    m_inUse.scale = programScale();
    emit changed();
}

void CProgram::setFontScaling(int points)
{
    setProgramFontScaling(points);
    if (m_inUse.fontScaling == programFontScaling())
        return;
    m_inUse.fontScaling = programFontScaling();
    emit changed();
}

void CProgram::stepScale(int direction)
{
    setScale(direction == 0 ? standardScale : m_inUse.scale + direction * programScaleStep);
    m_saved.scale = m_inUse.scale;
    if (m_facts.settings != nullptr)
        m_facts.settings->setValue(key("scale"), m_inUse.scale);
    emit changed();
}

void CProgram::setHowOften(int how)
{
    if (how == m_inUse.howOften)
        return;
    m_inUse.howOften = how;
    emit changed();
}

bool CProgram::hasChanges() const
{
    return !(m_inUse == m_saved) || m_custom->isNew();
}

QString CProgram::save()
{
    const bool isKept = m_custom->keep();
    if (m_updater != nullptr)
        m_updater->setHowOften(static_cast<CUpdater::HowOften>(m_inUse.howOften));
    const ThemeChoice before = m_saved.theme;
    m_saved = m_inUse;
    if (!isKept)
        m_saved.theme = before; // it still waits to be kept or put back
    if (m_facts.settings != nullptr) {
        if (m_facts.hasLanguages)
            m_facts.settings->setValue(key("language"), m_saved.language);
        m_facts.settings->setValue(key("theme"), static_cast<int>(m_saved.theme));
        m_facts.settings->setValue(key("scale"), m_saved.scale);
        m_facts.settings->setValue(key("fontScaling"), m_saved.fontScaling);
    }
    emit changed();
    return isKept ? QString() : QDir::toNativeSeparators(m_custom->file());
}

QString CProgram::settingsNotWritten() const
{
    if (m_facts.settings == nullptr)
        return {};
    m_facts.settings->sync();
    // Qt keeps the first error of a QSettings for good, so another one of the same file says how it is now.
    QSettings now(m_facts.settings->fileName(), m_facts.settings->format());
    now.sync();
    return m_facts.settings->isWritable() && now.status() == QSettings::NoError ? QString() : QDir::toNativeSeparators(m_facts.settings->fileName());
}

void CProgram::put(const Values& values)
{
    m_inUse.howOften = values.howOften;
    setLanguage(values.language);
    setScale(values.scale);
    setFontScaling(values.fontScaling);
    m_inUse.theme = values.theme == Custom && !hasCustomTheme() ? System : values.theme;
    showTheme();
}

void CProgram::revert()
{
    if (m_custom->isNew())
        m_custom->putBack();
    put(m_saved);
}

void CProgram::restoreDefaults()
{
    Values defaults;
    defaults.language = firstLanguage();
    put(defaults);
}

QVariantMap CProgram::values() const
{
    QVariantMap values{{key("theme"), static_cast<int>(m_inUse.theme)}, {key("scale"), m_inUse.scale},
                       {key("fontScaling"), m_inUse.fontScaling}};
    if (m_facts.hasLanguages)
        values.insert(key("language"), m_inUse.language);
    return values;
}

void CProgram::use(const QVariantMap& values)
{
    Values given = m_inUse;
    given.scale = validProgramScale(values.value(key("scale"), given.scale).toInt());
    given.fontScaling = validFontScaling(values.value(key("fontScaling"), given.fontScaling).toInt());
    if (const int theme = values.value(key("theme"), static_cast<int>(given.theme)).toInt(); theme >= Light && theme <= Custom)
        given.theme = static_cast<ThemeChoice>(theme);
    if (const QString language = values.value(key("language")).toString(); isLanguage(language))
        given.language = language;
    put(given);
}

void CProgram::factoryReset()
{
    if (m_facts.settings != nullptr) {
        m_facts.settings->clear();
        m_facts.settings->sync();
        QFile::remove(besideSettings(m_facts.settings));
        setSettingsDeleted();
    }
    emit settingsDeleted();
    emit restartRequested();
}

void CProgram::stay()
{
    CProgramRestart::takeBack();
}

void CProgram::openRepository() const
{
    if (!m_facts.repository.isEmpty())
        QDesktopServices::openUrl(QUrl(repositoryUrl()));
}

} // namespace chrono_quick
