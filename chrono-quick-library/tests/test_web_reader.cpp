// SPDX-License-Identifier: AGPL-3.0-only
//
// The tests of CWebReader, with a web server of their own on this computer.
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

#include "chrono_quick/web/c_web_reader.h"
#include "chrono_quick/web/web_certificates.h"
#include "web_server.h"

#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QNetworkProxy>
#include <QQmlComponent>
#include <QQmlContext>
#include <QQmlEngine>
#include <QRandomGenerator>
#include <QScopeGuard>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QTest>
#include <QtQml/QQmlExtensionPlugin>

// --- Version ------------------------------------------------------------
// test_web_reader.cpp 0.0.24

// --- Version history ----------------------------------------------------
// v0.0.24: Leaves out the one answer of which Qt can't tell that it broke off; can run with one method alone
// v0.0.23: Answers that break off, compressed ones too, and those that rightly have no body or another size
// v0.0.12: Initial release

Q_IMPORT_QML_PLUGIN(Chrono_QuickPlugin)

using namespace chrono_quick;
using CWeb::Method;
using CWeb::Problem;

namespace {

WebAnswer answerOf(CWebTransfer *transfer)
{
    QSignalSpy spy(transfer, &CWebTransfer::finished);
    if (!spy.wait(15000)) {
        qWarning("no answer came");
        return {};
    }
    return spy.first().first().value<WebAnswer>();
}

QByteArray contentsOf(const QString &path)
{
    QFile file(path);
    return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray("(not there)");
}

void write(const QString &path, const QByteArray &bytes)
{
    QFile file(path);
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.write(bytes);
}

// "Hello, world" a hundred times, compressed by gzip
const QByteArray kGzip = QByteArray::fromHex(
    "1f8b08000000000002fff348cdc9c9d75128cf2fca49e1f218e58c724639a39c91cd0100524a6a1214050000");

const QByteArray kGzipOfNothing = QByteArray::fromHex("1f8b08000000000002ff03000000000000000000");

} // namespace

class TestWebReader : public QObject
{
    Q_OBJECT

private slots:
    void init();
    void cleanup();

    void a_page_is_read_with_its_status_headers_and_text_data() { methods(); }
    void a_page_is_read_with_its_status_headers_and_text();
    void a_status_such_as_403_is_an_answer_data() { methods(); }
    void a_status_such_as_403_is_an_answer();
    void data_is_sent_with_its_content_type_data() { methods(); }
    void data_is_sent_with_its_content_type();
    void a_header_of_the_program_goes_over_the_usual_one_data() { methods(); }
    void a_header_of_the_program_goes_over_the_usual_one();
    void cookies_are_kept_or_forgotten_data() { methods(); }
    void cookies_of_the_program_go_with_those_of_the_site_data() { methods(); }
    void cookies_are_kept_or_forgotten();
    void cookies_of_the_program_go_with_those_of_the_site();
    void redirects_are_followed_up_to_a_limit_data() { methods(); }
    void redirects_are_followed_up_to_a_limit();
    void a_redirect_leaves_the_web_never_data() { methods(); }
    void a_redirect_leaves_the_web_never();
    void the_time_is_limited_data() { methods(); }
    void the_time_is_limited();
    void a_request_can_be_stopped_data() { methods(); }
    void a_request_can_be_stopped();
    void a_compressed_answer_is_opened_data() { methods(); }
    void a_compressed_answer_is_opened();
    void an_answer_goes_into_a_file_only_when_it_is_whole_data() { methods(); }
    void an_answer_goes_into_a_file_only_when_it_is_whole();
    void an_answer_that_breaks_off_never_counts_as_whole_data() { methods(); }
    void an_answer_that_breaks_off_never_counts_as_whole();
    void a_large_compressed_answer_is_whole_or_broken_off_data() { methods(); }
    void a_large_compressed_answer_is_whole_or_broken_off();
    void an_answer_may_have_no_body_or_another_size_data() { methods(); }
    void an_answer_may_have_no_body_or_another_size();
    void an_answer_that_is_too_large_is_refused_data() { methods(); }
    void an_answer_that_is_too_large_is_refused();
    void what_fails_has_its_own_reason_data() { methods(); }
    void what_fails_has_its_own_reason();
    void a_certificate_is_always_checked_data() { methods(); }
    void a_proxy_that_refuses_gives_no_connection_data() { methods(); }
    void a_certificate_is_always_checked();
    void a_proxy_that_refuses_gives_no_connection();
    void progress_is_told_data() { methods(); }
    void progress_is_told();
    void several_requests_run_at_the_same_time_data() { methods(); }
    void many_requests_to_one_site_wait_their_turn_data() { methods(); }
    void several_requests_run_at_the_same_time();
    void many_requests_to_one_site_wait_their_turn();
    void a_reader_that_goes_away_stops_at_once_data() { methods(); }
    void a_reader_that_goes_away_stops_at_once();
    void a_proxy_of_the_program_is_used_data() { methods(); }
    void a_proxy_of_the_program_is_used();
    void qml_asks_in_the_same_way_data() { methods(); }
    void qml_asks_in_the_same_way();

    void the_text_is_read_in_its_own_encoding_data();
    void the_text_is_read_in_its_own_encoding();
    void every_problem_has_a_sentence();
    void the_certificates_of_each_linux_are_found();
    void without_the_method_browser_it_says_so();

private:
    // Each test runs with every method that this build has, or with the one in WEB_METHOD: each has a run of its own in tests/CMakeLists.txt.
    static void methods()
    {
        QTest::addColumn<Method>("method");
        const QByteArray only = qgetenv("WEB_METHOD");
        if (only != "Browser")
            QTest::newRow("QtNetwork") << Method::QtNetwork;
        if (CWebReader::hasBrowser() && only != "QtNetwork")
            QTest::newRow("Browser") << Method::Browser;
    }

    std::unique_ptr<WebServer> m_server;
    std::unique_ptr<CWebReader> m_reader;
    QTemporaryDir m_folder;
};

