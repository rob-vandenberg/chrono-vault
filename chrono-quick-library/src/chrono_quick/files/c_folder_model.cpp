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
#include "chrono_quick/files/c_folder_model.h"

#include "chrono_quick/regional_formats/c_formats.h"

#include <QCollator>
#include <QDir>
#include <QLocale>
#include <QMimeDatabase>
#include <QtConcurrentRun>

#include <algorithm>
#include <filesystem>
#include <system_error>

// --- Version ------------------------------------------------------------
// c_folder_model.cpp 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

namespace chrono_quick {

namespace {

// The kind of a file in words, by its name only: reading every file would make a slow drive slower.
QString kindOf(const QFileInfo& file)
{
    static const QMimeDatabase kinds;
    return kinds.mimeTypeForFile(file, QMimeDatabase::MatchExtension).comment();
}

} // namespace

CFolderModel::CFolderModel(QObject* parent) : QAbstractListModel(parent)
{
    m_soon.setSingleShot(true);
    m_soon.setInterval(0);
    connect(&m_soon, &QTimer::timeout, this, &CFolderModel::readAgain);
    // A listing that runs is finished first: files that keep coming would otherwise start it anew each time, and it would never be shown.
    connect(&m_watcher, &QFileSystemWatcher::directoryChanged, this, [this] {
        if (m_reading.isRunning())
            m_isOutdated = true;
        else
            m_soon.start();
    });
    // The rows of the folder before stay for a moment, so a quick one doesn't blink; a slow one shows no rows that aren't its own.
    m_slow.setSingleShot(true);
    m_slow.setInterval(150);
    connect(&m_slow, &QTimer::timeout, this, [this] {
        beginResetModel();
        m_entries.clear();
        endResetModel();
    });
    connect(&m_reading, &QFutureWatcher<Listing>::finished, this, [this] {
        m_slow.stop();
        Listing listing = m_reading.result();
        sort(listing.entries);
        beginResetModel();
        m_entries = listing.entries;
        m_isRefused = listing.isRefused;
        endResetModel();
        emit isReadingChanged();
        emit listed();
        if (m_isOutdated)
            m_soon.start();
    });
}

CFolderModel::~CFolderModel()
{
    m_reading.disconnect(this);
}

int CFolderModel::rowCount(const QModelIndex& parent) const
{
    return parent.isValid() ? 0 : count();
}

QHash<int, QByteArray> CFolderModel::roleNames() const
{
    return {{Name, "name"}, {Path, "path"}, {IsFolder, "isFolder"}, {IconName, "iconName"}, {Size, "size"}, {Kind, "kind"}, {Modified, "modified"}};
}

QVariant CFolderModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid() || index.row() >= count())
        return {};
    const QFileInfo& entry = m_entries.at(index.row());
    switch (role) {
    case Qt::DisplayRole:
    case Name: return entry.fileName();
    case Path: return entry.absoluteFilePath();
    case IsFolder: return entry.isDir();
    case IconName: return entry.isDir() ? QStringLiteral("folder") : QStringLiteral("file");
    case Size: return entry.isDir() ? QString() : QLocale(CRegionalFormats::programLanguage()).formattedDataSize(entry.size(), 1, QLocale::DataSizeTraditionalFormat);
    case Kind: {
        if (entry.isDir())
            return tr("Folder");
        return kindOf(entry);
    }
    case Modified: {
        const QDateTime when = entry.lastModified();
        return CFormats::instance()->date(when) + QLatin1Char(' ') + CFormats::instance()->time(when);
    }
    default: return {};
    }
}

void CFolderModel::setFolder(const QString& folder)
{
    const QString clean = QDir::cleanPath(QDir(folder).absolutePath());
    if (clean == m_folder)
        return;
    if (!m_watcher.directories().isEmpty())
        m_watcher.removePaths(m_watcher.directories());
    m_folder = clean;
    if (m_isWatching)
        m_watcher.addPath(clean);
    emit folderChanged();
    m_slow.start();
    readAgain();
}

void CFolderModel::setWatching(bool watches)
{
    if (watches == m_isWatching)
        return;
    m_isWatching = watches;
    if (watches && !m_folder.isEmpty()) {
        m_watcher.addPath(m_folder);
    } else if (!m_watcher.directories().isEmpty()) {
        m_watcher.removePaths(m_watcher.directories());
        m_soon.stop();
    }
    emit isWatchingChanged();
}

