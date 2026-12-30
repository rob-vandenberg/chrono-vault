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

#include "chrono_quick/look/c_colours.h"
#include "chrono_quick/look/c_custom_ui_theme.h"
#include "chrono_quick/look/theme.h"
#include "chrono_quick/updates/c_updater.h"

#include <QObject>
#include <QTranslator>
#include <QUrl>
#include <QVariantMap>
#include <QtQml/qqmlregistration.h>

#include <functional>
#include <memory>

// --- Version ------------------------------------------------------------
// c_program.h 0.0.14

// --- Version history ----------------------------------------------------
// v0.0.14: fontScaling
// v0.0.11: The first start and Restore Defaults take the language of the computer
// v0.0.10: textsChanged()
// v0.0.4: A restart taken back when the program stays
// v0.0.2: Initial release

class QJSEngine;
class QQmlEngine;
class QSettings;

namespace chrono_quick {



// What a program tells the library about itself, once, before its first window.
struct ProgramFacts
{
    QString name;           // the display name, as in "Chrono Example"
    QString version;        // without "v" in front
    QString repository;     // on GitHub, as in "owner/name"; empty: no link and no updates
    int firstReleaseYear = 0;
    QString icon;           // the application icon, ":/art/chrono-example.svg"
    QString licenseFile;    // the full path of the file LICENSE of the installation package
    QSettings* settings = nullptr;  // outlives the program's windows
    // The beginning of the names of its translations: ":/i18n/chrono-example_" for ":/i18n/chrono-example_nl.qm". Empty: English only.
    QString translations;
    // The names in the settings of what General keeps: "<group>/language", "<group>/theme", "<group>/scale", "<group>/fontScaling".
    QString settingsGroup = QStringLiteral("program");
    bool hasUpdater = true;
    // Whether the theme is that of the whole program; false for a program that gives its windows colours of their own (`colours`).
    bool isThemeOfAll = true;
    // Without a kept choice the program starts in the language of the computer, when it is one of the library's; else in US English.
    // Whether the languages of the library can be chosen; a program in English only leaves them out.
    bool hasLanguages = true;
};

// The program: what it is, and its language, theme, UI scaling, font scaling and updates, which Preferences > General shows. Every change is in use at
// once in the whole program; save() keeps it, revert() puts back what was kept.
class CProgram : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(QString name READ name CONSTANT)
    Q_PROPERTY(QString version READ version CONSTANT)
    Q_PROPERTY(QString repositoryUrl READ repositoryUrl CONSTANT)
    Q_PROPERTY(int firstReleaseYear READ firstReleaseYear CONSTANT)
    Q_PROPERTY(QUrl icon READ icon CONSTANT)
    Q_PROPERTY(QString licenseText READ licenseText CONSTANT)
    Q_PROPERTY(QVariantList languages READ languages NOTIFY changed)
    Q_PROPERTY(QString language READ language WRITE setLanguage NOTIFY changed)
    Q_PROPERTY(ThemeChoice theme READ theme WRITE setTheme NOTIFY changed)
    Q_PROPERTY(int scale READ scale WRITE setScale NOTIFY changed)
    // Whole points more or less than the 10 points of the program's text, -4 to 8.
    Q_PROPERTY(int fontScaling READ fontScaling WRITE setFontScaling NOTIFY changed)
    Q_PROPERTY(bool hasCustomTheme READ hasCustomTheme NOTIFY changed)
    Q_PROPERTY(CColours* colours READ colours CONSTANT)
    Q_PROPERTY(CUpdater* updater READ updater CONSTANT)
    // CUpdateCheck::HowOften.
    Q_PROPERTY(int howOften READ howOften WRITE setHowOften NOTIFY changed)
    Q_PROPERTY(bool hasChanges READ hasChanges NOTIFY changed)

public:
    // The numbers are kept in settings: a new one comes last.
    enum ThemeChoice { Light, Dark, System, HighContrastLight, HighContrastDark, Custom };
    Q_ENUM(ThemeChoice)

