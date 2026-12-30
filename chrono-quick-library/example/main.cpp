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
#include "chrono_quick/program/qt_arguments.h"
#include "chrono_quick/program_restart/c_program_restart.h"
#include "chrono_quick/sections_window/c_command_keys.h"
#include "chrono_quick/sections_window/c_shortcuts.h"
#include "chrono_quick/updates/c_updater.h"

#include <QCommandLineParser>
#include <QGuiApplication>
#include <QImage>
#include <QQmlApplicationEngine>
#include <QQuickWindow>
#include <QTimer>
#include <QtQml/QQmlExtensionPlugin>

// --- Version ------------------------------------------------------------
// main.cpp 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

Q_IMPORT_QML_PLUGIN(Chrono_QuickPlugin)

// Shows every control and window of the library. With --picture it saves a picture of its window and ends.
int main(int argc, char* argv[])
{
    chrono_quick::QtArguments arguments(argc, argv);
    QGuiApplication application(arguments.count(), arguments.values());
    QCommandLineParser options;
    options.addOption({QStringLiteral("theme"), QStringLiteral("light, dark, high-contrast-light or high-contrast-dark."), QStringLiteral("name")});
    options.addOption({QStringLiteral("scale"), QStringLiteral("The UI scaling."), QStringLiteral("percent")});
    options.addOption({QStringLiteral("language"), QStringLiteral("The language."), QStringLiteral("code")});
    options.addOption({QStringLiteral("window"), QStringLiteral("Open this window: preferences, shortcuts, about, open, save, folder, parts."), QStringLiteral("name")});
    options.addOption({QStringLiteral("picture"), QStringLiteral("Save a picture of the window and end."), QStringLiteral("file")});
    options.addOption({QStringLiteral("license"), QStringLiteral("The license file."), QStringLiteral("file")});
    options.parse(QStringList(argv, argv + argc));

    QSettings settings(QStringLiteral("chrono-quick-example"), QStringLiteral("chrono-quick-example"));
    using namespace chrono_quick;
    CProgram::start({.name = QStringLiteral("Chrono Example"), .version = QStringLiteral("1.0.0"), .repository = QStringLiteral("owner/chrono-example"),
                     .firstReleaseYear = 2026, .icon = QStringLiteral(":/chrono_quick/icons-light/file.svg"),
                     .licenseFile = options.value(QStringLiteral("license")), .settings = &settings});
    CProgram* program = CProgram::instance();
    const QStringList themes{QStringLiteral("light"), QStringLiteral("dark"), QStringLiteral("system"), QStringLiteral("high-contrast-light"),
                             QStringLiteral("high-contrast-dark")};
    if (const qsizetype theme = themes.indexOf(options.value(QStringLiteral("theme"))); theme >= 0)
        program->setTheme(static_cast<CProgram::ThemeChoice>(theme));
    if (options.isSet(QStringLiteral("scale")))
        program->setScale(options.value(QStringLiteral("scale")).toInt());
    if (options.isSet(QStringLiteral("language")))
        program->setLanguage(options.value(QStringLiteral("language")));
    program->save();
    using Action = CShortcutProgram::Action;
    CCommandKeys keys([] { return QList<Action>{{QStringLiteral("open"), QStringLiteral("File"), QStringLiteral("Open")},
                                                {QStringLiteral("save"), QStringLiteral("File"), QStringLiteral("Save")},
                                                {QStringLiteral("copy"), QStringLiteral("Edit"), QStringLiteral("Copy")},
                                                {QStringLiteral("comment"), QStringLiteral("Edit"), QStringLiteral("Comment")},
                                                {QStringLiteral("other"), QStringLiteral("Edit"), QStringLiteral("A command without a key")}}; },
                      {{QStringLiteral("open"), {QStringLiteral("Ctrl+O")}}, {QStringLiteral("save"), {QStringLiteral("Ctrl+S"), QStringLiteral("Ctrl+Shift+S")}},
                       {QStringLiteral("copy"), {QStringLiteral("Ctrl+C")}}, {QStringLiteral("comment"), {QStringLiteral("Ctrl+K, Ctrl+C")}}},
                      &settings);
    CShortcuts::setProgram(&keys);
    QObject::connect(program, &CProgram::restartRequested, [] { CProgramRestart::ask(); QCoreApplication::quit(); });
    QObject::connect(program->updater(), &CUpdater::restartRequested, [] {
        CProgramRestart::ask({}, CProgram::instance()->updater()->installedProgramFile());
        QCoreApplication::quit();
    });
    QObject::connect(program->updater(), &CUpdater::quitRequested, [] { QCoreApplication::quit(); });
    QQmlApplicationEngine engine;
    engine.loadFromModule("Chrono.QuickExample", "Main");
    if (engine.rootObjects().isEmpty())
        return 1;
    QVariant shown = QVariant::fromValue(engine.rootObjects().constFirst());
    if (options.isSet(QStringLiteral("window")))
        QMetaObject::invokeMethod(engine.rootObjects().constFirst(), "show_", Q_RETURN_ARG(QVariant, shown),
                                  Q_ARG(QVariant, options.value(QStringLiteral("window"))));
    if (options.isSet(QStringLiteral("picture"))) {
        auto* window = qobject_cast<QQuickWindow*>(shown.value<QObject*>());
        QTimer::singleShot(900, window, [window, &options] {
            QCoreApplication::exit(window->grabWindow().save(options.value(QStringLiteral("picture"))) ? 0 : 1);
        });
    }
    const int result = QGuiApplication::exec();
    CProgramRestart::run();
    return result;
}
