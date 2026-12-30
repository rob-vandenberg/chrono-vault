# SPDX-License-Identifier: AGPL-3.0-only

# The library's own translation catalog, made in Poedit. US English is written in the code; every other language is a .po file in
# translations/, made from the template translations/chrono-quick-library.pot.
#
#   cmake --build build --target update_quick_library_translations
#       gathers every text of the library into translations/chrono-quick-library.ts (Qt's own format) and from that writes
#       translations/chrono-quick-library.pot, the template Poedit opens.
#
# The library carries its translations itself, under :/chrono_quick/i18n, and CProgram loads the one of the language in use.

# --- Version ------------------------------------------------------------
# translations.cmake 0.0.7

# --- Version history ----------------------------------------------------
# v0.0.7: Builds with make too
# v0.0.2: Initial release

find_package(Qt6 REQUIRED COMPONENTS LinguistTools)

set(CHRONO_QUICK_TRANSLATIONS_DIR "${CMAKE_CURRENT_LIST_DIR}/../translations")

add_custom_target(update_quick_library_translations
    COMMAND Qt6::lupdate -silent -locations relative -extensions cpp,h,qml "${CMAKE_CURRENT_LIST_DIR}/../src"
            -ts "${CHRONO_QUICK_TRANSLATIONS_DIR}/chrono-quick-library.ts"
    COMMAND Qt6::lconvert -i "${CHRONO_QUICK_TRANSLATIONS_DIR}/chrono-quick-library.ts"
            -o "${CHRONO_QUICK_TRANSLATIONS_DIR}/chrono-quick-library.pot" -of pot
    COMMENT "Gathering the library's texts into translations/chrono-quick-library.ts and chrono-quick-library.pot"
    VERBATIM
)

# Compiles every .po into a .qm and carries them inside the given target.
function(chrono_quick_add_translations target)
    file(GLOB po_files CONFIGURE_DEPENDS "${CHRONO_QUICK_TRANSLATIONS_DIR}/chrono-quick-library_*.po")
    set(qm_files "")
    file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/i18n") # make does not make it itself
    foreach(po_file IN LISTS po_files)
        get_filename_component(name "${po_file}" NAME_WE)
        set(qm_file "${CMAKE_CURRENT_BINARY_DIR}/i18n/${name}.qm")
        add_custom_command(OUTPUT "${qm_file}" COMMAND Qt6::lconvert -i "${po_file}" -o "${qm_file}" -of qm DEPENDS "${po_file}" VERBATIM)
        list(APPEND qm_files "${qm_file}")
    endforeach()
    if(qm_files)
        qt_add_resources(${target} chrono_quick_translations PREFIX "/chrono_quick/i18n" BASE "${CMAKE_CURRENT_BINARY_DIR}/i18n" FILES ${qm_files})
    endif()
endfunction()
