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
// CTabBar.qml 0.0.14

// --- Version history ----------------------------------------------------
// v0.0.14: As high as its tabs with larger text
// v0.0.2: Initial release

// A row of tabs; the page of the open one stands below it (CTabPanel).
T.TabBar {
    id: bar
    spacing: 2 * CScale.factor
    implicitWidth: contentItem.contentWidth
    implicitHeight: contentHeight
    Accessible.role: Accessible.PageTabList
    // The arrow keys, Home and End step over a tab that is switched off.
    function step(from, by) {
        for (let index = from; index >= 0 && index < count; index += by) {
            if (itemAt(index).enabled) {
                setCurrentIndex(index)
                itemAt(index).forceActiveFocus(Qt.TabFocusReason)
                return
            }
        }
    }
    Keys.onPressed: event => {
        const right = mirrored ? -1 : 1
        const moves = {[Qt.Key_Right]: [currentIndex + right, right], [Qt.Key_Left]: [currentIndex - right, -right],
                       [Qt.Key_Home]: [0, 1], [Qt.Key_End]: [count - 1, -1]}
        if (moves[event.key] === undefined || (event.modifiers & ~Qt.KeypadModifier))
            return
        event.accepted = true
        step(...moves[event.key])
    }
    contentItem: ListView {
        keyNavigationEnabled: false
        model: bar.contentModel
        currentIndex: bar.currentIndex
        implicitHeight: (28 + CScale.moreLine) * CScale.factor
        spacing: bar.spacing
        orientation: ListView.Horizontal
        boundsBehavior: Flickable.StopAtBounds
        flickableDirection: Flickable.AutoFlickIfNeeded
        snapMode: ListView.SnapToItem
        highlightMoveDuration: 0
        highlightRangeMode: ListView.ApplyRange
        preferredHighlightBegin: 24
        preferredHighlightEnd: width - 24
    }
}
