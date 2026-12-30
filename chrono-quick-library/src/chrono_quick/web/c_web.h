// SPDX-License-Identifier: AGPL-3.0-only
//
// CWeb, the words of CWebReader: how a request is made, and what can go wrong.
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

#include <QObject>
#include <QtQml/qqmlregistration.h>

// --- Version ------------------------------------------------------------
// c_web.h 0.0.12

// --- Version history ----------------------------------------------------
// v0.0.12: Initial release

namespace chrono_quick::CWeb {

Q_NAMESPACE
QML_ELEMENT

enum class Method {
    QtNetwork,  // Qt's own network, as every program with Qt
    Browser,    // as a browser, with everything that browser says and does on the connection
};
Q_ENUM_NS(Method)

// Why there is no answer. A status such as 403 or 500 is an answer, and no problem.
enum class Problem {
    NoProblem,
    BadAddress,          // not a web address, or the site sent on to something that isn't one
    BadRequest,          // a method or a header that can't be sent
    NameNotFound,        // nobody knows the site's name, or there is no network
    NoConnection,        // the site can't be reached, or no secure connection could be made
    CertificateRefused,  // the site can't prove who it is
    TimeOver,
    BrokenOff,           // the connection ended before the answer was complete
    TooManyRedirects,
    TooLarge,            // larger than the program allows in memory
    FileNotWritten,
    Stopped,
    UnknownProfile,      // a browser that this build doesn't have
    NotInThisBuild,      // the method Browser in a program without it
};
Q_ENUM_NS(Problem)

} // namespace chrono_quick::CWeb
