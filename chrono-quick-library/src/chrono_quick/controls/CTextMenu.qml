// SPDX-License-Identifier: AGPL-3.0-only
//
// The Chrono Quick library, shared by every Chrono program.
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

// --- Version ------------------------------------------------------------
// CTextMenu.qml 0.0.4

// --- Version history ----------------------------------------------------
// v0.0.4: Names for the tests
// v0.0.2: Initial release

// The right-click menu of every text field: what cannot be done is grey. What a password field hides is never cut or copied.
CMenu {
    id: control
    objectName: "textMenu"
    required property Item editor
    readonly property bool hides: editor.echoMode !== undefined && editor.echoMode !== TextInput.Normal
    readonly property bool hasChosen: editor.selectedText !== ""
    // Its field has the keyboard, so what is chosen stays seen as chosen.
    onAboutToShow: editor.forceActiveFocus(Qt.MouseFocusReason)
    CMenuItem {
        objectName: "textCut"
        text: qsTr("Cut")
        enabled: control.hasChosen && !control.hides && !control.editor.readOnly
        onTriggered: control.editor.cut()
    }
    CMenuItem {
        objectName: "textCopy"
        text: qsTr("Copy")
        enabled: control.hasChosen && !control.hides
        onTriggered: control.editor.copy()
    }
    CMenuItem {
        objectName: "textPaste"
        text: qsTr("Paste")
        enabled: control.editor.canPaste && !control.editor.readOnly
        onTriggered: control.editor.paste()
    }
    CMenuSeparator {}
    CMenuItem {
        objectName: "textSelectAll"
        text: qsTr("Select All")
        enabled: control.editor.length > 0 && control.editor.selectedText.length < control.editor.length
        onTriggered: control.editor.selectAll()
    }
}
