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
// DialogWindow.qml 1.2.144

// --- Version history ----------------------------------------------------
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

// A dialog as a window of its own (D-020): movable and resizable, it remembers
// its size and place under its name and opens centred over the main window the
// first time. Its buttons and answers are those of Qt's own Dialog.
// An application window, not a plain one: only that carries a font, which
// the UI scaling needs to reach the dialog's controls (D-023).
ApplicationWindow {
    id: dialogWindow
    font: Appearance.font
    // The program's colours, never the desktop theme's (D-023).
    Component.onCompleted: {
        Appearance.dress(this)
        markLetters()
    }

    property string memoryName: ""
    property alias standardButtons: buttonBox.standardButtons
    readonly property bool opened: visible
    default property alias content: contentArea.data
    // Buttons of the dialog's own, at the bottom left (as Check for update in
    // About); the standard buttons stay at the bottom right.
    property alias leftButtons: leftArea.data
    // Buttons of the dialog's own at the bottom right, before the standard ones
    // (as Download and Skip this update before Cancel).
    property alias rightButtons: rightArea.data
    property bool answered: false
    // The button selected when the window opens, with the keyboard and its
    // blue edge: the highlighted one, or what a window names itself (the safe
    // one, when the other cannot be undone). Enter presses only the selected
    // button (D-079).
    property int defaultButton: Dialog.NoButton
    property Item defaultItem: null
    readonly property Item enterTarget: {
        if (defaultItem)
            return defaultItem
        for (let i = 0; i < rightArea.children.length; ++i) {
            const own = rightArea.children[i]
            if (own.highlighted === true && own.visible)
                return own
        }
        const wanted = defaultButton !== Dialog.NoButton ? [defaultButton]
                     : [Dialog.Ok, Dialog.Save, Dialog.Yes, Dialog.Close, Dialog.Cancel, Dialog.No] // never Discard
        const all = buttonBox.standardButtons
        for (const one of wanted) {
            if ((all & one) && buttonBox.standardButton(one))
                return buttonBox.standardButton(one)
        }
        return null
    }
    // Enter presses the selected button, the default one too while the
    // keyboard is on no button (Sync conflict: Apply once it can be used, the
    // owner, D-082).
    property bool enterWithoutButton: false
    // A button, not a tick box or a choice.
    function isButton(item) {
        return item && typeof item.click === "function" && !item.indicator
    }
    function isTyping(item) {
        return item && item.cursorPosition !== undefined
    }
    // A field to type in anywhere in the window's content (a text only to
    // read, as the licences, is none).
    function hasFields(item) {
        const from = item || contentArea
        for (let i = 0; i < from.children.length; ++i) {
            const one = from.children[i]
            if (one.visible && ((isTyping(one) && !one.readOnly) || hasFields(one)))
                return true
        }
        return false
    }
    // Esc presses Cancel, or Close in a window without a field; nothing else
    // (the owner, D-079).
    function escTarget() {
        const cancel = buttonBox.standardButton(Dialog.Cancel)
        if (cancel && cancel.visible && cancel.enabled)
            return cancel
        const close = buttonBox.standardButton(Dialog.Close)
        if (close && close.visible && close.enabled && !hasFields())
            return close
        return null
    }
    function pressEscape() {
        const target = escTarget()
        if (target)
            target.click()
    }
    // Yes and No without a field: Y and N press them, the letter underlined
    // and the translator's own (D-079).
    readonly property bool asksYesNo: (standardButtons & Dialog.Yes) !== 0 && (standardButtons & Dialog.No) !== 0
    property string yesLetter: ""
    property string noLetter: ""
    function letterOf(text) {
        const at = text.indexOf("&")
        return at >= 0 && at + 1 < text.length ? text.charAt(at + 1).toUpperCase() : ""
    }
    function markLetters() {
        const discard = buttonBox.standardButton(Dialog.Discard)
        if (discard)
            discard.visible = false
        const yes = buttonBox.standardButton(Dialog.Yes)
        const no = buttonBox.standardButton(Dialog.No)
        // The translator's letters press the buttons; the words are shown
        // without the "&": a "&" given to a button while it is made leaves it
        // without any text at all (0.8.121, the dialog pictures).
        const yesWords = qsTr("&Yes")
        const noWords = qsTr("&No")
        if (yes)
            yes.text = yesWords.replace("&", "")
        if (no)
            no.text = noWords.replace("&", "")
        yesLetter = yes ? letterOf(yesWords) : ""
        noLetter = no ? letterOf(noWords) : ""
    }
    onStandardButtonsChanged: markLetters()
    // A dialog of text, a few fields and buttons: one width for all of them,
    // exactly as tall as its content, never resized, no size remembered. A
    // window with a list, an editor or a file view says false: it is resized
    // by the person and remembers that under its own name (the owner, D-082).
    property bool fitsContent: true
    // Opened: the keyboard on its button, unless the window put it in a field.
    function focusDefault() {
        if (!isTyping(activeFocusItem) && enterTarget && enterTarget.enabled && enterTarget.visible)
            enterTarget.forceActiveFocus(Qt.TabFocusReason)
    }
    // A button holding the keyboard is the selected one, which Enter presses,
    // so it always shows its blue edge (the owner, D-079). Passed on through
    // the button row, or given back as the window becomes active, it would
    // arrive as "other" or "window", which Qt draws without the edge.
    Connections {
        target: dialogWindow.isButton(dialogWindow.activeFocusItem) ? dialogWindow.activeFocusItem : null
        ignoreUnknownSignals: true
        function onFocusReasonChanged() { dialogWindow.markSelected() }
    }
    onActiveFocusItemChanged: markSelected()
    function markSelected() {
        const on = activeFocusItem
        if (isButton(on) && on.focusReason !== undefined
                && (on.focusReason === Qt.OtherFocusReason || on.focusReason === Qt.ActiveWindowFocusReason))
            on.focusReason = Qt.TabFocusReason
    }

    signal shown()
    signal accepted()
    signal rejected()
    signal discarded()

    // Shown without taking the keyboard from someone who is typing (an update
    // found by itself, D-024).
    function openQuietly() {
        answered = false
        if (!memory.hasSaved() && transientParent) {
            x = transientParent.x + (transientParent.width - width) / 2
            y = transientParent.y + (transientParent.height - height) / 2
        }
        show()
        shown()
    }
    // Paragraphs for one label with textFormat Text.RichText, 8 pixels
    // apart, as within a group (the owner, D-082); never read as markup.
    function paragraphs(list) {
        const escape = function(text) {
            return String(text).replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;")
        }
        const apart = Math.round(8 * Appearance.factor)
        let joined = ""
        for (let i = 0; i < list.length; ++i)
            joined += "<p style=\"margin-top:0; margin-bottom:" + (i + 1 < list.length ? apart : 0) + "px\">" + escape(list[i]) + "</p>"
        return joined
    }
    // A link for a label: the words (already translated) escaped, never read
    // as markup.
    function link(address, words) {
        const escape = function(text) {
            return String(text).replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;").replace(/"/g, "&quot;")
        }
        return "<a href=\"" + escape(address) + "\">" + escape(words) + "</a>"
    }

    // While false the window cannot be closed (the system is installing).
    property bool closable: true

    function open() {
        answered = false
        if (!memory.hasSaved() && transientParent) {
            x = transientParent.x + (transientParent.width - width) / 2
            y = transientParent.y + (transientParent.height - height) / 2
        }
        show()
        raise()
        requestActivate()
        focusDefault()
        shown()
    }
    function accept() {
        answered = true
        hide()
        accepted()
    }
    function reject() {
        if (!closable)
            return
        answered = true
        hide()
        rejected()
    }
    function discard() {
        answered = true
        discarded()
    }
    function buttonBox_yes() { return buttonBox.standardButton(Dialog.Yes) }
    function buttonBox_no() { return buttonBox.standardButton(Dialog.No) }
    function selectNext(forward) {
        let next = activeFocusItem
        for (let step = 0; step < 50; ++step) {
            next = next.nextItemInFocusChain(forward)
            if (!next || next === activeFocusItem)
                return
            if (isButton(next) && next.visible && next.enabled) {
                next.forceActiveFocus(forward ? Qt.TabFocusReason : Qt.BacktabFocusReason)
                return
            }
        }
    }
    function standardButton(button) {
        return buttonBox.standardButton(button)
    }

    // A title and ×, never minimize or maximize (D-079).
    flags: Appearance.questionFlags
    modality: Qt.ApplicationModal
    visible: false
    // The edge around everything: 16 pixels on all four sides, the bottom
    // too (the owner, D-082); a window with a layout of its own sets another.
    property real edge: 16 * Appearance.factor
    // The room between the parts of the content, and between the content and
    // the buttons (16 pixels, the owner, D-082).
    property alias contentGap: contentArea.gap
    // A face of its own for the standard buttons (the About box); the button
    // takes its size from it. Without one, the style's.
    property Component standardButtonFace: null
    property real buttonsGap: 16 * Appearance.factor
    // 8 pixels between the buttons of one group (the owner, D-082).
    readonly property real buttonGap: 8 * Appearance.factor
    // Buttons, fields and choices in a dialog are 28 pixels high, buttons
    // at least 88 wide (the owner, D-082): the style reads this.
    readonly property bool dialogDesign: true
    // The width of every dialog that fits its content: 440, a window of
    // fields with long values (WebDAV) wider (the owner, D-082).
    property real fitWidth: 440
    readonly property real simpleWidth: Math.round(fitWidth * Appearance.factor)
    // A dialog that fits its content in height, but may be made wider, so a
    // long address shows whole (WebDAV, the owner, D-082).
    property bool widthResizable: false
    // The room the screen gives a window, its frame taken off.
    readonly property real roomHigh: Appearance.screenRoom(dialogWindow).height - Appearance.frameOf(dialogWindow).height
    // Buttons are alike in width only inside a group that belongs together
    // (the owner, D-082): the decision at the right (its own buttons and the
    // standard ones) is one group; at the left, a ButtonGap starts a new one.
    readonly property real buttonWidth: {
        let widest = 0
        for (let i = 0; i < rightArea.children.length; ++i) {
            const one = rightArea.children[i]
            if (isButton(one) && one.visible)
                widest = Math.max(widest, one.implicitWidth)
        }
        const boxed = buttonBox.contentChildren
        for (let i = 0; i < boxed.length; ++i) {
            if (boxed[i].visible)
                widest = Math.max(widest, boxed[i].implicitWidth)
        }
        return Math.ceil(widest)
    }
    // The widest button of the left group the button is in.
    function leftGroupWidth(button) {
        const all = leftArea.children
        let at = 0
        while (at < all.length && all[at] !== button)
            ++at
        let first = at
        while (first > 0 && isButton(all[first - 1]))
            --first
        let widest = 0
        for (let i = first; i < all.length && isButton(all[i]); ++i) {
            if (all[i].visible)
                widest = Math.max(widest, all[i].implicitWidth)
        }
        return Math.ceil(widest)
    }
    // Between two groups of buttons at the left: 16 pixels more than
    // between the buttons of one group (the mockups, D-082).
    component ButtonGap: Item {
        implicitWidth: 16 * Appearance.factor
        implicitHeight: 1
    }
    function sizeOwnButtons() {
        for (let i = 0; i < rightArea.children.length; ++i) {
            const one = rightArea.children[i]
            if (isButton(one))
                one.Layout.preferredWidth = Qt.binding(function() { return dialogWindow.buttonWidth })
        }
        for (let i = 0; i < leftArea.children.length; ++i) {
            const one = leftArea.children[i]
            if (isButton(one))
                one.Layout.preferredWidth = Qt.binding(function() { return dialogWindow.leftGroupWidth(one) })
        }
    }
    // The size it first opens at; then the person's own, which scales along
    // with the UI scaling (D-070).
    property real firstWidth: Math.max(400 * Appearance.factor, layout.implicitWidth + 2 * edge)
    property real firstHeight: Math.max(160 * Appearance.factor, layout.implicitHeight + 2 * edge)
    readonly property real fittedHeight: Math.min(Math.ceil(layout.implicitHeight + 2 * edge), roomHigh)
    width: fitsContent ? minimumWidth : memory.wide(firstWidth, minimumWidth, memory.own)
    height: fitsContent ? fittedHeight : memory.high(firstHeight, minimumHeight, memory.own)
    // Never narrower than its content can take, so nothing is cut off or
    // pushed outside: texts wrap within their reading width, and the window
    // only grows wider (D-061).
    // One width for every dialog that fits its content: its texts wrap
    // within it, its fields fill it (D-082).
    minimumWidth: fitsContent ? simpleWidth : layout.implicitWidth + 2 * edge
    // A text taller than the screen scrolls inside the window (D-082).
    minimumHeight: fitsContent ? fittedHeight : Math.min(layout.implicitHeight + 2 * edge, roomHigh)
    maximumWidth: fitsContent && !widthResizable ? minimumWidth : 16777215
    maximumHeight: fitsContent ? fittedHeight : 16777215
    color: palette.window

    // Closed with its own title bar button: the same as Cancel.
    onClosing: function(close) {
        if (!closable) {
            close.accepted = false
            return
        }
        if (!answered) {
            answered = true
            rejected()
        }
    }

    WindowMemory {
        id: memory
        window: dialogWindow
        name: dialogWindow.fitsContent ? "" : dialogWindow.memoryName
    }

    // Only the active window's: a dialog made inside another has this key too,
    // and two of them at once would make neither answer.
    Shortcut {
        sequences: [StandardKey.Cancel]
        enabled: Appearance.focusWindow === dialogWindow
        onActivated: dialogWindow.pressEscape()
    }
    Shortcut {
        sequences: [dialogWindow.yesLetter]
        enabled: Appearance.focusWindow === dialogWindow && dialogWindow.asksYesNo && dialogWindow.yesLetter !== ""
        onActivated: if (!dialogWindow.hasFields()) dialogWindow.buttonBox_yes().click()
    }
    Shortcut {
        sequences: [dialogWindow.noLetter]
        enabled: Appearance.focusWindow === dialogWindow && dialogWindow.asksYesNo && dialogWindow.noLetter !== ""
        onActivated: if (!dialogWindow.hasFields()) dialogWindow.buttonBox_no().click()
    }

    ExactColumn {
        id: layout
        anchors.fill: parent
        anchors.margins: dialogWindow.edge
        focus: true
        // Esc also through the window's own keys, as Chrono Viewer's QDialog
        // takes it (D-052): it closes the dialog when the shortcut did not.
        Keys.onPressed: function(event) {
            if (event.key === Qt.Key_Escape && event.modifiers === Qt.NoModifier) {
                event.accepted = true
                dialogWindow.pressEscape()
            } else if ((event.key === Qt.Key_Return || event.key === Qt.Key_Enter) && !event.isAutoRepeat
                       && (event.modifiers === Qt.NoModifier || event.modifiers === Qt.KeypadModifier)) {
                // Enter presses the selected button only; a field that is
                // typed in answers Enter itself (D-079).
                const on = dialogWindow.activeFocusItem
                if (dialogWindow.isButton(on) && on.enabled && on.visible) {
                    event.accepted = true
                    // Never a button that deletes for good (D-083).
                    if (on.enterNeverPresses !== true)
                        on.click()
                } else if (dialogWindow.enterWithoutButton && !dialogWindow.isButton(on) && !dialogWindow.isTyping(on)) {
                    const target = dialogWindow.enterTarget
                    if (target && target.enabled && target.visible) {
                        event.accepted = true
                        target.click()
                    }
                }
            } else if ((event.key === Qt.Key_Left || event.key === Qt.Key_Right) && event.modifiers === Qt.NoModifier
                       && dialogWindow.isButton(dialogWindow.activeFocusItem)) {
                // The arrows move the selection from button to button.
                event.accepted = true
                dialogWindow.selectNext(event.key === Qt.Key_Right)
            }
        }
        // 16 pixels between the content and the buttons, as between groups
        // (the owner, D-082).
        gap: dialogWindow.buttonsGap

        // The content scrolls only when the screen is too small for it.
        Flickable {
            id: scroller
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.preferredHeight: contentArea.implicitHeight
            Layout.preferredWidth: contentArea.implicitWidth
            implicitWidth: contentArea.implicitWidth
            implicitHeight: contentArea.implicitHeight
            contentWidth: width
            contentHeight: contentArea.height
            // Only a dialog that fits its content scrolls as a whole; a
            // resizable one gives its list or editor the room.
            clip: dialogWindow.fitsContent && contentArea.implicitHeight > height + 0.5
            interactive: clip
            boundsBehavior: Flickable.StopAtBounds
            ScrollBar.vertical: ScrollBar { policy: scroller.interactive ? ScrollBar.AlwaysOn : ScrollBar.AlwaysOff }
            // A resizable window gives its extra room to the part that grows;
            // without one its content stays at the top, never spread out
            // (the owner, D-082).
            ExactColumn {
                id: contentArea
                objectName: "dialogContent"
                width: scroller.width
                readonly property bool grows: {
                    for (let i = 0; i < children.length; ++i) {
                        if (children[i].visible && children[i].Layout.fillHeight)
                            return true
                    }
                    return false
                }
                height: dialogWindow.fitsContent || !grows ? Math.max(implicitHeight, dialogWindow.fitsContent ? scroller.height : 0)
                                                          : scroller.height
            }
        }

        ExactRow {
            Layout.fillWidth: true
            gap: dialogWindow.buttonGap
            // Discard apart at the far left, in the red of every button with
            // red text (the owner, D-082); the box's own stays hidden, so
            // Enter and Esc never reach it.
            Button {
                id: discardButton
                objectName: "discardButton"
                visible: (dialogWindow.standardButtons & Dialog.Discard) !== 0
                text: qsTr("Discard")
                palette.buttonText: "#ff6b6b"
                onClicked: {
                    const boxed = buttonBox.standardButton(Dialog.Discard)
                    if (boxed)
                        boxed.clicked()
                }
            }
            ExactRow {
                id: leftArea
                gap: dialogWindow.buttonGap
                onChildrenChanged: dialogWindow.sizeOwnButtons()
            }
            // The free room between the left buttons and the right ones, so
            // the right ones stand against the right edge (a row of buttons
            // cannot grow past them itself).
            Item {
                Layout.fillWidth: true
            }
            ExactRow {
                id: rightArea
                gap: dialogWindow.buttonGap
                onChildrenChanged: dialogWindow.sizeOwnButtons()
            }
            DialogButtonBox {
                id: buttonBox
                // No edge, frame or room of its own: the window's edge is the
                // only one, and the box is exactly as large as its buttons.
                padding: 0
                spacing: dialogWindow.buttonGap
                background: null
                alignment: Qt.AlignRight
                // A row as wide as its buttons now, not as they were made.
                // A row that leaves out a button not shown (Import's own OK).
                contentItem: Row {
                    spacing: buttonBox.spacing
                    Repeater { model: buttonBox.contentModel }
                }
                // By its number of buttons: whether they show depends on the box.
                visible: count > 0
                contentWidth: implicitWidth
                // Its buttons shown, each as wide as the widest in the row.
                implicitWidth: contentItem ? contentItem.implicitWidth : 0
                implicitHeight: contentItem ? contentItem.implicitHeight : 0
                delegate: Button {
                    width: dialogWindow.buttonWidth
                    Component.onCompleted: {
                        if (dialogWindow.standardButtonFace)
                            background = dialogWindow.standardButtonFace.createObject(this, {button: this})
                    }
                }
                onAccepted: dialogWindow.accept()
                onRejected: dialogWindow.reject()
                onDiscarded: dialogWindow.discard()
            }
        }
    }
}
