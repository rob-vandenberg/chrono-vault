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

#include "chrono_quick/web/web_certificates.h"

#include <QFileInfo>
#include <QMutex>
#include <QSslCertificate>
#include <QSslConfiguration>

// --- Version ------------------------------------------------------------
// web_certificates.cpp 0.0.12

// --- Version history ----------------------------------------------------
// v0.0.12: Initial release

namespace chrono_quick::WebCertificates {

namespace {
QMutex s_mutex;
QByteArray s_forTests;
}

QString fileOfTheSystem(const QString &root)
{
    for (const char *path : {"/etc/ssl/certs/ca-certificates.crt",                 // Debian, Ubuntu, Arch, Gentoo, NixOS
                             "/etc/pki/ca-trust/extracted/pem/tls-ca-bundle.pem",  // Fedora, Red Hat and theirs
                             "/etc/pki/tls/certs/ca-bundle.crt",                   // older ones of these
                             "/etc/ssl/ca-bundle.pem",                             // openSUSE
                             "/var/lib/ca-certificates/ca-bundle.pem",             // openSUSE
                             "/etc/pki/tls/cacert.pem",
                             "/etc/ssl/cert.pem"}) {                               // Alpine and others
        const QFileInfo file(root + QLatin1String(path));
        if (file.isFile() && file.isReadable() && file.size() > 0)
            return file.filePath();
    }
    return {};
}

QByteArray ofTheSystemByQt()
{
    QByteArray all;
    for (const QSslCertificate &each : QSslConfiguration::systemCaCertificates())
        all += each.toPem();
    return all;
}

void trustAlsoForTests(const QByteArray &pem)
{
    const QMutexLocker locker(&s_mutex);
    s_forTests = pem;
}

QByteArray trustedForTests()
{
    const QMutexLocker locker(&s_mutex);
    return s_forTests;
}

} // namespace chrono_quick::WebCertificates
