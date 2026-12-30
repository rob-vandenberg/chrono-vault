// SPDX-License-Identifier: AGPL-3.0-only
//
// WebReceiver, where an answer from the web comes in, in memory or in a file.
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

#include <QElapsedTimer>
#include <QSaveFile>

#include <functional>
#include <memory>

// --- Version ------------------------------------------------------------
// web_receiver.h 0.0.12

// --- Version history ----------------------------------------------------
// v0.0.12: Initial release

namespace chrono_quick {

// What an engine tells about a request, by its number, from a thread of its own.
struct WebListener {
    std::function<void(quint64 number, qint64 received, qint64 total)> progress;  // total: -1 when the site doesn't say it
    std::function<void(quint64 number, const WebAnswer &answer)> finished;
};

// Takes the answer of one request in, the same for both methods. Only an answer with a status of 200 to 299 goes into
// the file; another one, such as "not found", stays in memory and touches no file. The file has its name only when it is whole.
class WebReceiver
{
public:
    WebReceiver(quint64 number, const WebRequest &request, const WebListener &listener);

    quint64 number() const { return m_number; }
    const WebRequest &request() const { return m_request; }

    // The first line of an answer came: what came of an earlier one, which sent on to here, is forgotten.
    void begin(int status);
    void addHeader(const QByteArray &name, const QByteArray &value);
    int status() const { return m_answer.status; }
    // False: it can't go on, and why() says why.
    bool take(const char *bytes, qint64 size);
    CWeb::Problem why() const { return m_why; }
    // The engine breaks the request off itself.
    void breakOff(CWeb::Problem why);

    // Something came or went.
    void moved(qint64 received, qint64 total);
    // The silence begins again: this request waits for others to the same site.
    void waits() { m_sinceMove.restart(); }
    // The time is over: the whole of it, or that of the silence.
    bool isTimeOver() const;

    // The end, told to the listener. An earlier problem of this side goes before that of the connection.
    void finish(CWeb::Problem problem, const QUrl &lastAddress);

private:
    bool openTheFile();

    quint64 m_number;
    WebRequest m_request;
    WebListener m_listener;
    WebAnswer m_answer;
    std::unique_ptr<QSaveFile> m_file;
    CWeb::Problem m_why = CWeb::Problem::NoProblem;
    QElapsedTimer m_sinceStart;
    QElapsedTimer m_sinceMove;
    QElapsedTimer m_sinceTold;
    qint64 m_received = 0;    // as it was told last
    qint64 m_toldTotal = -1;
    qint64 m_cameIn = 0;      // as it is
};

// One method. Everything in it runs in a thread of its own; when it goes away it stops what runs, and waits for its thread.
class WebEngine
{
public:
    virtual ~WebEngine() = default;
    virtual void start(quint64 number, const WebRequest &request) = 0;
    virtual void stop(quint64 number) = 0;
    virtual void forgetCookies() = 0;
};

} // namespace chrono_quick
