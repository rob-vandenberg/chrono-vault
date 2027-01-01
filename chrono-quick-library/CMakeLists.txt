cmake_minimum_required(VERSION 3.21)
project(chrono-quick-library VERSION 0.0.29 LANGUAGES CXX)

# --- Version ------------------------------------------------------------
# CMakeLists.txt 0.0.29

# --- Version history ----------------------------------------------------
# v0.0.29: Version 0.0.29
# v0.0.28: Version 0.0.28
# v0.0.27: Version 0.0.27
# v0.0.26: Version 0.0.26
# v0.0.25: Version 0.0.25
# v0.0.24: Version 0.0.24
# v0.0.23: Version 0.0.23
# v0.0.22: Version 0.0.22
# v0.0.21: Version 0.0.21
# v0.0.20: Version 0.0.20
# v0.0.19: Version 0.0.19
# v0.0.18: application_colour_places
# v0.0.17: Version 0.0.17
# v0.0.16: Version 0.0.16
# v0.0.15: Version 0.0.15
# v0.0.14: The font scaling: all text of a program from 4 points smaller to 8 points larger (D-079)
# v0.0.13: Version 0.0.13; the comments on how a program adds the library
# v0.0.12: CWebReader; the option CHRONO_QUICK_WEB_BROWSER
# v0.0.11: Version 0.0.11
# v0.0.10: Version 0.0.10
# v0.0.9: Version 0.0.9
# v0.0.8: Version 0.0.8; the headers of Qt's own key mapper
# v0.0.7: Version 0.0.7; builds on Windows without the warnings of Qt's own headers
# v0.0.6: A shortcut that goes on working behind a dialog
# v0.0.5: A number field that keeps following its setting
# v0.0.4: What Chrono Vault needs
# v0.0.3: The UI Theme Editor
# v0.0.2: The library: target chrono_quick, QML module Chrono.Quick
# v0.0.1: Initial release: the project's name and version, no code yet

# A program has its own copy of the library, adds it with add_subdirectory(chrono-quick-library) and links the target chrono_quick (README.md). Every name in it is
# its own, so that a program can link the library made with Qt Widgets beside it.
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Never Widgets here: the library must work on a phone (REQUIREMENTS.md, point 2)
set(QT_NO_PRIVATE_MODULE_WARNING ON) # said for the headers of Qt's own key mapper, which are used on purpose
find_package(Qt6 6.10 REQUIRED COMPONENTS Core Gui GuiPrivate Svg Network Concurrent Qml Quick QuickControls2)
if(LINUX)
    find_package(Qt6 6.10 REQUIRED COMPONENTS DBus)
endif()
qt_standard_project_setup(REQUIRES 6.10)
qt_policy(SET QTP0004 NEW)

# For work on the library: the QML is not compiled ahead of time, so a change of it builds at once
option(CHRONO_QUICK_FAST_BUILD "Do not compile the QML ahead of time" OFF)

# CWebReader can read websites as a browser too. A program says it before it adds the library: set(CHRONO_QUICK_WEB_BROWSER ON)
option(CHRONO_QUICK_WEB_BROWSER "Read websites as a browser too, with curl-impersonate" OFF)

# Every QML file stands beside the others in the module, whatever folder it is in here
file(GLOB_RECURSE chrono_quick_qml_files RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}" CONFIGURE_DEPENDS src/chrono_quick/*.qml)
list(FILTER chrono_quick_qml_files EXCLUDE REGEX "/phone/")
foreach(file IN LISTS chrono_quick_qml_files)
    get_filename_component(name "${file}" NAME)
    set_source_files_properties("${file}" PROPERTIES QT_RESOURCE_ALIAS "${name}"
        QT_QML_SKIP_CACHEGEN ${CHRONO_QUICK_FAST_BUILD})
endforeach()