    static CProgram* instance();
    static CProgram* create(QQmlEngine* engine, QJSEngine* script);
    // Puts the look, the kept language, theme and scaling in use. main() calls it before it loads its first window.
    static void start(const ProgramFacts& facts);
    // The program's own translations are loaded again in every engine that shows windows.
    static void follow(QQmlEngine* engine);

    const ProgramFacts& facts() const { return m_facts; }
    QString name() const { return m_facts.name; }
    QString version() const { return m_facts.version; }
    QString repositoryUrl() const;
    int firstReleaseYear() const { return m_facts.firstReleaseYear; }
    QUrl icon() const;
    QString licenseText() const;

    // The language in use first, the others by name.
    QVariantList languages() const;
    QString language() const { return m_inUse.language; }
    void setLanguage(const QString& code);
    ThemeChoice theme() const { return m_inUse.theme; }
    void setTheme(ThemeChoice theme);
    int scale() const { return m_inUse.scale; }
    void setScale(int percent);
    int fontScaling() const { return m_inUse.fontScaling; }
    void setFontScaling(int points);
    bool hasCustomTheme() const { return m_custom->isThere(); }
    CCustomUiTheme& customTheme() { return *m_custom; }
    CColours* colours() const { return m_colours; }
    CUpdater* updater() const { return m_updater; }
    int howOften() const { return m_inUse.howOften; }
    void setHowOften(int how);
    bool hasChanges() const;

    // One step down (-1) or up (1), or back to 100% (0), and kept at once: the program's own keys and menu for the UI scaling.
    Q_INVOKABLE void stepScale(int direction);
    // The user cancelled the end of the program: a restart that was asked for is taken back.
    Q_INVOKABLE static void stay();
    // "" when it is all kept, else the file that can't be written.
    Q_INVOKABLE QString save();
    // Writes the settings to the disk now: "" when that went well, else their file.
    Q_INVOKABLE QString settingsNotWritten() const;
    Q_INVOKABLE void revert();
    Q_INVOKABLE void restoreDefaults();
    // For Export and Import: by the names in the settings.
    Q_INVOKABLE QVariantMap values() const;
    Q_INVOKABLE void use(const QVariantMap& values);
    // Puts these colours in use as the theme Custom, without keeping them.
    void showImportedTheme(const ColourTable& colours);
    // The theme in use, or the colours of Custom, were changed by something else: shows them.
    void showTheme();
    // Deletes every setting of the program; the program then starts again (restartRequested).
    Q_INVOKABLE void factoryReset();
    Q_INVOKABLE void openRepository() const;

signals:
    void changed();
    // The language is another one, and its catalogs are in use: a text that C++ gives to QML is asked again.
    void textsChanged();
    // Before the settings are deleted: the program can delete what else belongs to a reset.
    void settingsDeleted();
    // The program ends its work and calls CProgramRestart; its main() starts it again.
    void restartRequested();

private:
    CProgram();
    void read();
    void useLanguage();
    QString firstLanguage() const;
    ::chrono_quick::Theme look() const;
    bool isLanguage(const QString& code) const;
    QString key(const char* what) const;

    struct Values
    {
        QString language = QStringLiteral("en_US");
        ThemeChoice theme = System;
        int scale = 100;
        int fontScaling = 0;
        int howOften = 0;
        bool operator==(const Values&) const = default;
    };
    void put(const Values& values);

    ProgramFacts m_facts;
    Values m_inUse;
    Values m_saved;
    std::unique_ptr<CCustomUiTheme> m_custom;
    CColours* m_colours;
    CUpdater* m_updater = nullptr;
    QTranslator m_ownTexts;
    QTranslator m_libraryTexts;
    QTranslator m_qtTexts;
    QList<QPointer<QQmlEngine>> m_engines;
};

} // namespace chrono_quick
