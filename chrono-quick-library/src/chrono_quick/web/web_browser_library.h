// SPDX-License-Identifier: AGPL-3.0-only
//
// WebBrowserLibrary, the file of curl-impersonate, loaded so that nobody else sees its names.
// Copyright (C) 2026 Rob Vandenberg <RobVandenberg64@gmail.com>
//
// This program is free software: you can redistribute it and/or modify it
// under the terms of the GNU Affero General Public License version 3 as
// published by the Free Software Foundation.
//
// This program is distributed in the hope that it will be useful, but
// WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero
// General Public License for more details.
//
// You should have received a copy of the GNU Affero General Public License
// along with this program. If not, see <https://www.gnu.org/licenses/>.

#pragma once

// The names of curl's functions stay what they are: its header makes macros of some of them.
#define CURL_DISABLE_TYPECHECK
#include <curl/curl.h>

#include <QStringList>

// --- Version ------------------------------------------------------------
// web_browser_library.h 0.0.12

// --- Version history ----------------------------------------------------
// v0.0.12: Initial release

namespace chrono_quick {

// The functions of curl-impersonate that CWebReader uses.
//
// The library carries BoringSSL, zlib, zstd, nghttp2 and others inside it and exports their names, while Qt and the program
// have OpenSSL and their own copies. So it is never linked: a program that did would answer calls of the one with functions of
// the other. It is loaded when it is first needed, with names that only this class sees, and it uses its own before all others.
struct WebBrowserLibrary {
    decltype(&::curl_easy_init) easyInit = nullptr;
    decltype(&::curl_easy_setopt) easySetopt = nullptr;
    decltype(&::curl_easy_getinfo) easyGetinfo = nullptr;
    decltype(&::curl_easy_cleanup) easyCleanup = nullptr;
    decltype(&::curl_easy_impersonate) easyImpersonate = nullptr;
    decltype(&::curl_multi_init) multiInit = nullptr;
    decltype(&::curl_multi_add_handle) multiAddHandle = nullptr;
    decltype(&::curl_multi_remove_handle) multiRemoveHandle = nullptr;
    decltype(&::curl_multi_perform) multiPerform = nullptr;
    decltype(&::curl_multi_poll) multiPoll = nullptr;
    decltype(&::curl_multi_wakeup) multiWakeup = nullptr;
    decltype(&::curl_multi_info_read) multiInfoRead = nullptr;
    decltype(&::curl_multi_cleanup) multiCleanup = nullptr;
    decltype(&::curl_share_init) shareInit = nullptr;
    decltype(&::curl_share_setopt) shareSetopt = nullptr;
    decltype(&::curl_share_cleanup) shareCleanup = nullptr;
    decltype(&::curl_slist_append) slistAppend = nullptr;
    decltype(&::curl_slist_free_all) slistFreeAll = nullptr;

    // Null when the file isn't there or can't be used. The first call loads it, and it stays until the program ends.
    static const WebBrowserLibrary *get();
    // Where it may stand: beside the program file, in lib/ there, and in lib/ beside the program file's folder.
    static QStringList places();
};

} // namespace chrono_quick