#define THE_METHOD() \
    QFETCH(Method, method); \
    m_reader->setMethod(method)

void TestWebReader::init()
{
    m_server = std::make_unique<WebServer>(false);
    m_reader = std::make_unique<CWebReader>();
}

void TestWebReader::cleanup()
{
    m_reader.reset();
    m_server.reset();
    WebCertificates::trustAlsoForTests({});
    QNetworkProxy::setApplicationProxy(QNetworkProxy::NoProxy);
}

void TestWebReader::a_page_is_read_with_its_status_headers_and_text()
{
    THE_METHOD();
    m_server->answer([](QTcpSocket *socket, const auto &) {
        WebServer::send(socket, WebServer::page("<p>Één</p>", "Content-Type: text/html; charset=utf-8\r\nX-Two: a\r\nX-Two: b\r\n"));
    });
    const WebAnswer answer = answerOf(m_reader->read(m_server->address(QStringLiteral("/a?b=c"))));
    QCOMPARE(answer.problem, Problem::NoProblem);
    QCOMPARE(answer.problemText(), QString());
    QCOMPARE(answer.status, 200);
    QCOMPARE(answer.text(), QStringLiteral("<p>Één</p>"));
    QCOMPARE(answer.header(QStringLiteral("content-type")), QStringLiteral("text/html; charset=utf-8"));
    QCOMPARE(answer.header(QStringLiteral("X-Two")), QStringLiteral("a, b"));
    QCOMPARE(answer.address, m_server->address(QStringLiteral("/a?b=c")));
    QCOMPARE(m_server->requests().first().path, "/a?b=c");
}

void TestWebReader::a_status_such_as_403_is_an_answer()
{
    THE_METHOD();
    for (const QByteArray &status : {QByteArray("403 Forbidden"), QByteArray("401 Unauthorized"), QByteArray("404 Not Found"),
                                     QByteArray("429 Too Many Requests"), QByteArray("500 Error"), QByteArray("503 Busy")}) {
        m_server->answer([status](QTcpSocket *socket, const auto &) { WebServer::send(socket, WebServer::page("no", {}, status)); });
        const WebAnswer answer = answerOf(m_reader->read(m_server->address()));
        QCOMPARE(answer.problem, Problem::NoProblem);
        QCOMPARE(answer.status, status.left(3).toInt());
        QCOMPARE(answer.bytes, "no");
    }
}

void TestWebReader::data_is_sent_with_its_content_type()
{
    THE_METHOD();
    for (const QByteArray &verb : {QByteArray("POST"), QByteArray("PUT"), QByteArray("PATCH"), QByteArray("DELETE")}) {
        WebRequest request = m_reader->request(m_server->address());
        request.verb = verb;
        request.body = "{\"a\":1}";
        request.contentType = "application/json";
        QCOMPARE(answerOf(m_reader->read(request)).status, 200);
        QCOMPARE(m_server->requests().last().verb, verb);
        QCOMPARE(m_server->requests().last().body, "{\"a\":1}");
        QCOMPARE(m_server->requests().last().header("Content-Type"), "application/json");
    }
    // A large one goes at once, without asking whether it may.
    WebRequest request = m_reader->request(m_server->address());
    request.verb = "post";
    request.body = QByteArray(3 * 1024 * 1024, 'x');
    QCOMPARE(answerOf(m_reader->read(request)).status, 200);
    QCOMPARE(m_server->requests().last().body.size(), request.body.size());
    QVERIFY(!m_server->requests().last().has("Expect"));
    if (method == Method::Browser)
        QVERIFY(!m_server->requests().last().has("Content-Type"));
    // Nothing to send
    request.body.clear();
    QCOMPARE(answerOf(m_reader->read(request)).status, 200);
    QCOMPARE(m_server->requests().last().header("Content-Length"), "0");
    request.verb = "HEAD";
    m_server->answer([](QTcpSocket *socket, const auto &) {
        WebServer::send(socket, "HTTP/1.1 200 OK\r\nContent-Length: 1000\r\nConnection: close\r\n\r\n");
    });
    const WebAnswer head = answerOf(m_reader->read(request));
    QCOMPARE(head.problem, Problem::NoProblem);
    QCOMPARE(head.header(QStringLiteral("Content-Length")), QStringLiteral("1000"));
}

void TestWebReader::a_header_of_the_program_goes_over_the_usual_one()
{
    THE_METHOD();
    WebRequest request = m_reader->request(m_server->address());
    request.headers = {{"user-agent", "Mine/1.0"}, {"X-Mine", "yes"}, {"Accept-Language", ""}};
    QCOMPARE(answerOf(m_reader->read(request)).status, 200);
    const WebServer::Request &came = m_server->requests().last();
    QCOMPARE(came.header("User-Agent"), "Mine/1.0");
    QCOMPARE(came.header("X-Mine"), "yes");
    if (method == Method::Browser)  // Qt always says one
        QVERIFY(!came.has("Accept-Language"));
    QCOMPARE(std::count_if(came.headers.cbegin(), came.headers.cend(),
                           [](const auto &each) { return each.first.toLower() == "user-agent"; }), 1);
}

void TestWebReader::cookies_of_the_program_go_with_those_of_the_site()
{
    THE_METHOD();
    m_server->answer([](QTcpSocket *socket, const WebServer::Request &request) {
        QByteArrayList cookies;
        for (const auto &[name, value] : request.headers) {
            if (name.toLower() == "cookie")
                cookies.append(value);
        }
        WebServer::send(socket, WebServer::page(cookies.join(" | "), "Set-Cookie: a=1; Path=/\r\nSet-Cookie: b=2; Path=/\r\n"));
    });
    WebRequest request = m_reader->request(m_server->address());
    request.headers = {{"Cookie", "mine=42"}};
    WebAnswer answer = answerOf(m_reader->read(request));
    QCOMPARE(answer.bytes, "mine=42");
    QCOMPARE(answer.headerValues(QStringLiteral("Set-Cookie")), QStringList({QStringLiteral("a=1; Path=/"), QStringLiteral("b=2; Path=/")}));
    answer = answerOf(m_reader->read(request));
    QVERIFY2(answer.bytes == "a=1; b=2; mine=42" || answer.bytes == "b=2; a=1; mine=42", answer.bytes.constData());
    request.keepsCookies = false;
    QCOMPARE(answerOf(m_reader->read(request)).bytes, "mine=42");
}

