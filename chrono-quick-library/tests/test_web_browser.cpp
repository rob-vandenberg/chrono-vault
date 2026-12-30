// SPDX-License-Identifier: AGPL-3.0-only
//
// The tests of the method Browser of CWebReader: what it says is what the browser says, and nothing mixes with OpenSSL.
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

#include <QNetworkProxy>
#include <QScopeGuard>
#include <QSet>
#include <QSignalSpy>
#include <QTest>
#include <QtEndian>

#ifdef Q_OS_LINUX
#include <dlfcn.h>
#include <elf.h>
#include <link.h>
#ifdef HAS_OPENSSL
#include <openssl/ssl.h>
#endif
#endif

// --- Version ------------------------------------------------------------
// test_web_browser.cpp 0.0.12

// --- Version history ----------------------------------------------------
// v0.0.12: Initial release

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

// The numbers that Chrome puts between the others by chance, to keep servers from getting used to anything
bool isGrease(int number)
{
    return (number & 0x0f0f) == 0x0a0a && (number >> 8) == (number & 0xff);
}

// The first message of a secure connection, in which a browser says what it can.
struct ClientHello {
    QList<int> ciphers;
    QList<int> extensions;  // in their order
    QHash<int, QByteArray> contents;
    int grease = 0;

    static int number(const QByteArray &bytes, qsizetype at) { return at + 2 <= bytes.size() ? qFromBigEndian<quint16>(bytes.constData() + at) : -1; }
    static QList<int> numbers(const QByteArray &bytes, qsizetype from)
    {
        QList<int> list;
        for (qsizetype at = from; at + 1 < bytes.size(); at += 2) {
            if (!isGrease(number(bytes, at)))
                list.append(number(bytes, at));
        }
        return list;
    }

    explicit ClientHello(const QByteArray &hello)
    {
        qsizetype at = 4 + 2 + 32;                 // its kind and length, the version, the random part
        at += 1 + quint8(hello.mid(at, 1).toHex().toUInt(nullptr, 16));         // the session
        const int length = number(hello, at);
        ciphers = numbers(hello.mid(at + 2, length), 0);
        grease += length / 2 - int(ciphers.size());
        at += 2 + length;
        at += 1 + quint8(hello.mid(at, 1).toHex().toUInt(nullptr, 16)) + 2;     // compression, and the length of all extensions
        while (at + 4 <= hello.size()) {
            const int kind = number(hello, at);
            const int size = number(hello, at + 2);
            if (isGrease(kind)) {
                ++grease;
            } else {
                extensions.append(kind);
                contents.insert(kind, hello.mid(at + 4, size));
            }
            at += 4 + size;
        }
    }
    // The groups that a key is sent for at once
    QList<int> keys() const
    {
        QList<int> list;
        const QByteArray all = contents.value(51);
        for (qsizetype at = 2; at + 4 <= all.size(); at += 4 + number(all, at + 2)) {
            if (!isGrease(number(all, at)))
                list.append(number(all, at));
        }
        return list;
    }
};

// The first message, out of the records it is sent in; empty while it isn't complete.
QByteArray handshakeIn(const QByteArray &sent)
{
    QByteArray message;
    qsizetype at = 0;
    while (at + 5 <= sent.size() && sent.at(at) == 0x16) {
        const int length = ClientHello::number(sent, at + 3);
        if (at + 5 + length > sent.size())
            return {};
        message += sent.mid(at + 5, length);
        at += 5 + length;
    }
    if (message.size() < 4)
        return {};
    const int length = (quint8(message.at(1)) << 16) | ClientHello::number(message, 2);
    return message.size() >= 4 + length ? message.left(4 + length) : QByteArray();
}

QByteArrayList lines(const WebServer::Request &request)
{
    QByteArrayList all;
    for (const auto &[name, value] : request.headers)
        all.append(name.toLower() + ": " + value);
    return all;
}

} // namespace

class TestWebBrowser : public QObject
{
    Q_OBJECT

private slots:
    void init();

    // Each of these two runs in a program of its own (CMakeLists.txt): what comes first can't be done again.
    void qt_first_and_the_browser_after_it();
    void the_browser_first_and_qt_after_it();

