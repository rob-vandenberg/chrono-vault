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
import QtQuick.Layouts

// --- Version ------------------------------------------------------------
// CSection.qml 0.0.25

// --- Version history ----------------------------------------------------
// v0.0.25: 18 from a frame to the next heading
// v0.0.14: What has the keyboard stays where it is when the size of the text changes
// v0.0.2: Initial release

// A section of a window with sections: its name in the list, and its page, which scrolls when it is taller than its room.
FocusScope {
    id: section
    default property alias content: column.data
    property string title
    // The section it stands under; opening that one opens its first sub-section.
    property CSection parentSection: null
    property bool hasDividerAbove: false
    // False: it isn't in the list.
    property bool isAvailable: true
    // The search finds the page by these too, which it shows nowhere.
    property list<string> alsoFoundBy: []
    // What stands at the right of its row in the list; it gets "section".
    property Component rowEnd: null
    // A page that fills its room itself, such as a list with its own scroll bar, never scrolls as a whole.
    property bool isFilling: false
    readonly property alias column: column
    readonly property alias pageItem: column
    // Set by the window.
    property bool isOpen: false
    property var window: null
    visible: isOpen
    anchors.fill: parent

    // Brings an item of the page into view.
    function show(item: Item) {
        const flickable = scroll.contentItem
        if (section.isFilling || !item)
            return
        const at = item.mapToItem(column, 0, 0).y
        if (at < flickable.contentY)
            flickable.contentY = Math.max(0, at - 6 * CScale.factor)
        else if (at + item.height > flickable.contentY + scroll.height)
            flickable.contentY = Math.min(Math.max(0, flickable.contentHeight - scroll.height), at + item.height + 6 * CScale.factor - scroll.height)
    }
    CScrollView {
        id: scroll
        anchors.fill: parent
        contentWidth: availableWidth
        contentHeight: section.isFilling ? availableHeight : column.Layout.preferredHeight
        clip: true
        CExactColumn {
            id: column
            width: scroll.availableWidth
            height: section.isFilling ? scroll.availableHeight : implicitHeight
            gap: 18 * CScale.factor
        }
    }
    // Larger text moves everything on the page down: what the user is working with, such as the slider of the font scaling, stays where it is.
    property Item keptItem: null
    property real keptAt: 0
    function ownFocusItem() {
        const item = section.Window.window ? section.Window.window.activeFocusItem : null
        for (let each = item; each; each = each.parent) {
            if (each === column)
                return item
        }
        return null
    }
    Connections {
        target: CScale
        enabled: section.isOpen && !section.isFilling
        function onTextAboutToChange() {
            if (section.keptItem)
                return
            section.keptItem = section.ownFocusItem()
            if (section.keptItem)
                section.keptAt = section.keptItem.mapToItem(scroll, 0, 0).y
        }
        function onTextChanged() { if (section.keptItem) placed.restart() }
    }
    // Before every picture, until the page stands with the new text.
    Connections {
        target: section.Window.window
        enabled: section.keptItem !== null
        function onAfterAnimating() {
            const flickable = scroll.contentItem
            const to = section.keptItem.mapToItem(column, 0, 0).y - section.keptAt
            flickable.contentY = Math.max(0, Math.min(to, flickable.contentHeight - scroll.height))
        }
    }
    Timer { id: placed; interval: 200; onTriggered: section.keptItem = null }
    // The page follows the keyboard: what gets it is always in view.
    Connections {
        target: section.Window.window
        enabled: section.isOpen
        function onActiveFocusItemChanged() {
            const item = section.Window.window.activeFocusItem
            for (let each = item; each; each = each.parent) {
                if (each === column) {
                    section.show(item)
                    return
                }
            }
        }
    }
}
