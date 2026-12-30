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
// CScrollView.qml 0.0.4

// --- Version history ----------------------------------------------------
// v0.0.4: Room around the content
// v0.0.2: Initial release

// A page that scrolls when it is taller than its room. It stops at its ends and is never pulled past them.
T.ScrollView {
    id: control
    implicitWidth: contentWidth + leftPadding + rightPadding
    implicitHeight: contentHeight + topPadding + bottomPadding
    // Room around the content, beside the scroll bar.
    property real edge: 0
    topPadding: edge
    bottomPadding: edge
    rightPadding: edge + (bar.visible && !mirrored ? bar.width : 0)
    leftPadding: edge + (bar.visible && mirrored ? bar.width : 0)
    T.ScrollBar.vertical: CScrollBar {
        id: bar
        parent: control
        x: control.mirrored ? 0 : control.width - width
        height: control.height
    }
    // As a property: a child would make the flickable before the scroll bar is there, and the bar would never hear of it.
    readonly property Binding ends: Binding {
        target: control.contentItem
        property: "boundsBehavior"
        value: Flickable.StopAtBounds
        when: control.contentItem && control.contentItem.boundsBehavior !== undefined
    }
}
