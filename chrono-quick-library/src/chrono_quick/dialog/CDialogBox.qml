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
import QtQuick.Layouts

// --- Version ------------------------------------------------------------
// CDialogBox.qml 0.0.25

// --- Version history ----------------------------------------------------
// v0.0.25: The spacing standard: 18 beside the icon, 6 between the parts
// v0.0.14: Wider with larger text, so everything in it still fits
// v0.0.2: Initial release

// A box that tells something or asks something: an icon, a text, buttons, and a part of the program's own below the text. It opens
// centred on the main window every time, and is as high as its contents.
CDialog {
    id: box
    enum Type { Information, Confirmation, Success, Warning, Critical, Generic }
    property int type: CDialogBox.Information
    property alias text: words.text
    property alias textFormat: words.textFormat
    // The width of the box at 100% and with text of 10 points; with larger text it is wider in proportion, as far as its screen has room.
    property real boxWidth: 440
    // The part says the text itself; Ctrl+C still copies it.
    property bool isTextVisible: true
    default property alias part: partArea.data
    readonly property list<string> icons: ["message-information", "message-question", "message-success", "message-warning", "message-critical", ""]

    buttons: [CStandardButton.Ok]
    isForgetting: true
    readonly property int fittedWidth: Math.max(Math.round(boxWidth * CScale.factor), Math.ceil(buttonsWidth + 2 * edge),
                                                   CScale.textGrowth > 1 ? Math.min(CWindowTools.roomFor(box).width, Math.round(boxWidth * CScale.textGrowth * CScale.factor)) : 0)
    readonly property int fittedHeight: Math.ceil(wantedHeight)
    width: fittedWidth
    height: fittedHeight
    minimumWidth: fittedWidth
    maximumWidth: fittedWidth
    minimumHeight: fittedHeight
    maximumHeight: fittedHeight

    CExactRow {
        gap: 18 * CScale.factor
        Layout.fillWidth: true
        visible: box.isTextVisible
        CIcon {
            visible: box.type !== CDialogBox.Generic
            name: box.icons[box.type]
            size: 32
            Layout.preferredWidth: width
            Layout.preferredHeight: height
            Layout.alignment: Qt.AlignTop
        }
        CText {
            id: words
            wrapMode: Text.Wrap
            textFormat: Text.PlainText
            Layout.fillWidth: true
            Layout.alignment: Qt.AlignVCenter
        }
    }
    CExactColumn {
        id: partArea
        visible: children.length > 0
        gap: 6 * CScale.factor
        Layout.fillWidth: true
    }
    Shortcut {
        sequences: [StandardKey.Copy]
        enabled: box.active && !(box.activeFocusItem && box.activeFocusItem.selectedText)
        onActivated: {
            const names = box.leftButtons.concat(box.buttons).map(entry => CMnemonics.plain(box.button(entry).text))
            CClipboard.setText([box.title, box.text, names.join("   ")].join("\n\n"))
        }
    }
}
