# SPDX-License-Identifier: AGPL-3.0-only
#
# Chrono Vault, a password manager.
# Copyright (C) 2026 Rob Vandenberg <RobVandenberg64@gmail.com>
#
# This program is free software: you can redistribute it and/or modify it
# under the terms of the GNU Affero General Public License version 3 as
# published by the Free Software Foundation.
#
# This program is distributed in the hope that it will be useful, but
# WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero
# General Public License for more details.
#
# You should have received a copy of the GNU Affero General Public License
# along with this program. If not, see <https://www.gnu.org/licenses/>.

# --- Version ------------------------------------------------------------
# tests/integration/CMakeLists.txt 2.1.159

# --- Version history ----------------------------------------------------
# v2.1.159: test_settings_buttons
# v2.1.158: test_smallest_size, test_smallest_size_languages, test_splitters (D-094)
# v2.0.156: test_font_scaling, test_font_sizes_1, test_font_sizes_2 and test_old_vault; the library is the copy in this project
# v2.0.154: test_languages (D-091), test_edit_in_tray (D-092)
# v2.0.152: Longer limits for the slowest tests
# v2.0.151: The Chrono Quick Library's test helpers
# v1.2.148: test_deleting (D-089)
# v1.2.144: test_about_box (D-021)
# v1.1.142: test_double_vaults (D-088)
# v1.1.141: test_vault_card_drag (the drag tests out of test_delete_vault_windows, D-087)
# v0.8.132: test_quick_unlock_linux (the keyring's search attributes registered for D-Bus)
# v0.8.122: test_delete_vault and test_delete_vault_windows (D-083)
# v0.8.120: test_dialog_design and test_dialog_design_200; test_webdav_windows with the Google Drive test server (D-082)
# v0.8.119: test_intuitive_bars (D-079), test_intuitive_sorting (D-081), test_pages_second, test_menus_second (OR-11)
# v0.8.117: test_vault_row_accounts (D-080)
# v0.8.115: test_google_drive and its interruptions (D-080)
# v0.6.100: test_vault_rows (D-071)
# v0.6.92: test_exact_scaling (D-069)
# v0.6.91: test_dialog_keys (D-068)
# v0.6.86: test_audit_windows (D-065)
# v0.5.83: test_selecting (D-063)
# v0.5.82: test_intuitive (D-062)
# v0.5.81: test_sync_conflicts (D-061)
# v0.5.75: test_vault_menu (D-060)
# v0.4.70: PIN unlock (D-059)
# v0.3.62: test_webdav_create (D-057)
# v0.3.60: The WebDAV sync and windows tests, with our own test server (D-057)
# v0.0.40: test_icon_picker (D-050)
# v0.0.23: The fingerprint unlock test, with a stand-in
# v0.0.22: The item pages test, apart from the pages test (OR-11)
# v0.0.20: The website icons test
# v0.0.17: The items test: history, sections, hidden fields, Trash and Archive
# v0.0.16: The test of a change made elsewhere
# v0.0.15: The vaults test: several vaults, the keyfile, changing the master password
# v0.0.14: The customizing test: categories, templates, tags, favourites, attachments
# v0.0.9: The update windows test
# v0.0.7: The theme and UI scaling test
# v0.0.5: The update test
# v0.0.4: The window test uses the UI library, for the style; the tray and icon tests
# v0.0.3: The tests of the controller and of the pages
# v0.0.1: Initial release

qt_add_executable(test_no_grab test_no_grab.cpp)
target_link_libraries(test_no_grab PRIVATE chrono_vault_ui Qt6::Core Qt6::Gui Qt6::Test)
target_compile_definitions(test_no_grab PRIVATE CHRONO_VAULT_SOURCE_DIR="${PROJECT_SOURCE_DIR}")
chrono_vault_strict_warnings(test_no_grab)
chrono_vault_add_test(test_no_grab)

qt_add_executable(test_main_window test_main_window.cpp)
target_link_libraries(test_main_window PRIVATE
    chrono_vault_ui
    chrono_vault_uiplugin
    Qt6::Gui
    Qt6::Qml
    Qt6::Quick
    Qt6::Test
)
chrono_vault_strict_warnings(test_main_window)
chrono_vault_add_test(test_main_window)

