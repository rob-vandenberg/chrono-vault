// SPDX-License-Identifier: AGPL-3.0-only
//
// Chrono Vault, a password manager.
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

#include "app_setup.h"

#include "program_shortcuts.h"
#include "settings_files.h"
#include "version.h"

#include "chrono_quick/look/ui_theme_file.h"
#include "chrono_quick/program/c_program.h"
#include "chrono_quick/program/program_settings.h"
#include "chrono_quick/sections_window/c_shortcuts.h"

#include <QDataStream>
#include <QFile>
#include <QFontDatabase>
#include <QGuiApplication>
#include <QIcon>
#include <QLocale>
#include <QRect>
#include <QSettings>
#include <QTranslator>
#include <QWindow>

// --- Version ------------------------------------------------------------
// app_setup.cpp 2.0.154

// --- Version history ----------------------------------------------------
// v2.0.154: Thirteen languages; the first start in that of the computer (D-091)
// v2.0.151: The windows and their look from the Chrono Quick Library; the settings of version 1 taken over
// v0.2.55: 10 points on every system (the owner, D-017)
// v0.2.54: The font 11 points on every system, not the system's size (the owner, D-017)
// v0.0.38: --reset and the carry-over moved out (D-026)
// v0.0.10: Chrono Vault's own style over Fusion, for the UI scaling (D-023)
// v0.0.4: Initial release

