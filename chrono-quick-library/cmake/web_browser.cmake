# SPDX-License-Identifier: AGPL-3.0-only

# The method Browser of CWebReader: curl-impersonate, fetched when the program says set(CHRONO_QUICK_WEB_BROWSER ON).
# docs/web-reader.md says how a program uses it, and how to go to a newer version.
#
# The library is never linked. Its file goes beside every program of the build that has the Chrono Quick Library, and
# chrono_quick_install_web_browser() puts it, with its licenses, in a package. CWebReader loads it when it is needed.

# --- Version ------------------------------------------------------------
# web_browser.cmake 0.0.12

# --- Version history ----------------------------------------------------
# v0.0.12: Initial release

# The official files of the release, with the SHA-256 that GitHub gives. A newer version: change these three, then
# src/chrono_quick/web/web_profiles.cpp and the expected values in tests/test_web_browser.cpp.
set(CHRONO_QUICK_CURL_IMPERSONATE_VERSION 2.5.0)
set(CHRONO_QUICK_CURL_IMPERSONATE_LINUX 8bc741efc6f69b3b695f0ae96301ce49e21ff80762de431db0fa75adb93c92be)
set(CHRONO_QUICK_CURL_IMPERSONATE_WINDOWS 255e8ba7a39f001480e5d0d24b1e999fe2a2ecad21e766eafdeaea8091c58e1b)

set(chrono_quick_has_web_browser OFF)
if(CHRONO_QUICK_WEB_BROWSER)
    if(CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|amd64)$" AND CMAKE_SIZEOF_VOID_P EQUAL 8 AND (LINUX OR MSVC))
        set(chrono_quick_has_web_browser ON)
    else()
        message(WARNING "CHRONO_QUICK_WEB_BROWSER: curl-impersonate is only fetched for Linux and Windows on x86_64. "
            "The method Browser of CWebReader says \"not in this build\".")
    endif()
endif()

if(chrono_quick_has_web_browser)
    include(FetchContent)
    if(POLICY CMP0135)
        cmake_policy(SET CMP0135 NEW)
    endif()
    if(WIN32)
        set(system win32)
        set(hash ${CHRONO_QUICK_CURL_IMPERSONATE_WINDOWS})
    else()
        set(system linux-gnu)
        set(hash ${CHRONO_QUICK_CURL_IMPERSONATE_LINUX})
    endif()
    # FETCHCONTENT_SOURCE_DIR_CURL_IMPERSONATE names a folder with the unpacked file; then nothing is fetched.
    FetchContent_Declare(curl_impersonate
        URL "https://github.com/lexiforest/curl-impersonate/releases/download/v${CHRONO_QUICK_CURL_IMPERSONATE_VERSION}/libcurl-impersonate-v${CHRONO_QUICK_CURL_IMPERSONATE_VERSION}.x86_64-${system}.tar.gz"
        URL_HASH SHA256=${hash})
    FetchContent_MakeAvailable(curl_impersonate)

    set(chrono_quick_web_browser_folder "${CMAKE_CURRENT_BINARY_DIR}/web-browser")
    file(MAKE_DIRECTORY "${chrono_quick_web_browser_folder}")
    if(WIN32)
        set(fetched "${curl_impersonate_SOURCE_DIR}/lib/libcurl-impersonate.dll")
        set(file_name libcurl-impersonate.dll)
    else()
        set(fetched "${curl_impersonate_SOURCE_DIR}/libcurl-impersonate.so.4")
        set(file_name libcurl-impersonate.so.4)
    endif()
    if(NOT EXISTS "${fetched}")
        message(FATAL_ERROR "curl-impersonate has no ${fetched}")
    endif()
    set(chrono_quick_web_browser_file "${chrono_quick_web_browser_folder}/${file_name}")
    file(REAL_PATH "${fetched}" fetched)
    if(NOT EXISTS "${chrono_quick_web_browser_file}" OR "${fetched}" IS_NEWER_THAN "${chrono_quick_web_browser_file}")
        # Without the names and lines for a debugger, which are five times as large as the rest
        set(stripped 1)
        if(LINUX AND CMAKE_STRIP)
            execute_process(COMMAND "${CMAKE_STRIP}" --strip-unneeded -o "${chrono_quick_web_browser_file}" "${fetched}" RESULT_VARIABLE stripped)
        endif()
        if(NOT stripped EQUAL 0)
            file(COPY_FILE "${fetched}" "${chrono_quick_web_browser_file}")
        endif()
    endif()
    file(GLOB licenses "${curl_impersonate_SOURCE_DIR}/LICENSE*")
    set_property(GLOBAL PROPERTY CHRONO_QUICK_WEB_BROWSER_FILE "${chrono_quick_web_browser_file}")
    set_property(GLOBAL PROPERTY CHRONO_QUICK_WEB_BROWSER_LICENSES "${licenses}")

    target_sources(chrono_quick PRIVATE
        src/chrono_quick/web/web_browser_engine.cpp
        src/chrono_quick/web/web_browser_engine.h
        src/chrono_quick/web/web_browser_library.cpp
        src/chrono_quick/web/web_browser_library.h)
    target_compile_definitions(chrono_quick PRIVATE CHRONO_QUICK_HAS_WEB_BROWSER CHRONO_QUICK_WEB_BROWSER_FILE="${file_name}")
    target_include_directories(chrono_quick SYSTEM PRIVATE "${curl_impersonate_SOURCE_DIR}/include")
    target_link_libraries(chrono_quick PRIVATE ${CMAKE_DL_LIBS})

    # At the end of everything, when every program is known: the file beside each one that links the library
    cmake_language(DEFER DIRECTORY "${CMAKE_SOURCE_DIR}" CALL chrono_quick_place_web_browser)