void TestWebReader::cookies_are_kept_or_forgotten()
{
    THE_METHOD();
    m_server->answer([](QTcpSocket *socket, const WebServer::Request &request) {
        if (request.path == "/set")
            WebServer::send(socket, WebServer::page("", "Set-Cookie: a=1; Path=/\r\n"));
        else if (request.path == "/set-and-go")
            WebServer::send(socket, WebServer::page("", "Set-Cookie: b=2; Path=/\r\nLocation: /see\r\n", "302 Found"));
        else
            WebServer::send(socket, WebServer::page("cookies: " + request.header("Cookie")));
    });
    const auto read = [this](const char *path) { return answerOf(m_reader->read(m_server->address(QString::fromLatin1(path)))).bytes; };
    read("/set");
    QCOMPARE(read("/see"), "cookies: a=1");
    CWebReader other;
    other.setMethod(method);
    QCOMPARE(answerOf(other.read(m_server->address(QStringLiteral("/see")))).bytes, "cookies: ");
    m_reader->forgetCookies();
    QCOMPARE(read("/see"), "cookies: ");

    m_reader->setKeepsCookies(false);
    read("/set");
    QCOMPARE(read("/see"), "cookies: ");
    // Within one request it has them.
    QCOMPARE(read("/set-and-go"), "cookies: b=2");
    QCOMPARE(read("/see"), "cookies: ");
}

void TestWebReader::redirects_are_followed_up_to_a_limit()
{
    THE_METHOD();
    m_server->answer([](QTcpSocket *socket, const WebServer::Request &request) {
        const int left = request.path.mid(1).toInt();
        if (left > 0)
            WebServer::send(socket, WebServer::page("go on", "X-Old: yes\r\nLocation: /" + QByteArray::number(left - 1) + "\r\n", "302 Found"));
        else
            WebServer::send(socket, WebServer::page(request.verb + " " + request.body));
    });
    m_reader->setRedirectLimit(3);
    WebAnswer answer = answerOf(m_reader->read(m_server->address(QStringLiteral("/3"))));
    QCOMPARE(answer.problem, Problem::NoProblem);
    QCOMPARE(answer.status, 200);
    QCOMPARE(answer.address, m_server->address(QStringLiteral("/0")));
    QCOMPARE(answer.bytes, "GET ");
    QVERIFY(answer.header(QStringLiteral("X-Old")).isEmpty());
    QCOMPARE(answerOf(m_reader->read(m_server->address(QStringLiteral("/4")))).problem, Problem::TooManyRedirects);

    // After "found" what was sent isn't sent again.
    WebRequest request = m_reader->request(m_server->address(QStringLiteral("/1")));
    request.verb = "POST";
    request.body = "once";
    request.contentType = "text/plain";
    QCOMPARE(answerOf(m_reader->read(request)).bytes, "GET ");

    m_reader->setRedirectLimit(0);
    answer = answerOf(m_reader->read(m_server->address(QStringLiteral("/3"))));
    QCOMPARE(answer.problem, Problem::NoProblem);
    QCOMPARE(answer.status, 302);
    QCOMPARE(answer.header(QStringLiteral("Location")), QStringLiteral("/2"));
}

void TestWebReader::a_redirect_leaves_the_web_never()
{
    THE_METHOD();
    const QString secret = m_folder.filePath(QStringLiteral("secret.txt"));
    write(secret, "secret");
    m_server->answer([secret](QTcpSocket *socket, const auto &) {
        WebServer::send(socket, WebServer::page("", "Location: " + QUrl::fromLocalFile(secret).toEncoded() + "\r\n", "302 Found"));
    });
    const WebAnswer answer = answerOf(m_reader->read(m_server->address()));
    QCOMPARE(answer.problem, Problem::BadAddress);
    QVERIFY(answer.bytes.isEmpty());

    // From https to http it goes on, as a browser does, but takes no key of the first site to the second.
    WebCertificates::trustAlsoForTests(kCertificateOfTheServer);
    WebServer plain(false);
    WebServer secure(true);
    const QByteArray next = QUrl(plain.address().toString().replace(QLatin1String("127.0.0.1"), QLatin1String("localhost"))).toEncoded();
    secure.answer([next](QTcpSocket *socket, const auto &) {
        WebServer::send(socket, WebServer::page("", "Location: " + next + "\r\n", "302 Found"));
    });
    WebRequest request = m_reader->request(secure.address());
    request.headers = {{"Authorization", "Bearer key"}};
    QCOMPARE(answerOf(m_reader->read(request)).status, 200);
    QCOMPARE(plain.requests().size(), 1);
    QCOMPARE(secure.requests().first().header("Authorization"), "Bearer key");
    QCOMPARE(plain.requests().first().header("Authorization"), "");
}

void TestWebReader::the_time_is_limited()
{
    THE_METHOD();
    m_server->answer([](QTcpSocket *, const auto &) {});  // never
    m_reader->setSilenceLimit(300);
    QElapsedTimer clock;
    clock.start();
    QCOMPARE(answerOf(m_reader->read(m_server->address())).problem, Problem::TimeOver);
    QVERIFY(clock.elapsed() >= 300 && clock.elapsed() < 5000);

    // A little at a time: never silent, but too long.
    m_server->answer([](QTcpSocket *socket, const auto &) {
        socket->write("HTTP/1.1 200 OK\r\nContent-Length: 100000\r\n\r\n");
        auto *timer = new QTimer(socket);
        QObject::connect(timer, &QTimer::timeout, socket, [socket] { socket->write("x"); });
        timer->start(50);
    });
    m_reader->setSilenceLimit(5000);
    m_reader->setTimeLimit(1000);
    clock.restart();
    QCOMPARE(answerOf(m_reader->read(m_server->address())).problem, Problem::TimeOver);
    QVERIFY(clock.elapsed() >= 1000 && clock.elapsed() < 4500);
}

