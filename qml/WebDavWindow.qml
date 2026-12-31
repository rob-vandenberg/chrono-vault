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
// WebDavWindow.qml 2.1.157

// --- Version history ----------------------------------------------------
// v2.1.157: The spacing standard: every gap 6, 12, 18 or 24 (D-093)
// v2.0.151: On the Chrono Quick Library
// v1.1.138: The owner's decisions: sync before Lock, Close and Quit; Find vault…'s texts (D-085, D-086)
// v1.1.136: Find vault… and a vault not found (D-086)
// v1.0.134: The vault's name follows a rename (D-084)
// v0.8.121: Labels at the left of the fields, 580 wide, wider when the person makes it so (D-082)
// v0.8.120: Connected: the file dialog opens by itself, a choice goes on at once, its Cancel ends it all; no Vault field (D-082)
// v0.6.92: Exact sizes (D-069)
// v0.5.75: Move is the vault menu's: the vault leaves its old place once its copy is checked (D-060)
// v0.3.67: Leaving the file dialog without a new choice goes back to the folder of the choice shown
// v0.3.63: One button: Connect, then Open, Next… or Move; the vault or folder chosen with Browse… in a file dialog of
//          its own; the window as tall as its content (the owner, D-057)
// v0.3.62: The server chosen from a list, the folder chosen in a browser with New folder; a reason shown when the
//          window comes back (the owner, D-057)
// v0.3.60: Initial release (D-057)

