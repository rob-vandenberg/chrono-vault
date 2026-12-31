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
import QtQuick.Templates as T
import Chrono.Quick

// --- Version ------------------------------------------------------------
// FieldRow.qml 2.1.157

// --- Version history ----------------------------------------------------
// v2.1.157: The spacing standard: every gap 6, 12, 18 or 24 (D-093)
// v2.0.156: Its texts and sizes follow the font scaling
// v2.0.151: On the Chrono Quick Library
// v1.2.150: A label too long for its column wraps onto two lines (D-033)
// v1.2.149: The copy button directly left of the three dots; a code's ring stays between them (D-039)
// v1.2.148: The copy button on every field, only while the mouse is over its row (D-039)
// v0.8.119: A copy or the website opened is a use of the item (D-081)
// v0.6.100: Padlocks and Open in Settings > Vaults; round picture buttons (D-071)
// v0.6.92: Exact sizes (D-069)
// v0.6.86: What the audit says under a password (D-065)
// v0.5.82: A double click copies, a right click opens the menu (D-062)
// v0.0.24: A copy button for the one-time code; Item > Show Passwords (D-039)
// v0.0.17: Initial release (D-033)

// One field's row in an item's card (D-033): the label at the right in grey,
// the value beside it (as dots while hidden, a link for a web or email
// address), a one-time code with its ring, and the "…" menu.
Item {
    id: row
    required property var details  // the item's view, for its sizes, colours and windows
    required property var modelData
    required property int index
    property bool revealed: false
    readonly property string kind: modelData.kind
    // Shown as text by its own Show, or by Item > Show Passwords (D-039).
    readonly property bool shownPlain: revealed || details.revealAll
    readonly property bool isSecret: modelData.sensitive === true && VaultController.hideSensitive && !shownPlain
    readonly property bool isLink: (kind === "url" && /^https?:\/\//i.test(modelData.value)) || kind === "email"
    readonly property string code: { details.tick; return kind === "totp" ? VaultController.oneTimeCode(modelData.value) : "" }
    readonly property int secondsLeft: { details.tick; return kind === "totp" ? VaultController.oneTimeCodeSecondsLeft(modelData.value) : 0 }
    width: parent ? parent.width : 0
    // What the audit says of a password (D-065).
    readonly property var remarks: kind === "password" && VaultController.audit
                                   ? VaultController.auditRemarks(details.itemId, modelData.uid || 0) : []
    readonly property real remarksHeight: remarks.length > 0 ? remarkColumn.implicitHeight + 6 * CScale.factor : 0
    readonly property real nameRoom: details.namesAbove ? nameText.implicitHeight + 6 * CScale.factor : 0
    implicitHeight: Math.max(details.rowHeight, nameText.implicitHeight + 24 * CScale.factor,
                             nameRoom + valueText.implicitHeight + remarksHeight + 24 * CScale.factor)

    HoverHandler { id: hover }
    readonly property string toCopy: kind === "totp" ? code : modelData.value
    // A field copied is a use of its item (D-081).
    function copy(text) {
        VaultController.copyToClipboard(text)
        VaultController.usedItem(details.itemId)
    }
    // A double click copies the value, a right click opens the "…" menu
    // (D-062); a link opens with its own click.
    TapHandler {
        acceptedButtons: Qt.LeftButton
        onDoubleTapped: if (valueText.hoveredLink === "") row.copy(row.toCopy)
    }
    TapHandler {
        acceptedButtons: Qt.RightButton
        onTapped: rowMenu.popup()
    }
    Rectangle {
        anchors.fill: parent
        anchors.margins: 1
        radius: Math.round(5 * CScale.factor)
        color: CStyle.colours.selectionBackground
        opacity: hover.hovered ? 0.08 : 0
    }
    Rectangle {
        visible: row.index > 0
        width: parent.width
        height: 1
        color: details.lineColour
    }
    // Where the name stands beside the value: Qt's own centering, to the pixel.
    Item {
        id: centered
        height: nameText.height
        anchors.verticalCenter: parent.verticalCenter
    }
    // On two lines when it is too long for one, "…" after that; larger text takes more lines.
    CText {
        id: nameText
        objectName: "fieldName"
        text: row.modelData.name
        textFormat: Text.PlainText
        horizontalAlignment: details.namesAbove ? Text.AlignLeft : Text.AlignRight
        opacity: 0.7
        wrapMode: Text.Wrap
        maximumLineCount: CScale.textGrowth > 1 ? 5 : 2
        elide: Text.ElideRight
        x: details.namesAbove ? valueText.x : 0
        // One rule for both: an anchor taken away while the item shows would leave the name where it was.
        y: details.namesAbove ? 12 * CScale.factor : centered.y
        width: details.namesAbove ? valueText.width : details.labelWidth
    }
    CText {
        id: valueText
        objectName: "fieldValue"
        x: details.namesAbove ? 12 * CScale.factor : details.labelWidth + 24 * CScale.factor
        // Never under the copy button: 78 from the right edge, 114 beside a ring.
        width: parent.width - x - (row.kind === "totp" ? 126 + CScale.moreLine : 94) * CScale.factor
        anchors.verticalCenter: row.kind === "multiline" ? undefined : parent.verticalCenter
        anchors.verticalCenterOffset: (row.nameRoom - row.remarksHeight) / 2
        y: row.kind === "multiline" ? 12 * CScale.factor + row.nameRoom : 0
        text: row.isSecret ? "••••••••"
              : row.kind === "totp" ? (row.code.length === 6 ? row.code.slice(0, 3) + " " + row.code.slice(3) : row.code)
              : row.isLink ? details.link(row.kind === "email" ? "mailto:" + row.modelData.value : row.modelData.value,
                                              row.modelData.value)
              : row.modelData.value
        textFormat: row.isLink && !row.isSecret ? Text.RichText : Text.PlainText
        linkColor: CStyle.colours.textLink
        font.family: row.modelData.sensitive && row.shownPlain ? "Noto Sans Mono" : CScale.font.family
        wrapMode: Text.Wrap
        onLinkActivated: function(address) {
            Qt.openUrlExternally(address)
            if (row.kind === "url")
                VaultController.usedItem(details.itemId) // its website opened (D-081)
        }
        HoverHandler {
            enabled: valueText.textFormat === Text.RichText
            cursorShape: Qt.PointingHandCursor
        }
    }
    Column {
        id: remarkColumn
        objectName: "auditRemarks"
        visible: row.remarks.length > 0
        x: valueText.x
        width: valueText.width
        anchors.top: valueText.bottom
        anchors.topMargin: 6 * CScale.factor
        spacing: 6 * CScale.factor
        Repeater {
            model: row.remarks
            delegate: CText {
                id: remark
                required property var modelData
                readonly property bool opens: modelData.kind === "reused"
                width: remarkColumn.width
                readonly property string address: "items"
                text: opens ? details.link(address, modelData.text) : modelData.text
                textFormat: opens ? Text.RichText : Text.PlainText
                color: CStyle.colours.textAlarm
                linkColor: color
                wrapMode: Text.Wrap
                onLinkActivated: sameMenu.popup()
                HoverHandler {
                    enabled: remark.opens
                    cursorShape: Qt.PointingHandCursor
                }
                // The other items with this password.
                CMenu {
                    id: sameMenu
                    Instantiator {
                        model: remark.modelData.items || []
                        delegate: CMenuItem {
                            required property var modelData
                            text: CMnemonics.escaped(modelData.title)
                            onTriggered: details.itemRequested(modelData.id)
                        }
                        onObjectAdded: function(index, object) { sameMenu.insertItem(index, object) }
                        onObjectRemoved: function(index, object) { sameMenu.removeItem(object) }
                    }
                }
            }
        }
        AuditSource {
            visible: row.remarks.some(function(one) { return one.kind === "leaked" || one.kind === "breached" })
        }
    }
    // The value copied with one click, as a whole and also while it is hidden;
    // directly left of the three dots, or of a code's ring (D-039).
    PictureButton {
        objectName: "copyButton"
        visible: hover.hovered && row.toCopy !== ""
        icon.source: "qrc:/icons/copy.svg"
        icon.color: CStyle.colours.buttonText
        anchors.right: ring.visible ? ring.left : menuButton.left
        anchors.rightMargin: 6 * CScale.factor
        anchors.verticalCenter: parent.verticalCenter
        onClicked: row.copy(row.toCopy)
        CToolTip { visible: parent.hovered; text: qsTr("Copy") }
    }
    // The seconds the one-time code has left, as a ring, red at the end.
    Item {
        id: ring
        visible: row.kind === "totp" && row.code !== ""
        width: (26 + CScale.moreLine) * CScale.factor
        height: width
        anchors.right: menuButton.left
        anchors.rightMargin: 12 * CScale.factor
        anchors.verticalCenter: parent.verticalCenter
        Canvas {
            anchors.fill: parent
            readonly property int seconds: row.secondsLeft
            readonly property color good: OwnColours.good(CStyle.colours)
            onSecondsChanged: requestPaint()
            onGoodChanged: requestPaint()
            onPaint: {
                const context = getContext("2d")
                context.reset()
                context.lineWidth = 2
                context.strokeStyle = CStyle.colours.fieldBorder
                context.beginPath()
                context.arc(width / 2, height / 2, width / 2 - 2, 0, 2 * Math.PI)
                context.stroke()
                context.strokeStyle = seconds <= 5 ? CStyle.colours.textAlarm : good
                context.beginPath()
                context.arc(width / 2, height / 2, width / 2 - 2, -Math.PI / 2, -Math.PI / 2 + 2 * Math.PI * seconds / 30)
                context.stroke()
            }
        }
        CText {
            anchors.centerIn: parent
            text: row.secondsLeft
            font.pointSize: CScale.font.pointSize * 0.7
        }
    }
    PictureButton {
        id: menuButton
        objectName: "rowMenuButton"
        dots: true
        menuOpen: rowMenu.visible
        anchors.right: parent.right
        anchors.rightMargin: 12 * CScale.factor
        anchors.verticalCenter: parent.verticalCenter
        onClicked: rowMenu.popup(this, 0, height)
        CMenu {
            id: rowMenu
            T.Action {
                text: qsTr("Copy")
                onTriggered: row.copy(row.toCopy)
            }
            CMenuItem {
                text: row.revealed ? qsTr("Hide") : qsTr("Show")
                visible: row.modelData.sensitive === true && VaultController.hideSensitive
                height: visible ? implicitHeight : 0
                onTriggered: row.revealed = !row.revealed
            }
            CMenuItem {
                objectName: "historyItem"
                text: qsTr("History")
                visible: (row.modelData.history || []).length > 0
                height: visible ? implicitHeight : 0
                onTriggered: details.showHistory(row.modelData)
            }
        }
    }
}
