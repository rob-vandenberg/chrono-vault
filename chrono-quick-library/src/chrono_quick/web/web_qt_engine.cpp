// SPDX-License-Identifier: AGPL-3.0-only
//
// WebQtEngine, the method QtNetwork: Qt's own network in a thread of its own.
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

#include "chrono_quick/web/web_qt_engine.h"

#include "chrono_quick/web/web_certificates.h"
#include "chrono_quick/web/web_name_lookup.h"

#include <QHash>
#include <QNetworkAccessManager>
#include <QNetworkCookie>
#include <QNetworkCookieJar>
#include <QNetworkProxyFactory>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QSslCertificate>
#include <QSslConfiguration>
#include <QTimer>

// --- Version ------------------------------------------------------------
// web_qt_engine.cpp 0.0.23

// --- Version history ----------------------------------------------------
// v0.0.23: An answer that is shorter than the site announced is broken off, also when Qt calls it whole
// v0.0.12: Initial release

namespace chrono_quick {

namespace {
constexpr int kLook = 250;                        // milliseconds between two looks at the clock
constexpr qint64 kLargestPiece = 256 * 1024;      // bytes taken at once
constexpr qint64 kHeldBack = 16 * 1024;           // bytes: a smaller piece Qt would put in a buffer of its own first
constexpr qint64 kLargestInQt = 4 * 1024 * 1024;  // bytes that Qt keeps for us before it waits
}

// Counts the bytes of a compressed answer as they came, before Qt opens them. Qt tells that number only with a signal of its own,
// "readBufferFreed": each time something is read, all that came since the last time; and, between two of those, the size of a piece
// out of which nothing could be opened, but not always. So the count is right when something was left to read at the end: read()
// holds that back.
class CompressedCounter : public QObject
{
    Q_OBJECT

public:
    explicit CompressedCounter(QNetworkReply *reply)
        : QObject(reply)
        , m_isTold(reply->metaObject()->indexOfSignal("readBufferFreed(qint64)") >= 0
                   && connect(reply, SIGNAL(readBufferFreed(qint64)), this, SLOT(count(qint64)), Qt::DirectConnection))
    {
    }

    bool isTold() const { return m_isTold; }
    qint64 bytes() const { return m_read + m_waiting; }
    void setReading(bool reads) { m_reads = reads; }

private slots:
    void count(qint64 size)
    {
        if (!m_reads) {
            m_waiting += size;
        } else if (size > 0) {
            m_read += size;
            m_waiting = 0;
        }
    }

private:
    bool m_isTold;
    bool m_reads = false;
    qint64 m_read = 0;
    qint64 m_waiting = 0;
};

class WebQtEngine::Worker : public QObject
{
public:
    explicit Worker(const WebListener &listener)
        : m_listener(listener)
        , m_names(this)
        , m_clock(this)
    {
        m_clock.setInterval(kLook);
        connect(&m_clock, &QTimer::timeout, this, &Worker::lookAtTheClock);
    }

    ~Worker() override
    {
        for (const Running &each : std::as_const(m_running)) {
            if (!each.reply)
                continue;
            each.reply->disconnect(this);
            each.reply->abort();  // the networks go with this object
        }
    }

    void start(quint64 number, const WebRequest &request);
    void stop(quint64 number) { breakOff(number, CWeb::Problem::Stopped); }
    void forgetCookies() { network()->setCookieJar(new QNetworkCookieJar(network())); }

private:
    struct Running {
        std::shared_ptr<WebReceiver> receiver;
        WebRequest request;  // as it goes now: a redirect changes it
        QNetworkAccessManager *manager = nullptr;
        QNetworkReply *reply = nullptr;  // null while the name of the site is asked for
        int redirects = 0;
        qint64 received = 0;
        CompressedCounter *compressed = nullptr;  // goes with the reply
        bool certificateRefused = false;
        bool isSent = false;  // Qt sends only a few at a time to one site, and holds the others back
    };

