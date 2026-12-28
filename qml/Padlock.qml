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

import QtQuick
import Chrono.Quick

// --- Version ------------------------------------------------------------
// Padlock.qml 2.0.152

// --- Version history ----------------------------------------------------
// v2.0.152: The library's own icon parts in place of Qt's private ones
// v2.0.151: On the Chrono Quick Library
// v1.1.136: A vault not found: an amber broken chain, "Not found" (the owner, D-086)
// v0.7.113: The padlock pictures renamed padlock-locked, -closed, -open
// v0.6.105: Another primary vault; Remember my credentials; Open, Closed, Locked (D-074)
// v0.6.103: Initial release (D-073)

// Open or locked, seen by shape and color (the owner, D-071).
CIconText {
    id: padlock
    property string vaultFile: ""
    // 2 Open, 1 Closed, 0 Locked (the owner, D-074).
    readonly property int vaultState: VaultController.keptRevision >= 0 && VaultController.vaults.length >= 0
                                      && (VaultController.vaultPath !== vaultFile || VaultController.state >= 0)
                                      ? VaultController.vaultStateOf(vaultFile) : 0
    readonly property bool open: vaultState === 2 && !missing
    // Not found: no padlock but an amber broken chain (the owner, D-086).
    readonly property bool missing: VaultController.vaults.length >= 0
                                    && VaultController.foundVaults.indexOf(vaultFile) < 0
    property color paper: CStyle.colours.windowBackground // what it is drawn on
    property color ink: CStyle.colours.text
    readonly property real wide: (open ? 22.5 : 18) * CScale.factor
    icon.source: missing ? "qrc:/icons/vault-not-found.svg" : open ? "qrc:/icons/padlock-open.svg"
            : vaultState === 1 ? "qrc:/icons/padlock-closed.svg" : "qrc:/icons/padlock-locked.svg"
    icon.color: missing ? OwnColours.missing(CStyle.colours) : open ? OwnColours.good(CStyle.colours) : Qt.tint(paper, Qt.alpha(ink, 0.6))
    icon.width: Math.round(wide)
    icon.height: Math.round(18 * CScale.factor)
    HoverHandler { id: overPadlock }
    CToolTip { visible: overPadlock.hovered; text: missing ? qsTr("Not found") : open ? qsTr("Open") : vaultState === 1 ? qsTr("Closed") : qsTr("Locked") }
}
