// SPDX-License-Identifier: AGPL-3.0-only
//
// CWebReader, reads pages and files from the web, with Qt's network or as a browser.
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

#include "chrono_quick/web/web_profiles.h"
#include "chrono_quick/web/web_qt_engine.h"
#include "chrono_quick/web/web_receiver.h"
#ifdef CHRONO_QUICK_HAS_WEB_BROWSER
#include "chrono_quick/web/web_browser_engine.h"
#endif

#include <QJSEngine>
#include <QLoggingCategory>

#include <algorithm>

// --- Version ------------------------------------------------------------
// c_web_reader.cpp 0.0.12

// --- Version history ----------------------------------------------------
// v0.0.12: Initial release

namespace chrono_quick {

namespace {

// The signs that a method and the name of a header are made of (RFC 9110, "token").
bool isToken(const QByteArray &word)
{
    return !word.isEmpty() && std::all_of(word.cbegin(), word.cend(), [](char sign) {
        return (sign >= '0' && sign <= '9') || (sign >= 'a' && sign <= 'z') || (sign >= 'A' && sign <= 'Z')
               || QByteArrayView("!#$%&'*+-.^_`|~").contains(sign);
    });
}

bool isOneLine(const QByteArray &value)
{
    return !value.contains('\r') && !value.contains('\n') && !value.contains('\0');
}

} // namespace

CWebTransfer::CWebTransfer(CWebReader *reader, quint64 number)
    : QObject(reader)
    , m_reader(reader)
    , m_number(number)
{
}

void CWebTransfer::stop()
{
    m_reader->stop(m_number);
}

CWebReader::CWebReader(QObject *parent)
    : QObject(parent)
{
}

CWebReader::~CWebReader()
{
    // First the threads, which tell this object what they do.
    m_browser.reset();
    m_qt.reset();
}

bool CWebReader::hasBrowser()
{
#ifdef CHRONO_QUICK_HAS_WEB_BROWSER
    return WebBrowserLibrary::get() != nullptr;
#else
    return false;
#endif
}

QList<CWebReader::Profile> CWebReader::profiles()
{
    QList<Profile> profiles;
    if (!hasBrowser())
        return profiles;
    for (const WebProfile &each : WebProfiles::all())
        profiles.append({each.name, each.text(), each.browser, each.version, each.system});
    return profiles;
}

QVariantList CWebReader::profilesForQml()
{
    QVariantList list;
    for (const Profile &each : profiles()) {
        list.append(QVariantMap{{QStringLiteral("name"), each.name},
                                {QStringLiteral("text"), each.text},
                                {QStringLiteral("browser"), each.browser},
                                {QStringLiteral("version"), each.version},
                                {QStringLiteral("system"), each.system}});
    }
    return list;
}

QString CWebReader::defaultProfile()
{
    return hasBrowser() ? WebProfiles::first() : QString();
}

WebRequest CWebReader::request(const QUrl &address) const
{
    WebRequest request = m_defaults;
    request.address = address;
    return request;
}

WebListener CWebReader::listener()
{
    // From the thread of an engine to that of this object, which outlives the engine.
    return {[this](quint64 number, qint64 received, qint64 total) {
                QMetaObject::invokeMethod(this, [this, number, received, total] {
                    if (CWebTransfer *transfer = m_transfers.value(number)) {
                        transfer->m_received = received;
                        transfer->m_total = total;
                        emit transfer->progressChanged();
                    }
                }, Qt::QueuedConnection);
            },
            [this](quint64 number, const WebAnswer &answer) {
                QMetaObject::invokeMethod(this, [this, number, answer] { finish(number, answer); }, Qt::QueuedConnection);
            }};
}

WebEngine *CWebReader::engineOf(CWeb::Method method)
{
    if (method == CWeb::Method::QtNetwork) {
        if (!m_qt)
            m_qt = std::make_unique<WebQtEngine>(listener());
        return m_qt.get();
    }
#ifdef CHRONO_QUICK_HAS_WEB_BROWSER
    if (!m_browser && WebBrowserLibrary::get())
        m_browser = std::make_unique<WebBrowserEngine>(*WebBrowserLibrary::get(), listener());
#endif
    return m_browser.get();
}

CWeb::Problem CWebReader::problemWith(const WebRequest &request)
{
    const QString scheme = request.address.scheme();
    if (!request.address.isValid() || request.address.host().isEmpty()
        || (scheme != QLatin1String("http") && scheme != QLatin1String("https")))
        return CWeb::Problem::BadAddress;
    if (!isToken(request.verb) || !isOneLine(request.contentType))
        return CWeb::Problem::BadRequest;
    for (const auto &[name, value] : request.headers) {
        if (!isToken(name) || !isOneLine(value))
            return CWeb::Problem::BadRequest;
    }
    if (request.method == CWeb::Method::Browser && !hasBrowser())
        return CWeb::Problem::NotInThisBuild;
    return CWeb::Problem::NoProblem;
}

CWebTransfer *CWebReader::read(const WebRequest &asked)
{
    auto *transfer = new CWebTransfer(this, ++m_last);
    QJSEngine::setObjectOwnership(transfer, QJSEngine::CppOwnership);
    m_transfers.insert(m_last, transfer);
    WebRequest request = asked;
    request.verb = request.verb.toUpper();
    if (const CWeb::Problem problem = problemWith(request); problem != CWeb::Problem::NoProblem) {
        WebAnswer answer;
        answer.problem = problem;
        answer.address = request.address;
        listener().finished(m_last, answer);
    } else {
        engineOf(request.method)->start(m_last, request);
    }
    return transfer;
}

CWebTransfer *CWebReader::read(const QString &address, const QVariantMap &options)
{
    WebRequest request = this->request(QUrl(address.trimmed()));
    for (const auto &[name, value] : options.asKeyValueRange()) {
        if (name == QLatin1String("method"))
            request.method = CWeb::Method(value.toInt());
        else if (name == QLatin1String("profile"))
            request.profile = value.toString();
        else if (name == QLatin1String("verb"))
            request.verb = value.toString().toUtf8();
        else if (name == QLatin1String("body"))
            request.body = value.typeId() == QMetaType::QByteArray ? value.toByteArray() : value.toString().toUtf8();
        else if (name == QLatin1String("contentType"))
            request.contentType = value.toString().toUtf8();
        else if (name == QLatin1String("headers")) {
            for (const auto &[header, words] : value.toMap().asKeyValueRange())
                request.headers.append({header.toUtf8(), words.toString().toUtf8()});
        } else if (name == QLatin1String("file"))
            request.file = value.toString();
        else if (name == QLatin1String("keepsCookies"))
            request.keepsCookies = value.toBool();
        else if (name == QLatin1String("redirectLimit"))
            request.redirectLimit = qMax(0, value.toInt());
        else if (name == QLatin1String("timeLimit"))
            request.timeLimit = qMax(0, value.toInt());
        else if (name == QLatin1String("silenceLimit"))
            request.silenceLimit = qMax(0, value.toInt());
        else if (name == QLatin1String("memoryLimit"))
            request.memoryLimit = qMax(qint64(0), value.toLongLong());
        else
            qWarning("CWebReader.read(): there is no option \"%s\"", qUtf8Printable(name));
    }
    return read(request);
}

void CWebReader::stop(quint64 number)
{
    for (WebEngine *engine : {m_qt.get(), m_browser.get()}) {
        if (engine)
            engine->stop(number);
    }
}

void CWebReader::finish(quint64 number, const WebAnswer &answer)
{
    const QPointer<CWebTransfer> transfer = m_transfers.take(number);
    if (!transfer)
        return;
    transfer->deleteLater();  // after everything that finished() does
    emit transfer->finished(answer);
}

void CWebReader::forgetCookies()
{
    for (WebEngine *engine : {m_qt.get(), m_browser.get()}) {
        if (engine)
            engine->forgetCookies();
    }
}

} // namespace chrono_quick