namespace chrono_vault {

namespace {

// The size and place, not maximized, in what QWidget::saveGeometry() wrote; not valid for anything else.
QRect normalPlaceIn(const QByteArray& kept)
{
    constexpr quint32 itsMark = 0x1D9D0CB;
    QDataStream stream(kept);
    stream.setVersion(QDataStream::Qt_4_0);
    quint32 mark = 0;
    quint16 major = 0;
    quint16 minor = 0;
    QRect framed;
    QRect normal;
    stream >> mark >> major >> minor >> framed >> normal;
    return stream.status() == QDataStream::Ok && mark == itsMark ? normal : QRect();
}

// The settings version 1 kept under names of its own, under those of the
// library. The old ones stay as they are: a version 1 on the same computer
// goes on with them.
void takeOverSettingsOfVersion1(QSettings& settings)
{
    const QString doneKey = QStringLiteral("program/took-over-version-1");
    if (settings.value(doneKey).toBool()) {
        return;
    }
    const auto carry = [&settings](const QString& from, const QString& to, const auto& changed) {
        const QVariant old = settings.value(from);
        if (old.isValid() && !settings.contains(to)) {
            settings.setValue(to, changed(old));
        }
    };
    carry(QStringLiteral("view/theme"), QStringLiteral("program/theme"), [](const QVariant& old) {
        const QString name = old.toString();
        return static_cast<int>(name == QLatin1String("light")  ? chrono_quick::CProgram::Light
                                : name == QLatin1String("dark") ? chrono_quick::CProgram::Dark
                                                                : chrono_quick::CProgram::System);
    });
    carry(QStringLiteral("view/scale"), QStringLiteral("program/scale"), [](const QVariant& old) { return old; });
    carry(QStringLiteral("updates/frequency"), QStringLiteral("update/how_often_to_check"), [](const QVariant& old) {
        const QStringList names{QStringLiteral("daily"), QStringLiteral("weekly"), QStringLiteral("monthly"), QStringLiteral("never")};
        return names.value(old.toInt(), names.constFirst());
    });
    carry(QStringLiteral("updates/skipped"), QStringLiteral("update/the_skipped_version"), [](const QVariant& old) { return old; });
    settings.beginGroup(QStringLiteral("windows"));
    const QStringList windows = settings.childGroups();
    settings.endGroup();
    for (const QString& name : windows) {
        const QString key = QStringLiteral("windows/") + name;
        const QRect place = settings.value(key + QStringLiteral("/geometry")).toRect();
        if (place.isEmpty() || settings.contains(key + QStringLiteral("-size"))) {
            continue;
        }
        // The main window keeps its size at every scaling, the others grow along.
        const double scale = name == QLatin1String("main") ? 1.0 : qMax(10, settings.value(key + QStringLiteral("/scale"), 100).toInt()) / 100.0;
        settings.setValue(key + QStringLiteral("-size"), QSizeF(place.size()) / scale);
        settings.setValue(key + QStringLiteral("-position"), place.topLeft());
        settings.setValue(key + QStringLiteral("-maximized"),
                          settings.value(key + QStringLiteral("/state")).toInt() == static_cast<int>(Qt::WindowMaximized));
        if (settings.value(key + QStringLiteral("/state")).toInt() == static_cast<int>(Qt::WindowMinimized)) {
            settings.setValue(key + QStringLiteral("-minimized"), true);
        }
    }
    // The windows for files, kept in the form of QWidget::saveGeometry().
    settings.beginGroup(QStringLiteral("fileDialogs"));
    const QStringList fileWindows = settings.childKeys();
    settings.endGroup();
    for (const QString& name : fileWindows) {
        const QRect place = normalPlaceIn(settings.value(QStringLiteral("fileDialogs/") + name).toByteArray());
        const QString key = QStringLiteral("windows/") + name;
        if (!place.isValid() || settings.contains(key + QStringLiteral("-size"))) {
            continue;
        }
        const double scale = qMax(10, settings.value(QStringLiteral("fileDialogScales/") + name, 100).toInt()) / 100.0;
        settings.setValue(key + QStringLiteral("-size"), QSizeF(place.size()) / scale);
        settings.setValue(key + QStringLiteral("-position"), place.topLeft());
    }
    settings.setValue(doneKey, true);
}

// The first start is in the language of the computer, when Chrono Vault has it; from then on the person's choice counts (D-091).
void chooseFirstLanguage(QSettings& settings)
{
    const QString key = QStringLiteral("program/language");
    if (settings.contains(key)) {
        return;
    }
    settings.setValue(key, languageFor(QLocale::system().name()));
}

// US English has a catalog of its own for "1 item" and "2 items". It lies below the catalog of the language in use, which is
// asked first and has every text, so it can stay there.
void loadEnglishPlurals()
{
    static QTranslator plurals;
    if (plurals.load(QStringLiteral(":/i18n/chrono-vault_en_US.qm"))) {
        QCoreApplication::installTranslator(&plurals);
    }
}

// Japanese is readable on a computer without a Japanese font too: the files beside the program are read only there.
void addJapaneseFontWhenMissing()
{
    if (!QFontDatabase::families(QFontDatabase::Japanese).isEmpty()) {
        return;
    }
    QString family;
    for (const QString& weight : {QStringLiteral("Regular"), QStringLiteral("Bold")}) {
        const int font = QFontDatabase::addApplicationFont(
            QStringLiteral("%1/fonts/NotoSansJP-%2.otf").arg(QCoreApplication::applicationDirPath(), weight));
        const QStringList families = QFontDatabase::applicationFontFamilies(font);
        if (family.isEmpty() && !families.isEmpty()) {
            family = families.constFirst();
        }
    }
    if (family.isEmpty()) {
        return;
    }
    for (const QChar::Script script : {QChar::Script_Han, QChar::Script_Hiragana, QChar::Script_Katakana, QChar::Script_Common}) {
        QFontDatabase::addApplicationFallbackFontFamily(script, family);
    }
}

} // namespace

QString languageFor(const QString& computer)
{
    const auto has = [](const QString& code) { return QFile::exists(QStringLiteral(":/i18n/chrono-vault_%1.qm").arg(code)); };
    // First the language with its country (en_GB, pt_PT), then the language alone (nl_BE gives nl).
    if (has(computer)) {
        return computer;
    }
    const QString alone = computer.section(QLatin1Char('_'), 0, 0);
    if (has(alone)) {
        return alone;
    }
    // Norwegian without its written form is Bokmål.
    return alone == QLatin1String("no") && has(QStringLiteral("nb")) ? QStringLiteral("nb") : QStringLiteral("en_US");
}

void startProgram(QSettings& settings)
{
    takeOverSettingsOfVersion1(settings);
    chooseFirstLanguage(settings);
    loadEnglishPlurals();
    // The colours that only Chrono Vault has, for each kind of theme; a theme can give its own.
    chrono_quick::useApplicationColours(QStringLiteral(":/ui-themes/chrono-vault-dark.json"), QStringLiteral(":/ui-themes/chrono-vault-light.json"),
                                        QStringLiteral(":/ui-themes/chrono-vault-high-contrast-dark.json"),
                                        QStringLiteral(":/ui-themes/chrono-vault-high-contrast-light.json"));
    chrono_quick::CProgram::start({.name = QStringLiteral("Chrono Vault"),
                                   .version = programVersion(),
                                   .repository = QStringLiteral("rob-vandenberg/chrono-vault"),
                                   .firstReleaseYear = 2026,
                                   .icon = QStringLiteral(":/icons/chrono-vault.svg"),
                                   .licenseFile = QStringLiteral(":/licences/AGPL-3.0.txt"),
                                   .settings = &settings,
                                   .translations = QStringLiteral(":/i18n/chrono-vault_"),
                                   .settingsGroup = QStringLiteral("program"),
                                   .hasUpdater = true,
                                   .isThemeOfAll = true,
                                   .hasLanguages = true});
    static ProgramShortcuts shortcuts(&settings);
    chrono_quick::CShortcuts::setProgram(&shortcuts);
    QFontDatabase::addApplicationFont(QStringLiteral(":/fonts/NotoSansMono-Regular.ttf"));
    addJapaneseFontWhenMissing();
}

void showMainWindow(QWindow* window, bool startMinimized, bool trayAvailable)
{
    if (!window) {
        return;
    }
    // Left minimized, it comes back minimized (D-020); its size, its place and whether it was maximized are the library's.
    const QString key = QStringLiteral("windows/main-minimized");
    const bool wasMinimized = SettingsFile().value(key).toBool();
    const auto keep = [window, key]() {
        if (window->isVisible() && !chrono_quick::areSettingsDeleted()) {
            SettingsFile().setValue(key, window->windowStates().testFlag(Qt::WindowMinimized));
        }
    };
    QObject::connect(window, &QWindow::windowStateChanged, window, keep);
    QObject::connect(window, &QWindow::visibleChanged, window, keep); // brought back from the tray
    if (startMinimized && trayAvailable) {
        return; // it waits in the tray
    }
    if (startMinimized || wasMinimized) {
        window->setWindowStates(window->windowStates() | Qt::WindowMinimized); // maximized again afterwards, if it was
        window->setVisible(true);
    } else {
        QMetaObject::invokeMethod(window, "open"); // as it was left (D-020)
    }
}

QIcon programIcon()
{
    return QIcon(QStringLiteral(":/icons/chrono-vault.svg"));
}

} // namespace chrono_vault
