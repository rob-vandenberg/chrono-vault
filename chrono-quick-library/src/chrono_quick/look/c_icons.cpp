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
#include "chrono_quick/look/c_icons.h"

#include <QFile>

// --- Version ------------------------------------------------------------
// c_icons.cpp 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

namespace chrono_quick {

CIcons::CIcons(QObject* parent) : QObject(parent) {}

QString CIcons::source(const QString& name, bool onDark)
{
    const QString kind = onDark ? QStringLiteral("dark") : QStringLiteral("light");
    for (const char* place : {":/art/icons-%1/%2.svg", ":/chrono_quick/icons-%1/%2.svg"}) {
        const QString file = QString::fromLatin1(place).arg(kind, name);
        if (QFile::exists(file))
            return QStringLiteral("qrc") + file;
    }
    return {};
}

} // namespace chrono_quick