    QNetworkAccessManager *network();
    static QNetworkRequest requestOf(const Running &running);
    void send(quint64 number);
    void sendNow(quint64 number);
    // Whether this answer only says where to go on.
    static bool sendsOn(const Running &running);
    void goOn(quint64 number);
    void readHeaders(quint64 number);
    void read(quint64 number);
    // While something comes from a site or goes to it, the silence of the requests that Qt holds back for it doesn't count.
    void movedAt(const QUrl &site);
    void breakOff(quint64 number, CWeb::Problem why);
    void lookAtTheClock();
    void end(quint64 number);
    void finish(quint64 number, CWeb::Problem problem);
    static CWeb::Problem problemOf(const Running &running);
    // Whether less came than the site announced. Qt doesn't always say so: of a compressed answer it forgets the announced size, and
    // when all that came was there before Qt began to wait for it, the end of the connection counts as the end of the answer.
    static bool isTooShort(const Running &running);

    WebListener m_listener;
    QHash<quint64, Running> m_running;
    QNetworkAccessManager *m_network = nullptr;
    WebNameLookup m_names;
    QTimer m_clock;
};

QNetworkAccessManager *WebQtEngine::Worker::network()
{
    if (!m_network)
        m_network = new QNetworkAccessManager(this);
    return m_network;
}

QNetworkRequest WebQtEngine::Worker::requestOf(const Running &running)
{
    const WebRequest &asked = running.request;
    QNetworkRequest request(asked.address.adjusted(QUrl::RemoveFragment));
    // goOn() follows redirects: Qt would give the program's own keys to every site it is sent on to.
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::ManualRedirectPolicy);
    request.setDecompressedSafetyCheckThreshold(-1);  // the reader has a limit of its own
    if (!asked.contentType.isEmpty())
        request.setHeader(QNetworkRequest::ContentTypeHeader, asked.contentType);
    else if (!asked.body.isEmpty() || asked.verb == "POST")
        request.setHeader(QNetworkRequest::ContentTypeHeader, QByteArrayLiteral("application/octet-stream"));
    for (const auto &[name, value] : asked.headers) {
        request.setRawHeader(name, value.isEmpty() ? QByteArray() : value);
        if (name.compare("Cookie", Qt::CaseInsensitive) != 0)
            continue;
        // Qt would put the cookies it keeps in the place of the program's; both go, those of the program last.
        request.setAttribute(QNetworkRequest::CookieLoadControlAttribute, QNetworkRequest::Manual);
        if (value.isEmpty())
            continue;
        QByteArrayList cookies;
        for (const QNetworkCookie &each : running.manager->cookieJar()->cookiesForUrl(asked.address))
            cookies.append(each.toRawForm(QNetworkCookie::NameAndValueOnly));
        cookies.append(value);
        request.setRawHeader(name, cookies.join("; "));
    }
    if (const QByteArray pem = WebCertificates::trustedForTests(); !pem.isEmpty()) {
        QSslConfiguration ssl = request.sslConfiguration();
        ssl.addCaCertificates(QSslCertificate::fromData(pem));
        request.setSslConfiguration(ssl);
    }
    return request;
}

void WebQtEngine::Worker::start(quint64 number, const WebRequest &asked)
{
    // A request that forgets its cookies has them only from one redirect to the next: in a network of its own.
    QNetworkAccessManager *manager = asked.keepsCookies ? network() : new QNetworkAccessManager(this);
    m_running.insert(number, {std::make_shared<WebReceiver>(number, asked, m_listener), asked, manager});
    send(number);
    m_clock.start();
}

