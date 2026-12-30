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

#pragma once

#include "chrono_quick/web/web_answer.h"

#include <QHash>
#include <QObject>
#include <QPointer>
#include <QVariantList>
#include <QVariantMap>

#include <memory>

// --- Version ------------------------------------------------------------
// c_web_reader.h 0.0.12

// --- Version history ----------------------------------------------------
// v0.0.12: Initial release

namespace chrono_quick {

class CWebReader;
class WebEngine;
struct WebListener;

// One request while it runs. The reader makes it, and it goes away by itself after finished().
class CWebTransfer : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("CWebReader.read() gives it")

    Q_PROPERTY(qint64 received READ received NOTIFY progressChanged)
    // The size of the whole; -1 while the site hasn't said it.
    Q_PROPERTY(qint64 total READ total NOTIFY progressChanged)
    // 0 to 1; -1 while the size isn't known.
    Q_PROPERTY(double progress READ progress NOTIFY progressChanged)

public:
    qint64 received() const { return m_received; }
    qint64 total() const { return m_total; }
    double progress() const { return m_total > 0 ? qMin(1.0, double(m_received) / double(m_total)) : -1; }

    // finished() still comes, with the problem Stopped.
    Q_INVOKABLE void stop();

signals:
    void progressChanged();
    // Always once, also with a problem, and never before read() is through.
    void finished(const chrono_quick::WebAnswer &answer);

private:
    friend class CWebReader;
    CWebTransfer(CWebReader *reader, quint64 number);

    CWebReader *m_reader;
    quint64 m_number;
    qint64 m_received = 0;
    qint64 m_total = -1;
};

// **Reads a page or a file from the web**, in the background: no window waits for it. How it is read is chosen per request:
// with Qt's own network, or as a browser (curl-impersonate, only in a program that has it: docs/web-reader.md). Both are asked,
// and answer, in the same way. A certificate is always checked. A reader that goes away stops what it reads.
class CWebReader : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    // For every request that doesn't say it itself.
    Q_PROPERTY(chrono_quick::CWeb::Method method READ method WRITE setMethod NOTIFY changed)
    Q_PROPERTY(QString profile READ profile WRITE setProfile NOTIFY changed)
    Q_PROPERTY(bool keepsCookies READ keepsCookies WRITE setKeepsCookies NOTIFY changed)
    Q_PROPERTY(int redirectLimit READ redirectLimit WRITE setRedirectLimit NOTIFY changed)
    Q_PROPERTY(int timeLimit READ timeLimit WRITE setTimeLimit NOTIFY changed)
    Q_PROPERTY(int silenceLimit READ silenceLimit WRITE setSilenceLimit NOTIFY changed)
    Q_PROPERTY(qint64 memoryLimit READ memoryLimit WRITE setMemoryLimit NOTIFY changed)

    // Whether this program can read as a browser; the browsers it can be, each with `name`, `text`, `browser`, `version` and
    // `system`; and the one that is used when none is chosen. Without the method Browser there are none.
    Q_PROPERTY(bool hasBrowser READ hasBrowser CONSTANT)
    Q_PROPERTY(QVariantList profiles READ profilesForQml CONSTANT)
    Q_PROPERTY(QString defaultProfile READ defaultProfile CONSTANT)

public:
    struct Profile {
        QString name;     // to give to a request: "chrome152"
        QString text;     // to show: "Chrome 152 (Windows)"
        QString browser;
        QString version;
        QString system;
    };

    explicit CWebReader(QObject *parent = nullptr);
    ~CWebReader() override;

    CWeb::Method method() const { return m_defaults.method; }
    void setMethod(CWeb::Method method) { set(m_defaults.method, method); }
    QString profile() const { return m_defaults.profile; }
    void setProfile(const QString &profile) { set(m_defaults.profile, profile); }
    bool keepsCookies() const { return m_defaults.keepsCookies; }
    void setKeepsCookies(bool keeps) { set(m_defaults.keepsCookies, keeps); }
    int redirectLimit() const { return m_defaults.redirectLimit; }
    void setRedirectLimit(int limit) { set(m_defaults.redirectLimit, qMax(0, limit)); }
    int timeLimit() const { return m_defaults.timeLimit; }
    void setTimeLimit(int milliseconds) { set(m_defaults.timeLimit, qMax(0, milliseconds)); }
    int silenceLimit() const { return m_defaults.silenceLimit; }
    void setSilenceLimit(int milliseconds) { set(m_defaults.silenceLimit, qMax(0, milliseconds)); }
    qint64 memoryLimit() const { return m_defaults.memoryLimit; }
    void setMemoryLimit(qint64 bytes) { set(m_defaults.memoryLimit, qMax(qint64(0), bytes)); }

    static bool hasBrowser();
    static QList<Profile> profiles();
    static QString defaultProfile();

    // A request to that address with what the reader has for all; to change, and to give to read().
    WebRequest request(const QUrl &address) const;
    CWebTransfer *read(const WebRequest &request);
    CWebTransfer *read(const QUrl &address) { return read(request(address)); }

    // For QML: read("https://...") or read("https://...", {method: CWeb.Browser, profile: "...", verb: "POST", body: "...",
    // contentType: "...", headers: {"Accept-Language": "nl"}, file: "/full/path", keepsCookies: ..., redirectLimit: ...,
    // timeLimit: ..., silenceLimit: ..., memoryLimit: ...}).
    Q_INVOKABLE chrono_quick::CWebTransfer *read(const QString &address, const QVariantMap &options = {});

    // Every cookie of this reader, of both methods.
    Q_INVOKABLE void forgetCookies();

signals:
    void changed();

private:
    friend class CWebTransfer;

    template<typename Value>
    void set(Value &kept, const Value &value)
    {
        if (kept == value)
            return;
        kept = value;
        emit changed();
    }
    static QVariantList profilesForQml();
    WebListener listener();
    WebEngine *engineOf(CWeb::Method method);
    static CWeb::Problem problemWith(const WebRequest &request);
    void stop(quint64 number);
    void finish(quint64 number, const WebAnswer &answer);

    WebRequest m_defaults;
    QHash<quint64, QPointer<CWebTransfer>> m_transfers;
    quint64 m_last = 0;
    std::unique_ptr<WebEngine> m_qt;
    std::unique_ptr<WebEngine> m_browser;
};

} // namespace chrono_quick