qt_add_executable(test_vault_controller test_vault_controller.cpp)
target_link_libraries(test_vault_controller PRIVATE chrono_vault_ui Qt6::Gui Qt6::Test)
chrono_vault_strict_warnings(test_vault_controller)
chrono_vault_add_test(test_vault_controller)

qt_add_executable(test_sync_conflicts test_sync_conflicts.cpp)
target_link_libraries(test_sync_conflicts PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_sync_conflicts)
chrono_vault_add_test(test_sync_conflicts)

qt_add_executable(test_intuitive test_intuitive.cpp intuitive_fixture.h)
target_link_libraries(test_intuitive PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_intuitive)
chrono_vault_add_test(test_intuitive)

# The title bars, the top bar and Settings' order, apart so each stays under 20 seconds (OR-11).
qt_add_executable(test_intuitive_bars test_intuitive.cpp intuitive_fixture.h)
target_compile_definitions(test_intuitive_bars PRIVATE CHRONO_VAULT_INTUITIVE_BARS)
target_link_libraries(test_intuitive_bars PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_intuitive_bars)
chrono_vault_add_test(test_intuitive_bars)

# Sort By and the letter keys, apart so each stays under 20 seconds (OR-11).
qt_add_executable(test_intuitive_sorting test_intuitive.cpp intuitive_fixture.h)
target_compile_definitions(test_intuitive_sorting PRIVATE CHRONO_VAULT_INTUITIVE_SORTING)
target_link_libraries(test_intuitive_sorting PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_intuitive_sorting)
chrono_vault_add_test(test_intuitive_sorting)

qt_add_executable(test_languages test_languages.cpp intuitive_fixture.h)
target_compile_definitions(test_languages PRIVATE
    CHRONO_VAULT_SOURCE_DIR="${PROJECT_SOURCE_DIR}"
    CHRONO_VAULT_LUPDATE="$<TARGET_FILE:Qt6::lupdate>"
    CHRONO_VAULT_LCONVERT="$<TARGET_FILE:Qt6::lconvert>"
)
target_link_libraries(test_languages PRIVATE chrono_vault_core chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_languages)
chrono_vault_add_test(test_languages)

qt_add_executable(test_edit_in_tray test_edit_in_tray.cpp intuitive_fixture.h)
target_link_libraries(test_edit_in_tray PRIVATE chrono_vault_core chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_edit_in_tray)
chrono_vault_add_test(test_edit_in_tray)

qt_add_executable(test_selecting test_selecting.cpp intuitive_fixture.h)
target_link_libraries(test_selecting PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_selecting)
chrono_vault_add_test(test_selecting)

qt_add_executable(test_deleting test_deleting.cpp intuitive_fixture.h)
target_link_libraries(test_deleting PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_deleting)
chrono_vault_add_test(test_deleting)

qt_add_executable(test_dialog_keys test_dialog_keys.cpp intuitive_fixture.h)
target_link_libraries(test_dialog_keys PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_dialog_keys)
chrono_vault_add_test(test_dialog_keys)

# Every dialog in the one design, at 100% and at 200% apart (D-082, OR-11).
qt_add_executable(test_dialog_design test_dialog_design.cpp intuitive_fixture.h)
target_link_libraries(test_dialog_design PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_dialog_design)
chrono_vault_add_test(test_dialog_design)
qt_add_executable(test_dialog_design_200 test_dialog_design.cpp intuitive_fixture.h)
target_compile_definitions(test_dialog_design_200 PRIVATE CHRONO_VAULT_DESIGN_200)
target_link_libraries(test_dialog_design_200 PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_dialog_design_200)
chrono_vault_add_test(test_dialog_design_200)

qt_add_executable(test_vault_rows test_vault_rows.cpp intuitive_fixture.h)
target_link_libraries(test_vault_rows PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_vault_rows)
chrono_vault_add_test(test_vault_rows)

# A cloud vault's account in its row, apart so each stays under 20 seconds (OR-11).
qt_add_executable(test_vault_row_accounts test_vault_rows.cpp intuitive_fixture.h)
target_compile_definitions(test_vault_row_accounts PRIVATE CHRONO_VAULT_ROW_ACCOUNTS)
target_link_libraries(test_vault_row_accounts PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_vault_row_accounts)
chrono_vault_add_test(test_vault_row_accounts)