endif()

# Puts the file of the method Browser and its licenses where a package takes them from, with `cmake --install`:
#   chrono_quick_install_web_browser(DESTINATION lib LICENSES licences/curl-impersonate)
# DESTINATION is the folder of the program file, or lib in it or beside it. Without the method Browser it does nothing.
function(chrono_quick_install_web_browser)
    cmake_parse_arguments(PARSE_ARGV 0 to "" "DESTINATION;LICENSES;COMPONENT" "")
    if(NOT to_DESTINATION OR NOT to_LICENSES)
        message(FATAL_ERROR "chrono_quick_install_web_browser() needs DESTINATION and LICENSES")
    endif()
    get_property(file GLOBAL PROPERTY CHRONO_QUICK_WEB_BROWSER_FILE)
    get_property(licenses GLOBAL PROPERTY CHRONO_QUICK_WEB_BROWSER_LICENSES)
    if(NOT file)
        return()
    endif()
    set(component "")
    if(to_COMPONENT)
        set(component COMPONENT "${to_COMPONENT}")
    endif()
    install(PROGRAMS "${file}" DESTINATION "${to_DESTINATION}" ${component})
    install(FILES ${licenses} DESTINATION "${to_LICENSES}" ${component})
endfunction()

function(chrono_quick_programs_in folder found)
    get_property(targets DIRECTORY "${folder}" PROPERTY BUILDSYSTEM_TARGETS)
    foreach(target IN LISTS targets)
        get_target_property(kind ${target} TYPE)
        if(kind STREQUAL "EXECUTABLE")
            list(APPEND ${found} ${target})
        endif()
    endforeach()
    get_property(folders DIRECTORY "${folder}" PROPERTY SUBDIRECTORIES)
    foreach(each IN LISTS folders)
        chrono_quick_programs_in("${each}" ${found})
    endforeach()
    set(${found} "${${found}}" PARENT_SCOPE)
endfunction()

# Whether a target has the library, also through another one
function(chrono_quick_links_the_library target answer)
    set(open ${target})
    set(seen "")
    set(${answer} OFF PARENT_SCOPE)
    while(open)
        list(POP_FRONT open each)
        if(each STREQUAL "chrono_quick")
            set(${answer} ON PARENT_SCOPE)
            return()
        endif()
        if(each IN_LIST seen OR NOT TARGET "${each}")
            continue()
        endif()
        list(APPEND seen "${each}")
        foreach(property IN ITEMS LINK_LIBRARIES INTERFACE_LINK_LIBRARIES)
            get_target_property(linked ${each} ${property})
            if(linked)
                string(REGEX REPLACE "\\$<LINK_ONLY:([^>]*)>" "\\1" linked "${linked}")
                list(APPEND open ${linked})
            endif()
        endforeach()
    endwhile()
endfunction()

function(chrono_quick_place_web_browser)
    get_property(file GLOBAL PROPERTY CHRONO_QUICK_WEB_BROWSER_FILE)
    set(programs "")
    chrono_quick_programs_in("${CMAKE_SOURCE_DIR}" programs)
    set(having_it "")
    set(copies "")
    foreach(program IN LISTS programs)
        chrono_quick_links_the_library(${program} has_it)
        if(has_it)
            list(APPEND having_it ${program})
            list(APPEND copies COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${file}" "$<TARGET_FILE_DIR:${program}>/")
        endif()
    endforeach()
    if(having_it)
        # One after the other, because programs often stand in the same folder
        add_custom_target(chrono_quick_web_browser_beside_programs ${copies} VERBATIM)
        foreach(program IN LISTS having_it)
            add_dependencies(${program} chrono_quick_web_browser_beside_programs)
        endforeach()
    endif()
endfunction()
