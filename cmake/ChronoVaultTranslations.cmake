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
# ChronoVaultTranslations.cmake 2.0.156

# --- Version history ----------------------------------------------------
# v2.0.156: Makes its folder itself: Ninja does that, a Makefile does not
# v2.0.154: Qt's own words in every catalog, for the packages have none (D-091)
# v2.0.151: On the Chrono Quick Library
# v0.0.40: The icon picker's headings from icons/icons.md (D-050)
# v0.0.2: Initial release

# Translations with Poedit (D-008). US English is written in the code; every
# other language is a .po file in translations/, made in Poedit from the
# template translations/chrono-vault.pot.
#
#   cmake --build build --target update_translations
#       gathers every text of the code and the windows into
#       translations/chrono-vault.ts (Qt's own format) and from that writes
#       translations/chrono-vault.pot, the template Poedit opens.
#
# Every translations/chrono-vault_<language>.po is compiled at build time and
# carried inside the program, under :/i18n.

set(CHRONO_VAULT_TRANSLATIONS_DIR "${PROJECT_SOURCE_DIR}/translations")

add_custom_target(update_translations
    # The icon picker's headings from icons/icons.md, as texts to translate (D-050).
    COMMAND ${CMAKE_COMMAND} -DICONS_MD=${PROJECT_SOURCE_DIR}/icons/icons.md
            -DOUT=${PROJECT_BINARY_DIR}/icon_headings/icon_headings.cpp
            -P ${PROJECT_SOURCE_DIR}/cmake/IconHeadings.cmake
    COMMAND Qt6::lupdate -silent -locations relative -extensions cpp,h,qml
            "${PROJECT_SOURCE_DIR}/src" "${PROJECT_SOURCE_DIR}/qml" "${PROJECT_BINARY_DIR}/icon_headings"
            -ts "${CHRONO_VAULT_TRANSLATIONS_DIR}/chrono-vault.ts"
    COMMAND Qt6::lconvert -i "${CHRONO_VAULT_TRANSLATIONS_DIR}/chrono-vault.ts"
            -o "${CHRONO_VAULT_TRANSLATIONS_DIR}/chrono-vault.pot" -of pot
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
    COMMENT "Gathering the texts into translations/chrono-vault.ts and chrono-vault.pot"
    VERBATIM
)

# Compiles every .po into a .qm and carries them inside the given target.
function(chrono_vault_add_translations target)
    file(GLOB po_files CONFIGURE_DEPENDS "${CHRONO_VAULT_TRANSLATIONS_DIR}/chrono-vault_*.po")
    set(qm_files "")
    file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/i18n")
    foreach(po_file IN LISTS po_files)
        get_filename_component(name "${po_file}" NAME_WE)
        set(qm_file "${CMAKE_CURRENT_BINARY_DIR}/i18n/${name}.qm")
        # Qt's own words with them: those of the buttons (Cancel, Apply) and of the keys (Strg, Entf), which the packages
        # bring along in no other way. Where Qt lacks the language, ours; where its words are others than ours, ours.
        string(REGEX REPLACE "^chrono-vault_" "" code "${name}")
        set(qt_words "")
        set(own_ts "${CHRONO_VAULT_TRANSLATIONS_DIR}/qt/qtbase_${code}.ts")
        set(own_words "${CHRONO_VAULT_TRANSLATIONS_DIR}/qt/words_${code}.ts")
        set(qt_shipped "${QT6_INSTALL_PREFIX}/${QT6_INSTALL_TRANSLATIONS}/qtbase_${code}.qm")
        if(EXISTS "${own_ts}")
            list(APPEND qt_words "${own_ts}")
        elseif(EXISTS "${qt_shipped}")
            list(APPEND qt_words "${qt_shipped}")
        elseif(NOT code MATCHES "^en")
            message(FATAL_ERROR "Qt's own texts in '${code}' are missing: ${qt_shipped}")
        endif()
        if(EXISTS "${own_words}")
            list(APPEND qt_words "${own_words}")
        endif()
        set(inputs "")
        foreach(file IN LISTS qt_words)
            list(APPEND inputs -i "${file}")
        endforeach()
        add_custom_command(
            OUTPUT "${qm_file}"
            COMMAND Qt6::lconvert ${inputs} -i "${po_file}" -o "${qm_file}" -of qm -target-language ${code}
            DEPENDS "${po_file}" ${qt_words}
            VERBATIM
        )
        list(APPEND qm_files "${qm_file}")
    endforeach()
    if(qm_files)
        qt_add_resources(${target} chrono_vault_translations
            PREFIX "/i18n"
            BASE "${CMAKE_CURRENT_BINARY_DIR}/i18n"
            FILES ${qm_files}
        )
    endif()
endfunction()
