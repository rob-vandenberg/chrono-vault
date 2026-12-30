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
import QtQuick.Templates as T
import Chrono.Quick

// --- Version ------------------------------------------------------------
// WelcomePage.qml 2.0.156

// --- Version history ----------------------------------------------------
// v2.0.156: Its texts and sizes follow the font scaling
// v2.0.151: On the Chrono Quick Library
// v1.0.134: The vault's name follows a rename (D-084)
// v0.8.121: The two tick boxes close together (D-082)
// v0.8.120: Choose the master password in the one width; no text bold as a whole (D-082)
// v0.8.115: The Google Drive window; a new vault created on Google Drive (D-080)
// v0.7.108: Open a vault lists the known vaults (D-077)
// v0.6.105: Another primary vault; Remember my credentials; Open, Closed, Locked (D-074)
// v0.6.100: Padlocks and Open in Settings > Vaults; round picture buttons (D-071)
// v0.6.92: Exact sizes (D-069)
// v0.5.82: Its windows in front of the window that asked (D-062)
// v0.5.78: Choose the master password: the saved password's tick box first; every text wraps with the window (D-061)
// v0.3.66: As the unlock page, with only Open an existing vault… and Create a new vault…, big (the owner, D-058)
// v0.3.65: The primary vault not found, with Look again (the owner, D-058)
// v0.3.64: A new vault of this device by default in Documents/chrono-vault; the primary vault explained (D-058)
// v0.3.62: The Select Storage window with its tiles; a failed new WebDAV vault reopens the WebDAV window (D-057)
// v0.3.60: A new vault, or one opened, on this computer or on a WebDAV server (D-057)
// v0.2.51: Its file dialogs as Chrono Viewer's (D-055)
// v0.0.22: OK greyed until ready: set once the button exists, as the earlier binding never took hold
// v0.0.15: A new vault may also be locked with a keyfile, chosen or made; its password may be saved in the primary
//          vault (D-030, D-031)
// v0.0.9: New vault and Open vault reachable from the File menu (D-025)
// v0.0.7: Text sizes follow the UI scaling (D-023)
// v0.0.4: The program's icon in the upper left; a typo; the eye in the password fields
// v0.0.3: Initial release

