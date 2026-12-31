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
// DialogWindow.qml 2.1.157

// --- Version history ----------------------------------------------------
// v2.1.157: The spacing standard: every gap 6, 12, 18 or 24 (D-093)
// v2.0.156: A window that the person resizes keeps its size when the text grows and scrolls where that is too small; a dialog of text grows with it
// v2.0.154: Wide enough for its buttons in every language (D-091)
// v2.0.151: The library's dialog, with this program's own rules
// v1.2.144: The edge, the gaps and the standard buttons' look can be set (the About box)
// v0.8.122: Enter never presses a button that says enterNeverPresses (Delete a vault, D-083)
// v0.8.121: The edge 16, 8 between buttons, buttons alike only inside a group, 28 high (D-082)
// v0.8.120: One design for every dialog: 440 wide, as tall as its content, one edge all round, the buttons of a row alike (D-082)
// v0.8.119: A title and × only, never minimize (D-079)
// v0.7.111: A question as tall as its text; Enter only on the selected button, shown; Esc on Cancel or Close; Y and N (D-079)
// v0.6.94: The main window keeps its size, the others scale along (D-070)
// v0.6.92: Exact sizes (D-069)
// v0.5.82: Esc only of the active dialog; Enter presses the button, which has the keyboard when a question opens (D-062)
// v0.5.78: Never narrower than its content can take (D-061)
// v0.1.43: Esc also through the window's own keys, as Chrono Viewer's QDialog
// v0.0.9: Opened quietly, without taking the keyboard; a window that cannot be closed for a while; buttons of its own at the right (D-024)
// v0.0.8: A narrow edge, as the settings window's; a place for the dialog's own buttons at the bottom left
// v0.0.7: An application window with the program's font, so the UI scaling reaches it (D-023)
// v0.0.4: Initial release

