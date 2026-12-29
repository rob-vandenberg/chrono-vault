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

#include <QString>
#include <QIcon>

class QSettings;
class QWindow;

// --- Version ------------------------------------------------------------
// app_setup.h 2.0.154

// --- Version history ----------------------------------------------------
// v2.0.154: languageFor()
// v2.0.151: The windows and their look from the Chrono Quick Library
// v0.2.55: 10 points, between Windows' 9 and the owner's Linux 11 (the owner, D-017)
// v0.2.54: The font size of our own, 11 points (the owner, D-017)
// v0.0.38: --reset and the carry-over moved out (D-026)
// v0.0.4: Initial release

namespace chrono_vault {

// Starts the library the windows are made with: the look, the UI scaling,
// the updates and what General keeps, in `settings`, which outlives every
// window. Called before any window loads, by the program and by the tests
// alike, so the tests check what people see.
void startProgram(QSettings& settings);

// The language of Chrono Vault for a computer with this one ("nl_BE"): its own code ("nl"), or US English when it has none.
[[nodiscard]] QString languageFor(const QString& computer);

// The monospaced font, for passwords and one-time codes.
inline constexpr char monospacedFontFamily[] = "Noto Sans Mono";

// Shows the main window as the program starts: hidden in the tray when
// "Start Chrono Vault minimized" is on and there is a tray, minimized when
// there is none, and normally otherwise (D-019).
void showMainWindow(QWindow* window, bool startMinimized, bool trayAvailable);

// The program's own icon, art/chrono-vault.svg (D-019).
[[nodiscard]] QIcon programIcon();

} // namespace chrono_vault