void WebQtEngine::Worker::send(quint64 number)
{
    const QUrl address = m_running.value(number).request.address;
    const QList<QNetworkProxy> ways = QNetworkProxyFactory::proxyForQuery(QNetworkProxyQuery(address));
    if (!ways.isEmpty() && ways.first().type() != QNetworkProxy::NoProxy && ways.first().type() != QNetworkProxy::DefaultProxy) {
        sendNow(number);  // the proxy knows the names
        return;
    }
    m_names.find(address.host(QUrl::FullyEncoded), [this, number](bool isFound) {
        if (!m_running.contains(number))
            return;
        if (isFound)
            sendNow(number);
        else
            finish(number, CWeb::Problem::NameNotFound);
    });
}

void WebQtEngine::Worker::sendNow(quint64 number)
{
    Running &running = m_running[number];
    const WebRequest &asked = running.request;
    const QNetworkRequest request = requestOf(running);
    QNetworkReply *reply = nullptr;
    if (asked.verb == "GET" && asked.body.isEmpty())
        reply = running.manager->get(request);
    else if (asked.verb == "HEAD")
        reply = running.manager->head(request);
    else if (asked.verb == "POST")
        reply = running.manager->post(request, asked.body);
    else if (asked.verb == "PUT")
        reply = running.manager->put(request, asked.body);
    else
        reply = running.manager->sendCustomRequest(request, asked.verb, asked.body);
    running.reply = reply;
    running.received = 0;
    running.isSent = false;
    reply->setReadBufferSize(kLargestInQt);
    running.compressed = new CompressedCounter(reply);

    connect(reply, &QNetworkReply::sslErrors, this, [this, number] {
        if (const auto found = m_running.find(number); found != m_running.end())
            found->certificateRefused = true;
    });
    connect(reply, &QNetworkReply::requestSent, this, [this, number] {
        if (const auto found = m_running.find(number); found != m_running.end())
            found->isSent = true;
    });
    connect(reply, &QNetworkReply::metaDataChanged, this, [this, number] { readHeaders(number); });
    connect(reply, &QNetworkReply::readyRead, this, [this, number] { read(number); });
    connect(reply, &QNetworkReply::uploadProgress, this, [this, number] {
        if (const auto found = m_running.constFind(number); found != m_running.cend()) {
            found->receiver->moved(0, -1);
            movedAt(found->request.address);
        }
    });
    // Not at once: a request that can't even begin says so before this function is through.
    connect(reply, &QNetworkReply::finished, this, [this, number] { end(number); }, Qt::QueuedConnection);
}

bool WebQtEngine::Worker::sendsOn(const Running &running)
{
    const int status = running.receiver->status();
    return running.receiver->request().redirectLimit > 0 && running.receiver->why() == CWeb::Problem::NoProblem
           && (status == 301 || status == 302 || status == 303 || status == 307 || status == 308)
           && !running.reply->rawHeader("Location").isEmpty();
}

// To where the site sends on, as a browser goes there: also from https to http, but never to something that isn't the web.
void WebQtEngine::Worker::goOn(quint64 number)
{
    Running &running = m_running[number];
    WebRequest &request = running.request;
    const QUrl from = request.address;
    const QUrl next = from.resolved(QUrl::fromEncoded(running.reply->rawHeader("Location")));
    CWeb::Problem problem = CWeb::Problem::NoProblem;
    if (++running.redirects > request.redirectLimit)
        problem = CWeb::Problem::TooManyRedirects;
    else if (!next.isValid() || next.host().isEmpty()
             || (next.scheme() != QLatin1String("http") && next.scheme() != QLatin1String("https")))
        problem = CWeb::Problem::BadAddress;
    if (problem != CWeb::Problem::NoProblem) {
        finish(number, problem);
        return;
    }
    request.address = next;
    const int status = running.receiver->status();
    if ((status == 303 && request.verb != "HEAD") || ((status == 301 || status == 302) && request.verb == "POST")) {
        request.verb = "GET";
        request.body.clear();
        request.contentType.clear();
        request.headers.removeIf([](const auto &each) { return each.first.compare("Content-Type", Qt::CaseInsensitive) == 0; });
    }
    const auto portOf = [](const QUrl &url) { return url.port(url.scheme() == QLatin1String("https") ? 443 : 80); };
    if (next.host() != from.host() || next.scheme() != from.scheme() || portOf(next) != portOf(from)) {
        // What proves who the user is stays with the site it is for.
        request.headers.removeIf([](const auto &each) {
            return each.first.compare("Authorization", Qt::CaseInsensitive) == 0 || each.first.compare("Cookie", Qt::CaseInsensitive) == 0
                   || each.first.compare("Host", Qt::CaseInsensitive) == 0;
        });
    }
    running.reply->disconnect(this);
    running.reply->deleteLater();
    running.reply = nullptr;
    running.receiver->begin(0);
    send(number);
}

