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

// --- Version ------------------------------------------------------------
// CDialogWindow.qml 0.0.14

// --- Version history ----------------------------------------------------
// v0.0.14: Larger text never makes an open window larger
// v0.0.2: Initial release

// A window with contents of the program's own that can be resized. "isBlocking" false: beside the main window, with a maximize button;
// it opens where and as large as it was left, under "placeKey". "isBlocking" true: everything behind it waits, and it opens centred in
// its first size every time.
CDialog {
    id: window
    isBlocking: false
    isForgetting: isBlocking
    flags: CWindowTools.dialogFlags(!isBlocking)
    firstSize: Qt.size(neededWidth / CScale.factor, neededHeight / CScale.factor)
    // At 100%; without it, never smaller than what shows everything.
    property size smallestSize: Qt.size(0, 0)
    minimumWidth: Math.min(CWindowTools.roomFor(window).width, smallestSize.width > 0 ? smallestSize.width * CScale.factor : Math.ceil(leastWidth_))
    minimumHeight: Math.min(CWindowTools.roomFor(window).height, smallestSize.height > 0 ? smallestSize.height * CScale.factor : Math.ceil(leastHeight_))

    // Larger text never makes an open window larger: the user does that (D-079). What the contents need more, or less, for the text since the
    // window opened is left out, at 100%; all else they need more still counts.
    property size forText: Qt.size(0, 0)
    property size held: Qt.size(0, 0)
    // The same for what it is at least, which does become smaller with the text.
    property size leastForText: Qt.size(0, 0)
    property size heldLeast: Qt.size(0, 0)
    property bool isHeld: false
    // The part is a measure, so it is a hair too much rather than a pixel.
    readonly property real neededWidth: isHeld ? held.width * CScale.factor : forText.width === 0 ? wantedWidth : wantedWidth - forText.width * CScale.factor - 0.01
    readonly property real neededHeight: isHeld ? held.height * CScale.factor : forText.height === 0 ? wantedHeight : wantedHeight - forText.height * CScale.factor - 0.01
    readonly property real leastWidth_: isHeld ? heldLeast.width * CScale.factor : leastForText.width === 0 ? wantedWidth : wantedWidth - leastForText.width * CScale.factor - 0.01
    readonly property real leastHeight_: isHeld ? heldLeast.height * CScale.factor : leastForText.height === 0 ? wantedHeight : wantedHeight - leastForText.height * CScale.factor - 0.01
    onAboutToOpen: {
        // Only brought to the front: it is open already and keeps its size.
        if (visible)
            return
        settling.stop()
        isHeld = false
        forText = Qt.size(0, 0)
        // The size the user gave it is not made larger for larger text either.
        const own = CScale.textGrowth > 1 ? place.keptSize() : Qt.size(0, 0)
        leastForText = own.width > 0 ? Qt.size(Math.max(0, wantedWidth / CScale.factor - own.width), Math.max(0, wantedHeight / CScale.factor - own.height)) : Qt.size(0, 0)
    }
    Connections {
        target: CScale
        function onTextAboutToChange() {
            if (!window.visible || window.isHeld)
                return
            window.held = Qt.size(Math.ceil(window.neededWidth) / CScale.factor, Math.ceil(window.neededHeight) / CScale.factor)
            window.heldLeast = Qt.size(Math.ceil(window.leastWidth_) / CScale.factor, Math.ceil(window.leastHeight_) / CScale.factor)
            window.isHeld = true
        }
        function onTextChanged() {
            if (window.isHeld)
                settling.restart()
        }
    }
    // Once the contents stand with the new text.
    Timer {
        id: settling
        interval: 100
        onTriggered: {
            window.forText = Qt.size(window.wantedWidth / CScale.factor - window.held.width, window.wantedHeight / CScale.factor - window.held.height)
            window.leastForText = Qt.size(Math.max(0, window.wantedWidth / CScale.factor - window.heldLeast.width),
                                          Math.max(0, window.wantedHeight / CScale.factor - window.heldLeast.height))
            window.isHeld = false
        }
    }
}
