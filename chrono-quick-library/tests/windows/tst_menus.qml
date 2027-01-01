import QtQuick
import QtTest
import Chrono.Quick

// --- Version ------------------------------------------------------------
// tst_menus.qml 0.0.28

// --- Version history ----------------------------------------------------
// v0.0.28: Initial release

// The width of a menu with entries, a separator, a submenu and a hidden entry, in a window where it fits and in one where it scrolls.
TestCase {
    id: test
    name: "Menus"
    when: windowShown
    visible: true

    function init() { failOnWarning(/Binding loop/) }

    Component {
        id: withMenu
        CWindow {
            property alias menu: menu
            property alias submenu: submenu
            property alias hidden: hidden
            property alias last: last
            // Every room for the bar the menu had since it was made
            property var rooms: []
            width: 400
            CMenu {
                id: menu
                onBarRoomChanged: rooms.push(barRoom)
                // The widest one in view is the last: each entry makes the menu wider while it opens.
                CMenuItem { text: "Copy" }
                CMenuItem { id: hidden; text: "An entry that is hidden and much wider than all others"; visible: false; height: visible ? implicitHeight : 0 }
                CMenuSeparator {}
                CMenu {
                    id: submenu
                    title: "More"
                    CMenuItem { text: "Rename" }
                    CMenuItem { text: "Another hidden entry, wider than the others"; visible: false; height: visible ? implicitHeight : 0 }
                    CMenuItem { text: "Move to another folder" }
                }
                CMenuItem { id: last; text: "Open the folder of this item" }
            }
        }
    }

    function barOf(menu) { return menu.contentItem.parent.children.find(item => item instanceof CScrollBar) }
    function opened(height) {
        const window = createTemporaryObject(withMenu, test, {height: height})
        window.show()
        tryVerify(() => window.active)
        window.menu.popup(20, 0)
        tryVerify(() => window.menu.opened)
        wait(50)
        return window
    }

    function test_width_data() {
        return [{tag: "it fits", height: 400, scrolls: false}, {tag: "it scrolls", height: 70, scrolls: true}]
    }
    function test_width(data) {
        const window = opened(data.height), menu = window.menu, bar = barOf(menu), first = menu.itemAt(0)
        // The bar never comes for a moment only.
        compare(window.rooms, data.scrolls ? [bar.width] : [])
        compare(bar.visible, data.scrolls)
        // The widest entry in view, the edge of 1 on either side, and the bar where there is one
        compare(menu.width, Math.ceil(window.last.implicitWidth) + 2 + (data.scrolls ? bar.width : 0))
        compare(first.width, menu.width - 2 - (data.scrolls ? bar.width : 0))
        if (data.scrolls)
            compare(first.mapToItem(bar, first.width, 0).x, 0)
        // Open when the window gets higher or lower
        window.height = data.scrolls ? 400 : 70
        tryCompare(bar, "visible", !data.scrolls)
        compare(menu.width, Math.ceil(window.last.implicitWidth) + 2 + (data.scrolls ? 0 : bar.width))
        // And once more
        menu.close()
        tryVerify(() => !menu.visible)
        menu.popup(20, 0)
        tryVerify(() => menu.opened)
        compare(menu.width, Math.ceil(window.last.implicitWidth) + 2 + (data.scrolls ? 0 : bar.width))
        window.hide()
    }
    function test_submenu() {
        const window = opened(400), submenu = window.submenu
        submenu.open()
        tryVerify(() => submenu.opened)
        compare(submenu.barRoom, 0)
        compare(submenu.width, Math.max(120, Math.ceil(submenu.itemAt(2).implicitWidth) + 2))
        window.hide()
    }
    function test_theHiddenEntryIsShown() {
        const window = opened(400), menu = window.menu
        const before = menu.width
        window.hidden.visible = true
        tryCompare(menu, "width", Math.ceil(window.hidden.implicitWidth) + 2)
        verify(menu.width > before)
        window.hidden.visible = false
        tryCompare(menu, "width", before)
        window.hide()
    }
}
