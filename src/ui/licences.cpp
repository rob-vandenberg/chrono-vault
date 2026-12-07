// SPDX-License-Identifier: AGPL-3.0-only
//
// Chrono Vault, a password manager.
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
#include "licences.h"

#include <QFile>

// --- Version ------------------------------------------------------------
// licences.cpp 1.2.143

// --- Version history ----------------------------------------------------
// v1.2.143: Only the text of LICENSE, no heading, no other licence (the owner, D-021)
// v0.0.8: Initial release (D-021)

namespace chrono_vault {

QString Licences::text()
{
    // The text of LICENSE as it is, one line per paragraph, so the text area
    // wraps it to its own width (the owner).
    QFile file(QStringLiteral(":/licences/AGPL-3.0.txt"));
    if (!file.open(QIODevice::ReadOnly)) {
        return {};
    }
    QString text = QString::fromUtf8(file.readAll());
    text.replace(QStringLiteral("\r\n"), QStringLiteral("\n"));
    return text;
}

} // namespace chrono_vault
