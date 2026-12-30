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

#include "last_themes.h"

#include <QSettings>

// --- Version ------------------------------------------------------------
// last_themes.cpp 0.0.3

// --- Version history ----------------------------------------------------
// v0.0.3: Taken over from the editor made with Qt Widgets

namespace {

const QString sideKey = QStringLiteral("ui-theme-files/last-side");

QString fileKey(bool dark)
{
    return dark ? QStringLiteral("ui-theme-files/last-dark-file") : QStringLiteral("ui-theme-files/last-light-file");
}

} // namespace

LastThemes::LastThemes(QSettings& settings)
    : m_settings(settings)
{
}

QString LastThemes::file(bool dark) const
{
    return m_settings.value(fileKey(dark)).toString();
}

void LastThemes::setFile(bool dark, const QString& path)
{
    m_settings.setValue(fileKey(dark), path);
}

bool LastThemes::isDark() const
{
    return m_settings.value(sideKey).toString() != QLatin1String("light");
}

void LastThemes::setDark(bool dark)
{
    m_settings.setValue(sideKey, dark ? QStringLiteral("dark") : QStringLiteral("light"));
}