void WebQtEngine::Worker::readHeaders(quint64 number)
{
    const auto found = m_running.constFind(number);
    if (found == m_running.cend() || found->receiver->status() != 0)
        return;
    const int status = found->reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
    if (status == 0)
        return;
    found->receiver->begin(status);
    for (const auto &[name, value] : found->reply->rawHeaderPairs()) {
        // Qt gives several of the same name as one, those with cookies on a line each.
        for (const QByteArray &each : value.split('\n'))
            found->receiver->addHeader(name, each);
    }
}

void WebQtEngine::Worker::read(quint64 number)
{
    const auto found = m_running.find(number);
    if (found == m_running.end())
        return;
    readHeaders(number);
    movedAt(found->request.address);
    // The size of a compressed answer says nothing about the size of what comes out of it.
    const qint64 size = found->reply->rawHeader("Content-Encoding").isEmpty() ? found->reply->rawHeader("Content-Length").toLongLong() : 0;
    const bool isCompressed = found->reply->attribute(QNetworkRequest::OriginalContentLengthAttribute).isValid();
    while (const qint64 there = found->reply->bytesAvailable()) {
        const bool holdsBack = isCompressed && !found->reply->isFinished();
        if (holdsBack && there <= kHeldBack) {
            if (!sendsOn(*found))
                found->receiver->moved(found->received + there, -1);
            return;
        }
        found->compressed->setReading(true);
        const QByteArray piece = found->reply->read(holdsBack ? qMin(kLargestPiece, there - 1) : kLargestPiece);
        found->compressed->setReading(false);
        if (piece.isEmpty())
            return;
        if (sendsOn(*found))
            continue;
        found->received += piece.size();
        found->receiver->moved(found->received, size > 0 ? size : -1);
        if (!found->receiver->take(piece.constData(), piece.size())) {
            found->reply->abort();
            return;
        }
    }
}

void WebQtEngine::Worker::movedAt(const QUrl &site)
{
    for (const Running &each : std::as_const(m_running)) {
        if (!each.isSent && each.request.address.host() == site.host() && each.request.address.port() == site.port())
            each.receiver->waits();
    }
}

void WebQtEngine::Worker::breakOff(quint64 number, CWeb::Problem why)
{
    if (const auto found = m_running.constFind(number); found != m_running.cend()) {
        found->receiver->breakOff(why);
        if (found->reply)
            found->reply->abort();
        else
            finish(number, why);
    }
}

void WebQtEngine::Worker::lookAtTheClock()
{
    const QList<quint64> numbers = m_running.keys();
    for (const quint64 number : numbers) {
        if (m_running.value(number).receiver->isTimeOver())
            breakOff(number, CWeb::Problem::TimeOver);
    }
}

void WebQtEngine::Worker::end(quint64 number)
{
    const auto found = m_running.constFind(number);
    if (found == m_running.cend())
        return;
    if (found->receiver->why() == CWeb::Problem::NoProblem) {
        readHeaders(number);
        if (found->reply->isOpen())
            read(number);
    }
    if (sendsOn(*found)) {
        goOn(number);
        return;
    }
    const CWeb::Problem problem = problemOf(*found);
    finish(number, problem == CWeb::Problem::NoProblem && isTooShort(*found) ? CWeb::Problem::BrokenOff : problem);
}

