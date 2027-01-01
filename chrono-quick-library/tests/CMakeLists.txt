# --- Version ------------------------------------------------------------
# CMakeLists.txt 0.0.29

# --- Version history ----------------------------------------------------
# v0.0.29: test_sidebar
# v0.0.28: test_menus
# v0.0.25: test_spacing
# v0.0.24: No test of 20 seconds waits for the disk to write a cache of QML; test_font_scaling is three tests, and test_web_reader
#          two where there are two methods
# v0.0.19: test_application_rows
# v0.0.18: test_application_colours
# v0.0.17: test_general_sliders
# v0.0.15: test_window_order
# v0.0.14: test_font_scaling
# v0.0.12: test_web_reader; test_web_browser, in a build that can read as a browser
# v0.0.11: test_window_frame, with a real window manager
# v0.0.10: test_language
# v0.0.8: test_shift_and_signs
# v0.0.7: Folders of their own on Windows too
# v0.0.6: test_dialogs plays the end of the session
# v0.0.4: The tests of the desktop's places and of what a program adds itself
# v0.0.3: The test of the UI Theme Editor
# v0.0.2: Initial release

find_package(Qt6 6.10 REQUIRED COMPONENTS Test QuickTest GuiPrivate)

# Without this Qt writes the QML it compiled into the home folder of the test, and waits for the disk with each file: on a busy disk that
# takes seconds. What was compiled with the library is still used.
set(no_cache "QML_DISK_CACHE=aot")

# Every test runs on a screen of its own, never on the desktop, with a home folder of its own.
# USERPROFILE, APPDATA and LOCALAPPDATA are where Windows looks for them.
function(chrono_quick_test name)
    qt_add_executable(${name} ${name}.cpp ${ARGN})
    target_link_libraries(${name} PRIVATE chrono_quick chrono_quickplugin Qt6::Test)
    add_test(NAME ${name} COMMAND ${name})
    set(home "${CMAKE_CURRENT_BINARY_DIR}/home/${name}")
    file(MAKE_DIRECTORY "${home}/config" "${home}/data" "${home}/cache")
    set_tests_properties(${name} PROPERTIES TIMEOUT 20 ENVIRONMENT
        "QT_QPA_PLATFORM=offscreen;${no_cache};HOME=${home};XDG_CONFIG_HOME=${home}/config;XDG_DATA_HOME=${home}/data;XDG_CACHE_HOME=${home}/cache;USERPROFILE=${home};APPDATA=${home}/config;LOCALAPPDATA=${home}/data")
endfunction()

chrono_quick_test(test_every_control)
chrono_quick_test(test_dialogs)
target_link_libraries(test_dialogs PRIVATE Qt6::GuiPrivate)
chrono_quick_test(test_start)
chrono_quick_test(test_shift_and_signs)
chrono_quick_test(test_contrast)
chrono_quick_test(test_colour_table)
chrono_quick_test(test_ui_theme_file)
chrono_quick_test(test_update_check)
chrono_quick_test(test_program_restart)
chrono_quick_test(test_desktop_places)
chrono_quick_test(test_colours_in_code)
chrono_quick_test(test_translations)
chrono_quick_test(test_web_reader)
# The method Browser, where the build has it. What is loaded first, OpenSSL or curl-impersonate, can only be tried once in a
# program, so each order has a run of its own.
if(CHRONO_QUICK_WEB_BROWSER)
    # Each method a run of its own: the tests of the time limits wait on purpose.
    get_test_property(test_web_reader ENVIRONMENT environment)
    set(home "${CMAKE_CURRENT_BINARY_DIR}/home/test_web_reader")
    file(MAKE_DIRECTORY "${home}_as_a_browser/config" "${home}_as_a_browser/data" "${home}_as_a_browser/cache")
    string(REPLACE "${home}" "${home}_as_a_browser" as_a_browser "${environment}")
    set_tests_properties(test_web_reader PROPERTIES ENVIRONMENT "WEB_METHOD=QtNetwork;${environment}")
    add_test(NAME test_web_reader_as_a_browser COMMAND test_web_reader)
    set_tests_properties(test_web_reader_as_a_browser PROPERTIES TIMEOUT 20 ENVIRONMENT "WEB_METHOD=Browser;${as_a_browser}")
    chrono_quick_test(test_web_browser)
    target_link_libraries(test_web_browser PRIVATE ${CMAKE_DL_LIBS})
    find_package(OpenSSL QUIET)
    if(LINUX AND TARGET OpenSSL::SSL)
        # As a program that has OpenSSL of its own
        target_link_libraries(test_web_browser PRIVATE OpenSSL::SSL OpenSSL::Crypto)
        target_compile_definitions(test_web_browser PRIVATE HAS_OPENSSL)
    endif()
    get_test_property(test_web_browser ENVIRONMENT environment)
    foreach(order IN ITEMS qt_first_and_the_browser_after_it the_browser_first_and_qt_after_it)
        add_test(NAME test_web_${order} COMMAND test_web_browser ${order})
        set_tests_properties(test_web_${order} PROPERTIES TIMEOUT 20 ENVIRONMENT "${environment}")
    endforeach()