void TestWebReader::a_request_can_be_stopped()
{
    THE_METHOD();
    m_server->answer([](QTcpSocket *, const auto &) {});
    CWebTransfer *transfer = m_reader->read(m_server->address());
    QTRY_COMPARE(m_server->requests().size(), 1);
    QElapsedTimer clock;
    clock.start();
    transfer->stop();
    QCOMPARE(answerOf(transfer).problem, Problem::Stopped);
    QVERIFY(clock.elapsed() < 2000);
    const QPointer<CWebTransfer> gone(transfer);
    QTRY_VERIFY(!gone);
    // At once, before it went away
    transfer = m_reader->read(m_server->address());
    transfer->stop();
    QCOMPARE(answerOf(transfer).problem, Problem::Stopped);
}

void TestWebReader::a_compressed_answer_is_opened()
{
    THE_METHOD();
    QByteArray words;
    for (int each = 0; each < 100; ++each)
        words += "Hello, world\n";
    m_server->answer([](QTcpSocket *socket, const WebServer::Request &request) {
        WebServer::send(socket, request.header("Accept-Encoding").contains("gzip")
                                    ? WebServer::page(kGzip, "Content-Encoding: gzip\r\n") : WebServer::page("not asked for"));
    });
    QCOMPARE(answerOf(m_reader->read(m_server->address())).bytes, words);
    WebRequest request = m_reader->request(m_server->address());
    request.file = m_folder.filePath(QStringLiteral("opened.txt"));
    QCOMPARE(answerOf(m_reader->read(request)).problem, Problem::NoProblem);
    QCOMPARE(contentsOf(request.file), words);
    // The limit is for what it is when it is opened.
    m_reader->setMemoryLimit(words.size() - 1);
    QCOMPARE(answerOf(m_reader->read(m_server->address())).problem, Problem::TooLarge);
}

void TestWebReader::an_answer_goes_into_a_file_only_when_it_is_whole()
{
    THE_METHOD();
    const QByteArray large(2 * 1024 * 1024, 'y');
    m_server->answer([large](QTcpSocket *socket, const WebServer::Request &request) {
        if (request.path == "/whole")
            WebServer::send(socket, WebServer::page(large));
        else if (request.path == "/empty")
            WebServer::send(socket, WebServer::page(""));
        else if (request.path == "/half")
            WebServer::send(socket, "HTTP/1.1 200 OK\r\nContent-Length: 5000000\r\n\r\n" + large);
        else
            WebServer::send(socket, WebServer::page("not here", {}, "404 Not Found"));
    });
    const QString file = m_folder.filePath(QStringLiteral("é file.bin"));
    const auto read = [&](const char *path) {
        WebRequest request = m_reader->request(m_server->address(QString::fromLatin1(path)));
        request.file = file;
        request.memoryLimit = 1000;  // not for a file
        return answerOf(m_reader->read(request));
    };
    write(file, "the old one");
    WebAnswer answer = read("/half");
    QCOMPARE(answer.problem, Problem::BrokenOff);
    QCOMPARE(answer.file, QString());
    QCOMPARE(contentsOf(file), "the old one");
    answer = read("/other");
    QCOMPARE(answer.status, 404);
    QCOMPARE(answer.bytes, "not here");
    QCOMPARE(answer.file, QString());
    QCOMPARE(contentsOf(file), "the old one");
    answer = read("/whole");
    QCOMPARE(answer.problem, Problem::NoProblem);
    QCOMPARE(answer.file, file);
    QVERIFY(answer.bytes.isEmpty());
    QCOMPARE(contentsOf(file), large);
    QCOMPARE(read("/empty").file, file);
    QCOMPARE(contentsOf(file), "");
    // Nothing else is left in the folder.
    QCOMPARE(QDir(m_folder.path()).entryList({QStringLiteral("é file*")}, QDir::Files).size(), 1);

    WebRequest request = m_reader->request(m_server->address(QStringLiteral("/whole")));
    request.file = m_folder.filePath(QStringLiteral("no such folder/file.bin"));
    QCOMPARE(answerOf(m_reader->read(request)).problem, Problem::FileNotWritten);
}

void TestWebReader::an_answer_that_breaks_off_never_counts_as_whole()
{
    QFETCH(Method, method);
    WebCertificates::trustAlsoForTests(kCertificateOfTheServer);
    CWebReader reader;
    reader.setMethod(method);
    const QByteArray packed = "HTTP/1.1 200 OK\r\nContent-Encoding: gzip\r\nContent-Length: " + QByteArray::number(kGzip.size()) + "\r\n\r\n";
    const QList<std::pair<const char *, QByteArray>> answers{
        {"nothing of the body", "HTTP/1.1 200 OK\r\nContent-Length: 10\r\n\r\n"},
        {"half", "HTTP/1.1 200 OK\r\nContent-Length: 10\r\n\r\nhalf"},
        {"all but one byte", "HTTP/1.1 200 OK\r\nContent-Length: 10\r\n\r\n123456789"},
        {"half a page that is not there", "HTTP/1.1 404 Not Found\r\nContent-Length: 10\r\n\r\nhalf"},
        {"half in chunks", "HTTP/1.1 200 OK\r\nTransfer-Encoding: chunked\r\n\r\na\r\nhalf"},
        {"compressed, nothing of the body", packed},
        {"compressed, only its beginning", packed + kGzip.left(10)},
        {"compressed, half", packed + kGzip.left(kGzip.size() / 2)},
        {"compressed, all but one byte", packed + kGzip.chopped(1)},
    };
    const QString file = m_folder.filePath(QStringLiteral("whole.bin"));
    write(file, "the old one");
    for (const bool isSecure : {false, true}) {
        m_server = std::make_unique<WebServer>(isSecure);
        for (const auto &[name, bytes] : answers) {
            // Over http Qt rarely calls this one whole, and no size was announced to tell: docs/web-reader.md, "What it can't notice".
            if (method == Method::QtNetwork && !isSecure && bytes.contains("chunked"))
                continue;
            m_server->answer([bytes = bytes](QTcpSocket *socket, const auto &) { WebServer::send(socket, bytes); });
            for (const bool intoFile : {false, true}) {
                WebRequest request = reader.request(m_server->address());
                if (intoFile)
                    request.file = file;
                const WebAnswer answer = answerOf(reader.read(request));
                QVERIFY2(answer.problem == Problem::BrokenOff, qPrintable(QStringLiteral("%1: problem %2, status %3, secure %4, into a file %5").arg(QLatin1String(name)).arg(int(answer.problem)).arg(answer.status).arg(isSecure).arg(intoFile)));
                QVERIFY2(answer.bytes.isEmpty() && answer.file.isEmpty(), name);
                QCOMPARE(contentsOf(file), "the old one");
            }
        }
    }
    QCOMPARE(QDir(m_folder.path()).entryList({QStringLiteral("whole*")}, QDir::Files).size(), 1);
}

