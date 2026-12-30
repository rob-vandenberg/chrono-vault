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
#pragma once

#include <QAbstractListModel>
#include <QFileInfo>
#include <QFileSystemWatcher>
#include <QFutureWatcher>
#include <QTimer>
#include <QtQml/qqmlregistration.h>

// --- Version ------------------------------------------------------------
// c_folder_model.h 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

namespace chrono_quick {

// What is in a folder, for the file windows: folders first, sorted by name, size, kind or time. It is read beside the thread that draws
// the windows, and again when something in the folder changes.
class CFolderModel : public QAbstractListModel
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(QString folder READ folder WRITE setFolder NOTIFY folderChanged)
    // Patterns such as "*.json"; none shows every file.
    Q_PROPERTY(QStringList patterns READ patterns WRITE setPatterns NOTIFY patternsChanged)
    Q_PROPERTY(bool showsHidden READ showsHidden WRITE setShowsHidden NOTIFY showsHiddenChanged)
    Q_PROPERTY(bool showsFiles READ showsFiles WRITE setShowsFiles NOTIFY showsFilesChanged)
    // "name", "size", "kind" or "modified".
    Q_PROPERTY(QString sortedBy READ sortedBy WRITE setSortedBy NOTIFY sortingChanged)
    Q_PROPERTY(bool isDescending READ isDescending WRITE setDescending NOTIFY sortingChanged)
    // Whether it lists the folder again after a change in it. Windows keeps a watched folder from being moved or renamed, so a window
    // that is closed doesn't watch.
    Q_PROPERTY(bool isWatching READ isWatching WRITE setWatching NOTIFY isWatchingChanged)
    Q_PROPERTY(int count READ count NOTIFY listed)
    Q_PROPERTY(bool isReading READ isReading NOTIFY isReadingChanged)
    // Whether the folder can't be read.
    Q_PROPERTY(bool isRefused READ isRefused NOTIFY listed)

public:
    enum Role { Name = Qt::UserRole + 1, Path, IsFolder, IconName, Size, Kind, Modified };

    explicit CFolderModel(QObject* parent = nullptr);
    ~CFolderModel() override;

    int rowCount(const QModelIndex& parent = {}) const override;
    QVariant data(const QModelIndex& index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    QString folder() const { return m_folder; }
    void setFolder(const QString& folder);
    QStringList patterns() const { return m_patterns; }
    void setPatterns(const QStringList& patterns);
    bool showsHidden() const { return m_showsHidden; }
    void setShowsHidden(bool shows);
    bool showsFiles() const { return m_showsFiles; }
    void setShowsFiles(bool shows);
    QString sortedBy() const { return m_sortedBy; }
    void setSortedBy(const QString& column);
    bool isWatching() const { return m_isWatching; }
    void setWatching(bool watches);
    bool isDescending() const { return m_isDescending; }
    void setDescending(bool descending);
    int count() const { return static_cast<int>(m_entries.size()); }
    bool isReading() const { return m_reading.isRunning(); }
    bool isRefused() const { return m_isRefused; }

    Q_INVOKABLE QString nameAt(int row) const;
    Q_INVOKABLE QString pathAt(int row) const;
    Q_INVOKABLE bool isFolderAt(int row) const;
    Q_INVOKABLE int rowOf(const QString& name) const;
    Q_INVOKABLE void readAgain();

signals:
    void folderChanged();
    void patternsChanged();
    void showsHiddenChanged();
    void showsFilesChanged();
    void sortingChanged();
    void isWatchingChanged();
    void isReadingChanged();
    void listed();

private:
    void sort(QFileInfoList& entries) const;
    void sortAgain();

    QString m_folder;
    QStringList m_patterns;
    bool m_showsHidden = false;
    bool m_showsFiles = true;
    QString m_sortedBy = QStringLiteral("name");
    bool m_isDescending = false;
    bool m_isRefused = false;
    bool m_isWatching = true;
    // Whether the folder changed since the listing that runs was started.
    bool m_isOutdated = false;
    QFileInfoList m_entries;
    QFileSystemWatcher m_watcher;
    struct Listing
    {
        QFileInfoList entries;
        bool isRefused = false;
    };
    QFutureWatcher<Listing> m_reading;
    QTimer m_soon;
    QTimer m_slow;
};

} // namespace chrono_quick
