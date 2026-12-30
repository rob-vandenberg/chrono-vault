// SPDX-License-Identifier: AGPL-3.0-only
//
// WebProfiles, the browsers that the method Browser can be.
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

#include <QList>
#include <QString>

// --- Version ------------------------------------------------------------
// web_profiles.h 0.0.12

// --- Version history ----------------------------------------------------
// v0.0.12: Initial release

namespace chrono_quick {

// One browser of the fetched version of curl-impersonate.
struct WebProfile {
    QString name;     // to give to a request: "chrome152"
    QString browser;  // "Chrome"
    QString version;  // "152"
    QString system;   // "Windows"

    // To show: "Chrome 152 (Windows)".
    QString text() const { return QStringLiteral("%1 %2 (%3)").arg(browser, version, system); }
};

namespace WebProfiles {

// Every browser of the version that is fetched, the newest of each first. A newer version of curl-impersonate has others:
// docs/web-reader.md says what to change.
const QList<WebProfile> &all();
// The newest Chrome for Windows.
QString first();

} // namespace WebProfiles

} // namespace chrono_quick
