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


#include "chrono_quick/look/ui_theme_ini.h"

#include "chrono_quick/look/ui_theme_file.h"

#include <QStringList>

// --- Version ------------------------------------------------------------
// ui_theme_ini.cpp 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Taken over from the library made with Qt Widgets

namespace chrono_quick {

namespace {

QString sectionHeader()
{
    return QLatin1Char('[') + QLatin1String(uiThemeSection) + QLatin1Char(']');
}

bool isComment(const QString& trimmed)
{
    return trimmed.isEmpty() || trimmed.startsWith(QLatin1Char('#')) || trimmed.startsWith(QLatin1Char(';'));
}

bool isSectionHeader(const QString& trimmed)
{
    return trimmed.startsWith(QLatin1Char('[')) && trimmed.endsWith(QLatin1Char(']'));
}

} // namespace

std::optional<QList<UiThemeEntry>> readUiThemeIni(const QString& path, const QByteArray& content, QString* problem)
{
    std::optional<QList<UiThemeEntry>> entries;
    bool inside = false;
    const QStringList all = QString::fromUtf8(content).split(QLatin1Char('\n'));
    for (int i = 0; i < all.size(); ++i) {
        const QString trimmed = all.at(i).trimmed();
        if (isSectionHeader(trimmed)) {
            inside = trimmed == sectionHeader();
            if (inside && !entries)
                entries = QList<UiThemeEntry>();
            continue;
        }
        if (!inside || isComment(trimmed))
            continue;
        const qsizetype equals = trimmed.indexOf(QLatin1Char('='));
        if (equals < 0)
            entries->append({i + 1, trimmed, QString()});
        else
            entries->append({i + 1, trimmed.left(equals).trimmed(), trimmed.mid(equals + 1).trimmed()});
    }
    if (!entries)
        *problem = QStringLiteral("%1 holds no UI theme: it has no [%2] section.").arg(path, QLatin1String(uiThemeSection));
    return entries;
}

} // namespace chrono_quick
