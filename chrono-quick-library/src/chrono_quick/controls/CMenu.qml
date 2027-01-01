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
// CMenu.qml 0.0.28

// --- Version history ----------------------------------------------------
// v0.0.28: The room for the scroll bar follows the window, not the bar, which comes and goes while the menu opens
// v0.0.25: The scroll bar of a long menu stands beside the entries
// v0.0.2: Initial release

// A menu inside its window. It never takes the keyboard of the desktop, and closes when another window or program gets it.
T.Menu {
    id: control
    readonly property real longest: {
        let widest = 0
        for (let index = 0; index < count; ++index) {
            const entry = itemAt(index)
            if (entry && entry.height > 0)
                widest = Math.max(widest, entry.implicitWidth)
        }
        return widest
    }
    popupType: T.Popup.Item
    margins: 0
    padding: 1
    verticalPadding: 2 * CScale.factor
    readonly property real windowHeight: parent && parent.Window.window ? parent.Window.window.height : Infinity
    // Beside the entries, never over them. Not by "bar.visible": the bar comes and goes while the entries get their places, in the middle
    // of setting the width, which then depends on itself.
    readonly property real barRoom: implicitHeight > windowHeight ? bar.width : 0
    rightPadding: padding + (Application.layoutDirection === Qt.RightToLeft ? 0 : barRoom)
    leftPadding: padding + (Application.layoutDirection === Qt.RightToLeft ? barRoom : 0)
    overlap: 1
    implicitWidth: Math.max(120 * CScale.factor, Math.ceil(longest) + leftPadding + rightPadding)
    implicitHeight: implicitContentHeight + topPadding + bottomPadding
    height: Math.min(implicitHeight, windowHeight)
    delegate: CMenuItem {}
    contentItem: ListView {
        implicitHeight: contentHeight
        model: control.contentModel
        currentIndex: control.currentIndex
        clip: true
        boundsBehavior: Flickable.StopAtBounds
        interactive: contentHeight > height + 1
        T.ScrollBar.vertical: CScrollBar {
            id: bar
            parent: control.contentItem.parent
            x: Application.layoutDirection === Qt.RightToLeft ? control.padding : control.width - control.padding - width
            y: control.topPadding
            height: control.availableHeight
        }
    }
    background: CPopupPanel {}
    Connections {
        target: CScale
        // A window can keep them open while the user works in another one of the program ("keepsMenusOpen").
        enabled: control.visible && !(control.parent && control.parent.Window.window && control.parent.Window.window.keepsMenusOpen === true)
        function onFocusWindowChanged() {
            if (control.parent && CScale.focusWindow !== control.parent.Window.window)
                control.close()
        }
    }
}
