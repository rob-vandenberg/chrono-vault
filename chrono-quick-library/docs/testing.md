# Testing a program with this library

The library tests its own parts. A program tests what is its own: its pages, its commands and their keys, its settings, and that they work together with the windows of the library.

## Classes without a window

`QTest` as always. A test that uses `CProgram`, `CFormats` or `CShortcuts` makes a `QGuiApplication` and calls `CProgram::start()` first, with a `QSettings` in a temporary folder.

## Windows

One program runs all tests written in QML, a file at a time:

```cpp
// tests/test_in_windows.cpp
#include "chrono_quick/program/c_program.h"

#include <QSettings>
#include <QTemporaryDir>
#include <QtQml/QQmlExtensionPlugin>
#include <QtQuickTest/quicktest.h>

Q_IMPORT_QML_PLUGIN(Chrono_QuickPlugin)

class Setup : public QObject
{
    Q_OBJECT
public slots:
    void applicationAvailable()   // Qt calls it after the application is made and before the first window
    {
        chrono_quick::CProgram::start({.name = "Chrono Example", .version = "1.0.0", .settings = &m_settings});
    }
private:
    QTemporaryDir m_folder;
    QSettings m_settings{m_folder.filePath("settings.ini"), QSettings::IniFormat};
};

int main(int argc, char** argv)
{
    Setup setup;
    return quick_test_main_with_setup(argc, argv, "windows", nullptr, &setup);
}

#include "test_in_windows.moc"
```

```cmake
find_package(Qt6 6.10 REQUIRED COMPONENTS Test QuickTest)
qt_add_executable(test_in_windows tests/test_in_windows.cpp)
target_link_libraries(test_in_windows PRIVATE chrono_quick chrono_quickplugin Qt6::Test Qt6::QuickTest)
add_test(NAME test_settings COMMAND test_in_windows -input "${CMAKE_CURRENT_SOURCE_DIR}/tests/tst_settings.qml")
set_tests_properties(test_settings PROPERTIES TIMEOUT 20 ENVIRONMENT "QT_QPA_PLATFORM=offscreen;QML_DISK_CACHE=aot")
```

```qml
// tests/tst_settings.qml
import QtQuick
import QtTest
import Chrono.Quick

TestCase {
    id: test
    name: "settings"
    when: windowShown
    Component {
        id: maker
        CDialogBox {
            property int answer: -1
            type: CDialogBox.Confirmation
            text: "Delete it?"
            buttons: [CStandardButton.Yes, CStandardButton.No]
            onFinished: button => answer = button
        }
    }
    function init() {              // before each test: the program as it is the first time
        CProgram.restoreDefaults()
        CProgram.save()
    }
    function test_answers() {
        const box = createTemporaryObject(maker, test)
        box.open()
        box.press(CStandardButton.No)
        compare(box.answer, CStandardButton.No)
        verify(!box.visible)
    }
}
```

1. `CProgram::start()` is called once in a program; between tests its choices are put back as above. A test that needs another start, another version for example, is a program of its own.
2. **To answer a dialog**: `dialog.press(button)` is a click on that button, `dialog.button(which)` the button itself, for `mouseClick()` or to see whether it is enabled. In a settings window `okButton` and `applyButton` are the buttons, and `closeWithoutAsking()` closes it at the end of a test.
3. **To find an item** `findChild(window, "name")` finds it by the `objectName` the program gave it. The parts of the library have hardly any names: give the program's own controls one, and use the properties of the library's windows for the rest. An old test that looked for a button of the About box or of an update window goes: the library tests that.
4. The program's own QML module is there when the test links the target that holds it. Put the windows of the program in a library of their own (`qt_add_library`, `qt_add_qml_module`), which the program and its tests link.
5. **Updates**: a test never looks on GitHub: it doesn't call `startAutomaticChecks()` or `checkNow()`. The functions of `CUpdater` whose names end in `ForTests` give the answers of GitHub and of the installer.
6. **The files a test opens are its own.** Never the settings, the themes or the documents of the user: with `HOME` and `XDG_CONFIG_HOME` in the `ENVIRONMENT` of the test, nothing can reach them.
7. **`-nograb`**: a test makes a `chrono_quick::QtArguments` of `argc` and `argv` and looks for the word among its `values()`. That holds on Linux; on Windows the switch means nothing, and `values()` holds the arguments as they were given.

8. **`QML_DISK_CACHE=aot`** keeps Qt from writing the QML it compiled into the home folder: it waits for the disk with each file, and on a busy disk a test then runs into its time limit. What was compiled with the program is still used.
9. **What only the desktop can show**, such as the buttons of a title bar or a place on the screen, isn't there without a screen: `QT_QPA_PLATFORM=offscreen` has no window manager. A test for that needs a real one on a screen of its own: `tests/under_kwin.sh x11 <program>` of the library runs a test in a closed session with KWin, on Linux.

On Windows the environment variables are `USERPROFILE`, `APPDATA` and `LOCALAPPDATA`, and `TEMP` and `TMP` for temporary files. They don't move `QDir::homePath()` and `QStandardPaths::HomeLocation`: those stay the real home folder of the user, so a test never writes there. The file of a screen (`offscreen:configfile=...`) is named without its folder there, with the `WORKING_DIRECTORY` of the test set to that folder: Qt splits the name at the `:` of `C:`.