void CFolderModel::setPatterns(const QStringList& patterns)
{
    if (patterns == m_patterns)
        return;
    m_patterns = patterns;
    emit patternsChanged();
    m_soon.start();
}

void CFolderModel::setShowsHidden(bool shows)
{
    if (shows == m_showsHidden)
        return;
    m_showsHidden = shows;
    emit showsHiddenChanged();
    m_soon.start();
}

void CFolderModel::setShowsFiles(bool shows)
{
    if (shows == m_showsFiles)
        return;
    m_showsFiles = shows;
    emit showsFilesChanged();
    m_soon.start();
}

void CFolderModel::setSortedBy(const QString& column)
{
    if (column == m_sortedBy)
        return;
    m_sortedBy = column;
    emit sortingChanged();
    sortAgain();
}

void CFolderModel::setDescending(bool descending)
{
    if (descending == m_isDescending)
        return;
    m_isDescending = descending;
    emit sortingChanged();
    sortAgain();
}

void CFolderModel::sortAgain()
{
    emit layoutAboutToBeChanged();
    sort(m_entries);
    emit layoutChanged();
    emit listed();
}

void CFolderModel::sort(QFileInfoList& entries) const
{
    QCollator names(CRegionalFormats::programLanguage());
    names.setNumericMode(true);
    names.setCaseSensitivity(Qt::CaseInsensitive);
    // Asked once for each file: sorting compares them many times.
    QHash<QString, QString> kinds;
    if (m_sortedBy == QLatin1String("kind")) {
        for (const QFileInfo& each : std::as_const(entries)) {
            if (!each.isDir())
                kinds.insert(each.fileName(), kindOf(each));
        }
    }
    std::stable_sort(entries.begin(), entries.end(), [&](const QFileInfo& a, const QFileInfo& b) {
        if (a.isDir() != b.isDir())
            return a.isDir();
        int order = 0;
        if (m_sortedBy == QLatin1String("size") && !a.isDir())
            order = a.size() < b.size() ? -1 : a.size() > b.size() ? 1 : 0;
        else if (m_sortedBy == QLatin1String("kind"))
            order = names.compare(kinds.value(a.fileName()), kinds.value(b.fileName()));
        else if (m_sortedBy == QLatin1String("modified"))
            order = a.lastModified() < b.lastModified() ? -1 : a.lastModified() > b.lastModified() ? 1 : 0;
        if (order == 0)
            order = names.compare(a.fileName(), b.fileName());
        return m_isDescending ? order > 0 : order < 0;
    });
}

void CFolderModel::readAgain()
{
    if (m_folder.isEmpty())
        return;
    QDir::Filters filters = QDir::Dirs | QDir::AllDirs | QDir::NoDotAndDotDot | QDir::Drives;
    if (m_showsFiles)
        filters |= QDir::Files | QDir::System;
    if (m_showsHidden)
        filters |= QDir::Hidden;
    m_isOutdated = false;
    m_reading.setFuture(QtConcurrent::run([folder = m_folder, patterns = m_patterns, filters] {
        QFileInfoList entries = QDir(folder).entryInfoList(patterns, filters, QDir::NoSort);
        // Asked here, once: the size and the time are ready when the rows are drawn.
        for (QFileInfo& each : entries)
            each.stat();
        // By opening it: the permissions alone say nothing on Windows.
        std::error_code problem;
        const std::filesystem::directory_iterator opened(QFileInfo(folder).filesystemAbsoluteFilePath(), problem);
        return Listing{entries, bool(problem)};
    }));
    emit isReadingChanged();
}

QString CFolderModel::nameAt(int row) const
{
    return row >= 0 && row < count() ? m_entries.at(row).fileName() : QString();
}

QString CFolderModel::pathAt(int row) const
{
    return row >= 0 && row < count() ? m_entries.at(row).absoluteFilePath() : QString();
}

bool CFolderModel::isFolderAt(int row) const
{
    return row >= 0 && row < count() && m_entries.at(row).isDir();
}

int CFolderModel::rowOf(const QString& name) const
{
    for (int row = 0; row < count(); ++row) {
        if (m_entries.at(row).fileName() == name)
            return row;
    }
    return -1;
}

} // namespace chrono_quick
