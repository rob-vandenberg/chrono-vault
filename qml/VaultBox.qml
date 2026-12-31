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
// VaultBox.qml 2.1.157

// --- Version history ----------------------------------------------------
// v2.1.157: The spacing standard: every gap 6, 12, 18 or 24 (D-093)
// v2.0.156: Its texts and sizes follow the font scaling
// v2.0.152: The library's own icon parts in place of Qt's private ones
// v2.0.151: On the Chrono Quick Library
// v1.1.136: Find vault… and a vault not found (D-086)
// v1.0.134: The vaults' names follow a rename (D-084)
// v0.8.120: large false: a field as in every dialog (D-082)
// v0.8.115: The places picture and name of any storage (D-080)
// v0.7.108: The primary's crown in the list and the field (D-077)
// v0.6.106: Close and Lock per vault; the primary first; back to the vault after a lock (D-075)
// v0.6.105: Another primary vault; Remember my credentials; Open, Closed, Locked (D-074)
// v0.6.103: Initial release (D-073)

// The large field that shows a vault, with its list: the start-up page's and the
// standard dialog's (the owner, D-058, D-073).
CDropDown {
    id: vaultBox
    // The vaults it lists, the one it shows; a last entry to open another; "last
    // used" at the one shown; padlocks; with false only a name, not a list.
    property var listed: []
    property string shown: ""
    property bool withOther: false
    property bool withLastUsed: false
    property bool withPadlocks: false
    property bool isList: true
    // Instead of a vault's name and picture: a server's.
    property string otherName: ""
    property string otherPicture: "qrc:/icons/places-webdav.svg"
    readonly property string other: "\u0001other"
    // false: a field as in every dialog, its normal text and height (D-082);
    // true: the unlock page's large one.
    property bool large: true
    readonly property real pictureSize: Math.round((large ? 24 : 16) * CScale.factor)
    model: withOther ? listed.concat([other]) : listed
    currentIndex: listed.indexOf(shown)
    font.pointSize: CScale.font.pointSize + (large ? 4 : 0)
    enabled: isList
    indicator.visible: isList
    function placeOf(vaultFile) {
        const place = VaultController.vaultPlace(vaultFile)
        if (!place.inCloud)
            return qsTr("this computer")
        if (!place.onWebDav)
            return place.storageName
        const host = String(place.address).replace(/^[a-z]+:\/\//i, "").split("/")[0]
        return host.toLowerCase().indexOf("pcloud") >= 0 ? qsTr("pCloud") : host
    }
    function iconOf(vaultFile) {
        return VaultController.vaultPlace(vaultFile).placePicture
    }
    contentItem: CExactRow {
        gap: 8 * CScale.factor
        Item { Layout.preferredWidth: (vaultBox.large ? 6 : 0) * CScale.factor }
        // A places picture, one colour in the text colour (the owner, D-079).
        CIconText {
            icon.source: vaultBox.otherName !== "" ? vaultBox.otherPicture : vaultBox.iconOf(vaultBox.shown)
            icon.color: CStyle.colours.buttonText
            icon.width: vaultBox.pictureSize
            icon.height: vaultBox.pictureSize
            Layout.preferredWidth: vaultBox.pictureSize
            Layout.preferredHeight: vaultBox.pictureSize
        }
        CText {
            text: vaultBox.otherName !== "" ? vaultBox.otherName : VaultController.vaultNameOf(vaultBox.shown, VaultController.vaultNamesRevision)
            opacity: 1
            textFormat: Text.PlainText
            elide: Text.ElideRight
            Layout.maximumWidth: implicitWidth
            Layout.fillWidth: true
        }
        // The primary's crown (the owner, D-077).
        Image {
            objectName: "boxCrown"
            visible: vaultBox.otherName === "" && vaultBox.shown !== "" && vaultBox.shown === VaultController.primaryVault
            source: "qrc:/icons/crown.svg"
            sourceSize: Qt.size(Math.round(18 * CScale.factor), Math.round(18 * CScale.factor))
            Layout.preferredWidth: Math.round(18 * CScale.factor)
            Layout.preferredHeight: Math.round(18 * CScale.factor)
        }
        Item { Layout.fillWidth: true }
    }
    // Rounded, as the owner's design.
    background: Rectangle {
        radius: vaultBox.large ? Math.round(8 * CScale.factor) : 2
        color: CStyle.colours.fieldBackground
        border.color: vaultBox.activeFocus ? CStyle.colours.selectionBackground : CStyle.colours.fieldBorder
    }
    // The list opens below the field, as big as it, in a rounded frame
    // (the mockup the owner chose).
    popup: T.Popup {
        // Below the field, scrolling when the room below is short; in a small
        // window as far up as it needs.
        readonly property real fromTop: vaultBox.Window.window && visible ? vaultBox.mapToItem(null, 0, 0).y : 0
        readonly property real inside: vaultBox.Window.window ? vaultBox.Window.window.height : 0
        readonly property real below: inside - fromTop - vaultBox.height - 12 * CScale.factor
        readonly property bool fits: below >= Math.min(contentItem.implicitHeight + 2, 180 * CScale.factor)
        implicitHeight: Math.min(contentItem.implicitHeight + 2, fits ? below : inside - 12 * CScale.factor)
        y: fits ? vaultBox.height + 6 * CScale.factor
                : Math.min(vaultBox.height + 6 * CScale.factor, inside - fromTop - implicitHeight - 6 * CScale.factor)
        width: vaultBox.width
        padding: 1
        margins: 0
        background: Rectangle {
            radius: Math.round(8 * CScale.factor)
            color: CStyle.colours.menuBackground // as every pop-up (D-067)
            border.color: CStyle.colours.fieldBorder
        }
        contentItem: ListView {
            clip: true
            boundsBehavior: Flickable.StopAtBounds // no bounce (the owner, D-046)
            T.ScrollBar.vertical: CScrollBar { id: listBar }
            implicitHeight: contentHeight
            model: vaultBox.popup.visible ? vaultBox.delegateModel : null
            currentIndex: vaultBox.highlightedIndex
        }
    }
    delegate: CListRow {
        id: vaultRow
        required property string modelData
        required property int index
        readonly property bool isOther: modelData === vaultBox.other
        readonly property bool missing: !isOther && VaultController.foundVaults.indexOf(modelData) < 0
        objectName: isOther ? "openOrCreateAnother" : "unlockVault_" + VaultController.vaultNameOf(modelData, VaultController.vaultNamesRevision)
        width: vaultBox.width - 2 - (listBar.visible ? listBar.width : 0)
        height: (isOther ? 48 + CScale.moreLine : 60 + 2 * CScale.moreLine) * CScale.factor
        font: vaultBox.font
        // A vault not found can be chosen: what now is asked (D-086).
        highlighted: vaultBox.highlightedIndex === index
        background: Rectangle {
            // In high contrast a frame: on half of its strong color the padlock and the words can't be read well.
            readonly property bool framed: CStyle.colours.isHighContrast
            color: !vaultRow.highlighted ? "transparent" : framed ? CStyle.colours.hoverFill : CStyle.colours.selectionBackground
            opacity: vaultRow.highlighted && !framed ? 0.5 : 1
            border.width: vaultRow.highlighted && framed ? 2 : 0
            border.color: CStyle.colours.focusRing
            radius: Math.round(6 * CScale.factor)
            // A line above "Open or create another vault…".
            Rectangle {
                visible: vaultRow.isOther
                anchors.top: parent.top
                width: parent.width
                height: 1
                color: CStyle.colours.fieldBorder
            }
        }
        contentItem: CExactRow {
            gap: 10 * CScale.factor
            CIconText {
                visible: !vaultRow.isOther
                icon.source: vaultRow.isOther ? "" : vaultBox.iconOf(vaultRow.modelData)
                icon.color: CStyle.colours.buttonText
                icon.width: Math.round(24 * CScale.factor)
                icon.height: Math.round(24 * CScale.factor)
                Layout.preferredWidth: Math.round(24 * CScale.factor)
                Layout.preferredHeight: Math.round(24 * CScale.factor)
            }
            CText {
                visible: vaultRow.isOther
                text: "+"
                font: vaultBox.font
                horizontalAlignment: Text.AlignHCenter
                Layout.preferredWidth: 24 * CScale.factor
            }
            CExactColumn {
                gap: 0
                Layout.fillWidth: true
                CExactRow {
                    gap: 6 * CScale.factor
                    Layout.fillWidth: true
                CText {
                    text: vaultRow.isOther ? qsTr("Open another vault…") : VaultController.vaultNameOf(vaultRow.modelData, VaultController.vaultNamesRevision)
                    textFormat: Text.PlainText
                    font.pointSize: vaultBox.font.pointSize
                    font.strikeout: vaultRow.missing
                    opacity: vaultRow.missing ? 0.45 : vaultRow.isOther ? 0.8 : 1
                    elide: Text.ElideRight
                    Layout.maximumWidth: implicitWidth
                    Layout.fillWidth: true
                }
                Image {
                    objectName: "rowCrown"
                    visible: !vaultRow.isOther && vaultRow.modelData === VaultController.primaryVault
                    source: "qrc:/icons/crown.svg"
                    sourceSize: Qt.size(Math.round(18 * CScale.factor), Math.round(18 * CScale.factor))
                    Layout.preferredWidth: Math.round(18 * CScale.factor)
                    Layout.preferredHeight: Math.round(18 * CScale.factor)
                }
                Item { Layout.fillWidth: true }
                }
                // Where it is kept, so two vaults of one name are told apart.
                CText {
                    visible: !vaultRow.isOther
                    text: vaultRow.isOther ? "" : vaultBox.placeOf(vaultRow.modelData)
                    textFormat: Text.PlainText
                    opacity: 0.6
                    elide: Text.ElideRight
                    Layout.fillWidth: true
                }
            }
            Padlock {
                objectName: "listPadlock"
                visible: vaultBox.withPadlocks && !vaultRow.isOther
                vaultFile: vaultRow.modelData
                paper: CStyle.colours.buttonTop
                ink: CStyle.colours.buttonText
                Layout.preferredWidth: Math.round(wide)
                Layout.preferredHeight: Math.round(18 * CScale.factor)
            }
            CText {
                visible: !vaultRow.isOther && (vaultRow.missing || (vaultBox.withLastUsed && vaultRow.modelData === VaultController.lastUsedVault))
                text: vaultRow.missing ? qsTr("not found") : qsTr("last used")
                opacity: 0.7
            }
        }
    }
}