# Another primary and kept credentials in the rows, apart so each stays under 20 seconds (OR-11).
qt_add_executable(test_vault_row_credentials test_vault_rows.cpp intuitive_fixture.h)
target_compile_definitions(test_vault_row_credentials PRIVATE CHRONO_VAULT_ROW_CREDENTIALS)
target_link_libraries(test_vault_row_credentials PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_vault_row_credentials)
chrono_vault_add_test(test_vault_row_credentials)

qt_add_executable(test_audit_windows test_audit_windows.cpp intuitive_fixture.h)
target_link_libraries(test_audit_windows PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Network Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_audit_windows)
chrono_vault_add_test(test_audit_windows)

qt_add_executable(test_pages test_pages.cpp)
target_link_libraries(test_pages PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_pages)
chrono_vault_add_test(test_pages)

# Its second half, apart so each stays under 20 seconds (OR-11).
qt_add_executable(test_pages_second test_pages.cpp)
target_compile_definitions(test_pages_second PRIVATE CHRONO_VAULT_PAGES_SECOND)
target_link_libraries(test_pages_second PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_pages_second)
chrono_vault_add_test(test_pages_second)

qt_add_executable(test_tray test_tray.cpp)
target_link_libraries(test_tray PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_tray)
chrono_vault_add_test(test_tray)

qt_add_executable(test_item_icons test_item_icons.cpp)
target_link_libraries(test_item_icons PRIVATE chrono_vault_ui Qt6::Gui Qt6::Test)
chrono_vault_strict_warnings(test_item_icons)
chrono_vault_add_test(test_item_icons)

qt_add_executable(test_windows test_windows.cpp)
target_link_libraries(test_windows PRIVATE chrono_vault_ui Qt6::Gui Qt6::Network Qt6::Test)
chrono_vault_strict_warnings(test_windows)
chrono_vault_add_test(test_windows)

qt_add_executable(test_customizing test_customizing.cpp)
target_link_libraries(test_customizing PRIVATE chrono_vault_ui Qt6::Gui Qt6::Test)
chrono_vault_strict_warnings(test_customizing)
chrono_vault_add_test(test_customizing)

qt_add_executable(test_vaults test_vaults.cpp)
target_link_libraries(test_vaults PRIVATE chrono_vault_ui Qt6::Gui Qt6::Test)
chrono_vault_strict_warnings(test_vaults)
chrono_vault_add_test(test_vaults)

qt_add_executable(test_elsewhere test_elsewhere.cpp)
target_link_libraries(test_elsewhere PRIVATE chrono_vault_ui Qt6::Gui Qt6::Test)
chrono_vault_strict_warnings(test_elsewhere)
chrono_vault_add_test(test_elsewhere)

qt_add_executable(test_items test_items.cpp)
target_link_libraries(test_items PRIVATE chrono_vault_ui Qt6::Gui Qt6::Test)
chrono_vault_strict_warnings(test_items)
chrono_vault_add_test(test_items)

qt_add_executable(test_website_icons test_website_icons.cpp)
target_link_libraries(test_website_icons PRIVATE chrono_vault_ui Qt6::Gui Qt6::Network Qt6::Test)
chrono_vault_strict_warnings(test_website_icons)
chrono_vault_add_test(test_website_icons)

qt_add_executable(test_item_pages test_item_pages.cpp)
target_link_libraries(test_item_pages PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_item_pages)
chrono_vault_add_test(test_item_pages)

qt_add_executable(test_file_pickers test_file_pickers.cpp)
target_link_libraries(test_file_pickers PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_file_pickers)
chrono_vault_add_test(test_file_pickers)

qt_add_executable(test_menus test_menus.cpp)
target_link_libraries(test_menus PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_menus)
chrono_vault_add_test(test_menus)

# Its second half, apart so each stays under 20 seconds (OR-11).
qt_add_executable(test_menus_second test_menus.cpp)
target_compile_definitions(test_menus_second PRIVATE CHRONO_VAULT_MENUS_SECOND)
target_link_libraries(test_menus_second PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_menus_second)
chrono_vault_add_test(test_menus_second)

qt_add_executable(test_autolock test_autolock.cpp)
target_link_libraries(test_autolock PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_autolock)
chrono_vault_add_test(test_autolock)

qt_add_executable(test_unlock_waits test_unlock_waits.cpp)
target_link_libraries(test_unlock_waits PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_unlock_waits)
chrono_vault_add_test(test_unlock_waits)