endif()
chrono_quick_test(test_ui_theme_editor)
target_link_libraries(test_ui_theme_editor PRIVATE chrono_ui_theme_editor_parts chrono_ui_theme_editor_partsplugin)
chrono_quick_test(test_application_colours)
target_link_libraries(test_application_colours PRIVATE chrono_ui_theme_editor_parts chrono_ui_theme_editor_partsplugin)
chrono_quick_test(test_application_rows)
target_link_libraries(test_application_rows PRIVATE chrono_ui_theme_editor_parts chrono_ui_theme_editor_partsplugin)
target_compile_definitions(test_colour_table PRIVATE TEST_FOLDER="${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_definitions(test_ui_theme_file PRIVATE TEST_FOLDER="${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_definitions(test_colours_in_code PRIVATE SOURCE_FOLDER="${PROJECT_SOURCE_DIR}")
target_compile_definitions(test_translations PRIVATE CHRONO_QUICK_LIBRARY_TRANSLATIONS_DIR="${PROJECT_SOURCE_DIR}/translations")

# With a real KWin on a closed screen; skipped where it isn't installed
if(UNIX AND NOT APPLE)
    qt_add_executable(test_window_frame test_window_frame.cpp)
    target_link_libraries(test_window_frame PRIVATE chrono_quick chrono_quickplugin Qt6::Test)
    foreach(kind IN ITEMS x11 bare)
        add_test(NAME test_window_frame_${kind} COMMAND "${CMAKE_CURRENT_SOURCE_DIR}/under_kwin.sh" ${kind} $<TARGET_FILE:test_window_frame>)
        set_tests_properties(test_window_frame_${kind} PROPERTIES TIMEOUT 60 SKIP_RETURN_CODE 77)
    endforeach()
    qt_add_executable(test_window_order test_window_order.cpp)
    target_link_libraries(test_window_order PRIVATE chrono_ui_theme_editor_parts chrono_ui_theme_editor_partsplugin chrono_quickplugin Qt6::Test)
    add_test(NAME test_window_order COMMAND "${CMAKE_CURRENT_SOURCE_DIR}/under_kwin.sh" x11 $<TARGET_FILE:test_window_order>)
    set_tests_properties(test_window_order PROPERTIES TIMEOUT 60 SKIP_RETURN_CODE 77)
endif()

# The tests in windows/ are QML: one program runs them, a file at a time
qt_add_executable(test_in_windows test_in_windows.cpp)
target_link_libraries(test_in_windows PRIVATE chrono_quick chrono_quickplugin Qt6::Test Qt6::QuickTest)
# Qt splits the name of the file with the screen at a ":", so it stands there without its folder.
foreach(name IN ITEMS settings language shortcuts files exchange updates panels formats own_parts font_scaling font_scaling_windows font_scaling_panels
        general_sliders spacing menus sidebar)
    add_test(NAME test_${name} COMMAND test_in_windows -input "${CMAKE_CURRENT_SOURCE_DIR}/windows/tst_${name}.qml")
    set(home "${CMAKE_CURRENT_BINARY_DIR}/home/${name}")
    file(MAKE_DIRECTORY "${home}/config" "${home}/data" "${home}/cache")
    set_tests_properties(test_${name} PROPERTIES TIMEOUT 20 WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" ENVIRONMENT
        "QT_QPA_PLATFORM=offscreen:configfile=screen_1920x1080.json;${no_cache};HOME=${home};XDG_CONFIG_HOME=${home}/config;XDG_DATA_HOME=${home}/data;XDG_CACHE_HOME=${home}/cache;USERPROFILE=${home};APPDATA=${home}/config;LOCALAPPDATA=${home}/data")
endforeach()

add_test(NAME test_no_widgets COMMAND "${CMAKE_COMMAND}" "-DSOURCES=${PROJECT_SOURCE_DIR}/src"
    "-DPROGRAM=$<TARGET_FILE:chrono_quick_example>" -P "${PROJECT_SOURCE_DIR}/cmake/check_no_widgets.cmake")
add_test(NAME test_no_widgets_in_the_editor COMMAND "${CMAKE_COMMAND}" "-DSOURCES=${PROJECT_SOURCE_DIR}/ui-theme-editor"
    "-DPROGRAM=$<TARGET_FILE:chrono-ui-theme-editor>" -P "${PROJECT_SOURCE_DIR}/cmake/check_no_widgets.cmake")
