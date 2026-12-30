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
#include "chrono_quick/files/desktop_places.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSet>
#include <QStandardPaths>
#include <QUrl>
#include <QXmlStreamReader>

// --- Version ------------------------------------------------------------
// desktop_places.cpp 0.0.4

// --- Version history ----------------------------------------------------
// v0.0.4: Initial release

namespace chrono_quick {

namespace {

// A larger file is damaged, or no such list.
constexpr qint64 largestFile = 1024 * 1024;
// Past this many nobody finds anything beside a list of files.
constexpr int mostPlaces = 60;

} // namespace

QList<DesktopPlace> desktopPlaces()
{
#ifdef Q_OS_LINUX
    const QString data = QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation);
    return data.isEmpty() ? QList<DesktopPlace>() : desktopPlacesIn(data + QStringLiteral("/user-places.xbel"));
#else
    return {};
#endif
}

QList<DesktopPlace> desktopPlacesIn(const QString& file)
{
    QList<DesktopPlace> places;
    QFile list(file);
    if (!list.exists() || list.size() > largestFile || !list.open(QIODevice::ReadOnly | QIODevice::Text))
        return places;
    QSet<QString> known;
    QXmlStreamReader reading(&list);
    while (!reading.atEnd() && places.size() < mostPlaces) {
        if (reading.readNext() != QXmlStreamReader::StartElement || reading.name() != QLatin1String("bookmark"))
            continue;
        const QUrl where(reading.attributes().value(QLatin1String("href")).toString());
        QString title;
        bool isHidden = false;
        // Its name and whether it is hidden stand inside it.
        for (int depth = 1; depth > 0 && !reading.atEnd();) {
            const auto token = reading.readNext();
            if (token == QXmlStreamReader::EndElement) {
                --depth;
            } else if (token == QXmlStreamReader::StartElement) {
                if (reading.name() == QLatin1String("title") && depth == 1)
                    title = reading.readElementText(QXmlStreamReader::SkipChildElements).trimmed();
                else if (reading.name() == QLatin1String("IsHidden"))
                    isHidden = reading.readElementText(QXmlStreamReader::SkipChildElements).compare(QLatin1String("true"), Qt::CaseInsensitive) == 0;
                else
                    ++depth;
            }
        }
        if (isHidden || !where.isLocalFile() || reading.hasError())
            continue;
        const QString path = QDir::cleanPath(where.toLocalFile());
        if (path.isEmpty() || known.contains(path))
            continue;
        known.insert(path);
        places.append({title.isEmpty() ? QFileInfo(path).fileName() : title, path});
    }
    return places;
}

} // namespace chrono_quick