    void every_profile_is_the_browser_it_says_data();
    void every_profile_is_the_browser_it_says();
    void the_first_message_is_that_of_the_browser_data();
    void the_first_message_is_that_of_the_browser();
    void the_headers_are_those_of_the_browser_data();
    void the_headers_are_those_of_the_browser();
    void the_beginning_of_http_2_is_that_of_the_browser_data();
    void the_beginning_of_http_2_is_that_of_the_browser();
    void what_the_program_gives_stands_in_the_place_of_the_browsers_own();

private:
    void bothWork();
    void nothingMixes();
    WebAnswer read(const QUrl &address, Method method, const QString &profile = {});
};

void TestWebBrowser::init()
{
    WebCertificates::trustAlsoForTests(kCertificateOfTheServer);
}

WebAnswer TestWebBrowser::read(const QUrl &address, Method method, const QString &profile)
{
    CWebReader reader;
    WebRequest request = reader.request(address);
    request.method = method;
    request.profile = profile;
    return answerOf(reader.read(request));
}

void TestWebBrowser::nothingMixes()
{
#ifdef Q_OS_LINUX
    // Nobody sees its names,
    for (const char *name : {"curl_easy_impersonate", "BORINGSSL_self_test"})
        QVERIFY2(!dlsym(RTLD_DEFAULT, name), name);
    // and every name that it has itself is answered by itself, though others in this program have the same ones.
    void *handle = dlopen(qPrintable(QCoreApplication::applicationDirPath() + QStringLiteral("/libcurl-impersonate.so.4")),
                          RTLD_NOW | RTLD_LOCAL | RTLD_NOLOAD);
    QVERIFY(handle);
    link_map *map = nullptr;
    QCOMPARE(dlinfo(handle, RTLD_DI_LINKMAP, static_cast<void *>(&map)), 0);
    QHash<qint64, quintptr> facts;
    for (const ElfW(Dyn) *each = map->l_ld; each->d_tag != DT_NULL; ++each)
        facts.insert(each->d_tag, each->d_un.d_ptr);
    const auto *names = reinterpret_cast<const char *>(facts.value(DT_STRTAB));
    const auto *symbols = reinterpret_cast<const ElfW(Sym) *>(facts.value(DT_SYMTAB));
    int looked = 0;
    for (const auto &[table, size] : {std::pair{DT_JMPREL, DT_PLTRELSZ}, std::pair{DT_RELA, DT_RELASZ}}) {
        const auto *rows = reinterpret_cast<const ElfW(Rela) *>(facts.value(table));
        for (size_t row = 0; row < facts.value(size) / sizeof(ElfW(Rela)); ++row) {
            const auto kind = ELF64_R_TYPE(rows[row].r_info);
            const ElfW(Sym) &symbol = symbols[ELF64_R_SYM(rows[row].r_info)];
            if ((kind != R_X86_64_JUMP_SLOT && kind != R_X86_64_GLOB_DAT) || symbol.st_shndx == SHN_UNDEF)
                continue;
            Dl_info owner{};
            QVERIFY(dladdr(*reinterpret_cast<void **>(map->l_addr + rows[row].r_offset), &owner));
            QVERIFY2(owner.dli_fbase == reinterpret_cast<void *>(map->l_addr), names + symbol.st_name);
            ++looked;
        }
    }
    QVERIFY(looked > 100);
    dlclose(handle);
#endif
}

void TestWebBrowser::bothWork()
{
    WebServer secure(true);
    for (const Method method : {Method::QtNetwork, Method::Browser, Method::Browser, Method::QtNetwork}) {
        const WebAnswer answer = read(secure.address(), method);
        QCOMPARE(answer.problem, Problem::NoProblem);
        QCOMPARE(answer.text(), QStringLiteral("<p>Hello</p>"));
    }
    // And at the same time
    CWebReader reader;
    int answers = 0;
    for (const Method method : {Method::QtNetwork, Method::Browser, Method::QtNetwork, Method::Browser}) {
        WebRequest request = reader.request(secure.address());
        request.method = method;
        connect(reader.read(request), &CWebTransfer::finished, this, [&answers](const WebAnswer &answer) { answers += answer.status == 200; });
    }
    QTRY_COMPARE_WITH_TIMEOUT(answers, 4, 10000);
}

