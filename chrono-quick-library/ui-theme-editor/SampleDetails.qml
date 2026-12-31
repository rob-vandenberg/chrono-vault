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
import Chrono.Quick

// --- Version ------------------------------------------------------------
// SampleDetails.qml 0.0.26

// --- Version history ----------------------------------------------------
// v0.0.26: Nothing runs out of a narrow panel
// v0.0.14: Follows the font scaling
// v0.0.3: Initial release

// The preview panel of the sample windows: the details of a device in every colour a text can have, and a table.
Item {
    id: panel
    readonly property CColours colours: CStyle.colours
    readonly property var sampleElement: ({name: "Details panel", roles: ["PreviewBackground"]})
    anchors.fill: parent
    // A text in the colour of one role.
    component Words: CText {
        property string role: "Text"
        readonly property var sampleElement: ({name: "Details text", roles: [role], isWhole: true})
        color: panel.colours[role.charAt(0).toLowerCase() + role.slice(1)]
        textFormat: Text.PlainText
    }
    Flickable {
        anchors.fill: parent
        contentHeight: column.height + 24 * CScale.factor
        boundsBehavior: Flickable.StopAtBounds
        clip: true
        Column {
            id: column
            x: 12 * CScale.factor
            y: x
            width: panel.width - 2 * x
            spacing: 6 * CScale.factor
            Words { text: "192.0.2.20"; font.pixelSize: 17 + CScale.morePixels; font.bold: true }
            Words { text: "Printer in the hall, answered 2 minutes ago"; role: "TextSecondary"; width: parent.width; wrapMode: Text.Wrap }
            Item { width: 1; height: 6 * CScale.factor }
            Words { text: "Details"; font.bold: true }
            Repeater {
                model: [["Name", "hall-printer"], ["Address", "192.0.2.20"], ["Answer time", "4 ms"]]
                Item {
                    required property var modelData
                    // A narrow panel has no room for two in a row.
                    readonly property bool isNarrow: column.width < (96 * CScale.textGrowth + CWindowTools.widthOf("hall-printer", CScale.font)) * CScale.factor
                    readonly property real line: (17 + CScale.moreLine) * CScale.factor
                    width: column.width
                    height: isNarrow ? 2 * line : line
                    Words { text: modelData[0]; font.bold: true }
                    Words { x: parent.isNarrow ? 0 : 96 * CScale.textGrowth * CScale.factor; y: parent.isNarrow ? parent.line : 0; text: modelData[1] }
                }
            }
            Words {
                text: "The answer time is how long the device took to answer the last check. A device that does not answer is shown in grey."
                role: "TextSecondary"
                width: parent.width
                wrapMode: Text.Wrap
            }
            Words { text: "Open the device's web page"; role: "TextLink"; font.underline: true; width: parent.width; wrapMode: Text.Wrap; HoverHandler { cursorShape: Qt.PointingHandCursor } }
            Words { text: "Help on answer times (visited)"; role: "TextVisited"; font.underline: true; width: parent.width; wrapMode: Text.Wrap }
            Words { text: "Port 21 is open: files are sent without a password"; role: "MessageDanger"; width: parent.width; wrapMode: Text.Wrap }
            Item { width: 1; height: 6 * CScale.factor }
            Words { text: "Open ports"; font.bold: true }
            CTable {
                width: parent.width
                height: (24 + CScale.moreLine) * 4 * CScale.factor + 2
                isSortable: false
                columns: [{title: "Port", role: "port", width: 60}, {title: "Service", role: "service"}]
                model: ListModel {
                    ListElement { port: "80"; service: "Web page" }
                    ListElement { port: "443"; service: "Secure web page" }
                    ListElement { port: "631"; service: "Printing" }
                }
            }
        }
    }
}
