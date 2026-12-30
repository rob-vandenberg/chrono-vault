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
// CPreviewPanel.qml 0.0.14

// --- Version history ----------------------------------------------------
// v0.0.14: The panel is wider with larger text, also while it is open
// v0.0.2: Initial release

// A list with a preview panel at its right: a bar between them, and in the margin right of them a tab that opens and closes the panel.
// The panel opens outward: the window grows by its width, moves left when the screen has no room, and only the rest is taken from the
// list. Dragged shut, it closes. Give it the room of the list and the 12 pixels of the margin of the window.
Item {
    id: view
    property alias list: listArea.data
    property alias panel: panelArea.data
    property CPreviewSwitch panelSwitch: CPreviewSwitch {}
    // The panel never changes the width of its window: it takes its room from the list.
    property bool keepsWindowWidth: false
    // On a page of a window with pages: the window is wider only while the page shows, and never keeps that width.
    property bool followsPage: false
    property real smallestPanel: 100
    readonly property bool isOpen: panelSwitch.isOpen
    readonly property real bar: 8 * CScale.factor
    readonly property real margin: 12 * CScale.factor
    readonly property real room: width - margin
    // With larger text the panel is as much wider.
    readonly property real line: 17 * CScale.textGrowth * CScale.factor
    readonly property real least: smallestPanel * CScale.textGrowth * CScale.factor
    // At most half the list as it is without the panel: what a wider window has more goes to the list.
    property real most: Infinity
    readonly property real leastList: Math.max(0, room - bar - most)
    // While open: the width of the list. A wider or narrower window goes to the panel.
    property real listWidth: 0
    readonly property real panelWidth: isOpen ? Math.max(0, room - bar - listArea.width) : 0
    readonly property var window: Window.window
    // Minimized, it stands as before.
    readonly property bool fillsScreen: window && (window.visibility === Window.Minimized ? wasFilling : window.visibility === Window.Maximized || window.visibility === Window.FullScreen)
    // On Wayland a program neither knows nor sets its place, so a window that grows can leave the screen: there the list makes room.
    readonly property bool mayGrow: !keepsWindowWidth && !Qt.platform.pluginName.startsWith("wayland")
    readonly property bool canGrow: mayGrow && !fillsScreen
    // Whether the panel is as it was left; until then the switch changes nothing.
    property bool isReady: false
    // Whether the window stands there already: a panel on a page that shows later widens it, as at a click.
    property bool windowStands: false
    // The room the sizes were given at: at that room there is no new width to keep.
    property real sharedAt: -1
    // The window was asked to grow and has not got its width yet.
    property bool isGrowing: false
    // For a moment after a window opens or stops filling the screen, its size comes in steps: the panel keeps its width in each.
    property bool isSettling: false
    Timer { id: settling; interval: 100; onTriggered: view.isSettling = false }
    Timer { interval: 100; running: view.window && view.window.visible && !view.windowStands; onTriggered: view.windowStands = true }
    // Once a drag at the edge of the window rests.
    Timer { id: resting; interval: view.isGrowing ? 500 : 100; onTriggered: { view.isGrowing = false; view.keep() } }
    readonly property bool isSettled: isReady && !isSettling
    implicitWidth: Array.from(listArea.children).reduce((most, one) => Math.max(most, one.implicitWidth), 0) + margin
                   + (isOpen && isSettled && !isGrowing ? bar + least : 0)
    implicitHeight: 200 * CScale.factor

    // The panel gets its kept width and the list the rest; the window keeps its width.
    function share() {
        // At the start the list is what it is once the panel is closed: smaller than the room only when the window grew for the panel.
        const first = mayGrow ? (room - bar) / 3 : room / 2
        const width = Math.round(Math.max(least, Math.min(panelSwitch.lines * line, most === Infinity ? first : Math.min(most, (room - bar) * 2 / 3))))
        if (most === Infinity)
            most = mayGrow ? Math.max(width, (room - bar - width) / 2) : Math.max(least, room / 2 * CScale.textGrowth)
        listWidth = room - bar - width
        sharedAt = room
    }
    function openIt() {
        if (!visible || !window)
            return
        const content = room
        most = Math.max(least, content / 2)
        const width = Math.round(Math.min(most, Math.max(least, panelSwitch.lines * line)))
        let grow = 0
        if (canGrow) {
            // To the right as far as the screen has room; then the whole window moves left; only then the list gives.
            const area = CWindowTools.areaOf(window)
            grow = Math.max(0, Math.min(width + bar, area.width - window.width))
            const over = window.x + window.width + grow - (area.x + area.width)
            if (over > 0)
                window.x = Math.max(area.x, window.x - over)
        }
        setExtra(grow)
        panelSwitch.inward = width + bar - grow
        listWidth = content - panelSwitch.inward
        sharedAt = content + grow
        if (grow > 0) {
            isGrowing = true
            window.width += grow
            resting.restart()
        }
    }
    function setExtra(pixels) {
        panelSwitch.extra = pixels
        // The size a window goes back to has the room it had before it filled the screen.
        if (followsPage && !fillsScreen)
            CWindowTools.leaveOut(window, Math.round(pixels))
    }
    // What the window is wider for the panel changes by as much as the panel does.
    function countExtra(panel) {
        if (mayGrow)
            setExtra(Math.max(0, panel + bar - panelSwitch.inward))
    }
    function keep() {
        if (!isReady || !isOpen || !visible || fillsScreen || isSettling || room === sharedAt)
            return
        countExtra(panelWidth)
        panelSwitch.lines = panelWidth / line
    }
    function closeIt() {
        if (visible)
            takeBack()
        else if (!followsPage)
            // Closed from another tab: after the panel in view, if there is one, which gives everything back itself.
            Qt.callLater(giveBack)
    }
    function takeBack() {
        if (!window)
            return
        if (!fillsScreen && !isGrowing && room !== sharedAt) {
            const panel = Math.max(least, Math.min(most, room - bar - listWidth))
            countExtra(panel)
            panelSwitch.lines = panel / line
        }
        giveBack()
    }
    function giveBack() {
        const extra = panelSwitch.extra
        setExtra(0)
        panelSwitch.inward = 0
        if (fillsScreen)
            owed = extra
        else if (extra > 0)
            window.width = Math.max(window.minimumWidth, window.width - extra)
    }
    // Closed while the window filled the screen: it gets narrower once it has its own size again.
    property real owed: 0
    property bool wasFilling: false
    Connections {
        target: view.window
        function onVisibilityChanged() {
            if (view.window.visibility === Window.Minimized)
                return
            if (view.window.visibility === Window.Hidden) {
                // It opens again as at the start: at its first size, or at the size it was left with.
                view.isReady = false
                view.most = Infinity
                view.windowStands = false
                view.owed = 0
                view.panelSwitch.extra = 0
                view.panelSwitch.inward = 0
            } else if (view.wasFilling && !view.fillsScreen) {
                view.settle()
                Qt.callLater(view.leaveScreen)
            }
            view.wasFilling = view.fillsScreen
            Qt.callLater(view.begin)
        }
    }
    function settle() {
        isSettling = true
        settling.restart()
    }
    function leaveScreen() {
        if (fillsScreen || !window)
            return
        if (isOpen) {
            if (owed > 0)
                panelSwitch.extra = owed
            else if (visible)
                share()
        } else if (owed > 0) {
            window.width = Math.max(window.minimumWidth, window.width - owed)
        }
        owed = 0
    }
    // Larger or smaller text: the open panel gets as much wider or narrower, and the list the rest.
    property real sharedGrowth: 1
    Component.onCompleted: sharedGrowth = CScale.textGrowth
    Connections {
        target: CScale
        function onTextChanged() { Qt.callLater(view.followText) }
    }
    function followText() {
        const change = CScale.textGrowth / sharedGrowth
        sharedGrowth = CScale.textGrowth
        if (change === 1)
            return
        most *= change
        hasNewText = true
        if (isReady && isOpen && visible && !isGrowing && !isSettling)
            shareAgain()
    }
    // The size of the text changed since the panel and the list shared the room.
    property bool hasNewText: false
    function shareAgain() {
        share()
        // The list gave what the text needs, not the window: closing the panel doesn't take it off the window.
        if (hasNewText && mayGrow)
            panelSwitch.inward = panelWidth + bar - panelSwitch.extra
        hasNewText = false
    }
    onIsOpenChanged: if (isReady) isOpen ? openIt() : closeIt()
    onRoomChanged: {
        if (isReady && isOpen && isSettling && !fillsScreen && visible)
            share()
        else
            resting.restart()
        Qt.callLater(begin)
    }
    onVisibleChanged: {
        if (isReady && isOpen && followsPage)
            visible ? Qt.callLater(openIt) : takeBack()
        // Another panel on the same switch may have got another width meanwhile.
        else if (isReady && isOpen && visible)
            Qt.callLater(shareAgain)
        Qt.callLater(begin)
    }
    function begin() {
        if (isReady || room <= 0 || !visible || !window || !window.visible)
            return
        isReady = true
        if (!isOpen)
            return
        if ((windowStands || followsPage) && panelSwitch.extra === 0 && panelSwitch.inward === 0) {
            openIt()
            return
        }
        settle()
        share()
        // The size the window opens with already holds the open panel.
        if (windowStands)
            return
        if (mayGrow)
            countExtra(room - bar - listWidth)
        else
            panelSwitch.inward = room - listWidth
    }
    Item {
        id: listArea
        visible: width > 0
        height: parent.height
        width: view.isOpen ? Math.max(0, Math.min(Math.max(view.listWidth, view.leastList), view.room - view.bar - (dragging.active ? 0 : view.least))) : view.room
        clip: true
    }
    CSplitHandle {
        id: splitter
        visible: view.isOpen
        x: listArea.width
        width: view.bar
        height: parent.height
        HoverHandler { cursorShape: Qt.SplitHCursor }
        DragHandler {
            id: dragging
            target: null
            xAxis.enabled: true
            yAxis.enabled: false
            property real from: 0
            onActiveChanged: {
                if (active) {
                    from = listArea.width
                    view.listWidth = from
                    return
                }
                const width = view.room - view.bar - view.listWidth
                view.sharedAt = view.room
                if (width < view.least / 2) {
                    // Dragged shut.
                    if (!view.fillsScreen)
                        view.countExtra(Math.max(0, width))
                    view.panelSwitch.isOpen = false
                } else {
                    view.panelSwitch.lines = Math.max(width, view.least) / view.line
                    if (!view.fillsScreen)
                        view.countExtra(Math.max(width, view.least))
                }
            }
            onActiveTranslationChanged: if (active) view.listWidth = Math.max(view.leastList, Math.min(view.room - view.bar, from + activeTranslation.x))
        }
    }
    Rectangle {
        visible: view.isOpen
        x: splitter.x + splitter.width
        width: view.panelWidth
        height: parent.height
        color: view.CStyle.colours.previewBackground
        clip: true
        Item { id: panelArea; anchors.fill: parent }
    }
    // The tab: right of the list, two lines high, in the middle.
    Rectangle {
        id: tab
        width: 10 * CScale.factor
        height: Math.min(parent.height, 2 * view.line)
        x: view.room + 1 * CScale.factor
        // In the middle of the part in view, on a page that scrolls.
        readonly property Item page: {
            let up = view.parent
            while (up && !(up instanceof Flickable))
                up = up.parent
            return up
        }
        readonly property real above: page ? Math.max(0, page.contentY - view.mapToItem(page.contentItem, 0, 0).y) : 0
        readonly property real below: page ? Math.min(view.height, above + page.height) : view.height
        y: above + Math.max(0, below - above - height) / 2
        color: view.CStyle.colours.previewTab
        activeFocusOnTab: true
        Keys.onSpacePressed: view.panelSwitch.toggle()
        Keys.onReturnPressed: view.panelSwitch.toggle()
        Keys.onEnterPressed: view.panelSwitch.toggle()
        border.width: activeFocus ? 1 : 0
        border.color: view.CStyle.colours.focusRing
        Accessible.focusable: true
        Accessible.role: Accessible.Button
        Accessible.name: qsTr("Details")
        Accessible.onPressAction: view.panelSwitch.toggle()
        CArrow {
            anchors.centerIn: parent
            rotation: view.isOpen ? 90 : -90
            color: view.CStyle.colours.previewTabArrow
        }
        HoverHandler { id: over; cursorShape: Qt.PointingHandCursor }
        TapHandler { onTapped: view.panelSwitch.toggle() }
        CToolTip { visible: over.hovered; text: qsTr("Details") }
    }
}
