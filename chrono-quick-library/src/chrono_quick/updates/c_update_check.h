// SPDX-License-Identifier: AGPL-3.0-only
//
// CUpdateCheck, what the update of every Chrono program reads in GitHub's answer.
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
#include <QDateTime>
#include <QList>
#include <QString>

#include <optional>

// --- Version ------------------------------------------------------------
// c_update_check.h 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Taken over from the library made with Qt Widgets


namespace chrono_quick {

// The parts of the update that need neither the network nor a window (cpp-application-requirements.md, section 11): how
// often it looks, versions, GitHub's list of releases, and which release is offered.
namespace CUpdateCheck {

// The choice of Preferences > General > Check for updates (section 11.1).
enum class HowOften { Daily, Weekly, Monthly, Quarterly, Never };

// As written in the settings file: daily, weekly, monthly, quarterly, never.
QString nameOf(HowOften how);
HowOften howOftenFromName(const QString &name, HowOften fallback = HowOften::Daily);

// Whether an automatic check is due, since GitHub last answered one.
bool isDue(HowOften how, const QDateTime &lastAnswered, const QDateTime &now);

using Version = QList<int>;

// "1.2.3" or "v1.2.3"; nothing else.
std::optional<Version> parseVersion(const QString &text);
QString versionText(const Version &version);

// How this copy was installed.
enum class InstallKind { None, Deb, Rpm, Setup };

// The end of the package's file name for that kind: "-amd64.deb", "-x86_64.rpm", "-x64-setup.exe".
QString packageEnding(InstallKind kind);

struct ReleaseFile {
    QString name;
    QString address;  // where it is downloaded from
    QString sha256;   // GitHub's fingerprint, 64 lower-case hexadecimal characters
    qint64 size = 0;
};

struct Release {
    Version version;
    QString page;  // the release's page on GitHub
    QList<ReleaseFile> files;
};

inline constexpr qint64 largestPackageBytes = 1024LL * 1024 * 1024;

// GitHub's list of releases: drafts, pre-releases and tags that are no version are left out, and so is every file
// that cannot be checked or saved safely.
QList<Release> parseReleases(const QByteArray &json);

struct Offer {
    Release release;
    ReleaseFile file;
};

// The newest release above the running and the skipped version that carries a package of this kind.
std::optional<Offer> newestUpdate(const QList<Release> &releases, InstallKind kind, const Version &running,
                                  const Version &skipped);

} // namespace CUpdateCheck

} // namespace chrono_quick
