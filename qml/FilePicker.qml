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
// FilePicker.qml 2.0.151

// --- Version history ----------------------------------------------------
// v2.0.151: The library's file window
// v0.2.51: Initial release (D-055)

// The library's window to open or save a file, with addresses (url) as the
// rest of the program has them, and closed by a lock.
QtObject {
    id: picker
    property string memoryName: ""
    property string title: ""
    property bool saves: false
    property var nameFilters: []
    property string defaultSuffix: ""
    property url selectedFile
    property url currentFolder: CFiles.url(CFiles.home())
    // The window it opens over.
    property var parentWindow: null

    signal accepted()
    signal rejected()

    property int stateBefore: 0
    // Made when it opens the first time: there are many pickers, and few are used.
    property CFileDialog dialog: null
    readonly property Component maker: Component { CFileDialog {
        objectName: "filePickerWindow"
        transientParent: !picker.parentWindow || picker.parentWindow instanceof Window ? picker.parentWindow : picker.parentWindow.Window.window
        placeKey: "windows/" + (picker.memoryName !== "" ? picker.memoryName : "file")
        firstSize: Qt.size(880, 640)
        mode: picker.saves ? CFileDialog.Save : CFileDialog.Open
        nameFilters: picker.nameFilters.length > 0 ? picker.nameFilters : [qsTr("All files (*)")]
        defaultSuffix: picker.defaultSuffix
        onChosen: paths => {
            if (VaultController.state !== picker.stateBefore) {
                picker.rejected()
                return
            }
            picker.selectedFile = CFiles.url(paths[0])
            // The next time it opens where the person went.
            picker.currentFolder = CFiles.url(CFiles.above(paths[0]))
            picker.accepted()
        }
        onRejected: picker.rejected()
    } }
    // A lock while the dialog is open closes it as Cancel: what it was asked
    // for belongs to a vault that is now locked.
    property Connections lockWatcher: Connections {
        target: VaultController
        function onStateChanged() {
            if (picker.dialog && picker.dialog.visible)
                picker.dialog.press(CStandardButton.Cancel)
        }
    }

    // Proposes a name to save under, one that the window doesn't refuse: a sign that no file name can have becomes "_",
    // a dot at the end goes, and a name that Windows keeps for itself, such as "aux.c", gets a "_" in front.
    function propose(name) {
        let good = name.replace(/[\\\/:*?"<>|\x00-\x1f]/g, "_").trim().replace(/[. ]+$/, "")
        if (!CFiles.isGoodName(good))
            good = "_" + good
        selectedFile = currentFolder + "/" + encodeURIComponent(good)
    }
    function open() {
        stateBefore = VaultController.state
        if (!dialog)
            dialog = maker.createObject(picker)
        const file = CFiles.path(selectedFile)
        dialog.title = title
        dialog.folder = file !== "" ? CFiles.above(file) : CFiles.path(currentFolder)
        dialog.fileName = file !== "" ? CFiles.nameOf(file) : ""
        dialog.ask()
    }
}