qt_add_library(chrono_quick STATIC)
qt_add_qml_module(chrono_quick
    URI Chrono.Quick
    VERSION 1.0
    OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/qml/Chrono/Quick"
    SOURCES
        src/chrono_quick/color_picker/c_colour_tools.cpp
        src/chrono_quick/color_picker/c_colour_tools.h
        src/chrono_quick/color_picker/c_screen_colour_picking.cpp
        src/chrono_quick/color_picker/c_screen_colour_picking.h
        src/chrono_quick/color_picker/hsv_colour.cpp
        src/chrono_quick/color_picker/hsv_colour.h
        src/chrono_quick/controls/c_row_keeper.cpp
        src/chrono_quick/controls/c_row_keeper.h
        src/chrono_quick/dialog/c_clipboard.cpp
        src/chrono_quick/dialog/c_clipboard.h
        src/chrono_quick/dialog/c_standard_button.cpp
        src/chrono_quick/dialog/c_standard_button.h
        src/chrono_quick/dialog/c_window_blocker.cpp
        src/chrono_quick/dialog/c_window_blocker.h
        src/chrono_quick/dialog/file_name.cpp
        src/chrono_quick/dialog/file_name.h
        src/chrono_quick/drag_and_drop/c_drop_area.cpp
        src/chrono_quick/drag_and_drop/c_drop_area.h
        src/chrono_quick/drag_and_drop/drop_answer.cpp
        src/chrono_quick/drag_and_drop/drop_answer.h
        src/chrono_quick/files/c_files.cpp
        src/chrono_quick/files/c_files.h
        src/chrono_quick/files/desktop_places.cpp
        src/chrono_quick/files/desktop_places.h
        src/chrono_quick/files/c_folder_model.cpp
        src/chrono_quick/files/c_folder_model.h
        src/chrono_quick/import_export/c_exchange.cpp
        src/chrono_quick/import_export/c_exchange.h
        src/chrono_quick/import_export/c_program_parts.h
        src/chrono_quick/import_export/export_file.cpp
        src/chrono_quick/import_export/export_file.h
        src/chrono_quick/import_export/import_sentences.cpp
        src/chrono_quick/import_export/import_sentences.h
        src/chrono_quick/look/c_colours.cpp
        src/chrono_quick/look/c_colours.h
        src/chrono_quick/look/c_custom_ui_theme.cpp
        src/chrono_quick/look/c_custom_ui_theme.h
        src/chrono_quick/look/c_icons.cpp
        src/chrono_quick/look/c_icons.h
        src/chrono_quick/look/c_mnemonics.cpp
        src/chrono_quick/look/c_mnemonics.h
        src/chrono_quick/look/c_scale.cpp
        src/chrono_quick/look/c_scale.h
        src/chrono_quick/look/c_style.cpp
        src/chrono_quick/look/c_style.h
        src/chrono_quick/look/c_window_place.cpp
        src/chrono_quick/look/c_window_place.h
        src/chrono_quick/look/c_window_tools.cpp
        src/chrono_quick/look/c_window_tools.h
        src/chrono_quick/look/colour_table.cpp
        src/chrono_quick/look/colour_table.h
        src/chrono_quick/look/contrast.cpp
        src/chrono_quick/look/contrast.h
        src/chrono_quick/look/library_look.cpp
        src/chrono_quick/look/library_look.h
        src/chrono_quick/look/program_font.cpp
        src/chrono_quick/look/program_font.h
        src/chrono_quick/look/program_scale.cpp
        src/chrono_quick/look/program_scale.h
        src/chrono_quick/look/theme.cpp
        src/chrono_quick/look/theme.h
        src/chrono_quick/look/ui_theme_entries.h
        src/chrono_quick/look/ui_theme_file.cpp
        src/chrono_quick/look/ui_theme_file.h
        src/chrono_quick/look/ui_theme_ini.cpp
        src/chrono_quick/look/ui_theme_ini.h
        src/chrono_quick/look/application_colour_places.cpp
        src/chrono_quick/look/application_colour_places.h
        src/chrono_quick/look/ui_theme_json.cpp
        src/chrono_quick/look/ui_theme_json.h
        src/chrono_quick/look/ui_theme_xml.cpp
        src/chrono_quick/look/ui_theme_xml.h
        src/chrono_quick/program/c_program.cpp
        src/chrono_quick/program/c_program.h
        src/chrono_quick/program/program_settings.cpp
        src/chrono_quick/program/program_settings.h
        src/chrono_quick/program/qt_arguments.cpp
        src/chrono_quick/program/qt_arguments.h
        src/chrono_quick/program_restart/c_program_restart.cpp
        src/chrono_quick/program_restart/c_program_restart.h
        src/chrono_quick/regional_formats/c_formats.cpp
        src/chrono_quick/regional_formats/c_formats.h
        src/chrono_quick/regional_formats/c_regional_formats.cpp
        src/chrono_quick/regional_formats/c_regional_formats.h
        src/chrono_quick/sections_window/c_command_keys.cpp
        src/chrono_quick/sections_window/c_command_keys.h
        src/chrono_quick/sections_window/c_key_catcher.cpp
        src/chrono_quick/sections_window/c_key_catcher.h
        src/chrono_quick/sections_window/c_keyboard_layout.cpp
        src/chrono_quick/sections_window/c_keyboard_layout.h
        src/chrono_quick/sections_window/c_page_search.cpp
        src/chrono_quick/sections_window/c_page_search.h
        src/chrono_quick/sections_window/c_settings_file.cpp
        src/chrono_quick/sections_window/c_settings_file.h
        src/chrono_quick/sections_window/c_settings_part.h
        src/chrono_quick/sections_window/c_shortcut_program.h
        src/chrono_quick/sections_window/c_shortcuts.cpp
        src/chrono_quick/sections_window/c_shortcuts.h
        src/chrono_quick/sections_window/c_window_keys.cpp
        src/chrono_quick/sections_window/c_window_keys.h
        src/chrono_quick/updates/c_update_check.cpp
        src/chrono_quick/updates/c_update_check.h
        src/chrono_quick/updates/c_updater.cpp
        src/chrono_quick/updates/c_updater.h
        src/chrono_quick/vs_code_themes/json_with_comments.cpp
        src/chrono_quick/vs_code_themes/json_with_comments.h
        src/chrono_quick/vs_code_themes/vs_code_colours.cpp
        src/chrono_quick/vs_code_themes/vs_code_colours.h
        src/chrono_quick/vs_code_themes/vs_code_table.cpp
        src/chrono_quick/vs_code_themes/vs_code_table.h
        src/chrono_quick/vs_code_themes/vs_code_theme.cpp
        src/chrono_quick/vs_code_themes/vs_code_theme.h
        src/chrono_quick/vs_code_themes/vs_code_ui_colours.cpp
        src/chrono_quick/vs_code_themes/vs_code_ui_colours.h
        src/chrono_quick/web/c_web.h
        src/chrono_quick/web/c_web_reader.cpp
        src/chrono_quick/web/c_web_reader.h
        src/chrono_quick/web/web_answer.cpp
        src/chrono_quick/web/web_answer.h
        src/chrono_quick/web/web_certificates.cpp
        src/chrono_quick/web/web_certificates.h
        src/chrono_quick/web/web_name_lookup.cpp
        src/chrono_quick/web/web_name_lookup.h
        src/chrono_quick/web/web_profiles.cpp
        src/chrono_quick/web/web_profiles.h
        src/chrono_quick/web/web_qt_engine.cpp
        src/chrono_quick/web/web_qt_engine.h
        src/chrono_quick/web/web_receiver.cpp
        src/chrono_quick/web/web_receiver.h
        src/chrono_quick/web/web_request.h
    QML_FILES
        src/chrono_quick/about_box/CAboutBox.qml
        src/chrono_quick/color_picker/CColourFrame.qml
        src/chrono_quick/color_picker/CColourGrid.qml
        src/chrono_quick/color_picker/CColourPatch.qml
        src/chrono_quick/color_picker/CColourPicker.qml
        src/chrono_quick/controls/CArrow.qml
        src/chrono_quick/controls/CBusyIndicator.qml
        src/chrono_quick/controls/CButton.qml
        src/chrono_quick/controls/CButtonPanel.qml
        src/chrono_quick/controls/CDropDown.qml
        src/chrono_quick/controls/CExactColumn.qml
        src/chrono_quick/controls/CExactRow.qml
        src/chrono_quick/controls/CFieldPanel.qml
        src/chrono_quick/controls/CGroupBox.qml
        src/chrono_quick/controls/CIcon.qml
        src/chrono_quick/controls/CIconButton.qml
        src/chrono_quick/controls/CIconText.qml
        src/chrono_quick/controls/CLabel.qml
        src/chrono_quick/controls/CListRow.qml
        src/chrono_quick/controls/CMenu.qml
        src/chrono_quick/controls/CMenuBar.qml
        src/chrono_quick/controls/CMenuBarItem.qml
        src/chrono_quick/controls/CMenuItem.qml
        src/chrono_quick/controls/CMenuSeparator.qml
        src/chrono_quick/controls/CNumberField.qml
        src/chrono_quick/controls/CPopupPanel.qml
        src/chrono_quick/controls/CProgressBar.qml
        src/chrono_quick/controls/CRadioButton.qml
        src/chrono_quick/controls/CScrollBar.qml
        src/chrono_quick/controls/CScrollView.qml
        src/chrono_quick/controls/CSearchField.qml
        src/chrono_quick/controls/CSlider.qml
        src/chrono_quick/controls/CSplitHandle.qml
        src/chrono_quick/controls/CSplitView.qml
        src/chrono_quick/controls/CSwitch.qml
        src/chrono_quick/controls/CTabBar.qml
        src/chrono_quick/controls/CTabButton.qml
        src/chrono_quick/controls/CTable.qml
        src/chrono_quick/controls/CText.qml
        src/chrono_quick/controls/CTextArea.qml
        src/chrono_quick/controls/CTextField.qml
        src/chrono_quick/controls/CTextMenu.qml
        src/chrono_quick/controls/CTickBox.qml
        src/chrono_quick/controls/CTickMark.qml
        src/chrono_quick/controls/CToolTip.qml
        src/chrono_quick/controls/CTree.qml
        src/chrono_quick/dialog/CDialog.qml
        src/chrono_quick/dialog/CDialogBox.qml
        src/chrono_quick/dialog/CDialogButtons.qml
        src/chrono_quick/dialog/CDialogWindow.qml
        src/chrono_quick/dialog/CWindow.qml
        src/chrono_quick/files/CFileDialog.qml
        src/chrono_quick/import_export/CImportExport.qml
        src/chrono_quick/import_export/CPartsDialog.qml
        src/chrono_quick/preview_panel/CPreviewPanel.qml
        src/chrono_quick/preview_panel/CPreviewSwitch.qml
        src/chrono_quick/sections_window/CGeneralSection.qml
        src/chrono_quick/sections_window/CKeyQuestion.qml
        src/chrono_quick/sections_window/CKeyboardShortcutsSection.qml
        src/chrono_quick/sections_window/CPreferencesWindow.qml
        src/chrono_quick/sections_window/CRegionalFormatsSection.qml
        src/chrono_quick/sections_window/CScaleSlider.qml
        src/chrono_quick/sections_window/CSection.qml
        src/chrono_quick/sections_window/CSectionsWindow.qml
        src/chrono_quick/sections_window/CSettingsSection.qml
        src/chrono_quick/sections_window/CSettingsWindow.qml
        src/chrono_quick/sections_window/CShortcutsWindow.qml
        src/chrono_quick/updates/CUpdateSteps.qml
)
target_include_directories(chrono_quick PUBLIC src src/chrono_quick/color_picker src/chrono_quick/controls src/chrono_quick/dialog src/chrono_quick/drag_and_drop src/chrono_quick/files src/chrono_quick/import_export src/chrono_quick/look src/chrono_quick/program src/chrono_quick/program_restart src/chrono_quick/regional_formats src/chrono_quick/sections_window src/chrono_quick/updates src/chrono_quick/vs_code_themes src/chrono_quick/web)
target_link_libraries(chrono_quick PUBLIC Qt6::Core Qt6::Gui Qt6::Svg Qt6::Network Qt6::Concurrent Qt6::Qml Qt6::Quick Qt6::QuickControls2)
# Qt's own key mapper, for the key under a sign. Only its headers: a program doesn't have to look for them.
target_include_directories(chrono_quick SYSTEM PRIVATE
    $<TARGET_PROPERTY:Qt6::GuiPrivate,INTERFACE_INCLUDE_DIRECTORIES> $<TARGET_PROPERTY:Qt6::CorePrivate,INTERFACE_INCLUDE_DIRECTORIES>)