qt_add_executable(test_pin_unlock test_pin_unlock.cpp)
target_link_libraries(test_pin_unlock PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_pin_unlock)
chrono_vault_add_test(test_pin_unlock)

qt_add_executable(test_reader test_reader.cpp)
target_link_libraries(test_reader PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_reader)
chrono_vault_add_test(test_reader)

qt_add_executable(test_settings_place test_settings_place.cpp)
target_link_libraries(test_settings_place PRIVATE chrono_vault_ui Qt6::Gui Qt6::Test)
chrono_vault_strict_warnings(test_settings_place)
chrono_vault_add_test(test_settings_place)

qt_add_executable(test_quick_unlock test_quick_unlock.cpp)
target_link_libraries(test_quick_unlock PRIVATE chrono_vault_ui Qt6::Gui Qt6::Test)
chrono_vault_strict_warnings(test_quick_unlock)
chrono_vault_add_test(test_quick_unlock)

if(LINUX)
    qt_add_executable(test_quick_unlock_linux test_quick_unlock_linux.cpp)
    target_link_libraries(test_quick_unlock_linux PRIVATE chrono_vault_ui Qt6::DBus Qt6::Test)
    chrono_vault_strict_warnings(test_quick_unlock_linux)
    chrono_vault_add_test(test_quick_unlock_linux)
endif()

qt_add_executable(test_icon_picker test_icon_picker.cpp)
target_link_libraries(test_icon_picker PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_icon_picker)
chrono_vault_add_test(test_icon_picker)

# A vault kept on a WebDAV server: two devices, a server of our own (D-057).
qt_add_executable(test_webdav_sync test_webdav_sync.cpp ../webdav_test_server.cpp ../webdav_test_server.h)
target_include_directories(test_webdav_sync PRIVATE "${PROJECT_SOURCE_DIR}/tests")
target_link_libraries(test_webdav_sync PRIVATE chrono_vault_ui Qt6::Gui Qt6::Network Qt6::Test)
chrono_vault_strict_warnings(test_webdav_sync)
chrono_vault_add_test(test_webdav_sync)

# The same test's interruptions at every step, apart (OR-11: under 20 seconds).
qt_add_executable(test_webdav_interruptions test_webdav_sync.cpp ../webdav_test_server.cpp ../webdav_test_server.h)
target_compile_definitions(test_webdav_interruptions PRIVATE CHRONO_VAULT_WEBDAV_INTERRUPTIONS)
target_include_directories(test_webdav_interruptions PRIVATE "${PROJECT_SOURCE_DIR}/tests")
target_link_libraries(test_webdav_interruptions PRIVATE chrono_vault_ui Qt6::Gui Qt6::Network Qt6::Test)
chrono_vault_strict_warnings(test_webdav_interruptions)
chrono_vault_add_test(test_webdav_interruptions)

# And its tests of making a vault on the server, apart (OR-11).
qt_add_executable(test_webdav_create test_webdav_sync.cpp ../webdav_test_server.cpp ../webdav_test_server.h)
target_compile_definitions(test_webdav_create PRIVATE CHRONO_VAULT_WEBDAV_CREATE)
target_include_directories(test_webdav_create PRIVATE "${PROJECT_SOURCE_DIR}/tests")
target_link_libraries(test_webdav_create PRIVATE chrono_vault_ui Qt6::Gui Qt6::Network Qt6::Test)
chrono_vault_strict_warnings(test_webdav_create)
chrono_vault_add_test(test_webdav_create)

# And its tests of the vault's own code and the sync at Lock and Close, apart (OR-11).
qt_add_executable(test_webdav_code test_webdav_sync.cpp ../webdav_test_server.cpp ../webdav_test_server.h)
target_compile_definitions(test_webdav_code PRIVATE CHRONO_VAULT_WEBDAV_CODE)
target_include_directories(test_webdav_code PRIVATE "${PROJECT_SOURCE_DIR}/tests")
target_link_libraries(test_webdav_code PRIVATE chrono_vault_ui Qt6::Gui Qt6::Network Qt6::Test)
chrono_vault_strict_warnings(test_webdav_code)
chrono_vault_add_test(test_webdav_code)

qt_add_executable(test_webdav_windows test_webdav_windows.cpp ../webdav_test_server.cpp ../webdav_test_server.h
    ../google_drive_test_server.cpp ../google_drive_test_server.h)
