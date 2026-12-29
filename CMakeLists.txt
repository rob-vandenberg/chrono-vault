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

cmake_minimum_required(VERSION 3.21)

project(chrono-vault VERSION 2.0.155 LANGUAGES CXX)

# --- Version ------------------------------------------------------------
# CMakeLists.txt 2.0.155

# --- Version history ----------------------------------------------------
# v2.0.155: Chrono Quick Library 0.0.11
# v2.0.154: Chrono Quick Library 0.0.10; thirteen languages
# v2.0.153: Chrono Quick Library 0.0.8
# v2.0.152: Version 2.0.152; the Chrono Quick Library through FetchContent, from the folder beside the project or its tag on GitHub
# v2.0.151: Version 2.0.151; the windows from the Chrono Quick Library, without Qt Widgets
# v1.2.150: Version 1.2.150; a long label of a field on two lines
# v1.2.149: Version 1.2.149; the copy button next to the three dots
# v1.2.148: Version 1.2.148; Empty Trash, Delete Permanently, a copy button on every field
# v1.2.147: Version 1.2.147; the answer of Check for update 16 from the button
# v1.2.146: Version 1.2.146; the answer of Check for update at most 360 wide
# v1.2.145: Version 1.2.145; the About box's texts at 11 points
# v1.2.144: Version 1.2.144; the About box as section 6 of the application requirements says
# v1.2.143: Version 1.2.143; the About box shows only our licence, its paragraphs one line each
# v1.0.134: Version 1.0.134; a vault shows its own name and can be renamed on this computer (D-084)
# v1.0.133: Version 1.0.133; every field's name can be changed, a template's field too (D-015 point 3)
# v0.8.132: Version 0.8.132; fingerprint unlock on Linux registers the keyring's search attributes for D-Bus
# v0.8.131: Version 0.8.131; Forget, Disconnect and Delete on a locked vault only; Continue, then the red action at the left (D-060, D-083)
# v0.8.130: Version 0.8.130; Forget, Disconnect and Delete: first the warning, then the password dialog (D-060, D-083)
# v0.8.129: Version 0.8.129; Forget, Disconnect and Delete: first the password dialog, then the warning (D-060, D-083)
# v0.8.128: Version 0.8.128; the password dialog per action, the fingerprint for the administrator only (D-043, D-060, D-073)
# v0.8.127: Version 0.8.127; Make primary asks the master password (D-074)
# v0.8.126: Version 0.8.126; the master password, the primary vault's, before the finger (D-043)
# v0.8.125: Version 0.8.125; the master password before the fingerprint (D-043)
# v0.8.124: Version 0.8.124; the tray icon only while its setting is on (D-019)
# v0.8.123: Version 0.8.123; the Delete dialog as its mockup (D-083)
# v0.8.122: Version 0.8.122; Delete a vault (D-083)
# v0.8.121: Version 0.8.121; every dialog as its mockup (D-082)
# v0.8.120: Version 0.8.120; one design for every dialog, WebDAV and Google Drive straight to the file dialog (D-082)
# v0.8.119: Version 0.8.119; Disconnect deletes nothing, no minimize button, the title, the top bar, Sort By (D-060, D-079, D-074, D-017, D-081)
# v0.8.118: Version 0.8.118; a double click on a vault's row opens it (D-071)
# v0.8.117: Version 0.8.117; a cloud vault's account on its row (D-080 point 20)
# v0.8.116: Version 0.8.116; a Google account per vault without a restart (D-080 point 13)
# v0.8.115: Version 0.8.115; Qt Network Authorization and the Google client (D-080)
# v0.8.114: Version 0.8.114 (D-080)
# v0.7.113: Version 0.7.113
# v0.7.112: Version 0.7.112 (D-046, D-079)
# v0.7.111: Version 0.7.111 (D-079)
# v0.7.110: Version 0.7.110
# v0.7.109: Version 0.7.109
# v0.7.108: Version 0.7.108 (D-077)
# v0.7.107: Version 0.7.107 (D-076)
# v0.6.106: Version 0.6.106
# v0.6.105: Version 0.6.105 (D-074)
# v0.6.104: Version 0.6.104
# v0.6.103: Version 0.6.103 (D-073)
# v0.6.102: Version 0.6.102
# v0.6.101: Version 0.6.101 (D-072)
# v0.6.100: Version 0.6.100 (D-071)
# v0.6.99: Version 0.6.99
# v0.6.98: Version 0.6.98
# v0.6.97: Version 0.6.97
# v0.6.96: Version 0.6.96
# v0.6.95: Version 0.6.95
# v0.6.94: Version 0.6.94 (D-070)
# v0.6.93: Version 0.6.93
# v0.6.92: Version 0.6.92 (D-069)
# v0.6.91: Version 0.6.91; Qt 6.9 or newer (D-068)
# v0.6.90: Version 0.6.90
# v0.6.89: Version 0.6.89
# v0.6.88: Version 0.6.88
# v0.6.87: Version 0.6.87
# v0.6.86: Version 0.6.86
# v0.5.85: Version 0.5.85
# v0.5.84: Version 0.5.84
# v0.5.83: Version 0.5.83
# v0.5.82: Version 0.5.82
# v0.5.81: Version 0.5.81
# v0.5.80: Version 0.5.80
# v0.5.79: Version 0.5.79
# v0.5.78.3: Debug version 0.5.78.3
# v0.5.78.2: Debug version 0.5.78.2
# v0.5.78.1: Debug version 0.5.78.1
# v0.5.78: Version 0.5.78
# v0.5.77: Version 0.5.77
# v0.5.76: Version 0.5.76
# v0.5.75: Version 0.5.75
# v0.4.74: Version 0.4.74
# v0.4.73: Version 0.4.73
# v0.4.72.1: Debug version: Windows Hello's window in the --debug log
# v0.4.72: Version 0.4.72
# v0.4.71: Version 0.4.71
# v0.4.70: Version 0.4.70
# v0.3.67: Version 0.3.67
# v0.3.66: Version 0.3.66
# v0.3.65: Version 0.3.65
# v0.3.64: Version 0.3.64
# v0.3.63: Version 0.3.63
# v0.3.62: Version 0.3.62
# v0.3.61: Version 0.3.61
# v0.3.60: Version 0.3.60: WebDAV storage (D-057)
# v0.2.59: Version 0.2.59
# v0.2.58: Version 0.2.58
# v0.2.57: Version 0.2.57
# v0.2.56: Version 0.2.56
# v0.2.55: Version 0.2.55
# v0.2.54: Version 0.2.54
# v0.2.53: Version 0.2.53
# v0.2.52: Version 0.2.52
# v0.2.51: Version 0.2.51
# v0.2.50: Version 0.2.50
# v0.2.49: Version 0.2.49
# v0.2.48: Version 0.2.48
# v0.2.47: Version 0.2.47
# v0.2.46: Version 0.2.46
# v0.2.45: Version 0.2.45, merging (D-054)
# v0.1.44: Version 0.1.44
# v0.1.43: Version 0.1.43
# v0.1.42: Version 0.1.42
# v0.1.41: Version 0.1.41
# v0.0.40: Version 0.0.40
# v0.0.39: Version 0.0.39
# v0.0.38: Version 0.0.38
# v0.0.37: Version 0.0.37
# v0.0.36: Version 0.0.36
# v0.0.35: Version 0.0.35
# v0.0.34: Version 0.0.34
# v0.0.33: Version 0.0.33
# v0.0.32: Version 0.0.32
# v0.0.31: Version 0.0.31
# v0.0.30: Version 0.0.30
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
# v0.0.18: Version 0.0.18
# v0.0.17: Version 0.0.17
# v0.0.16: Version 0.0.16
# v0.0.15: Version 0.0.15
# v0.0.14: Version 0.0.14
# v0.0.13: Version 0.0.13
# v0.0.12: Version 0.0.12
# v0.0.11: Version 0.0.11
# v0.0.10: Version 0.0.10; Chrono Vault's own style (D-023)
# v0.0.9: Version 0.0.9
# v0.0.8: Version 0.0.8
# v0.0.7: Version 0.0.7
# v0.0.6: Version 0.0.6
# v0.0.5: Version 0.0.5; Qt DBus on Linux, for installing an update through PackageKit (D-021)
# v0.0.4: Qt Widgets (the tray) and Qt Svg (the icons); the icon tool; tests can be left out of a release
# v0.0.3: Qt Concurrent, for the slow steps off the window's thread (OR-5)
# v0.0.2: Translations with Poedit (D-008); OpenSSL 3.2 or newer, for Argon2id and AES-256-GCM (D-013)
# v0.0.1: Initial release

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(CHRONO_VAULT_BUILD_TESTS "Build the tests (a release build leaves them out)" ON)
option(CHRONO_VAULT_SANITIZE "Build with AddressSanitizer and UndefinedBehaviorSanitizer" OFF)

