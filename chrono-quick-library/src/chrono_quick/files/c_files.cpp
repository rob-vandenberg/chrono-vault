// SPDX-License-Identifier: AGPL-3.0-only
//
// The Chrono Quick library, shared by every Chrono program.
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
#include "chrono_quick/files/c_files.h"

#include "chrono_quick/files/desktop_places.h"
#include "chrono_quick/program/program_settings.h"

#include <QDir>
#include <QFileInfo>
#include <QRegularExpression>
#include <QSettings>
#include <QStandardPaths>
#include <QStorageInfo>

// --- Version ------------------------------------------------------------
// c_files.cpp 0.0.4

// --- Version history ----------------------------------------------------
// v0.0.4: The places of the desktop's file manager
// v0.0.2: Initial release

namespace chrono_quick {

namespace {

// The drives a person knows: no parts of the system itself.
bool isForPeople(const QStorageInfo& drive)
{
    if (!drive.isValid() || !drive.isReady())
        return false;
#ifdef Q_OS_WIN
    return true;
#else
    const QString root = drive.rootPath();
    return root == QLatin1String("/") || root.startsWith(QLatin1String("/media/")) || root.startsWith(QLatin1String("/run/media/"))
           || root.startsWith(QLatin1String("/mnt/")) || root.startsWith(QLatin1String("/Volumes/"));
#endif
}

} // namespace

CFiles::CFiles(QObject* parent) : QObject(parent) {}

QVariantList CFiles::places()
{
    QVariantList places;
    QStringList known;
    const auto add = [&](const QString& name, const QString& path, const QString& icon) {
        const QString clean = QDir::cleanPath(path);
        if (path.isEmpty() || known.contains(clean) || !QFileInfo(clean).isDir())
            return;
        known.append(clean);
        places.append(QVariantMap{{QStringLiteral("name"), name}, {QStringLiteral("path"), clean}, {QStringLiteral("icon"), icon}});
    };
    // The places the user sees in the file manager, by the same names; without them the usual folders.
    const QList<DesktopPlace> theirs = desktopPlaces();
    for (const DesktopPlace& place : theirs) {
        known.append(place.path);
        const bool isComputer = place.path == QLatin1String("/");
        places.append(QVariantMap{{QStringLiteral("name"), isComputer ? tr("Computer") : place.path == QDir::homePath() ? tr("Home") : place.name},
                                  {QStringLiteral("path"), place.path}, {QStringLiteral("icon"), isComputer ? QStringLiteral("drive") : QStringLiteral("folder")}});
    }
    if (theirs.isEmpty())
        add(tr("Home"), QDir::homePath(), QStringLiteral("folder"));
    for (const auto place : {QStandardPaths::DesktopLocation, QStandardPaths::DocumentsLocation, QStandardPaths::DownloadLocation,
                             QStandardPaths::MusicLocation, QStandardPaths::PicturesLocation, QStandardPaths::MoviesLocation}) {
        if (!theirs.isEmpty())
            break;
        const QString path = QStandardPaths::writableLocation(place);
        add(QFileInfo(path).fileName(), path, QStringLiteral("folder"));
    }
    for (const QStorageInfo& drive : QStorageInfo::mountedVolumes()) {
        if (!isForPeople(drive))
            continue;
        const QString root = drive.rootPath();
        const QString folder = QFileInfo(root).fileName();
        add(root == QLatin1String("/") ? tr("Computer") : !drive.name().isEmpty() ? drive.name() : folder.isEmpty() ? QDir::toNativeSeparators(root) : folder,
            root, QStringLiteral("drive"));
    }
    return places;
}

QString CFiles::documents()
{
    const QString folder = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    return QFileInfo(folder).isDir() ? folder : QDir::homePath();
}

QString CFiles::home()
{
    return QDir::homePath();
}

QString CFiles::above(const QString& path)
{
    return QFileInfo(QDir::cleanPath(path)).absolutePath();
}

QString CFiles::nameOf(const QString& path)
{
    return QFileInfo(path).fileName();
}

bool CFiles::isFolder(const QString& path)
{
    return !path.isEmpty() && QFileInfo(path).isDir();
}

bool CFiles::exists(const QString& path)
{
    const QFileInfo file(path);
    return !path.isEmpty() && (file.exists() || file.isSymLink());
}

QString CFiles::resolved(const QString& typed, const QString& folder)
{
    QString path = QDir::fromNativeSeparators(typed.trimmed());
    if (path == QLatin1String("~") || path.startsWith(QLatin1String("~/")))
        path = QDir::homePath() + path.mid(1);
    return path.isEmpty() ? QString() : QDir::cleanPath(QDir(folder).absoluteFilePath(path));
}

QString CFiles::shown(const QString& path)
{
    return QDir::toNativeSeparators(path);
}

QString CFiles::path(const QUrl& url)
{
    return url.isLocalFile() ? url.toLocalFile() : QString();
}

QUrl CFiles::url(const QString& path)
{
    return QUrl::fromLocalFile(path);
}

bool CFiles::isGoodName(const QString& name)
{
    static const QRegularExpression forbidden(QStringLiteral(R"([/\\:*?"<>|\x00-\x1f])"));
    static const QRegularExpression reserved(QStringLiteral(R"(^(con|prn|aux|nul|com[1-9]|lpt[1-9])(\..*)?$)"), QRegularExpression::CaseInsensitiveOption);
    const QString clean = name.trimmed();
    return !clean.isEmpty() && clean != QLatin1String(".") && clean != QLatin1String("..") && !clean.contains(forbidden)
           && !clean.contains(reserved) && !clean.endsWith(QLatin1Char('.'));
}

QString CFiles::makeFolder(const QString& folder, const QString& name)
{
    const QDir in(folder);
    if (in.exists(name.trimmed()))
        return tr("There is already a file or folder \"%1\".").arg(name.trimmed());
    return in.mkdir(name.trimmed()) ? QString() : tr("The folder can't be made here.");
}

QStringList CFiles::patternsOf(const QString& filter)
{
    const qsizetype from = filter.lastIndexOf(QLatin1Char('('));
    const qsizetype to = filter.lastIndexOf(QLatin1Char(')'));
    if (from < 0 || to < from)
        return {};
    const QStringList patterns = filter.mid(from + 1, to - from - 1).split(QLatin1Char(' '), Qt::SkipEmptyParts);
    return patterns.contains(QStringLiteral("*")) ? QStringList() : patterns;
}

QString CFiles::lastFolder(const QString& key)
{
    const QString folder = kept(key, {}).toString();
    return isFolder(folder) ? folder : documents();
}

void CFiles::keepFolder(const QString& key, const QString& folder)
{
    keep(key, folder);
}

QVariant CFiles::kept(const QString& key, const QVariant& otherwise)
{
    const QSettings* settings = programSettings();
    return settings != nullptr && !key.isEmpty() ? settings->value(key, otherwise) : otherwise;
}

void CFiles::keep(const QString& key, const QVariant& value)
{
    if (QSettings* settings = programSettings(); settings != nullptr && !key.isEmpty())
        settings->setValue(key, value);
}

} // namespace chrono_quick