target_include_directories(test_webdav_windows PRIVATE "${PROJECT_SOURCE_DIR}/tests")
target_link_libraries(test_webdav_windows PRIVATE
    chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Network Qt6::NetworkAuth Qt6::Test)
chrono_vault_strict_warnings(test_webdav_windows)
chrono_vault_add_test(test_webdav_windows)

# A vault on Google Drive, against a Drive of our own (D-080).
qt_add_executable(test_google_drive test_google_drive.cpp ../google_drive_test_server.cpp ../google_drive_test_server.h)
target_include_directories(test_google_drive PRIVATE "${PROJECT_SOURCE_DIR}/tests")
target_link_libraries(test_google_drive PRIVATE chrono_vault_ui Qt6::Gui Qt6::Network Qt6::NetworkAuth Qt6::Test)
chrono_vault_strict_warnings(test_google_drive)
chrono_vault_add_test(test_google_drive)

qt_add_executable(test_google_drive_interruptions test_google_drive.cpp ../google_drive_test_server.cpp ../google_drive_test_server.h)
target_compile_definitions(test_google_drive_interruptions PRIVATE CHRONO_VAULT_DRIVE_INTERRUPTIONS)
target_include_directories(test_google_drive_interruptions PRIVATE "${PROJECT_SOURCE_DIR}/tests")
target_link_libraries(test_google_drive_interruptions PRIVATE chrono_vault_ui Qt6::Gui Qt6::Network Qt6::NetworkAuth Qt6::Test)
chrono_vault_strict_warnings(test_google_drive_interruptions)
chrono_vault_add_test(test_google_drive_interruptions)

# Delete a vault, here, on WebDAV and on Google Drive (D-083).
qt_add_executable(test_delete_vault test_delete_vault.cpp ../webdav_test_server.cpp ../webdav_test_server.h
                  ../google_drive_test_server.cpp ../google_drive_test_server.h)
target_include_directories(test_delete_vault PRIVATE "${PROJECT_SOURCE_DIR}/tests")
target_link_libraries(test_delete_vault PRIVATE chrono_vault_ui Qt6::Gui Qt6::Network Qt6::NetworkAuth Qt6::Test)
chrono_vault_strict_warnings(test_delete_vault)
chrono_vault_add_test(test_delete_vault)

qt_add_executable(test_delete_vault_windows test_delete_vault_windows.cpp intuitive_fixture.h)
target_link_libraries(test_delete_vault_windows PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_delete_vault_windows)
chrono_vault_add_test(test_delete_vault_windows)

# The vaults' order by dragging a card (D-087).
qt_add_executable(test_vault_card_drag test_vault_card_drag.cpp intuitive_fixture.h)
target_link_libraries(test_vault_card_drag PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_vault_card_drag)
chrono_vault_add_test(test_vault_card_drag)

# The vault menu: Lock, Move… and Forget… (D-060).
qt_add_executable(test_vault_menu test_vault_menu.cpp ../webdav_test_server.cpp ../webdav_test_server.h)
target_include_directories(test_vault_menu PRIVATE "${PROJECT_SOURCE_DIR}/tests")
target_link_libraries(test_vault_menu PRIVATE chrono_vault_ui Qt6::Gui Qt6::Network Qt6::Test)
chrono_vault_strict_warnings(test_vault_menu)
chrono_vault_add_test(test_vault_menu)

# Not found, Find vault…, Move synced first, the working copies' folders (D-086).
qt_add_executable(test_find_vault test_find_vault.cpp ../webdav_test_server.cpp ../webdav_test_server.h)
target_include_directories(test_find_vault PRIVATE "${PROJECT_SOURCE_DIR}/tests")
target_link_libraries(test_find_vault PRIVATE chrono_vault_ui Qt6::Gui Qt6::Network Qt6::Test)
chrono_vault_strict_warnings(test_find_vault)
chrono_vault_add_test(test_find_vault)

qt_add_executable(test_double_vaults test_double_vaults.cpp ../webdav_test_server.cpp ../webdav_test_server.h)
target_include_directories(test_double_vaults PRIVATE "${PROJECT_SOURCE_DIR}/tests")
target_link_libraries(test_double_vaults PRIVATE chrono_vault_ui Qt6::Gui Qt6::Network Qt6::Test)
chrono_vault_strict_warnings(test_double_vaults)
chrono_vault_add_test(test_double_vaults)

