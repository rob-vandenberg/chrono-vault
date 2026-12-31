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
// StorageWindow.qml 2.1.157

// --- Version history ----------------------------------------------------
// v2.1.157: The spacing standard: every gap 6, 12, 18 or 24 (D-093)
// v2.0.156: Its texts and sizes follow the font scaling
// v2.0.152: The library's own icon parts in place of Qt's private ones
// v2.0.151: On the Chrono Quick Library
// v1.1.136: Find vault… and a vault not found (D-086)
// v1.0.134: The vaults' names follow a rename (D-084)
// v0.8.120: Create a vault and Move a vault exactly as large as their tiles; only Open a vault remembers its size (D-082)
// v0.8.117: A cloud vault's line shows its account; the line was empty (arg takes one value in QML) (D-080 point 20)
// v0.8.115: One tile per storage of the build; any storage named in the vault lines (D-080)
// v0.7.111: Your vaults show where each is kept (D-079)
// v0.7.109: Create a vault and Move a vault in the look of Open a vault
// v0.7.108: Opening: "Open a vault", your vaults on top, the storage locations in one row (D-077)
// v0.6.97: A long text breaks in a window of normal width (D-061)
// v0.6.92: Exact sizes (D-069)
// v0.5.75: "move": where a vault is moved to (D-060)
// v0.3.63: Local at the top, Cloud below it (the owner)
// v0.3.62: Initial release (D-057)

