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
#include "chrono_quick/dialog/c_clipboard.h"

#include <QClipboard>
#include <QGuiApplication>

// --- Version ------------------------------------------------------------
// c_clipboard.cpp 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

namespace chrono_quick {

CClipboard::CClipboard(QObject* parent) : QObject(parent) {}

void CClipboard::setText(const QString& text)
{
    QGuiApplication::clipboard()->setText(text);
}

QString CClipboard::text()
{
    return QGuiApplication::clipboard()->text();
}

} // namespace chrono_quick