if(LINUX)
    target_link_libraries(chrono_quick PUBLIC Qt6::DBus)
endif()
if(WIN32)
    target_link_libraries(chrono_quick PRIVATE ws2_32)
endif()
if(CHRONO_QUICK_FAST_BUILD)
    target_precompile_headers(chrono_quick PRIVATE <QtCore> <QtGui> <QtQml> <QtQuick>)
endif()
include(cmake/web_browser.cmake)
# The phone's own file windows; no computer needs them
if(ANDROID OR IOS)
    find_package(Qt6 6.10 REQUIRED COMPONENTS QuickDialogs2)
    foreach(name IN ITEMS CPhoneFileWindow CPhoneFolderWindow)
        set_source_files_properties(src/chrono_quick/files/phone/${name}.qml PROPERTIES QT_RESOURCE_ALIAS ${name}.qml)
        qt_target_qml_sources(chrono_quick QML_FILES src/chrono_quick/files/phone/${name}.qml)
    endforeach()
    target_link_libraries(chrono_quick PUBLIC Qt6::QuickDialogs2)
endif()
target_compile_options(chrono_quick PRIVATE "$<IF:$<CXX_COMPILER_ID:MSVC>,/W4;/wd4702,-Wall;-Wextra;-Wpedantic>")

qt_add_resources(chrono_quick chrono_quick_icons PREFIX "/chrono_quick" BASE art FILES
    art/picker-colors.json
    art/icons-dark/cancel.svg
    art/icons-dark/close.svg
    art/icons-dark/delete.svg
    art/icons-dark/drive.svg
    art/icons-dark/file.svg
    art/icons-dark/folder-new.svg
    art/icons-dark/folder-up.svg
    art/icons-dark/folder.svg
    art/icons-dark/go-back.svg
    art/icons-dark/go-forward.svg
    art/icons-dark/message-critical.svg
    art/icons-dark/message-information.svg
    art/icons-dark/message-question.svg
    art/icons-dark/message-success.svg
    art/icons-dark/message-warning.svg
    art/icons-dark/ok.svg
    art/icons-dark/search.svg
    art/icons-dark/toolbar-more.svg
    art/icons-dark/view-detail.svg
    art/icons-dark/view-list.svg
    art/icons-light/cancel.svg
    art/icons-light/close.svg
    art/icons-light/delete.svg
    art/icons-light/drive.svg
    art/icons-light/file.svg
    art/icons-light/folder-new.svg
    art/icons-light/folder-up.svg
    art/icons-light/folder.svg
    art/icons-light/go-back.svg
    art/icons-light/go-forward.svg
    art/icons-light/message-critical.svg
    art/icons-light/message-information.svg
    art/icons-light/message-question.svg
    art/icons-light/message-success.svg
    art/icons-light/message-warning.svg
    art/icons-light/ok.svg
    art/icons-light/search.svg
    art/icons-light/toolbar-more.svg
    art/icons-light/view-detail.svg
    art/icons-light/view-list.svg
    art/marks/arrow.svg
    art/marks/tick.svg
)
# The built-in UI themes, and those of 4.0.71 of the library made with Qt Widgets, which every UI theme file is read onto
qt_add_resources(chrono_quick chrono_quick_ui_themes PREFIX "/chrono_quick" BASE src FILES
    src/ui-themes/ui-theme-dark-4.0.71.json
    src/ui-themes/ui-theme-dark.json
    src/ui-themes/ui-theme-high-contrast-dark.json
    src/ui-themes/ui-theme-high-contrast-light.json
    src/ui-themes/ui-theme-light-4.0.71.json
    src/ui-themes/ui-theme-light.json
)
qt_add_resources(chrono_quick chrono_quick_vs_code_themes PREFIX "/chrono_quick" BASE src/chrono_quick
    FILES src/chrono_quick/vs_code_themes/vs-code-ui-colours.json)
qt_add_resources(chrono_quick chrono_quick_fonts PREFIX "/chrono_quick"
    FILES fonts/NotoSans-Regular.ttf fonts/NotoSans-Bold.ttf fonts/NotoSansMono-Regular.ttf)

# The translations in the 12 other languages
include(cmake/translations.cmake)
chrono_quick_add_translations(chrono_quick)

# Every build looks whether anything of Qt Widgets got in
add_custom_target(chrono_quick_no_widgets ALL
    COMMAND "${CMAKE_COMMAND}" "-DSOURCES=${CMAKE_CURRENT_SOURCE_DIR}/src" -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/check_no_widgets.cmake"
    VERBATIM)

# The example program and the tests, only when the library is built on its own
if(PROJECT_IS_TOP_LEVEL)
    enable_testing()
    add_subdirectory(example)
    add_subdirectory(ui-theme-editor)
    add_subdirectory(tests)
endif()