void TestWebBrowser::qt_first_and_the_browser_after_it()
{
#ifdef HAS_OPENSSL
    // The program itself uses OpenSSL too, so its names are there for everybody.
    SSL_CTX *context = SSL_CTX_new(TLS_client_method());
    QVERIFY(context);
    SSL_CTX_free(context);
    QVERIFY(dlsym(RTLD_DEFAULT, "SSL_new"));
#endif
    {
        WebServer secure(true);
        QCOMPARE(read(secure.address(), Method::QtNetwork).status, 200);
    }
    bothWork();
    nothingMixes();
}

void TestWebBrowser::the_browser_first_and_qt_after_it()
{
    {
        // Over http, because the web server of the test has its https from Qt.
        WebServer plain(false);
        QCOMPARE(read(plain.address(), Method::Browser).status, 200);
    }
    bothWork();
    nothingMixes();
}

void TestWebBrowser::every_profile_is_the_browser_it_says_data()
{
    QTest::addColumn<QString>("browser");
    QTest::addColumn<QString>("version");
    QTest::addColumn<QString>("system");
    const QList<CWebReader::Profile> profiles = CWebReader::profiles();
    QCOMPARE(profiles.size(), 50);
    for (const CWebReader::Profile &each : profiles)
        QTest::newRow(qPrintable(each.name)) << each.browser << each.version << each.system;
}

void TestWebBrowser::every_profile_is_the_browser_it_says()
{
    QFETCH(QString, browser);
    QFETCH(QString, version);
    QFETCH(QString, system);
    WebServer server(false);
    const WebAnswer answer = read(server.address(), Method::Browser, QString::fromLatin1(QTest::currentDataTag()));
    QCOMPARE(answer.problem, Problem::NoProblem);
    QCOMPARE(answer.status, 200);
    const QString says = QString::fromLatin1(server.requests().first().header("User-Agent"));
    if (browser == QLatin1String("OkHttp")) {
        // In 2.5.0 this profile still has the headers of Safari; a newer version may say "okhttp".
        QVERIFY2(says.contains(QLatin1String("Version/17.0 ")), qPrintable(says));
        return;
    }
    const QHash<QString, QString> versions{{QStringLiteral("Chrome"), QStringLiteral("Chrome/") + version + QLatin1Char('.')},
                                           {QStringLiteral("Edge"), QStringLiteral("Edg/") + version + QLatin1Char('.')},
                                           {QStringLiteral("Firefox"), QStringLiteral("Firefox/") + version + QLatin1Char('.')},
                                           {QStringLiteral("Safari"), QStringLiteral("Version/") + version + QLatin1Char(' ')},
                                           {QStringLiteral("Tor Browser"), QStringLiteral("Firefox/128.")}};
    const QHash<QString, QString> systems{{QStringLiteral("Windows"), QStringLiteral("Windows NT 10.0")},
                                          {QStringLiteral("macOS"), QStringLiteral("Macintosh")},
                                          {QStringLiteral("Android"), QStringLiteral("Android")},
                                          {QStringLiteral("iOS"), QStringLiteral("iPhone")}};
    QVERIFY2(says.contains(versions.value(browser)), qPrintable(says));
    QVERIFY2(says.contains(systems.value(system)), qPrintable(says));
}