void TestWebReader::a_large_compressed_answer_is_whole_or_broken_off()
{
    THE_METHOD();
    // One that hardly gets smaller and one that gets very small; both larger than what is kept on the way.
    QRandomGenerator dice(23);
    QByteArray noise(5 * 1024 * 1024, Qt::Uninitialized);
    for (char &each : noise)
        each = char(dice.bounded(256));
    const QString file = m_folder.filePath(QStringLiteral("large.bin"));
    for (const QByteArray &large : {noise, QByteArray(20 * 1024 * 1024, 'y')}) {
        const QByteArray packed = qCompress(large).mid(4);  // without the size that Qt puts before it
        const QByteArray head = "HTTP/1.1 200 OK\r\nContent-Encoding: deflate\r\nContent-Length: " + QByteArray::number(packed.size()) + "\r\n\r\n";
        WebRequest request = m_reader->request(m_server->address());
        request.file = file;
        m_server->answer([&](QTcpSocket *socket, const auto &) { WebServer::send(socket, head + packed); });
        QCOMPARE(answerOf(m_reader->read(request)).problem, Problem::NoProblem);
        QVERIFY(contentsOf(file) == large);
        write(file, "the old one");
        m_server->answer([&](QTcpSocket *socket, const auto &) { WebServer::send(socket, head + packed.left(packed.size() / 2)); });
        QCOMPARE(answerOf(m_reader->read(request)).problem, Problem::BrokenOff);
        QCOMPARE(contentsOf(file), "the old one");
    }
}

void TestWebReader::an_answer_may_have_no_body_or_another_size()
{
    THE_METHOD();
    const QByteArray packed = "Content-Encoding: gzip\r\n";
    const QByteArray size = "Content-Length: " + QByteArray::number(kGzip.size()) + "\r\n";
    struct Case { const char *name; QByteArray verb; QByteArray answer; int status; QByteArray body; };
    m_server->answer([packed](QTcpSocket *socket, const auto &) { WebServer::send(socket, WebServer::page(kGzip, packed)); });
    const QByteArray unpacked = answerOf(m_reader->read(m_server->address())).bytes;
    QVERIFY(unpacked.size() > kGzip.size());
    const QList<Case> cases{
        {"HEAD", "HEAD", "HTTP/1.1 200 OK\r\nContent-Length: 5000\r\n\r\n", 200, ""},
        {"HEAD, compressed", "HEAD", "HTTP/1.1 200 OK\r\n" + packed + size + "\r\n", 200, ""},
        {"204", "GET", "HTTP/1.1 204 No Content\r\n\r\n", 204, ""},
        {"304", "GET", "HTTP/1.1 304 Not Modified\r\nContent-Length: 5000\r\n\r\n", 304, ""},
        {"empty", "GET", "HTTP/1.1 200 OK\r\nContent-Length: 0\r\n\r\n", 200, ""},
        {"no size", "GET", "HTTP/1.1 200 OK\r\nConnection: close\r\n\r\nall of it", 200, "all of it"},
        {"in chunks", "GET", "HTTP/1.1 200 OK\r\nTransfer-Encoding: chunked\r\n\r\n4\r\nall \r\n5\r\nof it\r\n0\r\n\r\n", 200, "all of it"},
        {"compressed, no size", "GET", "HTTP/1.1 200 OK\r\nConnection: close\r\n" + packed + "\r\n" + kGzip, 200, unpacked},
        {"compressed, in chunks", "GET", "HTTP/1.1 200 OK\r\nTransfer-Encoding: chunked\r\n" + packed + "\r\n" + QByteArray::number(kGzip.size(), 16) + "\r\n" + kGzip + "\r\n0\r\n\r\n", 200, unpacked},
        {"compressed", "GET", "HTTP/1.1 200 OK\r\n" + packed + size + "\r\n" + kGzip, 200, unpacked},
        {"compressed, nothing in it", "GET", "HTTP/1.1 200 OK\r\n" + packed + "Content-Length: 20\r\n\r\n" + kGzipOfNothing, 200, ""},
        {"compressed, nothing in it, not there", "GET", "HTTP/1.1 404 Not Found\r\n" + packed + "Content-Length: 20\r\n\r\n" + kGzipOfNothing, 404, ""},
    };
    for (const Case &each : cases) {
        m_server->answer([bytes = each.answer](QTcpSocket *socket, const auto &) { WebServer::send(socket, bytes); });
        WebRequest request = m_reader->request(m_server->address());
        request.verb = each.verb;
        const WebAnswer answer = answerOf(m_reader->read(request));
        QVERIFY2(answer.problem == Problem::NoProblem, each.name);
        QCOMPARE(answer.status, each.status);
        QCOMPARE(answer.bytes, each.body);
    }
    // What an answer that sends on says itself doesn't count.
    m_server->answer([](QTcpSocket *socket, const WebServer::Request &request) {
        WebServer::send(socket, request.path == "/end" ? WebServer::page("the end") : WebServer::page("go on", "Location: /end\r\n", "302 Found"));
    });
    QCOMPARE(answerOf(m_reader->read(m_server->address())).bytes, "the end");
    // A compressed answer that comes in pieces, the end of it byte by byte.
    m_server->answer([packed, size](QTcpSocket *socket, const auto &) {
        socket->write("HTTP/1.1 200 OK\r\n" + packed + size + "\r\n");
        auto *clock = new QTimer(socket);
        QObject::connect(clock, &QTimer::timeout, socket, [socket, clock, place = qsizetype(0)]() mutable {
            socket->write(kGzip.mid(place, 1));
            if (++place < kGzip.size())
                return;
            clock->stop();
            socket->disconnectFromHost();
        });
        clock->start(2);
    });
    QCOMPARE(answerOf(m_reader->read(m_server->address())).bytes, unpacked);
}

