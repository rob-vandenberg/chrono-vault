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
import QtQuick.Templates as T

// --- Version ------------------------------------------------------------
// CAboutBox.qml 0.0.25

// --- Version history ----------------------------------------------------
// v0.0.25: 6 between the button and the answer; the scroll bar has its own width
// v0.0.14: Its texts follow the font scaling, and its lines and buttons have room for them
// v0.0.2: Initial release

// The About box of a program: the icon, name and version, copyright and link, the license to read, Check for Update with its answer
// beside it, and Close. It can be made larger, and keeps its size and place.
CDialogWindow {
    id: box
    title: qsTr("About %1").arg(CProgram.name)
    placeKey: "about-window"
    isBlocking: true
    isForgetting: false
    edge: 18 * CScale.factor
    contentGap: 0
    firstSize: Qt.size(640, 480)
    smallestSize: Qt.size(640, 480)
    firstItem: license
    // False for a program without updates.
    property bool checksForUpdate: CProgram.updater !== null
    property alias answer: answerText.text
    readonly property CUpdater updater: CProgram.updater

    CExactRow {
        gap: 18 * CScale.factor
        Layout.fillWidth: true
        Image {
            source: CProgram.icon
            sourceSize: Qt.size(Math.round(80 * CScale.factor), Math.round(80 * CScale.factor))
            Layout.preferredWidth: 80 * CScale.factor
            Layout.preferredHeight: 80 * CScale.factor
            Accessible.ignored: true
        }
        // The first line at the top of the icon, the last at its bottom.
        Item {
            Layout.fillWidth: true
            Layout.preferredHeight: Math.max(80 * CScale.factor, nameLine.implicitHeight + rightsLine.implicitHeight + (link.visible ? link.implicitHeight : 0))
            CText { id: nameLine; text: CProgram.name + " " + CProgram.version; font.pixelSize: 20 + CScale.morePixels; font.bold: true; textFormat: Text.PlainText }
            CText {
                id: rightsLine
                text: "Copyright © " + CProgram.firstReleaseYear + " Rob Vandenberg"
                font.pixelSize: 15 + CScale.morePixels
                y: link.visible ? Math.max(Math.min((parent.height - height) / 2, link.y - height), nameLine.height) : parent.height - height
            }
            CText {
                id: link
                visible: CProgram.repositoryUrl !== ""
                // A link longer than the room goes on in a next line.
                width: Math.min(Math.ceil(implicitWidth), parent.width)
                wrapMode: Text.WrapAnywhere
                text: "<a href=\"%1\">%1</a>".arg(CProgram.repositoryUrl)
                textFormat: Text.StyledText
                font.pixelSize: 15 + CScale.morePixels
                anchors.bottom: parent.bottom
                activeFocusOnTab: true
                Accessible.role: Accessible.Link
                Accessible.name: CProgram.repositoryUrl
                Keys.onReturnPressed: CProgram.openRepository()
                Keys.onSpacePressed: CProgram.openRepository()
                onLinkActivated: CProgram.openRepository()
                Rectangle {
                    visible: link.activeFocus
                    anchors.fill: parent
                    anchors.margins: -2
                    color: "transparent"
                    border.color: box.CStyle.colours.focusRing
                    border.width: box.CStyle.colours.isHighContrast ? 2 : 1
                }
            }
        }
    }
    Item { Layout.preferredHeight: 18 * CScale.factor; implicitWidth: 1 }
    CExactRow {
        gap: 6 * CScale.factor
        Layout.fillWidth: true
        Layout.fillHeight: true
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            radius: 4 * CScale.factor
            color: box.CStyle.colours.fieldBackground
            border.color: license.activeFocus ? box.CStyle.colours.focusRing : box.CStyle.colours.groupBorder
            border.width: license.activeFocus && box.CStyle.colours.isHighContrast ? 2 : 1
            Flickable {
                id: page
                anchors.fill: parent
                anchors.margins: 12 * CScale.factor + 1
                clip: true
                boundsBehavior: Flickable.StopAtBounds
                contentHeight: license.height * CScale.factor
                T.ScrollBar.vertical: bar
                function go(by) { contentY = Math.max(0, Math.min(contentHeight - height, contentY + by)) }
                T.TextArea {
                    id: license
                    readOnly: true
                    selectByMouse: true
                    text: CProgram.licenseText
                    textFormat: TextEdit.PlainText
                    wrapMode: TextEdit.Wrap
                    width: page.width / CScale.factor
                    height: contentHeight
                    scale: CScale.factor
                    transformOrigin: Item.TopLeft
                    font.pixelSize: 15 + CScale.morePixels
                    color: box.CStyle.colours.fieldText
                    selectionColor: box.CStyle.colours.selectionBackground
                    selectedTextColor: box.CStyle.colours.selectionText
                    Accessible.name: qsTr("License")
                    Keys.onPressed: event => {
                        const line = (20 + CScale.lineChange) * CScale.factor
                        const moves = {[Qt.Key_Up]: -line, [Qt.Key_Down]: line, [Qt.Key_PageUp]: line - page.height, [Qt.Key_PageDown]: page.height - line,
                                       [Qt.Key_Home]: -page.contentHeight, [Qt.Key_End]: page.contentHeight}
                        if (moves[event.key] === undefined || (event.modifiers & ~Qt.KeypadModifier))
                            return
                        event.accepted = true
                        page.go(moves[event.key])
                    }
                }
            }
        }
        // Always shown, beside the field.
        CScrollBar {
            id: bar
            policy: T.ScrollBar.AlwaysOn
            Layout.fillHeight: true
        }
    }
    Item { Layout.preferredHeight: 24 * CScale.factor; implicitWidth: 1 }
    CExactRow {
        gap: 6 * CScale.factor
        Layout.fillWidth: true
        CButton {
            visible: box.checksForUpdate && CProgram.repositoryUrl !== ""
            text: qsTr("Check for Update")
            Layout.preferredWidth: Math.max(150 * CScale.factor, implicitWidth)
            Layout.preferredHeight: Math.max(36 * CScale.factor, implicitHeight)
            onClicked: box.updater.checkNow()
        }
        CText {
            id: answerText
            text: box.checksForUpdate && box.updater ? box.updater.answer : ""
            textFormat: Text.PlainText
            wrapMode: Text.Wrap
            Layout.fillWidth: true
            Layout.alignment: Qt.AlignVCenter
        }
        CButton {
            text: CStandardButton.words(CStandardButton.Close)
            isDefault: true
            Layout.preferredWidth: Math.max(100 * CScale.factor, implicitWidth)
            Layout.preferredHeight: Math.max(36 * CScale.factor, implicitHeight)
            onClicked: box.finish(CStandardButton.Close)
        }
    }
    Connections {
        target: box.updater
        enabled: box.visible
        // Asked for here: this window closes, and the update comes forward.
        function onOffered(byHand) { if (byHand) box.finish(null) }
    }
}
