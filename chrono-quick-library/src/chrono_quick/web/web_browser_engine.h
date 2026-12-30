// SPDX-License-Identifier: AGPL-3.0-only
//
// WebBrowserEngine, the method Browser: curl-impersonate in a thread of its own.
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

#include "chrono_quick/web/web_browser_library.h"
#include "chrono_quick/web/web_receiver.h"

#include <QMutex>
#include <QSet>

#include <atomic>
#include <map>
#include <memory>
#include <thread>
#include <vector>

// --- Version ------------------------------------------------------------
// web_browser_engine.h 0.0.12

// --- Version history ----------------------------------------------------
// v0.0.12: Initial release

namespace chrono_quick {

// Everything about the browser comes from curl_easy_impersonate(): its ciphers, its HTTP version, its headers and their
// order. This class sets nothing of that. What it sets is where to go, what the program asks for, how the certificate is
// checked, and where the answer goes.
class WebBrowserEngine final : public WebEngine
{
public:
    WebBrowserEngine(const WebBrowserLibrary &library, const WebListener &listener);
    ~WebBrowserEngine() override;

    void start(quint64 number, const WebRequest &request) override;
    void stop(quint64 number) override;
    void forgetCookies() override;

private:
    // One request while it runs: everything curl reads must stay where it is until the end.
    struct Transfer {
        Transfer(quint64 number, const WebRequest &request, const WebListener &listener)
            : receiver(number, request, listener) {}
        WebReceiver receiver;
        CURL *handle = nullptr;
        curl_slist *headers = nullptr;
        QByteArray certificates;
        QByteArray proxy;
        curl_off_t received = 0;
        curl_off_t went = 0;  // bytes of the request that are away
    };
    struct Asked {
        quint64 number;
        WebRequest request;
    };

    void run();
    void begin(const Asked &asked);
    CURLcode prepare(Transfer &transfer);
    void giveCertificates(Transfer &transfer);
    void giveProxy(Transfer &transfer);
    void end(quint64 number, CURLcode result);
    void letGo(Transfer &transfer);
    static CWeb::Problem problemOf(CURLcode result);

    static size_t headerCame(char *bytes, size_t size, size_t count, void *transfer);
    static size_t bodyCame(char *bytes, size_t size, size_t count, void *transfer);
    static int moved(void *transfer, curl_off_t total, curl_off_t received, curl_off_t toSend, curl_off_t sent);

    const WebBrowserLibrary &m_curl;
    WebListener m_listener;
    CURLM *m_multi = nullptr;
    CURLSH *m_cookies = nullptr;
    std::map<quint64, std::unique_ptr<Transfer>> m_transfers;

    QMutex m_mutex;  // for the four below, which the reader's thread fills
    std::vector<Asked> m_asked;
    QSet<quint64> m_stopped;
    bool m_forgets = false;
    std::atomic_bool m_ends = false;
    std::thread m_thread;
};

} // namespace chrono_quick