void TestWebReader::an_answer_that_is_too_large_is_refused()
{
    THE_METHOD();
    m_server->answer([](QTcpSocket *socket, const auto &) { WebServer::send(socket, WebServer::page(QByteArray(100000, 'z'))); });
    m_reader->setMemoryLimit(99999);
    const WebAnswer answer = answerOf(m_reader->read(m_server->address()));
    QCOMPARE(answer.problem, Problem::TooLarge);
    QVERIFY(answer.bytes.isEmpty());
    m_reader->setMemoryLimit(100000);
    QCOMPARE(answerOf(m_reader->read(m_server->address())).bytes.size(), 100000);
}

void TestWebReader::what_fails_has_its_own_reason()
{
    THE_METHOD();
    // Names that nobody may have. curl knows that of "onion" without asking a name server, which this computer may not reach.
    const QUrl unknown(method == Method::Browser ? QStringLiteral("http://nothing.onion/") : QStringLiteral("http://nothing.invalid/"));
    QCOMPARE(answerOf(m_reader->read(unknown)).problem, Problem::NameNotFound);
    for (const char *address : {"", "nothing", "ftp://127.0.0.1/", "file:///etc/hostname", "http://"})
        QCOMPARE(answerOf(m_reader->read(QUrl(QString::fromLatin1(address)))).problem, Problem::BadAddress);
    const QUrl closed = m_server->address();
    m_server.reset();
    WebAnswer answer = answerOf(m_reader->read(closed));
    QCOMPARE(answer.problem, Problem::NoConnection);
    QCOMPARE(answer.status, 0);

    m_server = std::make_unique<WebServer>(false);
    m_server->answer([](QTcpSocket *socket, const auto &) { socket->disconnectFromHost(); });
    QCOMPARE(answerOf(m_reader->read(m_server->address())).problem, Problem::BrokenOff);
    m_server->answer([](QTcpSocket *socket, const auto &) { WebServer::send(socket, "HTTP/1.1 200 OK\r\nContent-Length: 10\r\n\r\nhalf"); });
    answer = answerOf(m_reader->read(m_server->address()));
    QCOMPARE(answer.problem, Problem::BrokenOff);
    QVERIFY(answer.bytes.isEmpty());

    WebRequest request = m_reader->request(m_server->address());
    request.headers = {{"X-Mine", "a\r\nX-Other: b"}};
    QCOMPARE(answerOf(m_reader->read(request)).problem, Problem::BadRequest);
    request.headers = {{"X Mine", "a"}};
    QCOMPARE(answerOf(m_reader->read(request)).problem, Problem::BadRequest);
    request.headers.clear();
    request.verb = "GE T";
    QCOMPARE(answerOf(m_reader->read(request)).problem, Problem::BadRequest);
    if (method == Method::Browser) {
        request.verb = "GET";
        request.profile = QStringLiteral("netscape4");
        QCOMPARE(answerOf(m_reader->read(request)).problem, Problem::UnknownProfile);
    }
}

void TestWebReader::a_proxy_that_refuses_gives_no_connection()
{
    THE_METHOD();
    const QNetworkProxy proxy(QNetworkProxy::HttpProxy, m_server->address().host(), quint16(m_server->address().port()),
                              QStringLiteral("me"), QStringLiteral("wrong"));
    QNetworkProxy::setApplicationProxy(proxy);
    const auto noProxy = qScopeGuard([] { QNetworkProxy::setApplicationProxy(QNetworkProxy(QNetworkProxy::NoProxy)); });
    for (const char *status : {"407 Proxy Authentication Required", "502 Bad Gateway"}) {
        m_server->answer([status](QTcpSocket *socket, const auto &) {
            WebServer::send(socket, WebServer::page("Refused", "Proxy-Authenticate: Basic realm=\"office\"\r\n", status));
        });
        const WebAnswer answer = answerOf(m_reader->read(QUrl(QStringLiteral("https://site.test/"))));
        QCOMPARE(answer.problem, Problem::NoConnection);
        QCOMPARE(answer.status, 0);
        QVERIFY(answer.bytes.isEmpty());
    }
}

void TestWebReader::a_certificate_is_always_checked()
{
    THE_METHOD();
    WebServer secure(true);
    QCOMPARE(answerOf(m_reader->read(secure.address())).problem, Problem::CertificateRefused);
    QVERIFY(secure.requests().isEmpty());
    // The one of the test is trusted, and stands for "localhost" and 127.0.0.1, not for another address of this computer.
    WebCertificates::trustAlsoForTests(kCertificateOfTheServer);
    CWebReader reader;
    reader.setMethod(method);
    QCOMPARE(answerOf(reader.read(secure.address())).status, 200);
    WebServer other(true, "http/1.1", QHostAddress(QStringLiteral("127.0.0.2")));
    QCOMPARE(answerOf(reader.read(other.address())).problem, Problem::CertificateRefused);
    QVERIFY(other.requests().isEmpty());
}

