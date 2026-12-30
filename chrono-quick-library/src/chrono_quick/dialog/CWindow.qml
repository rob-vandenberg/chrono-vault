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
import QtQuick.Templates as T

// --- Version ------------------------------------------------------------
// CWindow.qml 0.0.14

// --- Version history ----------------------------------------------------
// v0.0.14: An ApplicationWindow with the font of the program, so all in it follows the font scaling
// v0.0.4: It has its place however it is shown
// v0.0.3: A place to open at the first time
// v0.0.2: Initial release

// The main window of a program. It keeps its size, its place and whether it was maximized; its size does not follow the UI scaling.
T.ApplicationWindow {
    id: window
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
    // The name its size and place are kept under.
    property string placeKey: "main-window"
    property size firstSize: Qt.size(1000, 700)
    // Where it opens the first time; without it, in the middle of the screen.
    property alias firstPlace: place.firstPlace
    color: CStyle.colours.windowBackground
    visible: false
    CWindowPlace {
        id: place
        window: window
        key: window.placeKey
        first: window.firstSize
        scales: false
    }
    // Its dialogs close first; one that asks about changes keeps it open. A program that settles this itself says false.
    property bool closesOthersFirst: true
    onClosing: close => { if (closesOthersFirst && !CWindowTools.closeAllOf(window)) close.accepted = false }
    // However it is shown first, also minimized or from the tray, it has its place already.
    Component.onCompleted: place.restore()
    // Shows it again after it was hidden: as it was.
    function showAgain() {
        place.show()
        raise()
        requestActivate()
    }
    // Shows it where it was left.
    function open() {
        place.restore()
        visible = true
        requestActivate()
    }
}
