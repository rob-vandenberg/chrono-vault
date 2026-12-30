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

#include <QString>

class QSettings;

// --- Version ------------------------------------------------------------
// last_themes.h 0.0.3

// --- Version history ----------------------------------------------------
// v0.0.3: Taken over from the editor made with Qt Widgets

// What the editor remembers across starts: the last dark and the last light UI theme file opened or saved, and the side in use.
class LastThemes
{
public:
    explicit LastThemes(QSettings& settings);

    // The full path; empty when there never was one.
    QString file(bool dark) const;
    void setFile(bool dark, const QString& path);
    // The side in use; Dark when nothing is remembered.
    bool isDark() const;
    void setDark(bool dark);

private:
    QSettings& m_settings;
};
