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
// CDialog.qml 0.0.25

// --- Version history ----------------------------------------------------
// v0.0.25: The spacing standard: 12 around, 24 above the buttons, 6 between the parts
// v0.0.14: An ApplicationWindow with the font of the program, so all in it follows the font scaling
// v0.0.6: The end of the session closes it without a question
// v0.0.4: Buttons a program makes itself; Enter only on the button that has the keyboard
// v0.0.3: A place to open at the first time
// v0.0.2: Initial release

// What dialog boxes and dialog windows share: the colours, the edge, the buttons, the keys, and our own blocking.
T.ApplicationWindow {
    id: dialog
    // The font scaling: every control, menu, tooltip and list in it follows.
    font.family: CScale.font.family
    font.pointSize: CScale.font.pointSize
    // What is in it gets its size when it is first shown, as in a plain Window: a layout that is given the size of now would divide it wrongly.
    // The outermost item of the window gets its size at that moment.
    readonly property bool hasSize: contentItem.parent.parent.width > 0
    leftPadding: 0
    topPadding: 0
    rightPadding: hasSize ? 0 : width
    bottomPadding: hasSize ? 0 : height
    default property alias content: contents.data
    property alias contents: contents
    property alias contentGap: contents.gap
    property alias buttons: row.atRight
    property alias leftButtons: row.atLeft
    property alias defaultButton: row.defaultButton
    property alias escapeButton: row.escapeButton
    // Buttons the program makes itself, beside those of the lists.
    property alias ownAtLeft: row.ownAtLeft
    property alias ownAtRight: row.ownAtRight
    property alias defaultItem: row.defaultItem
    // Whether Enter presses nothing but the button that has the keyboard.
    property bool enterNeedsButton: false
    // Whether everything behind it waits while it is open.
    property bool isBlocking: true
    // The button that was clicked, once it has closed.
    property var clickedButton: null
    // While false it can't be closed, such as while the system installs.
    property bool isClosable: true
    // Fields and buttons in a dialog are 28 pixels high, buttons at least 88 wide.
    readonly property bool dialogDesign: true
    property real edge: 12 * CScale.factor
    property real aboveButtons: 24 * CScale.factor
    readonly property bool hasButtons: row.all.length > 0 || row.hasOwn
    readonly property real buttonsWidth: row.implicitWidth
    readonly property real wantedWidth: layout.implicitWidth + 2 * edge
    readonly property real wantedHeight: layout.implicitHeight + 2 * edge
    property alias placeKey: place.key
    property alias firstSize: place.first
    property alias firstPlace: place.firstPlace
    property alias isForgetting: place.forgets
    readonly property alias place: place

    signal aboutToOpen()
    signal opened()
    signal buttonClicked(var button)
    signal accepted()
    signal rejected()
    // After it has closed.
    signal finished(var button)

    visible: false
    color: CStyle.colours.windowBackground
    flags: CWindowTools.dialogFlags(false)

    function open() {
        clickedButton = null
        aboutToOpen()
        place.restore()
        if (isBlocking)
            CWindowBlocker.begin(dialog)
        place.show()
        raise()
        requestActivate()
        focusFirst()
        opened()
    }
    // Shows it without taking the keyboard from where the user types.
    function openQuietly() {
        clickedButton = null
        aboutToOpen()
        place.restore()
        CWindowTools.setTakesKeyboard(dialog, false)
        place.show()
        CWindowTools.setTakesKeyboard(dialog, true)
        focusFirst()
        opened()
    }
    // From now on everything behind it waits.
    function block() {
        if (isBlocking || !visible)
            return
        isBlocking = true
        CWindowBlocker.begin(dialog)
    }
    // Where the keyboard starts: the item the program names, else the first field, else the default button.
    property Item firstItem: null
    function focusFirst() {
        const target = firstItem || firstField(contents) || defaultItem || button(row.defaultKey)
        if (target)
            target.forceActiveFocus(Qt.TabFocusReason)
    }
    function firstField(item) {
        for (let index = 0; index < item.children.length; ++index) {
            const one = item.children[index]
            if (!one.visible || !one.enabled)
                continue
            if (one.cursorPosition !== undefined && one.readOnly !== true)
                return one
            const below = firstField(one)
            if (below)
                return below
        }
        return null
    }
    function button(which) : CButton { return row.button(which) }
    // A click on a button. A dialog that must check first says so in "mayClose", which gets the button.
    property var mayClose: function(button) { return true }
    function press(key) {
        buttonClicked(key)
        if (!visible || !mayClose(key))
            return
        finish(key)
    }
    function finish(key) {
        clickedButton = key
        CWindowBlocker.closeFrom(dialog)
        hide()
        if (key === row.escapeKey && key !== row.defaultKey || (typeof key === "number" && CStandardButton.rejects(key)))
            rejected()
        else
            accepted()
        finished(key)
    }
    function pressEscape() {
        const target = row.escapeKey === null ? null : button(row.escapeKey)
        if (target && target.enabled && target.visible && isClosable)
            press(row.escapeKey)
        else if (!hasButtons && isClosable)
            finish(null)
    }
    onClosing: close => {
        // Logging out or shutting down: nothing is asked and nothing is refused, and no answer but Cancel is given.
        if (CWindowBlocker.isSessionEnding()) {
            finish(CStandardButton.Cancel)
            return
        }
        // Closed by its own button in the title bar: the same as Esc.
        close.accepted = false
        pressEscape()
        // Refused only while it still asks something: a refusal would hold up the end of the program.
        close.accepted = !visible
    }
    CWindowPlace {
        id: place
        window: dialog
    }
    CExactColumn {
        id: layout
        anchors.fill: parent
        anchors.margins: dialog.edge
        gap: dialog.aboveButtons
        focus: true
        Keys.onPressed: event => {
            const on = dialog.activeFocusItem
            const isButton = on instanceof CButton
            if (event.key === Qt.Key_Escape && event.modifiers === Qt.NoModifier) {
                event.accepted = true
                dialog.pressEscape()
            } else if ((event.key === Qt.Key_Return || event.key === Qt.Key_Enter) && !event.isAutoRepeat) {
                const target = dialog.defaultItem || dialog.button(row.defaultKey)
                if (!dialog.enterNeedsButton && target && target.enabled && target.visible) {
                    event.accepted = true
                    target.click()
                }
            } else if ((event.key === Qt.Key_Left || event.key === Qt.Key_Right) && isButton) {
                event.accepted = true
                const next = on.nextItemInFocusChain((event.key === Qt.Key_Right) === (Application.layoutDirection === Qt.LeftToRight))
                if (next instanceof CButton)
                    next.forceActiveFocus(Qt.TabFocusReason)
            }
        }
        CExactColumn {
            id: contents
            gap: 6 * CScale.factor
            Layout.fillWidth: true
            Layout.fillHeight: true
        }
        CDialogButtons {
            id: row
            visible: dialog.hasButtons
            Layout.fillWidth: true
            onClicked: key => dialog.press(key)
        }
    }
}
