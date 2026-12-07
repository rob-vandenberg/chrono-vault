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
import QtQuick.Controls
import QtQuick.Layouts

// --- Version ------------------------------------------------------------
// AboutWindow.qml 1.2.147

// --- Version history ----------------------------------------------------
// v1.2.147: The answer of Check for update 16 from the button (section 6)
// v1.2.146: The answer of Check for update at most 360 wide (the owner)
// v1.2.145: Its font 11 points, the rest of the program's 10 (the owner, D-021)
// v1.2.144: Sizes and colours as in section 6 of the application requirements (the owner, D-021)
// v1.2.143: Only the text of our licence file, wrapped to the field (the owner, D-021)
// v0.8.120: Resized by the person, its own size kept (D-082)
// v0.6.94: The main window keeps its size, the others scale along (D-070)
// v0.6.92: Exact sizes (D-069)
// v0.0.39: A normal scroll bar with arrows, beside the text (D-049)
// v0.0.13: Its size includes the title bar and frame (the owner)
// v0.0.12: Its size gives way to a screen too small for it (the owner)
// v0.0.11: Opens at 555 by 440, never smaller; the licences fill it (the owner)
// v0.0.9: The answer of Check for update beside it; a newer version opens the offer (D-024); the name, the
//         copyright and the link to GitHub lined up with the icon (D-021)
// v0.0.8: The licences in a scrollable text area; Check for update at the bottom left (D-021)
// v0.0.7: Text sizes follow the UI scaling (D-023)
// v0.0.5: Initial release

