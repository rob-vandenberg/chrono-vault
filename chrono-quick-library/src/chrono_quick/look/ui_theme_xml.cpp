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


#include "chrono_quick/look/ui_theme_xml.h"

#include "chrono_quick/look/ui_theme_file.h"

#include <QXmlStreamReader>

// --- Version ------------------------------------------------------------
// ui_theme_xml.cpp 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Taken over from the library made with Qt Widgets

namespace chrono_quick {

namespace {

// The entries of the <ui-theme> element the reader stands at.
QList<UiThemeEntry> entriesOf(QXmlStreamReader& reader)
{
    QList<UiThemeEntry> entries;
    const int line = static_cast<int>(reader.lineNumber());
    for (const QXmlStreamAttribute& attribute : reader.attributes())
        entries.append({line, attribute.name().toString(), attribute.value().toString()});
    while (reader.readNextStartElement()) {
        // A <follow> names a base colour, every other element a colour.
        const QLatin1String value(reader.name() == QLatin1String("follow") ? "base" : "colour");
        entries.append({static_cast<int>(reader.lineNumber()),
                        reader.name().toString() + QLatin1Char('.') + reader.attributes().value(QLatin1String("name")).toString(),
                        reader.attributes().value(value).toString()});
        reader.skipCurrentElement();
    }
    return entries;
}

} // namespace

std::optional<QList<UiThemeEntry>> readUiThemeXml(const QString& path, const QByteArray& content, QString* problem)
{
    QXmlStreamReader reader(content);
    std::optional<QList<UiThemeEntry>> entries;
    // The UI theme is the outermost element, or stands in it beside other sections.
    if (reader.readNextStartElement()) {
        if (reader.name() == QLatin1String(uiThemeSection)) {
            entries = entriesOf(reader);
        } else {
            while (reader.readNextStartElement()) {
                if (!entries && reader.name() == QLatin1String(uiThemeSection))
                    entries = entriesOf(reader);
                else
                    reader.skipCurrentElement();
            }
        }
    }
    while (!reader.atEnd())
        reader.readNext();
    if (reader.hasError()) {
        *problem = QStringLiteral("%1, line %2: this XML cannot be read: %3").arg(path).arg(reader.lineNumber()).arg(reader.errorString());
        return std::nullopt;
    }
    if (!entries)
        *problem = QStringLiteral("%1 holds no UI theme: it has no <%2>.").arg(path, QLatin1String(uiThemeSection));
    return entries;
}

} // namespace chrono_quick
