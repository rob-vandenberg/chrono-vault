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
# src/app/CMakeLists.txt 2.0.154

# --- Version history ----------------------------------------------------
# v2.0.154: The Japanese font beside the program; the translations are in the UI library (D-091)
# v2.0.151: Without Qt Widgets
# v0.0.40: The icons folder installed and copied beside the program (D-050)
# v0.0.4: The UI library itself, for the style and the icon; a window program with its icon; install
# v0.0.2: The translations are carried inside the program (D-008)
# v0.0.1: Initial release

qt_add_executable(chrono-vault
    main.cpp
)
target_link_libraries(chrono-vault PRIVATE
    chrono_vault_core
    chrono_vault_ui
    chrono_vault_uiplugin
    Qt6::Gui
    Qt6::Qml
    Qt6::Quick
)
chrono_vault_strict_warnings(chrono-vault)

# A window program, never a console one; on Windows its file carries the
# program's icon, which Explorer, the Start menu and the taskbar show (D-019).
set_target_properties(chrono-vault PROPERTIES WIN32_EXECUTABLE ON)
if(WIN32)
    file(TO_CMAKE_PATH "${CHRONO_VAULT_ICONS_DIR}/chrono-vault.ico" CHRONO_VAULT_ICO)
    configure_file("${PROJECT_SOURCE_DIR}/packaging/chrono-vault.rc.in" "${CMAKE_CURRENT_BINARY_DIR}/chrono-vault.rc" @ONLY)
    target_sources(chrono-vault PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/chrono-vault.rc")
endif()
add_dependencies(chrono-vault chrono_vault_icons)

install(TARGETS chrono-vault RUNTIME DESTINATION .)
# The icons that ship for the icon picker (D-050): the project's icons/ folder
# beside the program, installed and in the build folder alike, so the program
# finds them wherever it runs.
install(DIRECTORY "${PROJECT_SOURCE_DIR}/icons/" DESTINATION icons)
add_custom_command(TARGET chrono-vault POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory "${PROJECT_SOURCE_DIR}/icons" "$<TARGET_FILE_DIR:chrono-vault>/icons"
    VERBATIM
)
# The Japanese font (Noto Sans JP, OFL) beside the program, read only on a computer without a Japanese font (D-091).
set(CHRONO_VAULT_JAPANESE_FONTS "${PROJECT_SOURCE_DIR}/fonts/NotoSansJP-Regular.otf" "${PROJECT_SOURCE_DIR}/fonts/NotoSansJP-Bold.otf")
install(FILES ${CHRONO_VAULT_JAPANESE_FONTS} DESTINATION fonts)
add_custom_command(TARGET chrono-vault POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:chrono-vault>/fonts"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CHRONO_VAULT_JAPANESE_FONTS} "$<TARGET_FILE_DIR:chrono-vault>/fonts"
    VERBATIM
)