void TestWebReader::progress_is_told()
{
    THE_METHOD();
    m_server->answer([](QTcpSocket *socket, const auto &) {
        socket->write("HTTP/1.1 200 OK\r\nContent-Length: 200000\r\nConnection: close\r\n\r\n" + QByteArray(100000, 'a'));
        QTimer::singleShot(400, socket, [socket] { WebServer::send(socket, QByteArray(100000, 'b')); });
    });
    CWebTransfer *transfer = m_reader->read(m_server->address());
    QCOMPARE(transfer->progress(), -1.0);
    QList<double> told;
    connect(transfer, &CWebTransfer::progressChanged, this, [&] { told.append(transfer->progress()); });
    QCOMPARE(answerOf(transfer).bytes.size(), 200000);
    QVERIFY(told.size() >= 2);
    QVERIFY(std::is_sorted(told.cbegin(), told.cend()));
    QVERIFY(told.first() < 1.0);
    QCOMPARE(told.last(), 1.0);

    // Without a size, and with an end that comes right after the rest
    m_server->answer([](QTcpSocket *socket, const auto &) {
        socket->write("HTTP/1.1 200 OK\r\nConnection: close\r\n\r\n" + QByteArray(1000, 'a'));
        QTimer::singleShot(10, socket, [socket] { WebServer::send(socket, QByteArray(1000, 'b')); });
    });
    transfer = m_reader->read(m_server->address());
    qint64 received = 0;
    connect(transfer, &CWebTransfer::progressChanged, this, [&received, transfer] { received = transfer->received(); });
    QCOMPARE(answerOf(transfer).bytes.size(), 2000);
    QCOMPARE(received, 2000);
}

void TestWebReader::several_requests_run_at_the_same_time()
{
    THE_METHOD();
    // Nobody gets an answer before all four are there.
    QList<QPair<QTcpSocket *, QByteArray>> waiting;
    m_server->answer([&waiting](QTcpSocket *socket, const WebServer::Request &request) {
        waiting.append({socket, request.path});
        if (waiting.size() < 4)
            return;
        for (const auto &[each, path] : std::as_const(waiting))
            WebServer::send(each, WebServer::page(path));
    });
    QHash<QString, QByteArray> answers;
    for (const char *path : {"/1", "/2", "/3", "/4"}) {
        connect(m_reader->read(m_server->address(QString::fromLatin1(path))), &CWebTransfer::finished, this,
                [&answers, path](const WebAnswer &answer) { answers.insert(QString::fromLatin1(path), answer.bytes); });
    }
    QTRY_COMPARE_WITH_TIMEOUT(answers.size(), 4, 10000);
    for (const auto &[path, bytes] : answers.asKeyValueRange())
        QCOMPARE(QString::fromLatin1(bytes), path);
}

void TestWebReader::many_requests_to_one_site_wait_their_turn()
{
    THE_METHOD();
    // Each answer takes longer than the silence that is allowed, and is never silent itself.
    m_server->answer([](QTcpSocket *socket, const auto &) {
        socket->write("HTTP/1.1 200 OK\r\nContent-Length: 10\r\nConnection: close\r\n\r\n");
        auto *timer = new QTimer(socket);
        QObject::connect(timer, &QTimer::timeout, socket, [socket, timer, left = 10]() mutable {
            socket->write("x");
            if (--left == 0) {
                timer->stop();
                socket->disconnectFromHost();
            }
        });
        timer->start(100);
    });
    m_reader->setSilenceLimit(600);
    QList<Problem> problems;
    for (int number = 0; number < 10; ++number) {
        connect(m_reader->read(m_server->address()), &CWebTransfer::finished, this,
                [&problems](const WebAnswer &answer) { problems.append(answer.problem); });
    }
    QTRY_COMPARE_WITH_TIMEOUT(problems.size(), 10, 10000);
    QCOMPARE(problems, QList<Problem>(10, Problem::NoProblem));
}

void TestWebReader::a_reader_that_goes_away_stops_at_once()
{
    THE_METHOD();
    bool isGone = false;
    m_server->answer([this, &isGone](QTcpSocket *socket, const auto &) {
        connect(socket, &QTcpSocket::disconnected, this, [&isGone] { isGone = true; });
        socket->write("HTTP/1.1 200 OK\r\nContent-Length: 1000\r\n\r\nhalf");
    });
    int answers = 0;
    connect(m_reader->read(m_server->address()), &CWebTransfer::finished, this, [&answers] { ++answers; });
    m_reader->read(QUrl(QStringLiteral("http://nothing.invalid/")));
    QTRY_COMPARE(m_server->requests().size(), 1);
    QElapsedTimer clock;
    clock.start();
    m_reader.reset();
    QVERIFY(clock.elapsed() < 1000);
    QTRY_VERIFY(isGone);
    QCOMPARE(answers, 0);
    // From within the answer too
    m_reader = std::make_unique<CWebReader>();
    m_reader->setMethod(method);
    m_server->answer([](QTcpSocket *socket, const auto &) { WebServer::send(socket, WebServer::page("")); });
    connect(m_reader->read(m_server->address()), &CWebTransfer::finished, this, [&] { ++answers; m_reader.release()->deleteLater(); });
    QTRY_COMPARE(answers, 1);
}

void TestWebReader::a_proxy_of_the_program_is_used()
{
    THE_METHOD();
    m_server->answer([](QTcpSocket *socket, const WebServer::Request &request) {
        WebServer::send(socket, WebServer::page("by the proxy: " + request.path));
    });
    QNetworkProxy::setApplicationProxy(QNetworkProxy(QNetworkProxy::HttpProxy, QStringLiteral("127.0.0.1"), quint16(m_server->address().port())));
    QCOMPARE(answerOf(m_reader->read(QUrl(QStringLiteral("http://somewhere.invalid/x")))).bytes, "by the proxy: http://somewhere.invalid/x");
}

