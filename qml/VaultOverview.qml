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
// VaultOverview.qml 2.1.157

// --- Version history ----------------------------------------------------
// v2.1.157: The spacing standard: every gap 6, 12, 18 or 24 (D-093)
// v2.0.156: Its texts and sizes follow the font scaling
// v2.0.154: The place Archive has a text of its own (D-091)
// v2.0.151: On the Chrono Quick Library
// v0.6.92: Exact sizes (D-069)
// v0.6.88: Settings > Categories and Settings > Tags (D-066)
// v0.6.86: The audit above the counts (D-065)
// v0.5.83: Initial release (D-063)

// The right side while no item is focused: the vault's name and its counts,
// each a way to what it counts, under what the audit found.
CScrollView {
    id: overview
    signal filterChosen(string filter)
    signal categoriesRequested()
    signal tagsRequested()
    signal leakSettingRequested()
    readonly property var audit: VaultController.audit
    contentWidth: availableWidth
    // Larger text in a narrow window: one card in a row, so its words stay whole.
    readonly property int cardsBeside: CScale.textGrowth > 1 && availableWidth < 200 * CScale.textGrowth * CScale.factor ? 1 : 2

    component Count: T.AbstractButton {
        id: card
        property int count: 0
        // Words in place of the number, and a colour of its own.
        property string instead: ""
        property color numberColour: CStyle.colours.text
        Layout.fillWidth: true
        Layout.preferredWidth: 160 * CScale.factor
        // Larger text can break in one card and not in the one beside it.
        Layout.fillHeight: CScale.textGrowth > 1
        padding: 14 * CScale.factor
        implicitWidth: implicitContentWidth + leftPadding + rightPadding
        implicitHeight: implicitContentHeight + topPadding + bottomPadding
        hoverEnabled: true
        Accessible.name: text + " " + (instead !== "" ? instead : count)
        Keys.onReturnPressed: clicked()
        Keys.onEnterPressed: clicked()
        readonly property color ink: CStyle.colours.text
        background: Rectangle {
            radius: Math.round(6 * CScale.factor)
            color: Qt.rgba(card.ink.r, card.ink.g, card.ink.b, card.down ? 0.14 : card.hovered ? 0.10 : 0.06)
            border.width: card.visualFocus ? Math.max(1, Math.round(2 * CScale.factor)) : 0
            border.color: CStyle.colours.selectionBackground
        }
        contentItem: CExactColumn {
            gap: 2 * CScale.factor
            CText {
                text: card.text
                opacity: 0.7
                elide: Text.ElideRight
                wrapMode: CScale.textGrowth > 1 ? Text.Wrap : Text.NoWrap
                Layout.fillWidth: true
            }
            CText {
                text: card.instead !== "" ? card.instead : card.count
                color: card.numberColour
                elide: Text.ElideRight
                // Words are no larger than they were, so they fit the card with larger text too.
                font.pointSize: card.instead !== "" && CScale.textGrowth > 1 ? 18 : CScale.font.pointSize + 8
                wrapMode: CScale.textGrowth > 1 ? Text.Wrap : Text.NoWrap
                Layout.fillWidth: true
            }
        }
    }
    // A list of the audit: red with something in it, green without.
    component AuditCard: Count {
        property string list: ""
        property string state: "done"
        readonly property bool known: overview.audit.ready && state === "done"
        objectName: "auditCard_" + list
        count: overview.audit[list]
        instead: count > 0 && overview.audit.ready ? ""
                 : state === "failed" ? qsTr("Not checked")
                 : state === "off" && !VaultController.checkLeaks ? qsTr("Off")
                 : !known ? qsTr("Checking…") : ""
        numberColour: instead !== "" ? CStyle.colours.text : count > 0 ? overview.poor : overview.good
        onClicked: {
            if (instead !== "" && state === "failed")
                VaultController.checkLeaksNow()
            else if (instead !== "" && state === "off")
                overview.leakSettingRequested()
            else
                overview.filterChosen("audit:" + list)
        }
    }
    readonly property color poor: OwnColours.poor(CStyle.colours)
    readonly property color good: OwnColours.good(CStyle.colours)
    readonly property color scoreColour: audit.score >= 90 ? good : audit.score >= 60 ? OwnColours.fair(CStyle.colours) : poor

    function countOf(filter) {
        return VaultController.revision >= 0 ? VaultController.items.countOf(filter) : 0
    }

    CExactColumn {
        width: overview.availableWidth
        gap: 18 * CScale.factor
        CText {
            objectName: "overviewName"
            text: VaultController.vaultName
            textFormat: Text.PlainText
            font.pointSize: CScale.font.pointSize + 6
            elide: Text.ElideRight
            Layout.fillWidth: true
            Layout.margins: 12 * CScale.factor
            Layout.bottomMargin: 0
        }
        // The audit (D-065): the part of the passwords in none of its lists.
        CExactColumn {
            objectName: "auditBlock"
            gap: 6 * CScale.factor
            Layout.fillWidth: true
            Layout.maximumWidth: 640 * CScale.textGrowth * CScale.factor
            Layout.leftMargin: 12 * CScale.factor
            Layout.rightMargin: 12 * CScale.factor
            CExactRow {
                visible: overview.audit.score >= 0
                gap: 12 * CScale.factor
                CText {
                    text: qsTr("Score")
                    font.bold: true
                }
                Rectangle {
                    Layout.fillWidth: true
                    implicitHeight: 10 * CScale.factor
                    radius: height / 2
                    color: Qt.rgba(CStyle.colours.text.r, CStyle.colours.text.g, CStyle.colours.text.b, 0.12)
                    Rectangle {
                        width: parent.width * Math.max(0, overview.audit.score) / 100
                        height: parent.height
                        radius: height / 2
                        color: overview.scoreColour
                    }
                }
                CText {
                    objectName: "auditScore"
                    text: qsTr("%1%").arg(overview.audit.score)
                    color: overview.scoreColour
                    font.bold: true
                    font.pointSize: CScale.font.pointSize + 4
                }
            }
            GridLayout {
                columns: overview.cardsBeside
                uniformCellWidths: true
                columnSpacing: 12 * CScale.factor
                rowSpacing: 12 * CScale.factor
                Layout.fillWidth: true
                AuditCard { text: qsTr("Leaked"); list: "leaked"; state: overview.audit.leakState }
                AuditCard { text: qsTr("Reused"); list: "reused" }
                AuditCard { text: qsTr("Weak"); list: "weak" }
                AuditCard { text: qsTr("Old"); list: "old" }
                AuditCard { text: qsTr("Breached websites"); list: "breached"; state: overview.audit.breachState }
            }
            AuditSource { visible: VaultController.checkLeaks }
        }
        CExactColumn {
            Layout.fillWidth: true
            Layout.maximumWidth: 640 * CScale.textGrowth * CScale.factor
            Layout.leftMargin: 12 * CScale.factor
            Layout.rightMargin: 12 * CScale.factor
            Layout.bottomMargin: 12 * CScale.factor
            CText {
                text: qsTr("Vault")
                font.bold: true
            }
            GridLayout {
                columns: overview.cardsBeside
                uniformCellWidths: true
                columnSpacing: 12 * CScale.factor
                rowSpacing: 12 * CScale.factor
                Layout.fillWidth: true
                Count {
                    objectName: "countItems"
                    text: qsTr("Items")
                    count: overview.countOf("")
                    onClicked: overview.filterChosen("")
                }
                Count {
                    objectName: "countFavorites"
                    text: qsTr("Favorites")
                    count: overview.countOf("favourites")
                    onClicked: overview.filterChosen("favourites")
                }
                Count {
                    objectName: "countCategories"
                    text: qsTr("Categories")
                    count: VaultController.revision >= 0 ? VaultController.categories().length : 0
                    onClicked: overview.categoriesRequested()
                }
                Count {
                    objectName: "countTags"
                    text: qsTr("Tags")
                    count: VaultController.revision >= 0 ? VaultController.tags().length : 0
                    onClicked: overview.tagsRequested()
                }
                Count {
                    objectName: "countArchive"
                    text: qsTr("Archive", "the place")
                    count: overview.countOf("archive")
                    onClicked: overview.filterChosen("archive")
                }
                Count {
                    objectName: "countTrash"
                    text: qsTr("Trash")
                    count: overview.countOf("trash")
                    onClicked: overview.filterChosen("trash")
                }
            }
        }
    }
}