void TestWebBrowser::the_first_message_is_that_of_the_browser_data()
{
    QTest::addColumn<QList<int>>("ciphers");
    QTest::addColumn<QList<int>>("extensions");
    QTest::addColumn<bool>("inThatOrder");
    QTest::addColumn<int>("grease");
    QTest::addColumn<QList<int>>("groups");
    QTest::addColumn<QList<int>>("keys");
    QTest::addColumn<QList<int>>("signatures");
    QTest::addColumn<QByteArray>("compression");
    QTest::newRow("") << QList<int>{4865, 4866, 4867, 49195, 49199, 49196, 49200, 52393, 52392, 49171, 49172, 156, 157, 47, 53}
        << QList<int>{0, 5, 10, 11, 13, 16, 18, 23, 27, 35, 43, 45, 51, 17613, 51764, 65037, 65281} << false << 3
        << QList<int>{4588, 29, 23, 24} << QList<int>{4588, 29}
        << QList<int>{2308, 2309, 2310, 1027, 2052, 1025, 1283, 2053, 1281, 2054, 1537} << QByteArray::fromHex("020002");
    QTest::newRow("firefox160") << QList<int>{4865, 4867, 4866, 49195, 49199, 52393, 52392, 49196, 49200, 49171, 49172, 156, 157, 47, 53}
        << QList<int>{0, 23, 65281, 10, 11, 35, 16, 5, 34, 18, 51, 43, 13, 45, 28, 27, 65037} << true << 0
        << QList<int>{4588, 29, 23, 24, 25} << QList<int>{4588, 29, 23}
        << QList<int>{1027, 1283, 1539, 2052, 2053, 2054, 1025, 1281, 1537, 515, 513} << QByteArray::fromHex("06000100020003");
}

void TestWebBrowser::the_first_message_is_that_of_the_browser()
{
    QFETCH(QList<int>, ciphers);
    QFETCH(QList<int>, extensions);
    QFETCH(bool, inThatOrder);
    QFETCH(int, grease);
    QFETCH(QList<int>, groups);
    QFETCH(QList<int>, keys);
    QFETCH(QList<int>, signatures);
    QFETCH(QByteArray, compression);
    WebServer server(false);
    QByteArray first;
    // The server plays a proxy, so that the site can have a name without any name server.
    bool isOpen = false;
    server.listenOnly([&first, &isOpen](QTcpSocket *socket, const QByteArray &sent) {
        const qsizetype asked = sent.indexOf("\r\n\r\n") + 4;
        if (!sent.startsWith("CONNECT site.test:443 ") || asked < 4)
            return;
        if (!std::exchange(isOpen, true))
            socket->write("HTTP/1.1 200 OK\r\n\r\n");
        if (first = handshakeIn(sent.mid(asked)); !first.isEmpty())
            socket->abort();
    });
    QNetworkProxy::setApplicationProxy(QNetworkProxy(QNetworkProxy::HttpProxy, server.address().host(), quint16(server.address().port())));
    const auto noProxy = qScopeGuard([] { QNetworkProxy::setApplicationProxy(QNetworkProxy(QNetworkProxy::NoProxy)); });
    read(QUrl(QStringLiteral("https://site.test/")), Method::Browser, QString::fromLatin1(QTest::currentDataTag()));
    QVERIFY(!first.isEmpty());
    const ClientHello hello(first);
    QCOMPARE(hello.ciphers, ciphers);
    QList<int> said = hello.extensions;
    if (!inThatOrder)  // Chrome puts them in another order each time.
        std::sort(said.begin(), said.end());
    QCOMPARE(said, extensions);
    QCOMPARE(hello.grease, grease);
    QCOMPARE(ClientHello::numbers(hello.contents.value(10), 2), groups);
    QCOMPARE(hello.keys(), keys);
    QCOMPARE(ClientHello::numbers(hello.contents.value(13), 2), signatures);
    QCOMPARE(hello.contents.value(27), compression);
    QCOMPARE(hello.contents.value(16), QByteArray::fromHex("000c02683208687474702f312e31"));  // h2, http/1.1
}

