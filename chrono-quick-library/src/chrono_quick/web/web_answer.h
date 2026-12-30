// SPDX-License-Identifier: AGPL-3.0-only
//
// WebAnswer, what a website answered to CWebReader.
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

#include "chrono_quick/web/web_request.h"

#include <QStringList>

// --- Version ------------------------------------------------------------
// web_answer.h 0.0.12

// --- Version history ----------------------------------------------------
// v0.0.12: Initial release

namespace chrono_quick {

class WebAnswer
{
    Q_GADGET
    QML_VALUE_TYPE(webAnswer)

    Q_PROPERTY(chrono_quick::CWeb::Problem problem MEMBER problem CONSTANT)
    Q_PROPERTY(QString problemText READ problemText CONSTANT)
    Q_PROPERTY(int status MEMBER status CONSTANT)
    Q_PROPERTY(QUrl address MEMBER address CONSTANT)
    Q_PROPERTY(QStringList headers READ headerLines CONSTANT)
    Q_PROPERTY(QByteArray bytes MEMBER bytes CONSTANT)
    Q_PROPERTY(QString text READ text CONSTANT)
    Q_PROPERTY(QString file MEMBER file CONSTANT)

public:
    CWeb::Problem problem = CWeb::Problem::NoProblem;
    int status = 0;      // of the last answer; 0 when there was none
    QUrl address;        // the last one, after every redirect
    WebHeaders headers;  // of the last answer
    QByteArray bytes;    // empty when the answer went into the file
    QString file;        // the file that was written; empty when there is none

    // A sentence for the user, in the language in use when it is read; empty when there is no problem.
    QString problemText() const;
    static QString problemText(CWeb::Problem problem);
    // The bytes as text, in the encoding that they say they have.
    QString text() const;
    // The value of a header, whatever its letter case; of more than one of that name the values with ", " between them.
    Q_INVOKABLE QString header(const QString &name) const;
    // Each value of its own, for a header such as Set-Cookie.
    Q_INVOKABLE QStringList headerValues(const QString &name) const;
    QStringList headerLines() const;
};

} // namespace chrono_quick
