// SPDX-License-Identifier: AGPL-3.0-only
//
// WebRequest, what CWebReader is asked to read.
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

#include "chrono_quick/web/c_web.h"

#include <QByteArray>
#include <QList>
#include <QPair>
#include <QString>
#include <QUrl>

// --- Version ------------------------------------------------------------
// web_request.h 0.0.12

// --- Version history ----------------------------------------------------
// v0.0.12: Initial release

namespace chrono_quick {

using WebHeaders = QList<QPair<QByteArray, QByteArray>>;

// One request. What isn't set here is what the reader has for all its requests.
struct WebRequest {
    QUrl address;
    CWeb::Method method = CWeb::Method::QtNetwork;
    QString profile;                   // of the method Browser; empty: CWebReader::defaultProfile()
    QByteArray verb = "GET";
    QByteArray body;
    QByteArray contentType;            // of the body
    WebHeaders headers;                // over the usual ones; one without a value takes the usual one away
    QString file;                      // the full path; empty: the answer stays in memory
    bool keepsCookies = true;
    int redirectLimit = 10;            // 0: a redirect is the answer
    int timeLimit = 0;                 // milliseconds for the whole request; 0: no limit
    int silenceLimit = 30 * 1000;      // milliseconds without anything coming or going; 0: no limit
    qint64 memoryLimit = 32 * 1024 * 1024;  // bytes, opened; 0: no limit
};

} // namespace chrono_quick