void TestWebBrowser::the_headers_are_those_of_the_browser_data()
{
    QTest::addColumn<QByteArrayList>("headers");
    QTest::newRow("") << QByteArrayList{
        "sec-ch-ua: \"Chromium\";v=\"152\", \"Not?A_Brand\";v=\"24\", \"Google Chrome\";v=\"152\"",
        "sec-ch-ua-mobile: ?0",
        "sec-ch-ua-platform: \"Windows\"",
        "upgrade-insecure-requests: 1",
        "user-agent: Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/152.0.0.0 Safari/537.36",
        "accept: text/html,application/xhtml+xml,application/xml;q=0.9,image/avif,image/webp,image/apng,*/*;q=0.8,application/signed-exchange;v=b3;q=0.7",
        "sec-fetch-site: none",
        "sec-fetch-mode: navigate",
        "sec-fetch-user: ?1",
        "sec-fetch-dest: document",
        "accept-encoding: gzip, deflate, br, zstd",
        "accept-language: en-US,en;q=0.9"};  // "priority" only with HTTP/2
    QTest::newRow("firefox160") << QByteArrayList{
        "user-agent: Mozilla/5.0 (Windows NT 10.0; Win64; x64; rv:160.0) Gecko/20100101 Firefox/160.0",
        "accept: text/html,application/xhtml+xml,application/xml;q=0.9,*/*;q=0.8",
        "accept-language: en-US,en;q=0.9",
        "accept-encoding: gzip, deflate, br, zstd",
        "upgrade-insecure-requests: 1",
        "sec-fetch-dest: document",
        "sec-fetch-mode: navigate",
        "sec-fetch-site: same-origin",
        "sec-fetch-user: ?1",
        "priority: u=0, i"};
}

void TestWebBrowser::the_headers_are_those_of_the_browser()
{
    QFETCH(QByteArrayList, headers);
    WebServer secure(true);
    QCOMPARE(read(secure.address(), Method::Browser, QString::fromLatin1(QTest::currentDataTag())).status, 200);
    QByteArrayList came = lines(secure.requests().first());
    came.removeIf([](const QByteArray &line) { return line.startsWith("host: ") || line.startsWith("connection: ") || line.startsWith("te: "); });
    QCOMPARE(came, headers);
}

void TestWebBrowser::the_beginning_of_http_2_is_that_of_the_browser_data()
{
    QTest::addColumn<QByteArray>("settings");
    QTest::addColumn<int>("window");
    // Pairs of a number and its value
    QTest::newRow("") << QByteArray::fromHex("000100010000" "000200000000" "000400600000" "000600040000") << 15663105;
    QTest::newRow("firefox160") << QByteArray::fromHex("000100010000" "000200000000" "000400020000" "000500004000") << 12517377;
}

void TestWebBrowser::the_beginning_of_http_2_is_that_of_the_browser()
{
    QFETCH(QByteArray, settings);
    QFETCH(int, window);
    const QByteArray start = "PRI * HTTP/2.0\r\n\r\nSM\r\n\r\n";
    WebServer secure(true, "h2");
    QByteArray first;
    secure.listenOnly([&first, start](QTcpSocket *socket, const QByteArray &sent) {
        if (sent.size() < start.size() + 9 + 24 + 13)
            return;
        first = sent;
        socket->abort();
    });
    read(secure.address(), Method::Browser, QString::fromLatin1(QTest::currentDataTag()));
    QVERIFY(first.startsWith(start));
    // A frame: its length in three bytes, its kind, its flags, its stream in four bytes
    QCOMPARE(first.mid(start.size(), 9), QByteArray::fromHex("000018" "04" "00" "00000000"));
    QCOMPARE(first.mid(start.size() + 9, 24), settings);
    QCOMPARE(first.mid(start.size() + 33, 9), QByteArray::fromHex("000004" "08" "00" "00000000"));
    QCOMPARE(qFromBigEndian<qint32>(first.constData() + start.size() + 42), window);
}

void TestWebBrowser::what_the_program_gives_stands_in_the_place_of_the_browsers_own()
{
    WebServer server(false);
    CWebReader reader;
    reader.setMethod(Method::Browser);
    QCOMPARE(CWebReader::defaultProfile(), QStringLiteral("chrome152"));
    WebRequest request = reader.request(server.address());
    QCOMPARE(answerOf(reader.read(request)).status, 200);
    request.headers = {{"Accept-Language", "nl"}, {"X-Mine", "yes"}};
    QCOMPARE(answerOf(reader.read(request)).status, 200);
    QByteArrayList expected = lines(server.requests().first());
    expected.replace(expected.indexOf("accept-language: en-US,en;q=0.9"), "accept-language: nl");
    QByteArrayList came = lines(server.requests().last());
    QCOMPARE(came.removeAll("x-mine: yes"), 1);
    QCOMPARE(came, expected);
}

QTEST_GUILESS_MAIN(TestWebBrowser)
#include "test_web_browser.moc"
