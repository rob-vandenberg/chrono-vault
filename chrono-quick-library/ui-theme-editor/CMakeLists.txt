# --- Version ------------------------------------------------------------
# CMakeLists.txt 0.0.19

# --- Version history ----------------------------------------------------
# v0.0.19: application_rows
# v0.0.15: A program that opens the editor itself can add this folder
# v0.0.11: The icon in the program file on Windows, and in the menu of a Linux desktop once installed
# v0.0.7: Without the warnings of Qt's own headers on Windows
# v0.0.3: Initial release: the UI Theme Editor

# Not the folder of the project: that is another one when a program adds this folder itself.
cmake_path(GET CMAKE_CURRENT_SOURCE_DIR PARENT_PATH library_folder)

# The parts are a library of their own, so the test checks the very windows the program shows.
file(GLOB editor_qml_files RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}" CONFIGURE_DEPENDS *.qml)
set_source_files_properties(EditorWork.qml PickerWidths.qml PROPERTIES QT_QML_SINGLETON_TYPE TRUE)
set_source_files_properties(${editor_qml_files} PROPERTIES QT_QML_SKIP_CACHEGEN "${CHRONO_QUICK_FAST_BUILD}")
qt_add_library(chrono_ui_theme_editor_parts STATIC)
qt_add_qml_module(chrono_ui_theme_editor_parts
    URI Chrono.UiThemeEditor
    VERSION 1.0
    OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/qml/Chrono/UiThemeEditor"
    SOURCES
        application_rows.cpp application_rows.h
        application_theme.cpp application_theme.h
        click_to_find.cpp click_to_find.h
        colour_names.cpp colour_names.h
        edited_theme.cpp edited_theme.h
        editor_settings.cpp editor_settings.h
        element_roles.cpp element_roles.h
        hsv_table_file.cpp hsv_table_file.h
        last_themes.cpp last_themes.h
        qt_platform.cpp qt_platform.h
        role_layout.cpp role_layout.h
        theme_editor.cpp theme_editor.h
    QML_FILES ${editor_qml_files})
qt_add_resources(chrono_ui_theme_editor_parts chrono_ui_theme_editor_license PREFIX "/ui-theme-editor" BASE "${library_folder}"
    FILES "${library_folder}/LICENSE")
qt_add_resources(chrono_ui_theme_editor_parts chrono_ui_theme_editor_icon PREFIX "/ui-theme-editor" BASE "${library_folder}/art"
    FILES "${library_folder}/art/chrono-ui-theme-editor.svg")
target_compile_options(chrono_ui_theme_editor_parts PRIVATE "$<IF:$<CXX_COMPILER_ID:MSVC>,/W4;/wd4702,-Wall;-Wextra;-Wpedantic>")
target_include_directories(chrono_ui_theme_editor_parts PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(chrono_ui_theme_editor_parts PUBLIC chrono_quick)

qt_add_executable(chrono-ui-theme-editor WIN32 main.cpp)
target_compile_definitions(chrono-ui-theme-editor PRIVATE UI_THEME_EDITOR_VERSION="${PROJECT_VERSION}")
target_compile_options(chrono-ui-theme-editor PRIVATE "$<IF:$<CXX_COMPILER_ID:MSVC>,/W4;/wd4702,-Wall;-Wextra;-Wpedantic>")
target_link_libraries(chrono-ui-theme-editor PRIVATE chrono_ui_theme_editor_parts chrono_ui_theme_editor_partsplugin chrono_quickplugin)

# Every form of the icon is made from art/chrono-ui-theme-editor.svg: on Windows the program file carries it, which Explorer and the taskbar show.
if(WIN32)
    qt_add_executable(chrono_make_ico make_ico.cpp)
    target_link_libraries(chrono_make_ico PRIVATE Qt6::Gui Qt6::Svg)
    set(editor_ico "${CMAKE_CURRENT_BINARY_DIR}/chrono-ui-theme-editor.ico")
    add_custom_command(OUTPUT "${editor_ico}"
        COMMAND "${CMAKE_COMMAND}" -E env --modify "PATH=path_list_prepend:$<TARGET_FILE_DIR:Qt6::Gui>" QT_QPA_PLATFORM=offscreen
                $<TARGET_FILE:chrono_make_ico> "${library_folder}/art/chrono-ui-theme-editor.svg" "${editor_ico}"
        DEPENDS chrono_make_ico "${library_folder}/art/chrono-ui-theme-editor.svg"
        VERBATIM)
    file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/chrono-ui-theme-editor.rc" "IDI_ICON1 ICON \"${editor_ico}\"\n")
    set_source_files_properties("${CMAKE_CURRENT_BINARY_DIR}/chrono-ui-theme-editor.rc" PROPERTIES OBJECT_DEPENDS "${editor_ico}")
    target_sources(chrono-ui-theme-editor PRIVATE "${editor_ico}" "${CMAKE_CURRENT_BINARY_DIR}/chrono-ui-theme-editor.rc")
endif()

# "cmake --install build" puts the editor on the computer, on Linux with its entry and its icon in the menu of the desktop.
include(GNUInstallDirs)
install(TARGETS chrono-ui-theme-editor RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}")
if(WIN32)
    # With the files of Qt beside it.
    qt_generate_deploy_qml_app_script(TARGET chrono-ui-theme-editor OUTPUT_SCRIPT editor_deploy NO_UNSUPPORTED_PLATFORM_ERROR NO_TRANSLATIONS)
    install(SCRIPT "${editor_deploy}")
endif()
if(UNIX AND NOT APPLE)
    install(FILES chrono-ui-theme-editor.desktop DESTINATION "${CMAKE_INSTALL_DATADIR}/applications")
    install(FILES "${library_folder}/art/chrono-ui-theme-editor.svg" DESTINATION "${CMAKE_INSTALL_DATADIR}/icons/hicolor/scalable/apps")
endif()
