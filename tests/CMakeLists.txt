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
# tests/CMakeLists.txt 2.0.156

# --- Version history ----------------------------------------------------
# v2.0.156: Compiled QML is not written into the home folder: a busy disk made tests run into their time limit
# v0.0.4: LeakSanitizer ignores fontconfig's own lasting configuration only
# v0.0.1: Initial release

# Every test: at most 20 seconds, and never a window on the screen (OR-11).
function(chrono_vault_add_test name)
    add_test(NAME ${name} COMMAND ${name})
    set_tests_properties(${name} PROPERTIES
        TIMEOUT 20
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen;QML_DISK_CACHE=aot;LSAN_OPTIONS=suppressions=${PROJECT_SOURCE_DIR}/tests/lsan-suppressions.txt"
    )
endfunction()

add_subdirectory(unit)
add_subdirectory(integration)