// Every dialog of Chrono Vault: the library's dialog, with what the owner
// decided for this program (D-079, D-082, D-083). Its buttons are those named
// by "standardButtons"; buttons of its own stand at the left ("ownAtLeft")
// or before the standard ones ("ownAtRight") and answer their click themselves.
CDialogWindow {
    id: dialogWindow
    isBlocking: true
    flags: CWindowTools.dialogFlags(false) // never a maximize button (D-079)
    property string memoryName: ""
    property int standardButtons: CStandardButton.NoButton
    default property alias content: contentArea.data
    property alias contentGap: contentArea.gap
    function has(button) { return (standardButtons & button) !== 0 }

    // The decision at the right; Discard apart at the far left, in red.
    buttons: [CStandardButton.Yes, CStandardButton.Ok, CStandardButton.Save, CStandardButton.Retry, CStandardButton.No,
              CStandardButton.Close, CStandardButton.Cancel].filter(button => has(button))
    leftButtons: has(CStandardButton.Discard) ? [{button: CStandardButton.Discard, isDanger: true}] : []
    // Never Retry or Discard: what Enter does loses nothing.
    defaultButton: {
        const one = [CStandardButton.Ok, CStandardButton.Save, CStandardButton.Yes, CStandardButton.Close, CStandardButton.Cancel,
                     CStandardButton.No].find(each => has(each))
        return one === undefined ? null : one
    }
    // Enter presses the button that has the keyboard, never another one; the
    // default one too where a window says so (Sync conflict, D-082).
    enterNeedsButton: true

    // The button selected when the window opens, unless the window puts the
    // keyboard in a field itself (D-079).
    readonly property Item enterTarget: {
        const one = defaultItem || button(defaultButton !== null ? defaultButton : buttons[0])
        return one && one.enabled && one.visible ? one : null
    }
    firstItem: enterTarget
    function standardButton(which) { return button(which) }
    // A button holding the keyboard is the selected one, which Enter presses, so it always shows its edge (D-079). Given back as the
    // window becomes active, the keyboard would arrive as "window", which is drawn without the edge.
    Connections {
        target: dialogWindow.activeFocusItem instanceof CButton ? dialogWindow.activeFocusItem : null
        function onFocusReasonChanged() { dialogWindow.markSelected() }
    }
    onActiveFocusItemChanged: markSelected()
    function markSelected() {
        const on = activeFocusItem
        if (on instanceof CButton && (on.focusReason === Qt.OtherFocusReason || on.focusReason === Qt.ActiveWindowFocusReason))
            on.focusReason = Qt.TabFocusReason
    }

    signal shown()
    signal discarded()
    mayClose: button => {
        if (button !== CStandardButton.Discard)
            return true
        // Closed first, without a word of Cancel: what comes next can open a window.
        CWindowBlocker.closeFrom(dialogWindow)
        hide()
        discarded()
        return false
    }
    onOpened: {
        // Esc is Cancel, and Close only in a window without a field; nothing else, so never No (D-079).
        escapeButton = has(CStandardButton.Cancel) ? CStandardButton.Cancel
                       : has(CStandardButton.Close) && !firstField(contentArea) ? CStandardButton.Close : "none"
        shown()
    }
    // Its own button in the title bar is always Cancel.
    onClosing: close => {
        reject()
        close.accepted = !visible // one left open would stop the end of the program
    }
    function accept() { finish(CStandardButton.Ok) }
    function discard() { press(CStandardButton.Discard) }
    function reject() {
        if (isClosable && visible)
            finish(CStandardButton.Cancel)
    }

    // Yes and No without a field: Y and N press them, the translator's own
    // letters (D-079).
    readonly property bool asksYesNo: has(CStandardButton.Yes) && has(CStandardButton.No)
    function letterOf(text) {
        const at = text.indexOf("&")
        return at >= 0 ? text.charAt(at + 1).toUpperCase() : ""
    }
    Shortcut {
        sequences: [dialogWindow.letterOf(qsTr("&Yes"))]
        enabled: dialogWindow.active && dialogWindow.asksYesNo
        onActivated: if (!dialogWindow.firstField(contentArea)) dialogWindow.button(CStandardButton.Yes).click()
    }
    Shortcut {
        sequences: [dialogWindow.letterOf(qsTr("&No"))]
        enabled: dialogWindow.active && dialogWindow.asksYesNo
        onActivated: if (!dialogWindow.firstField(contentArea)) dialogWindow.button(CStandardButton.No).click()
    }

    // A dialog of text, a few fields and buttons: one width for all of them,
    // exactly as tall as its content, never resized, no size remembered. A
    // window with a list, an editor or a file view says false: the person
    // resizes it, and it remembers that under its own name (D-082).
    property bool fitsContent: true
    property real fitWidth: 440
    property bool widthResizable: false
    // Wider only where the buttons need it, in a language with long words (D-091).
    readonly property Item buttonRow: {
        const one = button(buttons.length > 0 ? buttons[0] : null) || ownAtRight[0] || ownAtLeft[0]
        if (!one || !one.parent)
            return null
        // A button of the lists stands in the row itself, one of the window's own in a group of the row.
        return one.parent instanceof CDialogButtons ? one.parent : one.parent.parent
    }
    readonly property real buttonsWidth: buttonRow ? Math.ceil(buttonRow.implicitWidth + 2 * edge) : 0
    readonly property real simpleWidth: Math.max(Math.round(fitWidth * CScale.factor), buttonsWidth,
                                              CScale.textGrowth > 1 ? Math.min(screenRoom.width, Math.round(fitWidth * CScale.textGrowth * CScale.factor)) : 0)
    readonly property size screenRoom: CWindowTools.roomFor(dialogWindow)
    readonly property real fittedHeight: Math.min(Math.ceil(wantedHeight), screenRoom.height)
    // A window that the person resizes doesn't follow larger text: the
    // library leaves out what the content needs more for the text since the window opened.
    property real firstWidth: Math.max(400 * CScale.factor, neededWidth)
    property real firstHeight: Math.max(160 * CScale.factor, neededHeight)
    placeKey: fitsContent || memoryName === "" ? "" : "windows/" + memoryName
    isForgetting: fitsContent
    firstSize: Qt.size((fitsContent ? simpleWidth : firstWidth) / CScale.factor, (fitsContent ? fittedHeight : firstHeight) / CScale.factor)
    // With larger text never narrower than its buttons: they would push all of it over the edge.
    readonly property real leastWithButtons: Math.max(leastWidth_, CScale.textGrowth > 1 ? buttonsWidth : 0)
    minimumWidth: fitsContent ? simpleWidth : Math.min(leastWithButtons, screenRoom.width)
    // Its buttons and a piece of what is above them, which scrolls.
    readonly property real leastToScroll: CScale.textGrowth > 1 ? wantedHeight - contentArea.implicitHeight + Math.min(contentArea.leastHeight, 100 * CScale.factor) : 0
    minimumHeight: fitsContent ? fittedHeight : Math.min(Math.max(leastHeight_, leastToScroll), screenRoom.height)
    maximumWidth: fitsContent && !widthResizable ? minimumWidth : 16777215
    maximumHeight: fitsContent ? fittedHeight : 16777215
    Binding on width { when: dialogWindow.fitsContent && !dialogWindow.widthResizable; value: dialogWindow.simpleWidth }
    Binding on height { when: dialogWindow.fitsContent; value: dialogWindow.fittedHeight }

    // Paragraphs for one text with textFormat Text.RichText, 6 pixels apart,
    // as within a group (D-093); never read as markup.
    function paragraphs(list) {
        return list.map((words, index) => "<p style=\"margin-top:0; margin-bottom:" + (index + 1 < list.length ? 6 : 0) + "px\">"
                                          + escaped(words) + "</p>").join("")
    }
    // A link for a text: the words (already translated) never read as markup.
    function link(address, words) { return "<a href=\"" + escaped(address) + "\">" + escaped(words) + "</a>" }
    function escaped(text) {
        return String(text).replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;").replace(/"/g, "&quot;")
    }

    // Of the height that the content asks for, what its list can do without (the list itself scrolls).
    property real spareHeight: 0

    // The content scrolls only when the screen is too small for it, and when larger text needs more room than a window has that
    // keeps the size the person gave it.
    Item {
        id: frame
        parent: dialogWindow.contents
        Layout.fillWidth: true
        Layout.fillHeight: true
        implicitWidth: contentArea.implicitWidth
        implicitHeight: contentArea.implicitHeight
        // Where larger text makes it scroll, the bar stands beside the content, which gives it its room (D-093). One bar for
        // both: one that another takes the place of stays hidden for good.
        CScrollBar {
            id: contentBar
            objectName: "contentBar"
            x: frame.width - width
            height: frame.height
            visible: scroller.interactive
        }
        Flickable {
            id: scroller
            anchors.fill: parent
            contentWidth: width
            contentHeight: contentArea.height
            readonly property bool isShort: !dialogWindow.fitsContent && CScale.textGrowth > 1 && height > 0
                                            && contentArea.leastHeight > height + 1
            clip: isShort || dialogWindow.fitsContent && contentArea.implicitHeight > height + 1
            interactive: clip
            boundsBehavior: Flickable.StopAtBounds
            T.ScrollBar.vertical: contentBar
            // What gets the keyboard stays in view.
            function showFocused() {
                const item = dialogWindow.activeFocusItem
                if (!isShort) {
                    contentY = 0
                    return
                }
                for (let one = item; one; one = one.parent) {
                    if (one === contentArea) {
                        const top = item.mapToItem(contentArea, 0, 0).y
                        contentY = Math.max(0, Math.min(contentHeight - height, top, Math.max(contentY, top + item.height - height)))
                        return
                    }
                }
            }
            onIsShortChanged: Qt.callLater(showFocused)
            Connections {
                target: dialogWindow
                function onActiveFocusItemChanged() { if (scroller.isShort) Qt.callLater(scroller.showFocused) }
            }
            // A resizable window gives its extra room to the part that grows;
            // without one its content stays at the top (D-082).
            CExactColumn {
                id: contentArea
                objectName: "dialogContent"
                gap: 6 * CScale.factor
                width: scroller.width - (contentBar.visible ? contentBar.width : 0)
                readonly property bool grows: visibleChildren.some ? visibleChildren.some(one => one.Layout.fillHeight)
                                                                   : Array.from(visibleChildren).some(one => one.Layout.fillHeight)
                readonly property real leastHeight: implicitHeight - dialogWindow.spareHeight
                height: grows && !dialogWindow.fitsContent ? Math.max(scroller.height, scroller.isShort ? leastHeight : 0) : Math.max(implicitHeight, dialogWindow.fitsContent ? scroller.height : 0)
            }
        }
    }
    Component.onCompleted: {
        const apart = button(CStandardButton.Discard)
        if (apart)
            apart.objectName = "discardButton"
    }
}
