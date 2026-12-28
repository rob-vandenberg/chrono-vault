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

#pragma once

#include "chrono_quick/sections_window/c_command_keys.h"

// --- Version ------------------------------------------------------------
// program_shortcuts.h 2.0.151

// --- Version history ----------------------------------------------------
// v2.0.151: Initial release: the commands and their first keys, from the vault controller, for the library's Keyboard Shortcuts

namespace chrono_vault {

// Every command of the menus that can have keys, for the library's window
// Keyboard Shortcuts (D-045).
class ProgramShortcuts : public chrono_quick::CCommandKeys
{
public:
    explicit ProgramShortcuts(QSettings* settings);

    // Every key but Esc can be given, as in version 1 (D-039): a key someone chose there, such as Ctrl+C, keeps working.
    bool isReserved(const QString& id, const QKeySequence& key) const override;
};

} // namespace chrono_vault