find_package(Qt6 6.10 REQUIRED COMPONENTS Core Gui GuiPrivate Svg Network NetworkAuth Qml Quick QuickControls2 Concurrent Test LinguistTools)
# The program's Google client for Google Drive (D-080), given by the build
# scripts from a private file; empty means no Google Drive in this build.
set(CHRONO_VAULT_GOOGLE_CLIENT_ID "" CACHE STRING "The Google client ID for Google Drive")
set(CHRONO_VAULT_GOOGLE_CLIENT_SECRET "" CACHE STRING "The Google client secret for Google Drive")
qt_standard_project_setup(REQUIRES 6.8)
find_package(OpenSSL 3.2 REQUIRED COMPONENTS Crypto)
if(LINUX)
    # PackageKit, which installs an update on Linux (D-021).
    find_package(Qt6 REQUIRED COMPONENTS DBus)
endif()

include(cmake/ChronoVaultBuild.cmake)
include(cmake/ChronoVaultTranslations.cmake)

add_subdirectory(src/tools)
add_subdirectory(src/core)
# The windows, their look, the settings windows, the About box and the updates.
# The Chrono Quick Library comes from its own repository at the version below, by itself: one clone of Chrono Vault is enough
# to build it. Where the library's own folder stands beside the project folder, that folder is used instead, without a download.
include(FetchContent)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)  # the files of the archive get the time of the download
endif()
FetchContent_Declare(chrono_quick_library
    URL https://github.com/rob-vandenberg/chrono-quick-library/archive/refs/tags/0.0.11.tar.gz
    URL_HASH SHA256=79eeaa305c8ab9a4427d6bfd69fa42b64db312d078f4530b02bcc58b33911e33)
if(NOT DEFINED FETCHCONTENT_SOURCE_DIR_CHRONO_QUICK_LIBRARY AND EXISTS "${CMAKE_SOURCE_DIR}/../chrono-quick-library/CMakeLists.txt")
    set(FETCHCONTENT_SOURCE_DIR_CHRONO_QUICK_LIBRARY "${CMAKE_SOURCE_DIR}/../chrono-quick-library")
endif()
FetchContent_MakeAvailable(chrono_quick_library)
# Where the library stands, for the scripts that make the packages and the setup
file(WRITE "${CMAKE_BINARY_DIR}/chrono-quick-library-folder.txt" "${chrono_quick_library_SOURCE_DIR}\n")
add_subdirectory(qml)
add_subdirectory(src/app)

if(CHRONO_VAULT_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