# What comes from the Chrono Quick Library, and the settings of version 1.
qt_add_executable(test_library_windows test_library_windows.cpp intuitive_fixture.h)
target_link_libraries(test_library_windows PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_library_windows)
chrono_vault_add_test(test_library_windows)

# Larger and smaller text.
qt_add_executable(test_font_scaling test_font_scaling.cpp intuitive_fixture.h)
target_link_libraries(test_font_scaling PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_font_scaling)
chrono_vault_add_test(test_font_scaling)
qt_add_executable(test_settings_buttons test_settings_buttons.cpp intuitive_fixture.h)
target_link_libraries(test_settings_buttons PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_settings_buttons)
chrono_vault_add_test(test_settings_buttons)
# Every page at four sizes of the text, two in each program, and what stays in place at every size: each program stays well within its time.
foreach(half 1 2)
    qt_add_executable(test_font_sizes_${half} test_font_scaling.cpp intuitive_fixture.h)
    target_compile_definitions(test_font_sizes_${half} PRIVATE CHRONO_VAULT_FONT_SIZES=${half})
    target_link_libraries(test_font_sizes_${half} PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
    chrono_vault_strict_warnings(test_font_sizes_${half})
    chrono_vault_add_test(test_font_sizes_${half})
endforeach()

# A vault that version 1.2.150 made, opened, changed, saved and opened again.
qt_add_executable(test_old_vault test_old_vault.cpp)
target_compile_definitions(test_old_vault PRIVATE TEST_DATA="${PROJECT_SOURCE_DIR}/tests/data")
target_link_libraries(test_old_vault PRIVATE chrono_vault_ui Qt6::Gui Qt6::Test)
chrono_vault_strict_warnings(test_old_vault)
chrono_vault_add_test(test_old_vault)

# The program ends, or stays, while another of its windows is open.
qt_add_executable(test_smallest_size test_smallest_size.cpp intuitive_fixture.h)
target_link_libraries(test_smallest_size PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_smallest_size)
chrono_vault_add_test(test_smallest_size)

# Its editor in every language, and its splitters, in a program of their own: each stays within the time limit (OR-11)
qt_add_executable(test_smallest_size_languages test_smallest_size.cpp intuitive_fixture.h)
target_compile_definitions(test_smallest_size_languages PRIVATE CHRONO_VAULT_LANGUAGES)
target_link_libraries(test_smallest_size_languages PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_smallest_size_languages)
chrono_vault_add_test(test_smallest_size_languages)
qt_add_executable(test_splitters test_smallest_size.cpp intuitive_fixture.h)
target_compile_definitions(test_splitters PRIVATE CHRONO_VAULT_SPLITTERS)
target_link_libraries(test_splitters PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_splitters)
chrono_vault_add_test(test_splitters)

qt_add_executable(test_closing test_closing.cpp intuitive_fixture.h)
target_link_libraries(test_closing PRIVATE chrono_vault_ui chrono_vault_uiplugin Qt6::GuiPrivate Qt6::Qml Qt6::Quick Qt6::Test)
chrono_vault_strict_warnings(test_closing)
chrono_vault_add_test(test_closing)

# No color in the code, and Chrono Vault's own readable in every theme; the check is the library's.
qt_add_executable(test_theme_colours test_theme_colours.cpp)
target_include_directories(test_theme_colours PRIVATE "${PROJECT_SOURCE_DIR}/chrono-quick-library/tests")
target_compile_definitions(test_theme_colours PRIVATE SOURCE_FOLDER="${PROJECT_SOURCE_DIR}")
target_link_libraries(test_theme_colours PRIVATE chrono_quick Qt6::Gui Qt6::Test)
chrono_vault_strict_warnings(test_theme_colours)
chrono_vault_add_test(test_theme_colours)

# Slower on Windows: seconds for each connection that is refused, and a slower screen.
if(WIN32)
    set_tests_properties(test_google_drive PROPERTIES TIMEOUT 90)
    set_tests_properties(test_webdav_sync PROPERTIES TIMEOUT 40)
endif()
# Opens every window of the program: 17 seconds in a debug build.
set_tests_properties(test_library_windows PROPERTIES TIMEOUT 40)