// A vault on a WebDAV server (D-057): the server (pCloud's two filled in on
// request, any other typed), the account, Connect; then a browser of the
// server's folders, where the vault is made, opened or moved to. A
// certificate the system does not trust is trusted only by its fingerprint;
// a plain http address is warned about.
DialogWindow {
    id: webDavWindow
    objectName: "webDavWindow"
    memoryName: "webDav"

    // "new", "open", "move" or "find" (D-086).
    property string mode: "new"
    // The vault to move, with "move".
    property string moveVault: ""

    property bool connecting: false
    property bool connected: false
    // "browse" while a folder is read or made, "act" while a vault is opened or moved.
    property string waitingFor: ""
    property var entries: []
    property var vaultFiles: []
    property string folderShown: ""
    property string serverRoot: ""
    property string chosenFile: ""
    property string chosenFolder: ""
    property bool chosen: false
    property string certificate: ""
    property string trusted: ""
    property string problem: ""
    // 580 wide, so a normal address fits without scrolling, and wider when
    // the person makes it so; its fields grow (the owner, Q21, D-082).
    fitWidth: 580
    widthResizable: true
    // As tall as its content, whatever height was remembered (the owner).
    maximumHeight: minimumHeight
    // Connected or signed in: the file dialog opens by itself, once (D-082).
    property bool browseWhenListed: false
    readonly property bool busy: connecting || waitingFor !== ""

    // A choice made in the file dialog holds while the folder it was made in
    // is still the one the connection is in.
    readonly property bool ready: connected && !busy && chosen && folderShown === chosenFolder

    // A new vault's name, once a folder is chosen: the master password comes next.
    signal newVaultNamed(string name)
    // Find vault…: the vault picked where it is now (D-086).
    signal findChosen(string name)

    title: mode === "new" ? qsTr("New vault on a WebDAV server")
         : mode === "open" ? qsTr("Open a vault on a WebDAV server")
         : mode === "find" ? qsTr("Find a vault")
         : qsTr("Move the vault to a WebDAV server")
    standardButtons: CStandardButton.Cancel

    function reset() {
        connecting = false
        connected = false
        waitingFor = ""
        entries = []
        vaultFiles = []
        folderShown = ""
        serverRoot = ""
        chosenFile = ""
        chosenFolder = ""
        chosen = false
        certificate = ""
        trusted = ""
        problem = ""
        passwordField.clear()
    }

    // Shown again with the reason a new vault was not kept (D-057).
    function openWithProblem(reason) {
        open()
        problem = reason
    }

    // The button at the bottom right: Connect until connected, then on to
    // the master password, or open, or move (the owner).
    function go() {
        if (!connected) {
            if (addressField.text.trim() !== "" && !busy)
                connectNow()
            return
        }
        if (!ready)
            return
        if (mode === "new") {
            passwordField.clear()
            accept()
            newVaultNamed(chosenFile)
        } else if (mode === "find") {
            // Its password next, in Settings (D-086).
            waitingFor = "act"
            findChosen(chosenFile)
        } else if (mode === "open") {
            waitingFor = "act"
            VaultController.openWebDavVault(chosenFile)
        } else {
            waitingFor = "act"
            VaultController.moveVaultToWebDav(moveVault)
        }
    }

    function browse() {
        fileDialog.browseFrom(mode === "open" || mode === "find" ? "open" : mode === "new" ? "save" : "folder", serverRoot, folderShown,
                        entries, vaultFiles)
    }

    function connectNow() {
        problem = ""
        connected = false
        // Each Connect starts the browser at that server's folder again.
        serverRoot = ""
        folderShown = ""
        entries = []
        vaultFiles = []
        chosenFile = ""
        chosenFolder = ""
        chosen = false
        connecting = true
        browseWhenListed = true
        VaultController.connectWebDav(addressField.text, userField.text, passwordField.text, trusted)
    }

    onShown: {
        reset()
        serverBox.forceActiveFocus()
    }
    onRejected: passwordField.clear()

    defaultItem: goButton
    ownAtRight: CButton {
        id: goButton
        objectName: "webDavGoButton"
        // Connected: the file dialog again, after a choice that failed (D-082).
        text: webDavWindow.connecting ? qsTr("Connecting…") : !webDavWindow.connected ? qsTr("Connect")
            : qsTr("Browse…")
        enabled: webDavWindow.connected ? !webDavWindow.busy : addressField.text.trim() !== "" && !webDavWindow.busy
        onClicked: webDavWindow.connected ? webDavWindow.browse() : webDavWindow.go()
    }

    Connections {
        target: VaultController
        function onWebDavConnected(ok, problem, files, certificate) {
            if (!webDavWindow.connecting)
                return
            webDavWindow.connecting = false
            webDavWindow.connected = ok
            webDavWindow.problem = problem
            webDavWindow.certificate = ok ? "" : certificate
        }
        function onWebDavFolderShown(address, entries, files) {
            if (!webDavWindow.visible)
                return
            if (webDavWindow.serverRoot === "")
                webDavWindow.serverRoot = address
            webDavWindow.folderShown = address
            webDavWindow.entries = entries
            webDavWindow.vaultFiles = files
            webDavWindow.waitingFor = ""
            if (webDavWindow.browseWhenListed) {
                webDavWindow.browseWhenListed = false
                Qt.callLater(webDavWindow.browse)
            }
        }
        // A move answers on its own (D-060).
        function onFindDone(ok, problem, file) {
            if (webDavWindow.mode !== "find" || webDavWindow.waitingFor !== "act")
                return
            webDavWindow.waitingFor = ""
            if (!ok)
                webDavWindow.problem = problem
        }
        function onMoveDone(ok, problem) {
            if (webDavWindow.mode !== "move" || webDavWindow.waitingFor !== "act")
                return
            webDavWindow.waitingFor = ""
            if (ok) {
                passwordField.clear()
                webDavWindow.accept()
            } else {
                webDavWindow.problem = problem
            }
        }
        function onWebDavDone(ok, problem) {
            if (webDavWindow.waitingFor === "")
                return
            const acting = webDavWindow.waitingFor === "act"
            webDavWindow.waitingFor = ""
            if (ok && acting) {
                passwordField.clear()
                webDavWindow.accept()
            } else if (!ok) {
                webDavWindow.problem = problem
            }
        }
    }

    CExactColumn {
        gap: 6 * CScale.factor

        CText {
            visible: webDavWindow.mode === "move"
            text: qsTr("“%1” moves to the WebDAV folder you choose. Where it is now, it is deleted once its copy there is checked.").arg(VaultController.vaultNameOf(webDavWindow.moveVault, VaultController.vaultNamesRevision))
            wrapMode: Text.Wrap
            Layout.fillWidth: true
        }
        // The labels at the left of their fields, in one column (the owner,
        // Q21, D-082).
        GridLayout {
            columns: 2
            columnSpacing: 12 * CScale.factor
            rowSpacing: 6 * CScale.factor
            Layout.fillWidth: true
        CText { text: qsTr("Server") }
        // pCloud's addresses are filled in only when chosen, and may be
        // changed: they may change one day (the owner).
        CDropDown {
            id: serverBox
            objectName: "webDavServerBox"
            model: [qsTr("pCloud (Europe)"), qsTr("pCloud (US)"), qsTr("Other WebDAV server")]
            currentIndex: -1
            displayText: currentIndex < 0 ? qsTr("Choose the server…") : currentText
            enabled: !webDavWindow.busy
            Layout.fillWidth: true
            onActivated: function(index) {
                addressField.text = index === 0 ? "https://ewebdav.pcloud.com"
                                  : index === 1 ? "https://webdav.pcloud.com" : ""
                if (index === 2)
                    addressField.forceActiveFocus()
                else
                    userField.forceActiveFocus()
            }
        }
        CText { text: qsTr("Address") }
        CTextField {
            id: addressField
            objectName: "webDavAddressField"
            placeholderText: qsTr("https://example.org/remote.php/webdav")
            enabled: !webDavWindow.busy
            Layout.fillWidth: true
            onTextChanged: { webDavWindow.connected = false; webDavWindow.certificate = ""; webDavWindow.trusted = "" }
        }
        CText {
            objectName: "plainHttpWarning"
            visible: VaultController.isPlainHttp(addressField.text)
            text: qsTr("This address is not encrypted (http). The vault itself stays encrypted, but your WebDAV user name and password cross the network readable by anyone on it.")
            color: CStyle.colours.textAlarm
            wrapMode: Text.Wrap
            Layout.fillWidth: true
            Layout.columnSpan: 2
        }
        CText { text: qsTr("User name") }
        CTextField {
            id: userField
            objectName: "webDavUserField"
            enabled: !webDavWindow.busy
            Layout.fillWidth: true
            onTextChanged: webDavWindow.connected = false
        }
        CText { text: qsTr("Password") }
        PasswordField {
            id: passwordField
            objectName: "webDavPasswordField"
            enabled: !webDavWindow.busy
            Layout.fillWidth: true
            onTextChanged: webDavWindow.connected = false
            onAccepted: webDavWindow.go()
        }
        }
        CText {
            objectName: "webDavProblem"
            visible: webDavWindow.problem !== ""
            text: webDavWindow.problem
            color: CStyle.colours.textAlarm
            wrapMode: Text.Wrap
            Layout.fillWidth: true
        }

        // A certificate the system does not trust (D-057).
        CExactColumn {
            visible: webDavWindow.certificate !== ""
            gap: 6 * CScale.factor
            CText {
                text: qsTr("Trust this certificate only when it is your server's. Its SHA-256 fingerprint:")
                wrapMode: Text.Wrap
                Layout.fillWidth: true
            }
            CText {
                objectName: "webDavFingerprint"
                text: webDavWindow.certificate
                font.family: "Noto Sans Mono"
                wrapMode: Text.WrapAnywhere
                Layout.fillWidth: true
            }
            CButton {
                objectName: "trustCertificateButton"
                text: qsTr("Trust this certificate and connect")
                onClicked: {
                    webDavWindow.trusted = webDavWindow.certificate
                    webDavWindow.certificate = ""
                    webDavWindow.connectNow()
                }
            }
        }
    }

    WebDavFileDialog {
        id: fileDialog
        transientParent: webDavWindow
        // Chosen: on at once, a new vault to its password (D-082).
        onChosen: function(fileName, folder) {
            webDavWindow.chosenFile = fileName
            webDavWindow.chosenFolder = folder
            webDavWindow.chosen = true
            Qt.callLater(webDavWindow.go)
        }
        // Cancel in the file dialog ends it all: it is the only window seen
        // (the owner, D-082).
        onRejected: webDavWindow.reject()
    }
}
