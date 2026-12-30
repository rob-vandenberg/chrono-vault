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

#include "chrono_quick/dialog/file_name.h"

#include <QRegularExpression>
#include <QString>

#include <algorithm>

// --- Version ------------------------------------------------------------
// file_name.cpp 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Taken over from the library made with Qt Widgets

namespace chrono_quick {

bool canBeFileName(const QString& name)
{
#ifdef Q_OS_WIN
    // No file can have these in its name there, and a "\\" would bring it to another folder.
    if (std::any_of(name.begin(), name.end(), [](QChar each) { return each < QLatin1Char(' ') || QStringLiteral("\\:*?\"<>|").contains(each); }))
        return false;
    // The names of devices, also with an extension; and it drops a dot or a space at the end without a word.
    static const QRegularExpression device(QStringLiteral("^(CON|PRN|AUX|NUL|COM[0-9]|LPT[0-9])(\\..*)?$"), QRegularExpression::CaseInsensitiveOption);
    return !device.match(name).hasMatch() && !name.endsWith(QLatin1Char('.')) && !name.endsWith(QLatin1Char(' '));
#else
    return name != QLatin1String(".") && name != QLatin1String("..");
#endif
}

}
