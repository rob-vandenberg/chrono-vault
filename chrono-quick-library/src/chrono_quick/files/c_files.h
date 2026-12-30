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

#include <QObject>
#include <QUrl>
#include <QVariantList>
#include <QtQml/qqmlregistration.h>

// --- Version ------------------------------------------------------------
// c_files.h 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

namespace chrono_quick {

// What the file windows ask of the computer.
class CFiles : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

public:
    explicit CFiles(QObject* parent = nullptr);

    // The places at the left of a file window: {name, path, icon}; the home folder, the folders of the user, and the drives.
    Q_INVOKABLE static QVariantList places();
    // The folder of the documents of the user.
    Q_INVOKABLE static QString documents();
    Q_INVOKABLE static QString home();
    // The folder that `path` stands in; `path` itself when it has none above it.
    Q_INVOKABLE static QString above(const QString& path);
    Q_INVOKABLE static QString nameOf(const QString& path);
    Q_INVOKABLE static bool isFolder(const QString& path);
    Q_INVOKABLE static bool exists(const QString& path);
    // `typed` as a full path: from `folder`, and with "~" for the home folder.
    Q_INVOKABLE static QString resolved(const QString& typed, const QString& folder);
    // As the system writes it.
    Q_INVOKABLE static QString shown(const QString& path);
    Q_INVOKABLE static QString path(const QUrl& url);
    Q_INVOKABLE static QUrl url(const QString& path);
    // Whether a file or folder can have this name on every system.
    Q_INVOKABLE static bool isGoodName(const QString& name);
    // "" when it is made, else the reason.
    Q_INVOKABLE static QString makeFolder(const QString& folder, const QString& name);
    // "Images (*.png *.jpg)" gives *.png and *.jpg; all files gives none.
    Q_INVOKABLE static QStringList patternsOf(const QString& filter);
    // The folder used last under `key`, when it is still there, else that of the documents.
    Q_INVOKABLE static QString lastFolder(const QString& key);
    Q_INVOKABLE static void keepFolder(const QString& key, const QString& folder);
    // A choice of the user under `key`.
    Q_INVOKABLE static QVariant kept(const QString& key, const QVariant& otherwise);
    Q_INVOKABLE static void keep(const QString& key, const QVariant& value);
};

} // namespace chrono_quick
