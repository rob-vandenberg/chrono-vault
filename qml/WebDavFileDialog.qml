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
// WebDavFileDialog.qml 2.1.157

// --- Version history ----------------------------------------------------
// v2.1.157: The spacing standard: every gap 6, 12, 18 or 24 (D-093)
// v2.0.156: Its texts and sizes follow the font scaling
// v2.0.155: Where Move… is, in the sentence about Google Drive
// v2.0.151: On the Chrono Quick Library
// v0.8.121: Open while a Google Drive choice is carried out; 8 between its parts (D-082)
// v0.8.120: Resized by the person; Google Drive's size apart from WebDAV's (D-082)
// v0.8.115: Any storage's folders: WebDAV or Google Drive (D-080)
// v0.6.97: A long text breaks in a window of normal width (D-061)
// v0.6.92: Exact sizes (D-069)
// v0.3.67: A folder joins Back's history only once the next one is shown
// v0.3.63: Initial release (the owner, D-057)

// A file dialog for a WebDAV server (D-057), laid out as Chrono Vault's own
// file dialogs: Back, Up, New folder and the folder's path at the top; the
// folders and vaults with their size and time of change; the file name and
// Open, Save or Choose folder at the bottom.
DialogWindow {
    id: fileDialog
    objectName: "webDavFileDialog"
    // Its own size per storage (D-082).
    memoryName: storage === "googledrive" ? "googleDriveFileDialog" : "webDavFileDialog2"
    // Resized by the person, who finds it at that size again (D-082).
    fitsContent: false
    spareHeight: 160 * CScale.factor // of the 300 of its list

    // "open", "save" or "folder".
    property string mode: "open"
    // The storage whose folders are shown: "webdav" or "googledrive" (D-080).
    property string storage: "webdav"
    property string serverRoot: ""
    property string folderShown: ""
    property var entries: []
    property var vaultFiles: []
    property var history: []
    // The folder being left; it joins the history only once the next one is shown.
    property string leaving: ""
    property bool waiting: false
    property string problem: ""
    // Open while the choice is carried out, so a failure shows in its own
    // error line (Google Drive, the only window on screen; the owner, D-082).
    property bool actsBeforeClosing: false

    // The choice: the file's name ("" for a folder) in the folder shown.
    signal chosen(string fileName, string folder)

    title: mode === "open" ? qsTr("Open a vault") : mode === "save" ? qsTr("Save the new vault") : qsTr("Choose a folder")
    standardButtons: CStandardButton.Cancel

    readonly property string typedName: {
        const name = nameField.text.trim()
        return mode === "save" && name !== "" && !name.toLowerCase().endsWith(".chronovault") ? name + ".chronovault" : name
    }
    readonly property bool nameTaken: vaultFiles.some(function(one) { return one.toLowerCase() === typedName.toLowerCase() })
    function goodName(text) {
        const name = text.trim()
        return name !== "" && !/[\/\\:*?"<>|\x00-\x1f]/.test(text) && !name.startsWith(".") && !name.endsWith(".")
                && !/^(con|prn|aux|nul|com[1-9]|lpt[1-9])$/i.test(name)
    }
    readonly property bool ready: !waiting && (mode === "folder" ? true
                                               : mode === "open" ? vaultFiles.indexOf(nameField.text) >= 0
                                               : goodName(nameField.text) && !nameTaken)

    function browseFrom(startMode, root, folder, list, files) {
        mode = startMode
        serverRoot = root
        folderShown = folder
        entries = list
        vaultFiles = files
        history = []
        leaving = ""
        problem = ""
        waiting = false
        nameField.clear()
        newFolderRow.visible = false
        open()
    }
    function go(name, remember) {
        leaving = remember ? folderShown : ""
        problem = ""
        waiting = true
        if (storage === "googledrive")
            VaultController.openGoogleDriveFolder(name)
        else
            VaultController.openWebDavFolder(name)
    }
    function back() {
        if (history.length === 0)
            return
        const previous = history[history.length - 1]
        history = history.slice(0, history.length - 1)
        go(previous, false)
    }
    function choose() {
        if (!ready)
            return
        const name = mode === "folder" ? "" : mode === "save" ? typedName.slice(0, -".chronovault".length) : nameField.text
        if (actsBeforeClosing) {
            problem = ""
            waiting = true
        } else {
            accept()
        }
        chosen(name, folderShown)
    }

    onShown: (mode === "open" ? browser : nameField).forceActiveFocus()

    defaultItem: chooseButton
    ownAtRight: CButton {
        id: chooseButton
        objectName: "fileDialogChooseButton"
        text: fileDialog.mode === "open" ? qsTr("Open") : fileDialog.mode === "save" ? qsTr("Save") : qsTr("Choose folder")
        enabled: fileDialog.ready
        onClicked: fileDialog.choose()
    }

    Connections {
        target: VaultController
        function onWebDavFolderShown(address, entries, files) {
            if (!fileDialog.visible)
                return
            if (fileDialog.leaving !== "" && fileDialog.leaving !== address)
                fileDialog.history = fileDialog.history.concat([fileDialog.leaving])
            fileDialog.leaving = ""
            fileDialog.folderShown = address
            fileDialog.entries = entries
            fileDialog.vaultFiles = files
            fileDialog.waiting = false
            if (fileDialog.mode === "open")
                nameField.clear()
        }
        function onWebDavDone(ok, problem) {
            if (!fileDialog.visible || !fileDialog.waiting)
                return
            fileDialog.waiting = false
            fileDialog.leaving = ""
            if (!ok)
                fileDialog.problem = problem
        }
    }

    // The list of files takes all extra room; the rest keeps its size (the
    // owner, D-082).
    CExactColumn {
        gap: 6 * CScale.factor
        Layout.fillWidth: true
        Layout.fillHeight: true

        // Only the file dialog is seen once signed in to Google Drive, so
        // what it shows is said here (the owner, Q15 and D-082).
        CText {
            objectName: "googleDriveOnlyOurs"
            visible: fileDialog.storage === "googledrive" && fileDialog.mode === "open"
            text: qsTr("Only vaults created or moved here by Chrono Vault are shown. To bring in another vault, open it from this computer, lock it, and use Move… in Settings, Vaults.")
            wrapMode: Text.Wrap
            opacity: 0.7
            Layout.fillWidth: true
        }
        CExactRow {
            gap: 6 * CScale.factor
            Layout.fillWidth: true
            CButton {
                objectName: "fileDialogBackButton"
                text: qsTr("Back")
                enabled: fileDialog.history.length > 0 && !fileDialog.waiting
                onClicked: fileDialog.back()
            }
            CButton {
                objectName: "fileDialogUpButton"
                text: qsTr("Up")
                enabled: fileDialog.folderShown !== fileDialog.serverRoot && !fileDialog.waiting
                onClicked: fileDialog.go("..", true)
            }
            CTextField {
                objectName: "fileDialogPath"
                // From the server's top, as the folder is shown in the WebDAV window.
                text: fileDialog.storage === "googledrive" ? fileDialog.folderShown
                      : fileDialog.folderShown.replace(fileDialog.serverRoot, "/").replace("//", "/")
                readOnly: true
                Layout.fillWidth: true
            }
            CButton {
                objectName: "fileDialogNewFolderButton"
                text: qsTr("New folder…")
                visible: fileDialog.mode !== "open"
                enabled: !fileDialog.waiting
                onClicked: {
                    newFolderRow.visible = true
                    folderNameField.forceActiveFocus()
                }
            }
        }
        CExactRow {
            id: newFolderRow
            visible: false
            gap: 6 * CScale.factor
            Layout.fillWidth: true
            CTextField {
                id: folderNameField
                objectName: "fileDialogFolderNameField"
                placeholderText: qsTr("Name of the new folder")
                Layout.fillWidth: true
                onAccepted: createFolder.clicked()
            }
            CButton {
                id: createFolder
                objectName: "fileDialogCreateFolderButton"
                text: qsTr("Create")
                enabled: fileDialog.goodName(folderNameField.text) && !fileDialog.waiting
                onClicked: {
                    if (!enabled)
                        return
                    fileDialog.leaving = fileDialog.folderShown
                    fileDialog.problem = ""
                    fileDialog.waiting = true
                    if (fileDialog.storage === "googledrive")
                        VaultController.makeGoogleDriveFolder(folderNameField.text)
                    else
                        VaultController.makeWebDavFolder(folderNameField.text)
                    folderNameField.clear()
                    newFolderRow.visible = false
                }
            }
        }

        Framed {
            padding: 1
            Layout.fillWidth: true
            Layout.preferredWidth: 600 * CScale.textGrowth * CScale.factor
            Layout.preferredHeight: 300 * CScale.factor
            Layout.fillHeight: true
            CExactColumn {
                anchors.fill: parent
                gap: 0
                // The columns' names.
                CExactRow {
                    gap: 6 * CScale.factor
                    Layout.fillWidth: true
                    Layout.topMargin: 6 * CScale.factor
                    Layout.leftMargin: 6 * CScale.factor
                    Layout.rightMargin: 6 * CScale.factor + (browserBar.visible ? browserBar.width : 0)
                    CText { text: qsTr("Name"); font.bold: true; Layout.fillWidth: true }
                    CText { text: qsTr("Size"); font.bold: true; Layout.preferredWidth: 90 * CScale.textGrowth * CScale.factor }
                    CText { text: qsTr("Modified"); font.bold: true; Layout.preferredWidth: 150 * CScale.textGrowth * CScale.factor }
                }
                ListView {
                    id: browser
                    objectName: "fileDialogList"
                    clip: true
                    boundsBehavior: Flickable.StopAtBounds
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    T.ScrollBar.vertical: CScrollBar { id: browserBar }
                    model: fileDialog.entries
                    currentIndex: -1
                    delegate: CListRow {
                        id: row
                        required property var modelData
                        required property int index
                        objectName: (modelData.folder ? "folder_" : "file_") + modelData.name
                        width: ListView.view.width - (browserBar.visible ? browserBar.width : 0)
                        enabled: !fileDialog.waiting && (modelData.folder || fileDialog.mode !== "folder")
                        highlighted: !modelData.folder && modelData.name === nameField.text
                        contentItem: CExactRow {
                            gap: 6 * CScale.factor
                            Image {
                                source: row.modelData.folder ? "qrc:/icons/folder.svg" : "qrc:/icons/chrono-vault.svg"
                                sourceSize: Qt.size(Math.round(20 * CScale.factor), Math.round(20 * CScale.factor))
                                Layout.preferredWidth: Math.round(20 * CScale.factor)
                                Layout.preferredHeight: Math.round(20 * CScale.factor)
                            }
                            CText {
                                text: row.modelData.name
                                textFormat: Text.PlainText
                                elide: Text.ElideMiddle
                                Layout.fillWidth: true
                            }
                            CText {
                                text: row.modelData.size
                                opacity: 0.8
                                Layout.preferredWidth: 90 * CScale.textGrowth * CScale.factor
                            }
                            CText {
                                text: row.modelData.modified
                                opacity: 0.8
                                Layout.preferredWidth: 150 * CScale.textGrowth * CScale.factor
                            }
                        }
                        onClicked: if (!modelData.folder) nameField.text = modelData.name
                        onDoubleClicked: {
                            if (modelData.folder)
                                fileDialog.go(modelData.name, true)
                            else {
                                nameField.text = modelData.name
                                fileDialog.choose()
                            }
                        }
                    }
                    CText {
                        anchors.centerIn: parent
                        visible: browser.count === 0
                        text: qsTr("This folder is empty.")
                        opacity: 0.6
                    }
                }
            }
        }

        CText {
            objectName: "fileDialogProblem"
            visible: fileDialog.problem !== "" || (fileDialog.mode === "save" && fileDialog.nameTaken)
                     || (fileDialog.mode === "save" && nameField.text.trim() !== "" && !fileDialog.goodName(nameField.text))
            text: fileDialog.problem !== "" ? fileDialog.problem
                : fileDialog.nameTaken ? qsTr("A vault with that name is already in this folder. Choose another name.")
                : qsTr("A name without / \\ : * ? \" < > |, not starting or ending with a dot.")
            color: CStyle.colours.textAlarm
            wrapMode: Text.Wrap
            Layout.fillWidth: true
        }
        CExactRow {
            visible: fileDialog.mode !== "folder"
            gap: 12 * CScale.factor
            Layout.fillWidth: true
            CText { text: qsTr("File name:") }
            CTextField {
                id: nameField
                objectName: "fileDialogNameField"
                readOnly: fileDialog.mode === "open"
                Layout.fillWidth: true
                onAccepted: fileDialog.choose()
            }
        }
    }
}
