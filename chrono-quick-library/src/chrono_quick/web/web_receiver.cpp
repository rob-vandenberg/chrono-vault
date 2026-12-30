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

#include "chrono_quick/web/web_receiver.h"

// --- Version ------------------------------------------------------------
// web_receiver.cpp 0.0.12

// --- Version history ----------------------------------------------------
// v0.0.12: Initial release

namespace chrono_quick {

namespace {
constexpr int kBetweenTwoTimesProgress = 50;  // milliseconds
}

WebReceiver::WebReceiver(quint64 number, const WebRequest &request, const WebListener &listener)
    : m_number(number)
    , m_request(request)
    , m_listener(listener)
{
    m_answer.address = request.address;
    m_sinceStart.start();
    m_sinceMove.start();
}

void WebReceiver::begin(int status)
{
    m_answer.status = status;
    m_answer.headers.clear();
    m_answer.bytes.clear();
    m_file.reset();
}

void WebReceiver::addHeader(const QByteArray &name, const QByteArray &value)
{
    m_answer.headers.append({name, value});
}

bool WebReceiver::openTheFile()
{
    if (m_file)
        return true;
    m_file = std::make_unique<QSaveFile>(m_request.file);
    if (m_file->open(QIODevice::WriteOnly))
        return true;
    breakOff(CWeb::Problem::FileNotWritten);
    return false;
}

bool WebReceiver::take(const char *bytes, qint64 size)
{
    if (m_why != CWeb::Problem::NoProblem)
        return false;
    const bool goesIntoFile = !m_request.file.isEmpty() && m_answer.status >= 200 && m_answer.status < 300;
    if (goesIntoFile) {
        if (!openTheFile())
            return false;
        if (m_file->write(bytes, size) == size)
            return true;
        breakOff(CWeb::Problem::FileNotWritten);
        return false;
    }
    if (m_request.memoryLimit > 0 && m_answer.bytes.size() + size > m_request.memoryLimit) {
        breakOff(CWeb::Problem::TooLarge);
        return false;
    }
    m_answer.bytes.append(bytes, qsizetype(size));
    return true;
}

void WebReceiver::breakOff(CWeb::Problem why)
{
    if (m_why == CWeb::Problem::NoProblem)
        m_why = why;
}

void WebReceiver::moved(qint64 received, qint64 total)
{
    m_sinceMove.restart();
    m_cameIn = received;
    if (received == m_received || (m_sinceTold.isValid() && m_sinceTold.elapsed() < kBetweenTwoTimesProgress && received != total))
        return;
    m_received = received;
    m_toldTotal = total;
    m_sinceTold.start();
    m_listener.progress(m_number, received, total);
}

bool WebReceiver::isTimeOver() const
{
    return (m_request.timeLimit > 0 && m_sinceStart.hasExpired(m_request.timeLimit))
           || (m_request.silenceLimit > 0 && m_sinceMove.hasExpired(m_request.silenceLimit));
}

void WebReceiver::finish(CWeb::Problem problem, const QUrl &lastAddress)
{
    if (lastAddress.isValid())
        m_answer.address = lastAddress;
    m_answer.problem = m_why != CWeb::Problem::NoProblem ? m_why : problem;
    if (m_answer.problem == CWeb::Problem::NoProblem && !m_request.file.isEmpty() && m_answer.status >= 200 && m_answer.status < 300) {
        // An empty answer is an empty file.
        if (openTheFile() && m_file->commit())
            m_answer.file = m_request.file;
        else
            m_answer.problem = CWeb::Problem::FileNotWritten;
    }
    m_file.reset();  // what is not whole is thrown away
    if (m_answer.problem != CWeb::Problem::NoProblem)
        m_answer.bytes.clear();
    else if (m_cameIn > 0 && (m_received != m_cameIn || m_toldTotal != m_cameIn))
        m_listener.progress(m_number, m_cameIn, m_cameIn);  // now the size is known in any case
    m_listener.finished(m_number, m_answer);
}

} // namespace chrono_quick