// The start: create a new vault, or open one that exists.
Item {
    id: welcomePage

    // File > New vault… and Open vault… (D-025).
    // Where the vault is kept is asked first (ref, D-057).
    // In front of the window that asked, the main window unless told (D-062).
    property var overWindow: null
    function newVault(over) { overWindow = over || null; storageChoice.mode = "new"; storageChoice.open() }
    // withVaults false where the vaults are listed already (the start-up page's list, D-077).
    function openVault(over, withVaults) {
        overWindow = over || null
        storageChoice.mode = "open"
        storageChoice.withVaults = withVaults !== false
        storageChoice.open()
    }
    signal knownVaultChosen(string vaultFile)

    // Scrolls only where the window is too small for it, such as with larger text.
    Flickable {
        id: startScroll
        objectName: "startScroll"
        anchors.fill: parent
        contentWidth: width
        contentHeight: Math.max(height, startColumn.implicitHeight + 32 * CScale.factor)
        interactive: contentHeight > height
        clip: interactive
        boundsBehavior: Flickable.StopAtBounds
        T.ScrollBar.vertical: CScrollBar { visible: startScroll.interactive }
        // What has the keyboard comes into view, and stays there when the window or the text gets another size. Only after the
        // layout is there a place to scroll to.
        readonly property Item typedIn: Window.activeFocusItem
        onTypedInChanged: Qt.callLater(showTypedIn)
        onHeightChanged: Qt.callLater(showTypedIn)
        onContentHeightChanged: Qt.callLater(showTypedIn)
        function showTypedIn() {
            for (let up = typedIn; up; up = up.parent) {
                if (up !== startColumn)
                    continue
                const top = typedIn.mapToItem(startScroll.contentItem, 0, 0).y
                if (top < contentY)
                    contentY = Math.max(0, top - 8 * CScale.factor)
                else if (top + typedIn.height > contentY + height)
                    contentY = Math.min(contentHeight - height, top + typedIn.height + 8 * CScale.factor - height)
                return
            }
        }

        CExactColumn {
            id: startColumn
            anchors.centerIn: parent
            gap: 12 * CScale.factor
            width: Math.min(parent.width - 32 * CScale.factor, 500 * CScale.textGrowth * CScale.factor)

            // As the unlock page: no vault found, so only open and create (the owner, D-058).
            Image {
                source: "qrc:/icons/chrono-vault.svg"
                sourceSize: Qt.size(Math.round(160 * CScale.factor), Math.round(160 * CScale.factor))
                Layout.preferredWidth: Math.round(160 * CScale.factor)
                Layout.preferredHeight: Math.round(160 * CScale.factor)
                Layout.alignment: Qt.AlignHCenter
            }
            CText {
                text: qsTr("Welcome to Chrono Vault")
                font.pointSize: CScale.font.pointSize + 12
                wrapMode: Text.Wrap
                horizontalAlignment: lineCount > 1 ? Text.AlignHCenter : Text.AlignLeft
                Layout.preferredWidth: CScale.whole(implicitWidth)
                Layout.maximumWidth: startColumn.width
                Layout.alignment: Qt.AlignHCenter
                Layout.bottomMargin: 24 * CScale.factor
            }
            // No vault found: said, and looked for again now and then (the owner, D-058).
            CExactRow {
                visible: VaultController.noVaultFound
                gap: 6 * CScale.factor
                Layout.alignment: Qt.AlignHCenter
                CText {
                    objectName: "primaryNotFound"
                    text: qsTr("Your primary vault “%1” was not found.").arg(VaultController.vaultNameOf(VaultController.primaryVault, VaultController.vaultNamesRevision))
                    textFormat: Text.PlainText
                    color: CStyle.colours.textAlarm
                }
                PictureButton {
                    objectName: "retryVaultsButton"
                    text: "↻"
                    Accessible.name: qsTr("Look again")
                    CToolTip { visible: parent.hovered; text: qsTr("Look again") }
                    onClicked: VaultController.checkVaults()
                }
            }
            BigButton {
                objectName: "openExistingButton"
                text: qsTr("Open an existing vault…")
                Layout.fillWidth: true
                onClicked: welcomePage.openVault()
            }
            BigButton {
                objectName: "createNewButton"
                text: qsTr("Create a new vault…")
                Layout.fillWidth: true
                onClicked: welcomePage.newVault()
            }
        }
    }

    // Where the vault is kept: a tile per storage (ref, REQUIREMENTS.md 5.4.1).
    StorageWindow {
        id: storageChoice
        transientParent: welcomePage.overWindow || welcomePage.Window.window
        onVaultChosen: function(vaultFile) { welcomePage.knownVaultChosen(vaultFile) }
        onChosen: function(storage) {
            if (storage === "device") {
                if (storageChoice.mode === "new") {
                    // Documents/chrono-vault until another folder was used (the owner, D-058).
                    if (!createFileDialog.folderUsed)
                        createFileDialog.currentFolder = VaultController.vaultsFolder()
                    createFileDialog.open()
                }
                else
                    openFileDialog.open()
            } else if (storage === "googledrive") {
                googleDriveWindow.mode = storageChoice.mode
                googleDriveWindow.open()
            } else {
                webDavWindow.mode = storageChoice.mode
                webDavWindow.open()
            }
        }
    }

    WebDavWindow {
        id: webDavWindow
        transientParent: welcomePage.overWindow || welcomePage.Window.window
        onNewVaultNamed: function(name) {
            newVaultDialog.cloudKind = "webdav"
            newVaultDialog.webDavName = name
            newVaultDialog.open()
        }
    }

    GoogleDriveWindow {
        id: googleDriveWindow
        transientParent: welcomePage.overWindow || welcomePage.Window.window
        onNewVaultNamed: function(name) {
            newVaultDialog.cloudKind = "googledrive"
            newVaultDialog.webDavName = name
            newVaultDialog.open()
        }
    }

    // A new WebDAV vault that did not reach the server: nothing was kept, and
    // the WebDAV window comes back with the reason (D-057).
    Connections {
        target: VaultController
        function onWebDavCreateFailed(problem) {
            webDavWindow.mode = "new"
            webDavWindow.openWithProblem(problem)
        }
        function onGoogleDriveCreateFailed(problem) {
            googleDriveWindow.mode = "new"
            googleDriveWindow.openWithProblem(problem)
        }
    }

    FilePicker {
        id: createFileDialog
        property bool folderUsed: false
        memoryName: "WelcomePage.createFileDialog"
        parentWindow: welcomePage.overWindow || welcomePage
        title: qsTr("Where should the new vault be kept?")
        saves: true
        defaultSuffix: "chronovault"
        nameFilters: [qsTr("Chrono Vault vaults (*.chronovault)")]
        onAccepted: {
            folderUsed = true
            if (VaultController.canCreateAt(selectedFile)) {
                newVaultDialog.webDavName = ""
                newVaultDialog.file = selectedFile
                newVaultDialog.open()
            }
        }
    }

    FilePicker {
        id: openFileDialog
        memoryName: "WelcomePage.openFileDialog"
        parentWindow: welcomePage.overWindow || welcomePage
        title: qsTr("Open a vault")
        nameFilters: [qsTr("Chrono Vault vaults (*.chronovault)"), qsTr("All files (*)")]
        onAccepted: VaultController.chooseVault(selectedFile)
    }

    DialogWindow {

        id: newVaultDialog
        transientParent: welcomePage.overWindow || welcomePage.Window.window
        objectName: "newVaultDialog"

        memoryName: "newVault"

        property url file
        // The new vault's name on the WebDAV server, "" for a file here (D-057).
        property string webDavName: ""
        // The storage of a vault named in its window: "webdav" or "googledrive".
        property string cloudKind: "webdav"
        property url keyfile
        // Asked when the window opens: whether the primary vault is unlocked.
        property bool offerSave: false

        readonly property bool passwordsAgree: firstPassword.text !== "" && firstPassword.text === secondPassword.text
        readonly property bool ready: passwordsAgree && (!useKeyfile.checked || keyfile.toString() !== "")

        title: qsTr("Choose the master password")
        standardButtons: CStandardButton.Ok | CStandardButton.Cancel

        // OK only when both fields hold the same password, so a typing slip
        // never sends the person back to the start.
        // Set once the button exists; a binding to it made earlier never took hold.
        Component.onCompleted: newVaultDialog.standardButton(CStandardButton.Ok).enabled = Qt.binding(function() { return newVaultDialog.ready })

        onShown: {
            offerSave = VaultController.canSaveInPrimary()
            saveInPrimary.checked = true
            useKeyfile.checked = false
            keyfile = ""
            firstPassword.forceActiveFocus()
        }
        onAccepted: {
            if (webDavName !== "" && cloudKind === "googledrive")
                VaultController.createGoogleDriveVault(webDavName, firstPassword.text, secondPassword.text,
                                                       useKeyfile.checked ? keyfile : "", offerSave && saveInPrimary.checked)
            else if (webDavName !== "")
                VaultController.createWebDavVault(webDavName, firstPassword.text, secondPassword.text,
                                                  useKeyfile.checked ? keyfile : "", offerSave && saveInPrimary.checked)
            else
                VaultController.createVault(file, firstPassword.text, secondPassword.text,
                                            useKeyfile.checked ? keyfile : "", offerSave && saveInPrimary.checked)
            firstPassword.clear()
            secondPassword.clear()
        }
        onRejected: {
            firstPassword.clear()
            secondPassword.clear()
        }

        CExactColumn {
            gap: 8 * CScale.factor
            CText {
                text: qsTr("This password opens the vault. Nobody can open it without it, not even you, so choose one you will remember.")
                wrapMode: Text.Wrap
                Layout.fillWidth: true
            }
            PasswordField {
                id: firstPassword
                objectName: "newVaultPassword"
                placeholderText: qsTr("Master password")
                Layout.fillWidth: true
            }
            PasswordField {
                id: secondPassword
                objectName: "newVaultPasswordAgain"
                placeholderText: qsTr("The same password again")
                Layout.fillWidth: true
                onAccepted: if (newVaultDialog.ready) newVaultDialog.accept()
            }
            CText {
                visible: secondPassword.text !== "" && !newVaultDialog.passwordsAgree
                text: qsTr("The two passwords are not the same yet.")
            }
            // The two tick boxes close together, 16 below the fields (the
            // owner, D-082).
            CExactColumn {
                gap: 4 * CScale.factor
                Layout.topMargin: 8 * CScale.factor
            // First the saved password, then the keyfile (the owner).
            CTickBox {
                id: saveInPrimary
                objectName: "saveInPrimaryBox"
                // 22 high, at the left edge, as in the mockup (D-082).
                topPadding: 2 * CScale.factor
                bottomPadding: 2 * CScale.factor
                leftPadding: 0
                visible: newVaultDialog.offerSave
                // What the primary vault is for, said where it matters (the owner, D-058).
                // Its text wraps with the window, as every text does (the owner).
                Layout.fillWidth: true
                contentItem: CText {
                    leftPadding: saveInPrimary.indicator.width + saveInPrimary.spacing
                    text: saveInPrimary.text
                    wrapMode: Text.Wrap
                    verticalAlignment: Text.AlignVCenter
                }
                text: qsTr("Remember my credentials")
            }
            // A keyfile beside the password (D-031).
            CTickBox {
                id: useKeyfile
                objectName: "useKeyfileBox"
                // 22 high, at the left edge, as in the mockup (D-082).
                topPadding: 2 * CScale.factor
                bottomPadding: 2 * CScale.factor
                leftPadding: 0
                text: qsTr("Also lock the vault with a keyfile")
            }
            }
            CExactColumn {
                visible: useKeyfile.checked
                gap: 8 * CScale.factor
                CText {
                    text: qsTr("Without its keyfile the vault cannot be opened, not even with the right password. Keep a copy of the keyfile somewhere safe, apart from the vault.")
                    wrapMode: Text.Wrap
                    Layout.fillWidth: true
                }
                CText {
                    objectName: "chosenKeyfileLabel"
                    text: newVaultDialog.keyfile.toString() === "" ? qsTr("No keyfile chosen yet.")
                          : qsTr("Keyfile: %1").arg(decodeURIComponent(newVaultDialog.keyfile.toString().replace(/^.*\//, "")))
                    elide: Text.ElideMiddle
                    opacity: 0.8
                    Layout.fillWidth: true
                }
                CExactRow {
                    CButton {
                        text: qsTr("Choose a keyfile…")
                        onClicked: keyfileOpenDialog.open()
                    }
                    CButton {
                        text: qsTr("Make a new keyfile…")
                        onClicked: keyfileSaveDialog.open()
                    }
                }
            }
        }
    }

    FilePicker {
        id: keyfileOpenDialog
        memoryName: "WelcomePage.keyfileOpenDialog"
        parentWindow: welcomePage.overWindow || welcomePage
        title: qsTr("Choose a keyfile")
        onAccepted: newVaultDialog.keyfile = selectedFile
    }

    FilePicker {
        id: keyfileSaveDialog
        memoryName: "WelcomePage.keyfileSaveDialog"
        parentWindow: welcomePage.overWindow || welcomePage
        title: qsTr("Where should the new keyfile be kept?")
        saves: true
        defaultSuffix: "chronovaultkey"
        nameFilters: [qsTr("Chrono Vault keyfiles (*.chronovaultkey)")]
        onAccepted: VaultController.makeKeyfile(selectedFile)
    }

    Connections {
        target: VaultController
        function onKeyfileMade(keyfile, ok) {
            if (ok && newVaultDialog.visible)
                newVaultDialog.keyfile = keyfileSaveDialog.selectedFile
        }
    }
}
