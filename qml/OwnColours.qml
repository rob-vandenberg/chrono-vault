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

pragma Singleton
import QtQuick

// --- Version ------------------------------------------------------------
// OwnColours.qml 2.0.151

// --- Version history ----------------------------------------------------
// v2.0.151: Initial release

// The colors that only Chrono Vault has, from the theme in use: ui-themes/chrono-vault-*.json, or the theme's own.
QtObject {
    function named(colours, name) {
        void colours.text // so what uses it follows a change of theme
        return colours.ofApplication("chrono-vault", name)
    }
    // Healthy: a good score, a list without problems, an open padlock.
    function good(colours) { return named(colours, "good") }
    function fair(colours) { return named(colours, "fair") }
    function poor(colours) { return named(colours, "poor") }
    // A vault that is not found.
    function missing(colours) { return named(colours, "missing") }
    // What differs in a sync conflict.
    function difference(colours) { return named(colours, "difference") }
}
