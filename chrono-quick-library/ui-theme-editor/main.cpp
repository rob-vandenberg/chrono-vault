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
#include "click_to_find.h"
#include "editor_settings.h"
#include "last_themes.h"
#include "qt_platform.h"
#include "theme_editor.h"

#include "chrono_quick/program/c_program.h"
#include "chrono_quick/program/qt_arguments.h"
#include "chrono_quick/program_restart/c_program_restart.h"
#include "chrono_quick/sections_window/c_command_keys.h"
#include "chrono_quick/sections_window/c_shortcuts.h"

#include <QCommandLineParser>
#include <QDir>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlExtensionPlugin>
#include <QQuickWindow>
#include <QSettings>
#include <QTimer>

// --- Version ------------------------------------------------------------
// main.cpp 0.0.3

// --- Version history ----------------------------------------------------
// v0.0.3: Initial release

Q_IMPORT_QML_PLUGIN(Chrono_QuickPlugin)
Q_IMPORT_QML_PLUGIN(Chrono_UiThemeEditorPlugin)

namespace {

// What the sample page Keyboard shortcuts shows; nothing of it is kept.
QList<chrono_quick::CShortcutProgram::Action> sampleCommands()
{
    const QString file = QStringLiteral("File");
    const QString edit = QStringLiteral("Edit");
    const QString view = QStringLiteral("View");
    return {{QStringLiteral("new"), file, QStringLiteral("New")}, {QStringLiteral("open"), file, QStringLiteral("Open")},
            {QStringLiteral("save"), file, QStringLiteral("Save")}, {QStringLiteral("print"), file, QStringLiteral("Print")},
            {QStringLiteral("undo"), edit, QStringLiteral("Undo")}, {QStringLiteral("redo"), edit, QStringLiteral("Redo")},
            {QStringLiteral("find"), edit, QStringLiteral("Find")}, {QStringLiteral("toolbar"), view, QStringLiteral("Toolbar")},
            {QStringLiteral("full-screen"), view, QStringLiteral("Full screen")}};
}

} // namespace

// The UI Theme Editor: a sample main window, a sample Preferences window and the editor, all three at once. Every change in the editor
// shows at once in the two samples. "--light" starts on Light. "--picture" with a file saves a picture of "--window" and ends.
int main(int argc, char* argv[])
{
    chrono_quick::QtArguments arguments(argc, argv);
    // On Wayland through Xwayland: native Wayland lets no program place its windows.
    choosePlatform();
    QGuiApplication application(arguments.count(), arguments.values());
    QCommandLineParser options;
    options.addOption({QStringLiteral("light"), QStringLiteral("Start on Light.")});
    options.addOption({QStringLiteral("window"), QStringLiteral("The window, group or question to show in the picture."), QStringLiteral("name")});
    options.addOption({QStringLiteral("picture"), QStringLiteral("Save a picture of the window and end."), QStringLiteral("file")});
    options.parse(QStringList(argv, argv + argc));

    using namespace chrono_quick;
    int result = 0;
    {
        // Its own file: the editor made with the older library keeps its settings.
        QSettings settings(QSettings::IniFormat, QSettings::UserScope, QStringLiteral("chrono-quick-ui-theme-editor"), QStringLiteral("chrono-quick-ui-theme-editor"));
        CProgram::start({.name = QStringLiteral("UI Theme Editor"), .version = QStringLiteral(UI_THEME_EDITOR_VERSION), .repository = {}, 
                         .firstReleaseYear = 2026, .icon = QStringLiteral(":/ui-theme-editor/chrono-ui-theme-editor.svg"),
                         .licenseFile = QStringLiteral(":/ui-theme-editor/LICENSE"), .settings = &settings, .translations = {}, .hasLanguages = false});
        ThemeEditor editor(&settings);
        ThemeEditor::use(&editor);
        if (options.isSet(QStringLiteral("light")))
            editor.setDark(false);
        EditorSettings own(settings, editor);
        CCommandKeys keys(sampleCommands, {{QStringLiteral("new"), {QStringLiteral("Ctrl+N")}}, {QStringLiteral("open"), {QStringLiteral("Ctrl+O")}},
                                           {QStringLiteral("save"), {QStringLiteral("Ctrl+S")}}, {QStringLiteral("print"), {QStringLiteral("Ctrl+P")}},
                                           {QStringLiteral("undo"), {QStringLiteral("Ctrl+Z")}}, {QStringLiteral("redo"), {QStringLiteral("Ctrl+Y"), QStringLiteral("Ctrl+Shift+Z")}},
                                           {QStringLiteral("find"), {QStringLiteral("Ctrl+F")}}, {QStringLiteral("full-screen"), {QStringLiteral("F11")}}}, nullptr);
        CShortcuts::setProgram(&keys);
        const ClickToFind clickToFind(editor);
        QObject::connect(CProgram::instance(), &CProgram::restartRequested, [] { CProgramRestart::ask(); QCoreApplication::quit(); });
        QQmlApplicationEngine engine;
        engine.loadFromModule("Chrono.UiThemeEditor", "EditorWindow");
        if (engine.rootObjects().isEmpty())
            return 1;
        if (options.isSet(QStringLiteral("picture"))) {
            QVariant shown;
            QMetaObject::invokeMethod(engine.rootObjects().constFirst(), "forPicture", Q_RETURN_ARG(QVariant, shown),
                                      Q_ARG(QVariant, options.value(QStringLiteral("window"))));
            auto* window = qobject_cast<QQuickWindow*>(shown.value<QObject*>());
            QTimer::singleShot(900, window, [window, &options] {
                QCoreApplication::exit(window->grabWindow().save(options.value(QStringLiteral("picture"))) ? 0 : 1);
            });
        }
        result = QGuiApplication::exec();
    }
    CProgramRestart::run();
    return result;
}