// Where a vault is kept, as the reference program asks it: a tile per
// storage, a large icon above its name, in two groups (ref, D-057). The
// storages still to come get their tiles when they are built.
DialogWindow {
    id: storageWindow
    objectName: "storageWindow"
    memoryName: "storage2"

    // "new", "open" or "move".
    property string mode: "new"
    // Opening: the vaults Chrono Vault knows on top (the owner, D-077); not
    // where they are listed already, as the start-up page's list.
    property bool withVaults: true
    readonly property bool opening: mode === "open"
    // Known, and not the one open now.
    readonly property var known: VaultController.vaults.filter(function(file) {
        return !(file === VaultController.vaultPath && VaultController.state === VaultController.Unlocked)
    })
    readonly property bool listShown: opening && withVaults && known.length > 0
    property string selected: ""

    signal chosen(string storage) // "webdav" or "device"
    signal vaultChosen(string vaultFile)

    // Only Open a vault, whose list grows, keeps the size the person gave it;
    // Create and Move are exactly as large as their tiles (the owner, D-079).
    fitsContent: !opening
    spareHeight: opening && listShown ? vaultList.Layout.preferredHeight - vaultList.Layout.minimumHeight : 0
    title: opening ? qsTr("Open a vault") : mode === "move" ? qsTr("Move a vault")
         : mode === "find" ? qsTr("Find a vault") : qsTr("Create a vault")
    standardButtons: CStandardButton.Cancel
    defaultItem: listShown ? openChosen : null
    ownAtRight: CButton {
        id: openChosen
        objectName: "openChosenButton"
        visible: storageWindow.listShown
        text: qsTr("OK")
        enabled: storageWindow.selected !== "" && VaultController.foundVaults.indexOf(storageWindow.selected) >= 0
        onClicked: storageWindow.openSelected()
    }
    // The keyboard in the list from the start: arrows choose, Enter opens (D-077).
    onVisibleChanged: {
        if (!visible)
            return
        selected = ""
        if (listShown)
            Qt.callLater(function() { vaultList.forceActiveFocus() })
    }

    function openSelected() {
        if (selected === "" || VaultController.foundVaults.indexOf(selected) < 0)
            return
        const file = selected
        accept()
        vaultChosen(file)
    }

    component Tile: T.AbstractButton {
        id: tile
        property string iconSource
        implicitWidth: 132 * CScale.textGrowth * CScale.factor
        implicitHeight: tileColumn.implicitHeight + 20 * CScale.factor
        hoverEnabled: true
        activeFocusOnTab: true
        Keys.onReturnPressed: clicked()
        Keys.onEnterPressed: clicked()
        background: Rectangle {
            radius: Math.round(8 * CScale.factor)
            color: tile.down ? Qt.darker(CStyle.colours.selectionBackground, 1.2)
                 : tile.hovered || tile.activeFocus ? CStyle.colours.selectionBackground : "transparent"
            opacity: tile.hovered || tile.activeFocus || tile.down ? 0.35 : 1
        }
        contentItem: Item {}
        CExactColumn {
            id: tileColumn
            anchors.centerIn: parent
            gap: 8 * CScale.factor
            Image {
                source: tile.iconSource
                sourceSize: Qt.size(Math.round(48 * CScale.factor), Math.round(48 * CScale.factor))
                Layout.preferredWidth: Math.round(48 * CScale.factor)
                Layout.preferredHeight: Math.round(48 * CScale.factor)
                Layout.alignment: Qt.AlignHCenter
            }
            CText {
                text: tile.text
                horizontalAlignment: Text.AlignHCenter
                Layout.alignment: Qt.AlignHCenter
            }
        }
    }

    function choose(storage) {
        accept()
        chosen(storage)
    }

    component OpenDeviceTile: Tile {
        objectName: "openDeviceTile"
        text: qsTr("This Device")
        iconSource: "qrc:/icons/storage-device.svg"
        onClicked: storageWindow.choose("device")
    }
    // One tile per cloud storage this build has (D-080).
    component OpenStorageTile: Tile {
        required property var modelData
        objectName: "open" + modelData.identifier + "Tile"
        text: modelData.name
        iconSource: modelData.tile
        onClicked: storageWindow.choose(modelData.kind)
    }

    // Opening: your vaults, then the storage locations in one row (the owner's
    // design, D-077). The list takes what room the window has beyond the tiles.
    CExactColumn {
        visible: storageWindow.opening
        gap: 6 * CScale.factor
        Layout.preferredWidth: 560 * CScale.textGrowth * CScale.factor
        Layout.fillWidth: true
        Layout.fillHeight: true

        CText {
            visible: storageWindow.listShown
            text: qsTr("Your vaults")
            font.pointSize: CScale.font.pointSize + 3
        }
        ListView {
            id: vaultList
            objectName: "knownVaults"
            visible: storageWindow.listShown
            clip: true
            spacing: 6 * CScale.factor
            model: storageWindow.listShown ? storageWindow.known : []
            boundsBehavior: Flickable.StopAtBounds
            T.ScrollBar.vertical: CScrollBar { id: vaultsBar }
            readonly property real rowHeight: (64 + 2 * CScale.moreLine) * CScale.factor
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.minimumHeight: visible ? rowHeight * Math.min(count, 2) : 0
            Layout.preferredHeight: visible ? Math.min(count, 4) * (rowHeight + spacing) - spacing : 0
            Keys.onReturnPressed: storageWindow.openSelected()
            Keys.onEnterPressed: storageWindow.openSelected()
            Keys.onUpPressed: storageWindow.selected = model[Math.max(0, model.indexOf(storageWindow.selected) - 1)] || ""
            Keys.onDownPressed: storageWindow.selected = model[Math.min(count - 1, model.indexOf(storageWindow.selected) + 1)] || ""
            delegate: Rectangle {
                id: knownRow
                required property string modelData
                readonly property var place: VaultController.vaultPlace(modelData)
                readonly property bool found: VaultController.foundVaults.indexOf(modelData) >= 0
                readonly property string name: VaultController.vaultNameOf(modelData, VaultController.vaultNamesRevision)
                objectName: "knownVault_" + name
                width: ListView.view.width - (vaultsBar.visible ? vaultsBar.width : 0)
                height: vaultList.rowHeight
                radius: Math.round(6 * CScale.factor)
                color: storageWindow.selected === modelData ? Qt.alpha(CStyle.colours.selectionBackground, 0.45)
                                                            : CStyle.colours.fieldBackground
                border.color: CStyle.colours.fieldBorder
                TapHandler {
                    enabled: knownRow.found
                    onTapped: {
                        storageWindow.selected = knownRow.modelData
                        vaultList.forceActiveFocus()
                    }
                    onDoubleTapped: {
                        storageWindow.selected = knownRow.modelData
                        storageWindow.openSelected()
                    }
                }
                CExactRow {
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.margins: 12 * CScale.factor
                    gap: 6 * CScale.factor
                    // Where it is kept: a places picture in the text colour (the owner, D-079).
                    CIconText {
                        icon.source: knownRow.place.placePicture
                        icon.color: CStyle.colours.text
                        icon.width: Math.round(32 * CScale.factor)
                        icon.height: Math.round(32 * CScale.factor)
                        Layout.preferredWidth: Math.round(32 * CScale.factor)
                        Layout.preferredHeight: Math.round(32 * CScale.factor)
                        Layout.alignment: Qt.AlignVCenter
                    }
                    CExactColumn {
                        Layout.fillWidth: true
                        gap: 2 * CScale.factor
                        CExactRow {
                            gap: 6 * CScale.factor
                            Layout.fillWidth: true
                            CText {
                                text: knownRow.name
                                textFormat: Text.PlainText
                                font.bold: true
                                font.strikeout: !knownRow.found
                                elide: Text.ElideRight
                                Layout.maximumWidth: implicitWidth
                                Layout.fillWidth: true
                            }
                            Image {
                                visible: knownRow.modelData === VaultController.primaryVault
                                source: "qrc:/icons/crown.svg"
                                sourceSize: Qt.size(Math.round(18 * CScale.factor), Math.round(18 * CScale.factor))
                                Layout.preferredWidth: Math.round(18 * CScale.factor)
                                Layout.preferredHeight: Math.round(18 * CScale.factor)
                            }
                            Padlock {
                                visible: knownRow.found
                                vaultFile: knownRow.modelData
                                paper: CStyle.colours.fieldBackground
                                ink: CStyle.colours.text
                                Layout.preferredWidth: Math.round(wide)
                                Layout.preferredHeight: Math.round(18 * CScale.factor)
                            }
                            Item { Layout.fillWidth: true }
                            CText {
                                visible: !knownRow.found
                                text: qsTr("Not found")
                                color: CStyle.colours.textAlarm
                            }
                        }
                        CText {
                            objectName: "knownPlace_" + knownRow.name
                            text: knownRow.place.inCloud
                                  ? (knownRow.place.account ? qsTr("%1: %2").arg(knownRow.place.storageName).arg(knownRow.place.account)
                                                            : knownRow.place.storageName)
                                    + (knownRow.place.lastSynced ? "   " + qsTr("Last synchronized: %1").arg(knownRow.place.lastSynced) : "")
                                  : qsTr("This computer: %1").arg(knownRow.place.address)
                            textFormat: Text.PlainText
                            opacity: 0.7
                            elide: Text.ElideMiddle
                            Layout.fillWidth: true
                        }
                    }
                }
            }
        }
        CText {
            text: qsTr("Storage locations")
            font.pointSize: CScale.font.pointSize + 3
            Layout.topMargin: storageWindow.listShown ? 12 * CScale.factor : 0
        }
        CExactRow {
            visible: CScale.textGrowth <= 1
            gap: 6 * CScale.factor
            OpenDeviceTile {}
            Repeater {
                model: VaultController.storages
                OpenStorageTile {}
            }
        }
        // Larger text: the tiles that have no room in the row go on at a next one.
        Flow {
            visible: CScale.textGrowth > 1
            spacing: 6 * CScale.factor
            Layout.fillWidth: true
            OpenDeviceTile {}
            Repeater {
                model: VaultController.storages
                OpenStorageTile {}
            }
        }
    }

    CExactColumn {
        visible: !storageWindow.opening
        gap: 6 * CScale.factor
        Layout.fillWidth: true

        // As Open a vault: one row of storage locations (the owner, 0.7.109).
        CText {
            text: qsTr("Storage locations")
            font.pointSize: CScale.font.pointSize + 3
        }
        CExactRow {
            gap: 6 * CScale.factor
            Tile {
                objectName: "deviceTile"
                text: qsTr("This Device")
                iconSource: "qrc:/icons/storage-device.svg"
                onClicked: storageWindow.choose("device")
            }
            Repeater {
                model: VaultController.storages
                Tile {
                    required property var modelData
                    objectName: modelData.identifier.charAt(0).toLowerCase() + modelData.identifier.slice(1) + "Tile"
                    text: modelData.name
                    iconSource: modelData.tile
                    onClicked: storageWindow.choose(modelData.kind)
                }
            }
        }
    }
}
