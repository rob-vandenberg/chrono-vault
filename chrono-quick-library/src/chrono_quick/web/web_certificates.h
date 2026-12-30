// SPDX-License-Identifier: AGPL-3.0-only
//
// WebCertificates, the certificates of the system that a website is checked against.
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
#include <QString>

// --- Version ------------------------------------------------------------
// web_certificates.h 0.0.12

// --- Version history ----------------------------------------------------
// v0.0.12: Initial release

namespace chrono_quick::WebCertificates {

// The file in which this Linux keeps the certificates it trusts, looked for when the program runs; empty when there is
// none. `root` is the beginning of every path, for the test.
QString fileOfTheSystem(const QString &root = {});
// The same certificates, as Qt finds them, for a system without such a file.
QByteArray ofTheSystemByQt();

// Tests only: one more certificate that is trusted, for the web server of a test. No certificate goes unchecked by it.
void trustAlsoForTests(const QByteArray &pem);
QByteArray trustedForTests();

} // namespace chrono_quick::WebCertificates