void TestWebReader::qml_asks_in_the_same_way()
{
    QFETCH(Method, method);
    QQmlEngine engine;
    engine.rootContext()->setContextProperty(QStringLiteral("address"), m_server->address().toString());
    QQmlComponent component(&engine);
    component.setData(R"(
        import QtQml
        import Chrono.Quick
        CWebReader {
            id: reader
            property string told
            property int browsers: profiles.length
            property string firstText: profiles.length > 0 ? profiles[1].text : ""
            function ask(how) {
                const transfer = read(address, {method: how, verb: "POST", body: "é", contentType: "text/plain", headers: {"X-Mine": "yes"}, timeLimit: 9000})
                transfer.finished.connect(answer => {
                    reader.told = [answer.status, answer.text, answer.header("content-type"), answer.problem === CWeb.NoProblem, answer.address].join("|")
                })
            }
        })", QUrl());
    const std::unique_ptr<QObject> reader(component.create());
    QVERIFY2(reader, qPrintable(component.errorString()));
    QVERIFY(QMetaObject::invokeMethod(reader.get(), "ask", QVariant::fromValue(int(method))));
    QTRY_COMPARE(reader->property("told").toString(),
                 QStringLiteral("200|<p>Hello</p>|text/html; charset=utf-8|true|") + m_server->address().toString());
    QCOMPARE(m_server->requests().last().body, QByteArray("é"));
    QCOMPARE(m_server->requests().last().header("X-Mine"), "yes");
    QCOMPARE(reader->property("browsers").toInt(), CWebReader::profiles().size());
}

void TestWebReader::the_text_is_read_in_its_own_encoding_data()
{
    QTest::addColumn<QByteArray>("type");
    QTest::addColumn<QByteArray>("bytes");
    QTest::addColumn<QString>("text");
    QTest::newRow("said in the header") << QByteArray("text/html; charset=\"ISO-8859-1\"") << QByteArray("caf\xe9 \x80") << QStringLiteral("café €");
    QTest::newRow("said in the page") << QByteArray("text/html") << QByteArray("<meta charset=windows-1251>\xcf\xf0") << QStringLiteral("<meta charset=windows-1251>Пр");
    QTest::newRow("said in the old way") << QByteArray("text/html")
        << QByteArray("<meta http-equiv='Content-Type' content='text/html; charset=shift_jis'>\x93\xfa")
        << QStringLiteral("<meta http-equiv='Content-Type' content='text/html; charset=shift_jis'>日");
    QTest::newRow("said in XML") << QByteArray("application/xml") << QByteArray("<?xml version=\"1.0\" encoding=\"iso-8859-15\"?>\xa4")
        << QStringLiteral("<?xml version=\"1.0\" encoding=\"iso-8859-15\"?>€");
    QTest::newRow("not said, UTF-8") << QByteArray("text/plain") << QByteArray("€") << QStringLiteral("€");
    QTest::newRow("not said, not UTF-8") << QByteArray("text/plain") << QByteArray("caf\xe9") << QStringLiteral("café");
    QTest::newRow("marked") << QByteArray("text/plain; charset=iso-8859-1") << QByteArray("\xff\xfe\xac\x20", 4) << QStringLiteral("€");
    QTest::newRow("unknown") << QByteArray("text/plain; charset=martian") << QByteArray("€") << QStringLiteral("€");
    QTest::newRow("nothing") << QByteArray("text/plain; charset=windows-1251") << QByteArray() << QString();
}

void TestWebReader::the_text_is_read_in_its_own_encoding()
{
    QFETCH(QByteArray, type);
    QFETCH(QByteArray, bytes);
    QFETCH(QString, text);
    WebAnswer answer;
    answer.headers = {{"Content-Type", type}};
    answer.bytes = bytes;
    QCOMPARE(answer.text(), text);
}

void TestWebReader::every_problem_has_a_sentence()
{
    const QMetaEnum problems = QMetaEnum::fromType<Problem>();
    QStringList sentences;
    for (int each = 1; each < problems.keyCount(); ++each) {
        const QString sentence = WebAnswer::problemText(Problem(problems.value(each)));
        QVERIFY2(sentence.endsWith(QLatin1Char('.')), problems.key(each));
        QVERIFY(!sentences.contains(sentence));
        sentences.append(sentence);
    }
}

void TestWebReader::the_certificates_of_each_linux_are_found()
{
    QTemporaryDir root;
    QCOMPARE(WebCertificates::fileOfTheSystem(root.path()), QString());
    for (const char *path : {"/etc/ssl/cert.pem", "/etc/ssl/ca-bundle.pem", "/etc/pki/tls/certs/ca-bundle.crt",
                             "/etc/pki/ca-trust/extracted/pem/tls-ca-bundle.pem", "/etc/ssl/certs/ca-certificates.crt"}) {
        const QString file = root.path() + QLatin1String(path);
        QVERIFY(QDir().mkpath(QFileInfo(file).path()));
        write(file, "a certificate");
        QCOMPARE(WebCertificates::fileOfTheSystem(root.path()), file);
    }
#ifdef Q_OS_LINUX
    QVERIFY(contentsOf(WebCertificates::fileOfTheSystem()).contains("BEGIN CERTIFICATE"));
#endif
}

void TestWebReader::without_the_method_browser_it_says_so()
{
    if (CWebReader::hasBrowser())
        QSKIP("this build has it");
    QVERIFY(CWebReader::profiles().isEmpty());
    QVERIFY(CWebReader::defaultProfile().isEmpty());
    m_reader->setMethod(Method::Browser);
    const WebAnswer answer = answerOf(m_reader->read(m_server->address()));
    QCOMPARE(answer.problem, Problem::NotInThisBuild);
    QVERIFY(m_server->requests().isEmpty());
}

QTEST_GUILESS_MAIN(TestWebReader)
#include "test_web_reader.moc"
