// SPDX-License-Identifier: AGPL-3.0-only
//
// WebServer, a small web server on this computer for the tests of CWebReader.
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

#include <QByteArray>
#include <QHash>
#include <QList>
#include <QPair>
#include <QSslCertificate>
#include <QSslConfiguration>
#include <QSslKey>
#include <QSslServer>
#include <QSslSocket>
#include <QTcpServer>
#include <QTcpSocket>
#include <QTimer>
#include <QUrl>

#include <functional>
#include <memory>

// --- Version ------------------------------------------------------------
// web_server.h 0.0.12

// --- Version history ----------------------------------------------------
// v0.0.12: Initial release

// Of this server only, on this computer only, made for these tests: it proves nothing to anybody else.
inline const QByteArray kCertificateOfTheServer = R"(-----BEGIN CERTIFICATE-----
MIIBmzCCAUGgAwIBAgIUB1x87FYUBXzEtjSIpg2EiCVoRsQwCgYIKoZIzj0EAwIw
FDESMBAGA1UEAwwJbG9jYWxob3N0MCAXDTI2MTIyOTExNTkyN1oYDzIxMjYxMjA1
MTE1OTI3WjAUMRIwEAYDVQQDDAlsb2NhbGhvc3QwWTATBgcqhkjOPQIBBggqhkjO
PQMBBwNCAAT0xdDV+FZV8KKwRmLelE75tFPDLp8Tejiq8QicfqVGY8ZVyQW9+Tbm
/JIVUJk9qrrhu11SD4ieabGET3ZVr2Eno28wbTAdBgNVHQ4EFgQUoDfs3dN69RNA
HuWOsJeRWrcMAP0wHwYDVR0jBBgwFoAUoDfs3dN69RNAHuWOsJeRWrcMAP0wGgYD
VR0RBBMwEYIJbG9jYWxob3N0hwR/AAABMA8GA1UdEwEB/wQFMAMBAf8wCgYIKoZI
zj0EAwIDSAAwRQIhAIRmfQcqvNAVQ8yW6J4X3saV/itQxD7XAMEXs/nx0y82AiAF
KPKwFNtZJZ1uxNBkmhVgwe+db1ZCSZx/z7UgjFouyw==
-----END CERTIFICATE-----
)";
inline const QByteArray kKeyOfTheServer = R"(-----BEGIN PRIVATE KEY-----
MIGHAgEAMBMGByqGSM49AgEGCCqGSM49AwEHBG0wawIBAQQgGWNJXV1XwLJLk7y6
VUDwzapeK0dPPDzpSWtin6jlW5qhRANCAAT0xdDV+FZV8KKwRmLelE75tFPDLp8T
ejiq8QicfqVGY8ZVyQW9+Tbm/JIVUJk9qrrhu11SD4ieabGET3ZVr2En
-----END PRIVATE KEY-----
)";

// A small web server of the test's own, on this computer.
class WebServer : public QObject
{
public:
    struct Request {
        QByteArray verb;
        QByteArray path;
        QList<QPair<QByteArray, QByteArray>> headers;  // in the order in which they came
        QByteArray body;

        QByteArray header(const QByteArray &name) const
        {
            for (const auto &[each, value] : headers) {
                if (each.compare(name, Qt::CaseInsensitive) == 0)
                    return value;
            }
            return {};
        }
        bool has(const QByteArray &name) const
        {
            for (const auto &each : headers) {
                if (each.first.compare(name, Qt::CaseInsensitive) == 0)
                    return true;
            }
            return false;
        }
    };
    // Gets each request; what it writes is the answer. The connection stays open until it closes it.
    using Handler = std::function<void(QTcpSocket *, const Request &)>;

    explicit WebServer(bool isSecure, const QByteArray &protocol = "http/1.1", const QHostAddress &place = QHostAddress::LocalHost)
    {
        if (isSecure) {
            auto *server = new QSslServer(this);
            QSslConfiguration ssl = QSslConfiguration::defaultConfiguration();
            ssl.setLocalCertificate(QSslCertificate(kCertificateOfTheServer));
            ssl.setPrivateKey(QSslKey(kKeyOfTheServer, QSsl::Ec));
            ssl.setPeerVerifyMode(QSslSocket::VerifyNone);
            ssl.setAllowedNextProtocols({protocol});
            server->setSslConfiguration(ssl);
            m_server = server;
            m_scheme = "https";
        } else {
            m_server = new QTcpServer(this);
        }
        connect(m_server, &QTcpServer::pendingConnectionAvailable, this, &WebServer::welcome);
        m_server->listen(place);
    }

    QUrl address(const QString &path = QStringLiteral("/")) const
    {
        return QUrl(QStringLiteral("%1://%2:%3%4").arg(QString::fromLatin1(m_scheme), m_server->serverAddress().toString()).arg(m_server->serverPort()).arg(path));
    }

    void answer(const Handler &handler) { m_handler = handler; }
    // Everything a connection says, as it is; then no request is read.
    void listenOnly(const std::function<void(QTcpSocket *, const QByteArray &)> &listener) { m_listener = listener; }

    const QList<Request> &requests() const { return m_requests; }

    static QByteArray page(const QByteArray &body, const QByteArray &headers = "Content-Type: text/html; charset=utf-8\r\n",
                           const QByteArray &status = "200 OK")
    {
        return "HTTP/1.1 " + status + "\r\n" + headers + "Content-Length: " + QByteArray::number(body.size())
               + "\r\nConnection: close\r\n\r\n" + body;
    }
    static void send(QTcpSocket *socket, const QByteArray &answer)
    {
        socket->write(answer);
        socket->disconnectFromHost();
    }

private:
    void welcome()
    {
        while (QTcpSocket *socket = m_server->nextPendingConnection()) {
            const auto words = std::make_shared<QByteArray>();
            const auto isAnswered = std::make_shared<bool>(false);
            const auto hear = [this, socket, words, isAnswered] {
                *words += socket->readAll();
                if (m_listener) {
                    m_listener(socket, *words);
                    return;
                }
                const qsizetype end = words->indexOf("\r\n\r\n");
                if (end < 0 || *isAnswered)
                    return;
                Request request;
                QList<QByteArray> lines = words->left(end).split('\n');
                const QList<QByteArray> first = lines.takeFirst().trimmed().split(' ');
                request.verb = first.value(0);
                request.path = first.value(1);
                for (const QByteArray &line : std::as_const(lines)) {
                    const qsizetype colon = line.indexOf(':');
                    request.headers.append({line.left(colon), line.mid(colon + 1).trimmed()});
                }
                request.body = words->mid(end + 4);
                if (request.body.size() < request.header("Content-Length").toLongLong())
                    return;
                *isAnswered = true;
                m_requests.append(request);
                m_handler(socket, request);
            };
            connect(socket, &QTcpSocket::readyRead, this, hear);
            connect(socket, &QTcpSocket::disconnected, socket, &QObject::deleteLater);
            if (socket->bytesAvailable() > 0)
                hear();
        }
    }

    QTcpServer *m_server = nullptr;
    QByteArray m_scheme = "http";
    Handler m_handler = [](QTcpSocket *socket, const Request &) { send(socket, page("<p>Hello</p>")); };
    std::function<void(QTcpSocket *, const QByteArray &)> m_listener;
    QList<Request> m_requests;
};