// About Chrono Vault (D-021), opened with F1 for now, as in Chrono Viewer.
DialogWindow {
    id: aboutWindow

    signal checkRequested()

    memoryName: "about"
    // Resized by the person, who finds it at that size again (D-082).
    fitsContent: false
    // The whole window, title bar and frame included, is the size set here
    // (the owner): the frame the desktop draws, known once it is shown, is
    // taken off the inside.
    property size frame: Qt.size(0, 0)
    onFrameSwapped: {
        if (frame.width === 0 && frame.height === 0) {
            const drawn = Appearance.frameOf(this)
            if (drawn.width > 0 || drawn.height > 0)
                frame = drawn
        }
    }
    // The application requirements, section 6 (the owner): its content opens
    // at 689 by 496 and is never smaller, also when a smaller size was
    // remembered from before; only a screen too small for it gives way.
    firstWidth: Math.min(Math.round(689 * Appearance.factor), Appearance.screenRoom(this).width - frame.width)
    firstHeight: Math.min(Math.round(496 * Appearance.factor), Appearance.screenRoom(this).height - frame.height)
    minimumWidth: firstWidth
    minimumHeight: firstHeight
    // 18 around everything and from the icon to the licence field, 24 from
    // the field to the buttons.
    edge: 18 * Appearance.factor
    // Its own font: 11 points at 100%, the program's 10 enlarged (the owner);
    // the UI scaling enlarges it as every font.
    font.pointSize: Appearance.font.pointSize * 11 / 10
    contentGap: 18 * Appearance.factor
    buttonsGap: 24 * Appearance.factor
    // The colours section 6 sets for both themes.
    readonly property bool dark: palette.window.hslLightness < 0.5
    readonly property color linkColour: dark ? "#5A88B5" : "#5E8ABE"
    readonly property color handleColour: dark ? "#707173" : "#A4A4A4"
    readonly property color buttonTop: dark ? "#4B4E52" : "#FEFEFE"
    readonly property color buttonBottom: dark ? "#404347" : "#E4E4E4"
    readonly property color buttonOutline: dark ? "#212224" : "#AFAFAF"
    readonly property color buttonText: dark ? "#E8E8E8" : "#1C1C1C"
    // A button of this window: 36 high, its gradient and outline; the
    // keyboard's button keeps its blue edge, a pressed one is the darker colour.
    component ButtonFace: Rectangle {
        required property Item button
        property real wide: 100
        implicitWidth: Math.round(wide * Appearance.factor)
        implicitHeight: Math.round(36 * Appearance.factor)
        radius: Math.round(2 * Appearance.factor)
        border.width: 1
        border.color: button.visualFocus ? aboutWindow.palette.highlight : aboutWindow.buttonOutline
        gradient: Gradient {
            GradientStop { position: 0; color: aboutWindow.buttonTop }
            GradientStop { position: 1; color: aboutWindow.buttonBottom }
        }
        Rectangle {
            anchors.fill: parent
            anchors.margins: 1
            radius: parent.radius
            visible: parent.button.down
            color: aboutWindow.buttonBottom
        }
    }
    // Close: 100 wide, its text in the buttons' colour.
    standardButtonFace: Component {
        ButtonFace {
            wide: 100
            Component.onCompleted: button.palette.buttonText = Qt.binding(function() { return aboutWindow.buttonText })
        }
    }
    title: qsTr("About Chrono Vault")
    standardButtons: Dialog.Close

    // The icon with the name, the version and the copyright beside it.
    ExactRow {
        gap: 18 * Appearance.factor
        Layout.fillWidth: true

        Image {
            objectName: "aboutIcon"
            source: "qrc:/icons/chrono-vault.svg"
            sourceSize: Qt.size(Math.round(80 * Appearance.factor), Math.round(80 * Appearance.factor))
            Layout.preferredWidth: Math.round(80 * Appearance.factor)
            Layout.preferredHeight: Math.round(80 * Appearance.factor)
            Layout.alignment: Qt.AlignTop
        }
        // The name at the top of the icon, the link at its bottom, the
        // copyright exactly in the middle between them.
        Item {
            id: heading
            Layout.fillWidth: true
            Layout.preferredHeight: Math.max(80 * Appearance.factor, nameLine.height + copyrightLine.height + siteLine.height)
            implicitWidth: Math.max(nameLine.implicitWidth, copyrightLine.implicitWidth, siteLine.implicitWidth)
            Layout.alignment: Qt.AlignTop

            Label {
                id: nameLine
                objectName: "nameLine"
                anchors.top: parent.top
                text: qsTr("Chrono Vault %1").arg(VaultController.version)
                font.bold: true
                font.pointSize: aboutWindow.font.pointSize * 1.4
                topPadding: 0
                bottomPadding: 0
            }
            Label {
                id: siteLine
                objectName: "siteLine"
                readonly property string address: "https://github.com/rob-vandenberg/chrono-vault"
                anchors.bottom: parent.bottom
                text: aboutWindow.link(address, address)
                textFormat: Text.StyledText
                linkColor: aboutWindow.linkColour
                topPadding: 0
                bottomPadding: 0
                onLinkActivated: Qt.openUrlExternally(address)
                HoverHandler { cursorShape: Qt.PointingHandCursor }
            }
            Label {
                id: copyrightLine
                objectName: "copyrightLine"
                y: (nameLine.y + nameLine.height / 2 + siteLine.y + siteLine.height / 2) / 2 - height / 2
                text: qsTr("Copyright © 2026 Rob Vandenberg")
                topPadding: 0
                bottomPadding: 0
            }
        }
    }

    // The text of our licence file and nothing else, wrapped to the width of the
    // field (the owner), filling the window between the top lines and the buttons.
    ScrollView {
        id: licenceScroll
        contentWidth: availableWidth
        contentHeight: licenceText.implicitHeight
        Layout.fillWidth: true
        Layout.fillHeight: true
        // A normal scroll bar, arrows at both ends, always there (the owner,
        // D-046, D-049): the style's own, beside the text.
        ScrollBar.vertical: ScrollBar {
            id: licenceScrollBar
            objectName: "licenceScrollBar"
            parent: licenceScroll
            x: licenceScroll.mirrored ? 0 : licenceScroll.width - width
            y: 0
            height: licenceScroll.height
            orientation: Qt.Vertical
            policy: ScrollBar.AlwaysOn
            thickness: Math.round(18 * Appearance.factor)
            handleColor: aboutWindow.handleColour
        }
        // The text box: its 1-pixel border stands still around the part of the
        // text in view, 6 from the scroll bar; the text scrolls inside it.
        objectName: "licenceField"
        readonly property real besideBar: licenceScrollBar.width + 6 * Appearance.factor
        topPadding: 1
        bottomPadding: 1
        leftPadding: mirrored ? besideBar + 1 : 1
        rightPadding: mirrored ? 1 : besideBar + 1
        leftInset: mirrored ? besideBar : 0
        rightInset: mirrored ? 0 : besideBar
        background: Rectangle {
            objectName: "licenceBox"
            color: aboutWindow.palette.base
            border.color: aboutWindow.palette.mid
        }
        // Up/Down a line, Page Up/Down a page, Home/End the start and end,
        // as a person expects of a text to read (the owner, D-046).
        function scrollTo(y) {
            const flick = contentItem
            flick.contentY = Math.max(0, Math.min(y, flick.contentHeight - flick.height))
        }
        function scrollBy(step) {
            scrollTo(contentItem.contentY + step)
        }
        TextArea {
            id: licenceText
            width: licenceScroll.availableWidth
            objectName: "licenceText"
            focus: true
            Keys.onPressed: function(event) {
                const line = Math.round((font.pixelSize > 0 ? font.pixelSize * 1.5 : 20) * Appearance.factor)
                const pageStep = licenceScroll.height - line
                switch (event.key) {
                case Qt.Key_Up: licenceScroll.scrollBy(-line); break
                case Qt.Key_Down: licenceScroll.scrollBy(line); break
                case Qt.Key_PageUp: licenceScroll.scrollBy(-pageStep); break
                case Qt.Key_PageDown: licenceScroll.scrollBy(pageStep); break
                case Qt.Key_Home: licenceScroll.scrollTo(0); break
                case Qt.Key_End: licenceScroll.scrollTo(licenceScroll.contentItem.contentHeight); break
                default: return
                }
                event.accepted = true
            }
            readOnly: true
            selectByMouse: true
            // 12 between the border and the text on all four sides: the
            // border's own pixel and 11 more.
            topPadding: 12 * Appearance.factor - 1
            bottomPadding: 12 * Appearance.factor - 1
            leftPadding: 12 * Appearance.factor - 1
            rightPadding: 12 * Appearance.factor - 1
            wrapMode: TextEdit.Wrap
            textFormat: TextEdit.PlainText
            text: Licences.text
            background: null
        }
    }

    leftButtons: [
        Button {
            id: checkButton
            objectName: "checkForUpdateButton"
            // 150 wide.
            palette.buttonText: aboutWindow.buttonText
            background: ButtonFace { button: checkButton; wide: 150 }
            text: qsTr("Check for update")
            enabled: Updater.state !== Updater.Checking
            onClicked: {
                aboutWindow.asked = true
                aboutWindow.checkRequested()
            }
        },
        // The answer of a check asked for here: looking, the newest already,
        // GitHub not reached, or not installed with an installer. A newer
        // version closes this window and opens the offer.
        Label {
            objectName: "updateNote"
            visible: aboutWindow.asked && text !== ""
            text: Updater.state === Updater.Checking || Updater.state === Updater.Current
                  || Updater.state === Updater.Unreachable || Updater.state === Updater.Failed ? Updater.message : ""
            textFormat: Text.PlainText
            wrapMode: Text.Wrap
            Layout.maximumWidth: 360 * Appearance.factor
            // 16 from Check for update: the row's 8 and 8 more (section 6).
            Layout.leftMargin: 8 * Appearance.factor
        }
    ]
    // Help > Check for update.
    // The text takes the keyboard as the box opens, so the keys scroll at once.
    onVisibleChanged: if (visible) licenceText.forceActiveFocus()

    function checkNow() {
        asked = true
        checkRequested()
    }
    // Only the answer to a check asked for in this window is shown here.
    property bool asked: false
    onShown: asked = false
}
