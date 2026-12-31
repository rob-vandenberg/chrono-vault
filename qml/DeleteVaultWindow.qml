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
import QtQuick.Layouts
import Chrono.Quick

// --- Version ------------------------------------------------------------
// DeleteVaultWindow.qml 2.1.157

// --- Version history ----------------------------------------------------
// v2.1.157: The spacing standard: every gap 6, 12, 18 or 24 (D-093)
// v2.0.156: Its texts and sizes follow the font scaling
// v2.0.151: On the Chrono Quick Library
// v1.0.134: The vault's name follows a rename (D-084)
// v0.8.131: Continue next to Cancel; Delete, red at the left, is in the password dialog (the owner, D-083)
// v0.8.130: First this warning, then the password in the standard dialog (the owner, D-083)
// v0.8.129: Two dialogs: the password in the standard dialog first, then this warning (the owner, D-083)
// v0.8.123: As wide as the question on one line; whose password it asks; "Password" always; requires its keyfile (D-083)
// v0.8.122: Initial release (D-083)

// Delete… in Settings > Vaults (the owner, D-083): first this warning; its
// Continue, next to Cancel, opens the standard dialog, where the locked
// vault's own password (and keyfile) is typed and proven and its red Delete
// deletes. Cancel is the default; Enter and Esc never delete.
DialogWindow {
    id: deleteWindow
    objectName: "deleteVaultWindow"
    title: qsTr("Delete the vault")

    property string vaultFile: ""
    property bool deleting: false
    readonly property string name: VaultController.vaultNameOf(vaultFile, VaultController.vaultNamesRevision)
    // Just wide enough that the question stands on one line, in every
    // language (the owner, D-083).
    readonly property string question: qsTr("This action cannot be undone. Are you sure you want to delete the vault?")
    fitWidth: Math.max(440, Math.ceil(CWindowTools.widthOf(question, CScale.font) / CScale.textGrowth) + 33)
    // The vault's password after this warning; a delete that fails says why
    // there, and the password can be typed again.
    AskWindow {
        id: askWindow
        objectName: "deleteAskWindow"
        transientParent: deleteWindow.transientParent
        typedOnly: true
        action: "delete"
        onRight: function(file) {
            deleteWindow.deleting = true
            VaultController.deleteVault(file)
        }
        onVisibleChanged: if (!visible) deleteWindow.deleting = false
    }
    function askVault(file) {
        deleting = false
        vaultFile = file
        open()
    }
    function go() {
        const file = vaultFile
        accept()
        askWindow.askVault(file)
    }

    standardButtons: CStandardButton.Cancel
    defaultButton: CStandardButton.Cancel
    ownAtRight: CButton {
        objectName: "deleteContinue"
        text: qsTr("Continue")
        onClicked: deleteWindow.go()
    }
    Connections {
        target: VaultController
        enabled: deleteWindow.deleting
        function onDeleteDone(ok, problem) {
            deleteWindow.deleting = false
            if (ok) {
                askWindow.accept()
            } else {
                askWindow.problem = problem
                VaultController.askFor(deleteWindow.vaultFile) // asked again, as new
            }
        }
    }

    CExactColumn {
        gap: 18 * CScale.factor
        Layout.fillWidth: true
        CExactColumn {
            gap: 6 * CScale.factor
            Layout.fillWidth: true
            CText {
                objectName: "deleteWarning"
                text: qsTr("WARNING: You are about to delete the vault “%1”.").arg(deleteWindow.name)
                textFormat: Text.PlainText
                font.bold: true
                wrapMode: Text.Wrap
                Layout.fillWidth: true
            }
            CText {
                objectName: "dialogText"
                textFormat: Text.RichText
                text: deleteWindow.paragraphs([
                    qsTr("The vault and all information it contains will be permanently lost!"),
                    deleteWindow.question])
                wrapMode: Text.Wrap
                Layout.fillWidth: true
            }
        }
    }
}
