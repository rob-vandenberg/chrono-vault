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

#include "chrono_quick/web/web_browser_engine.h"

#include "chrono_quick/web/web_certificates.h"
#include "chrono_quick/web/web_profiles.h"

#include <QFile>
#include <QMutexLocker>
#include <QNetworkProxyFactory>

#include <utility>

// --- Version ------------------------------------------------------------
// web_browser_engine.cpp 0.0.12

// --- Version history ----------------------------------------------------
// v0.0.12: Initial release

namespace chrono_quick {

namespace {
constexpr int kLongestLook = 250;  // milliseconds between two looks at the clock; a stop doesn't wait for it

bool isHeaderOf(const WebHeaders &headers, const char *name)
{
    for (const auto &each : headers) {
        if (each.first.compare(name, Qt::CaseInsensitive) == 0)
            return true;
    }
    return false;
}
}

WebBrowserEngine::WebBrowserEngine(const WebBrowserLibrary &library, const WebListener &listener)
    : m_curl(library)
    , m_listener(listener)
    , m_multi(library.multiInit())
{
    m_thread = std::thread([this] { run(); });
}

WebBrowserEngine::~WebBrowserEngine()
{
    m_ends = true;
    m_curl.multiWakeup(m_multi);
    m_thread.join();
}

void WebBrowserEngine::start(quint64 number, const WebRequest &request)
{
    {
        const QMutexLocker locker(&m_mutex);
        m_asked.push_back({number, request});
    }
    m_curl.multiWakeup(m_multi);
}

void WebBrowserEngine::stop(quint64 number)
{
    {
        const QMutexLocker locker(&m_mutex);
        m_stopped.insert(number);
    }
    m_curl.multiWakeup(m_multi);
}

void WebBrowserEngine::forgetCookies()
{
    {
        const QMutexLocker locker(&m_mutex);
        m_forgets = true;
    }
    m_curl.multiWakeup(m_multi);
}

void WebBrowserEngine::run()
{
    m_cookies = m_curl.shareInit();
    m_curl.shareSetopt(m_cookies, CURLSHOPT_SHARE, CURL_LOCK_DATA_COOKIE);
    while (!m_ends) {
        std::vector<Asked> asked;
        QSet<quint64> stopped;
        bool forgets = false;
        {
            const QMutexLocker locker(&m_mutex);
            asked.swap(m_asked);
            stopped.swap(m_stopped);
            forgets = std::exchange(m_forgets, false);
        }
        if (forgets) {
            // "ALL" empties the cookies that this handle shares with the others.
            CURL *handle = m_curl.easyInit();
            m_curl.easySetopt(handle, CURLOPT_SHARE, m_cookies);
            m_curl.easySetopt(handle, CURLOPT_COOKIELIST, "ALL");
            m_curl.easyCleanup(handle);
        }
        for (const Asked &each : asked)
            begin(each);

        int running = 0;
        m_curl.multiPerform(m_multi, &running);
        int waiting = 0;
        while (const CURLMsg *message = m_curl.multiInfoRead(m_multi, &waiting)) {
            if (message->msg != CURLMSG_DONE)
                continue;
            const CURLcode result = message->data.result;
            char *transfer = nullptr;
            m_curl.easyGetinfo(message->easy_handle, CURLINFO_PRIVATE, &transfer);
            end(reinterpret_cast<Transfer *>(transfer)->receiver.number(), result);
        }
        std::vector<quint64> over;
        for (const auto &[number, transfer] : m_transfers) {
            if (stopped.contains(number))
                transfer->receiver.breakOff(CWeb::Problem::Stopped);
            else if (transfer->receiver.isTimeOver())
                transfer->receiver.breakOff(CWeb::Problem::TimeOver);
            else
                continue;
            over.push_back(number);
        }
        for (const quint64 number : over)
            end(number, CURLE_ABORTED_BY_CALLBACK);

        m_curl.multiPoll(m_multi, nullptr, 0, m_transfers.empty() ? 60 * 1000 : kLongestLook, nullptr);
    }
    for (const auto &[number, transfer] : m_transfers)
        letGo(*transfer);
    m_transfers.clear();
    m_curl.multiCleanup(m_multi);
    m_curl.shareCleanup(m_cookies);
}

void WebBrowserEngine::begin(const Asked &asked)
{
    auto transfer = std::make_unique<Transfer>(asked.number, asked.request, m_listener);
    Transfer &here = *transfer;
    m_transfers[asked.number] = std::move(transfer);
    here.handle = m_curl.easyInit();
    const CURLcode result = here.handle ? prepare(here) : CURLE_OUT_OF_MEMORY;
    if (result != CURLE_OK || m_curl.multiAddHandle(m_multi, here.handle) != CURLM_OK)
        end(asked.number, result != CURLE_OK ? result : CURLE_FAILED_INIT);
}

CURLcode WebBrowserEngine::prepare(Transfer &transfer)
{
    CURL *handle = transfer.handle;
    const WebRequest &request = transfer.receiver.request();
    const auto set = [this, handle](CURLoption option, auto value) { return m_curl.easySetopt(handle, option, value); };

    // The browser, whole, with the headers it sends for a page.
    const QByteArray profile = (request.profile.isEmpty() ? WebProfiles::first() : request.profile).toLatin1();
    if (m_curl.easyImpersonate(handle, profile.constData(), 1) != CURLE_OK) {
        transfer.receiver.breakOff(CWeb::Problem::UnknownProfile);
        return CURLE_BAD_FUNCTION_ARGUMENT;
    }

    // Opens every compressed answer. What the browser says it can open stays what it is.
    set(CURLOPT_ACCEPT_ENCODING, "");

    // Where to go.
    const CURLcode result = set(CURLOPT_URL, request.address.toEncoded(QUrl::RemoveFragment).constData());
    if (result != CURLE_OK)
        return result;
    set(CURLOPT_PROTOCOLS_STR, "http,https");
    set(CURLOPT_REDIR_PROTOCOLS_STR, "http,https");
    set(CURLOPT_FOLLOWLOCATION, request.redirectLimit > 0 ? long(CURLFOLLOW_OBEYCODE) : 0L);
    set(CURLOPT_MAXREDIRS, long(request.redirectLimit));
    giveProxy(transfer);

    // What the program asks for.
    const bool hasBody = !request.body.isEmpty() || request.verb == "POST" || request.verb == "PUT" || request.verb == "PATCH";
    if (hasBody) {
        set(CURLOPT_POST, 1L);
        set(CURLOPT_POSTFIELDS, request.body.constData());
        set(CURLOPT_POSTFIELDSIZE_LARGE, curl_off_t(request.body.size()));
    }
    if (request.verb == "HEAD")
        set(CURLOPT_NOBODY, 1L);
    else if (request.verb != (hasBody ? "POST" : "GET"))
        set(CURLOPT_CUSTOMREQUEST, request.verb.constData());
    const auto addHeader = [this, &transfer](const QByteArray &line) {
        if (curl_slist *longer = m_curl.slistAppend(transfer.headers, line.constData()))
            transfer.headers = longer;
    };
    for (const auto &[name, value] : request.headers) {
        if (name.compare("Cookie", Qt::CaseInsensitive) == 0 && !value.isEmpty())
            set(CURLOPT_COOKIE, value.constData());  // one header, with the cookies that the reader keeps before it
        else
            addHeader(value.isEmpty() ? name + ':' : name + ": " + value);
    }
    if (hasBody) {
        // curl says two things of its own with a body that no browser says: what kind it is when the program didn't tell,
        // and that it waits for a "go on". Both are taken away.
        if (!isHeaderOf(request.headers, "Content-Type"))
            addHeader(request.contentType.isEmpty() ? QByteArray("Content-Type:") : "Content-Type: " + request.contentType);
        if (!isHeaderOf(request.headers, "Expect"))
            addHeader("Expect:");
    }
    if (transfer.headers)
        set(CURLOPT_HTTPHEADER, transfer.headers);

    // Cookies: those of the reader, or only from one redirect to the next.
    set(CURLOPT_COOKIEFILE, "");
    if (request.keepsCookies)
        set(CURLOPT_SHARE, m_cookies);

    // Certificates and names are always checked, on every way.
    set(CURLOPT_SSL_VERIFYPEER, 1L);
    set(CURLOPT_SSL_VERIFYHOST, 2L);
    giveCertificates(transfer);

    // Where the answer goes.
    set(CURLOPT_NOSIGNAL, 1L);
    set(CURLOPT_PRIVATE, &transfer);
    set(CURLOPT_SUPPRESS_CONNECT_HEADERS, 1L);  // what a proxy says is no answer of the site
    set(CURLOPT_HEADERFUNCTION, &WebBrowserEngine::headerCame);
    set(CURLOPT_HEADERDATA, &transfer);
    set(CURLOPT_WRITEFUNCTION, &WebBrowserEngine::bodyCame);
    set(CURLOPT_WRITEDATA, &transfer);
    set(CURLOPT_XFERINFOFUNCTION, &WebBrowserEngine::moved);
    set(CURLOPT_XFERINFODATA, &transfer);
    set(CURLOPT_NOPROGRESS, 0L);
    // The reader has its own clock; curl's own limit for making a connection must not come before it.
    set(CURLOPT_CONNECTTIMEOUT_MS, 24L * 60 * 60 * 1000);
    return CURLE_OK;
}

void WebBrowserEngine::giveCertificates(Transfer &transfer)
{
    CURL *handle = transfer.handle;
    transfer.certificates = WebCertificates::trustedForTests();
#ifdef Q_OS_WIN
    // Those of Windows itself.
    m_curl.easySetopt(handle, CURLOPT_SSL_OPTIONS, long(CURLSSLOPT_NATIVE_CA));
#else
    const QString file = WebCertificates::fileOfTheSystem();
    if (!file.isEmpty() && transfer.certificates.isEmpty()) {
        m_curl.easySetopt(handle, CURLOPT_CAINFO, QFile::encodeName(file).constData());
        return;
    }
    QFile system(file);
    transfer.certificates.append('\n');
    transfer.certificates.append(!file.isEmpty() && system.open(QIODevice::ReadOnly) ? system.readAll()
                                                                                       : WebCertificates::ofTheSystemByQt());
#endif
    if (transfer.certificates.trimmed().isEmpty())
        return;
    curl_blob blob{transfer.certificates.data(), size_t(transfer.certificates.size()), CURL_BLOB_NOCOPY};
    m_curl.easySetopt(handle, CURLOPT_CAINFO_BLOB, &blob);
}

// The same way out as Qt's network of this program: what the program set with QNetworkProxyFactory or QNetworkProxy.
void WebBrowserEngine::giveProxy(Transfer &transfer)
{
    const QList<QNetworkProxy> ways = QNetworkProxyFactory::proxyForQuery(QNetworkProxyQuery(transfer.receiver.request().address));
    const QNetworkProxy way = ways.isEmpty() ? QNetworkProxy(QNetworkProxy::NoProxy) : ways.first();
    QUrl proxy;
    if (way.type() == QNetworkProxy::HttpProxy || way.type() == QNetworkProxy::HttpCachingProxy)
        proxy.setScheme(QStringLiteral("http"));
    else if (way.type() == QNetworkProxy::Socks5Proxy)
        proxy.setScheme(QStringLiteral("socks5h"));
    if (!proxy.scheme().isEmpty()) {
        proxy.setHost(way.hostName());
        proxy.setPort(way.port());
        proxy.setUserName(way.user());
        proxy.setPassword(way.password());
        transfer.proxy = proxy.toEncoded();
    }
    // An empty one means none, whatever the surroundings of the program say.
    m_curl.easySetopt(transfer.handle, CURLOPT_PROXY, transfer.proxy.isEmpty() ? "" : transfer.proxy.constData());
}

size_t WebBrowserEngine::headerCame(char *bytes, size_t size, size_t count, void *data)
{
    WebReceiver &receiver = static_cast<Transfer *>(data)->receiver;
    const QByteArray line = QByteArray(bytes, qsizetype(size * count)).trimmed();
    if (line.startsWith("HTTP/"))
        receiver.begin(line.mid(line.indexOf(' ') + 1, 3).toInt());
    else if (const qsizetype colon = line.indexOf(':', 1); colon > 0)
        receiver.addHeader(line.left(colon), line.mid(colon + 1).trimmed());
    return size * count;
}

size_t WebBrowserEngine::bodyCame(char *bytes, size_t size, size_t count, void *data)
{
    return static_cast<Transfer *>(data)->receiver.take(bytes, qint64(size * count)) ? size * count : size_t(CURL_WRITEFUNC_ERROR);
}

int WebBrowserEngine::moved(void *data, curl_off_t total, curl_off_t received, curl_off_t, curl_off_t sent)
{
    auto *transfer = static_cast<Transfer *>(data);
    // curl calls this also when nothing moved.
    if (received != transfer->received || sent != transfer->went) {
        transfer->received = received;
        transfer->went = sent;
        transfer->receiver.moved(received, total > 0 ? total : -1);
    }
    return 0;
}

void WebBrowserEngine::end(quint64 number, CURLcode result)
{
    const auto found = m_transfers.find(number);
    if (found == m_transfers.end())
        return;
    const std::unique_ptr<Transfer> transfer = std::move(found->second);
    m_transfers.erase(found);
    QUrl last;
    char *address = nullptr;
    if (transfer->handle && m_curl.easyGetinfo(transfer->handle, CURLINFO_EFFECTIVE_URL, &address) == CURLE_OK && address)
        last = QUrl::fromEncoded(address);
    long proxySaid = 0;
    if (transfer->handle)
        m_curl.easyGetinfo(transfer->handle, CURLINFO_HTTP_CONNECTCODE, &proxySaid);
    letGo(*transfer);
    // A proxy that refuses, such as for a wrong password: there is no way to the site.
    transfer->receiver.finish(result != CURLE_OK && proxySaid >= 400 ? CWeb::Problem::NoConnection : problemOf(result), last);
}

void WebBrowserEngine::letGo(Transfer &transfer)
{
    if (transfer.handle) {
        m_curl.multiRemoveHandle(m_multi, transfer.handle);
        m_curl.easyCleanup(transfer.handle);
    }
    m_curl.slistFreeAll(transfer.headers);
    transfer.handle = nullptr;
    transfer.headers = nullptr;
}

CWeb::Problem WebBrowserEngine::problemOf(CURLcode result)
{
    switch (result) {
    case CURLE_OK:
        return CWeb::Problem::NoProblem;
    case CURLE_UNSUPPORTED_PROTOCOL:
    case CURLE_URL_MALFORMAT:
        return CWeb::Problem::BadAddress;
    case CURLE_COULDNT_RESOLVE_HOST:
    case CURLE_COULDNT_RESOLVE_PROXY:
        return CWeb::Problem::NameNotFound;
    case CURLE_PEER_FAILED_VERIFICATION:
    case CURLE_SSL_CACERT_BADFILE:
    case CURLE_SSL_ISSUER_ERROR:
    case CURLE_SSL_INVALIDCERTSTATUS:
        return CWeb::Problem::CertificateRefused;
    case CURLE_COULDNT_CONNECT:
    case CURLE_SSL_CONNECT_ERROR:
    case CURLE_FAILED_INIT:
    case CURLE_OUT_OF_MEMORY:
        return CWeb::Problem::NoConnection;
    case CURLE_OPERATION_TIMEDOUT:
        return CWeb::Problem::TimeOver;
    case CURLE_TOO_MANY_REDIRECTS:
        return CWeb::Problem::TooManyRedirects;
    default:
        return CWeb::Problem::BrokenOff;
    }
}

} // namespace chrono_quick