void WebQtEngine::Worker::finish(quint64 number, CWeb::Problem problem)
{
    const Running running = m_running.take(number);
    if (m_running.isEmpty())
        m_clock.stop();
    if (running.reply) {
        running.reply->disconnect(this);
        running.reply->deleteLater();
    }
    if (running.manager != m_network)
        running.manager->deleteLater();
    running.receiver->finish(problem, running.request.address);
}

bool WebQtEngine::Worker::isTooShort(const Running &running)
{
    const int status = running.receiver->status();
    if (running.request.verb == "HEAD" || status == 204 || status == 304)
        return false;  // these announce the size of what they leave out
    bool isAnnounced = false;
    qint64 size = running.reply->rawHeader("Content-Length").toLongLong(&isAnnounced);
    if (isAnnounced)
        return running.received < size;
    // Qt opened the answer itself: it keeps the size of the compressed bytes here.
    size = running.reply->attribute(QNetworkRequest::OriginalContentLengthAttribute).toLongLong(&isAnnounced);
    return isAnnounced && running.compressed->isTold() && running.compressed->bytes() < size;
}

CWeb::Problem WebQtEngine::Worker::problemOf(const Running &running)
{
    const QNetworkReply::NetworkError error = running.reply->error();
    switch (error) {
    case QNetworkReply::NoError:
        return CWeb::Problem::NoProblem;
    case QNetworkReply::HostNotFoundError:
    case QNetworkReply::ProxyNotFoundError:
        return CWeb::Problem::NameNotFound;
    case QNetworkReply::SslHandshakeFailedError:
        return running.certificateRefused ? CWeb::Problem::CertificateRefused : CWeb::Problem::NoConnection;
    case QNetworkReply::ProxyAuthenticationRequiredError:
        // Over https it is the proxy that refuses, and nothing came from the site.
        if (running.request.address.scheme() == QLatin1String("https"))
            return CWeb::Problem::NoConnection;
        break;
    case QNetworkReply::TimeoutError:
    case QNetworkReply::ProxyTimeoutError:
        return CWeb::Problem::TimeOver;
    case QNetworkReply::RemoteHostClosedError:
    case QNetworkReply::ProtocolFailure:
    case QNetworkReply::UnknownContentError:
        return running.receiver->status() >= 400 && error == QNetworkReply::UnknownContentError ? CWeb::Problem::NoProblem
                                                                                                : CWeb::Problem::BrokenOff;
    default:
        break;
    }
    // The rest: the status of an answer, such as 404 or 503, or the way to the site.
    if (running.receiver->status() >= 400)
        return CWeb::Problem::NoProblem;
    return running.receiver->status() == 0 ? CWeb::Problem::NoConnection : CWeb::Problem::BrokenOff;
}

WebQtEngine::WebQtEngine(const WebListener &listener)
    : m_worker(new Worker(listener))
{
    m_worker->moveToThread(&m_thread);
    QObject::connect(&m_thread, &QThread::finished, m_worker, &QObject::deleteLater);
    m_thread.start();
}

WebQtEngine::~WebQtEngine()
{
    m_thread.quit();
    m_thread.wait();
}

void WebQtEngine::start(quint64 number, const WebRequest &request)
{
    QMetaObject::invokeMethod(m_worker, [worker = m_worker, number, request] { worker->start(number, request); }, Qt::QueuedConnection);
}

void WebQtEngine::stop(quint64 number)
{
    QMetaObject::invokeMethod(m_worker, [worker = m_worker, number] { worker->stop(number); }, Qt::QueuedConnection);
}

void WebQtEngine::forgetCookies()
{
    QMetaObject::invokeMethod(m_worker, [worker = m_worker] { worker->forgetCookies(); }, Qt::QueuedConnection);
}

} // namespace chrono_quick

#include "web_qt_engine.moc"
