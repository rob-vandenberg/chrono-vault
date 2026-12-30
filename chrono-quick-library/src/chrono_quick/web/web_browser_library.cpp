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

#include "chrono_quick/web/web_browser_library.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QLoggingCategory>

#ifdef Q_OS_WIN
#include <qt_windows.h>
#else
#include <dlfcn.h>
#endif

// --- Version ------------------------------------------------------------
// web_browser_library.cpp 0.0.12

// --- Version history ----------------------------------------------------
// v0.0.12: Initial release

namespace chrono_quick {

namespace {

Q_LOGGING_CATEGORY(webReader, "chrono.quick.web")

#ifdef Q_OS_WIN
using File = HMODULE;

File load(const QString &path)
{
    // On Windows every file asks for its names from a file it names itself, so nothing can mix.
    return LoadLibraryExW(reinterpret_cast<const wchar_t *>(QDir::toNativeSeparators(path).utf16()), nullptr,
                          LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_SYSTEM32);
}

void *find(File file, const char *name)
{
    return reinterpret_cast<void *>(GetProcAddress(file, name));
}
#else
using File = void *;

File load(const QString &path)
{
    // RTLD_LOCAL: nobody else gets its names. RTLD_DEEPBIND: it gets its own ones, also where the program has the same
    // names already, of OpenSSL, zlib or another curl.
    return dlopen(QFile::encodeName(path).constData(), RTLD_NOW | RTLD_LOCAL | RTLD_DEEPBIND);
}

void *find(File file, const char *name)
{
    return dlsym(file, name);
}
#endif

const WebBrowserLibrary *loaded()
{
    static WebBrowserLibrary library;
    for (const QString &path : WebBrowserLibrary::places()) {
        if (!QFileInfo(path).isFile())
            continue;
        const File file = load(path);
        if (!file) {
            qCWarning(webReader, "%s can't be loaded", qUtf8Printable(path));
            continue;
        }
        bool isWhole = true;
        const auto take = [&](auto &function, const char *name) {
            function = reinterpret_cast<std::remove_reference_t<decltype(function)>>(find(file, name));
            isWhole = isWhole && function;
        };
        decltype(&::curl_global_init) globalInit = nullptr;
        take(globalInit, "curl_global_init");
        take(library.easyInit, "curl_easy_init");
        take(library.easySetopt, "curl_easy_setopt");
        take(library.easyGetinfo, "curl_easy_getinfo");
        take(library.easyCleanup, "curl_easy_cleanup");
        take(library.easyImpersonate, "curl_easy_impersonate");
        take(library.multiInit, "curl_multi_init");
        take(library.multiAddHandle, "curl_multi_add_handle");
        take(library.multiRemoveHandle, "curl_multi_remove_handle");
        take(library.multiPerform, "curl_multi_perform");
        take(library.multiPoll, "curl_multi_poll");
        take(library.multiWakeup, "curl_multi_wakeup");
        take(library.multiInfoRead, "curl_multi_info_read");
        take(library.multiCleanup, "curl_multi_cleanup");
        take(library.shareInit, "curl_share_init");
        take(library.shareSetopt, "curl_share_setopt");
        take(library.shareCleanup, "curl_share_cleanup");
        take(library.slistAppend, "curl_slist_append");
        take(library.slistFreeAll, "curl_slist_free_all");
        if (isWhole && globalInit(CURL_GLOBAL_DEFAULT) == CURLE_OK)
            return &library;
        qCWarning(webReader, "%s is not a curl-impersonate that can be used", qUtf8Printable(path));
    }
    return nullptr;
}

} // namespace

QStringList WebBrowserLibrary::places()
{
    const QString name = QStringLiteral(CHRONO_QUICK_WEB_BROWSER_FILE);
    const QDir folder(QCoreApplication::applicationDirPath());
    return {folder.filePath(name), folder.filePath(QStringLiteral("lib/") + name),
            QDir::cleanPath(folder.filePath(QStringLiteral("../lib/") + name))};
}

const WebBrowserLibrary *WebBrowserLibrary::get()
{
    static const WebBrowserLibrary *const library = loaded();
    return library;
}

} // namespace chrono_quick
