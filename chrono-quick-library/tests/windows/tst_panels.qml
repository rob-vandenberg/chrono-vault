import QtQuick
import QtTest
import QtQuick.Templates as T
import Chrono.Quick

// Table, tree, tabs, the split view, the preview panel and the color picker.
TestCase {
    id: test
    name: "Panels"
    when: windowShown
    visible: true
    width: 700
    height: 500
    CTree {
        id: tree
        width: 200
        height: 200
        nodes: [{key: "a", text: "Fruit", isOpen: true, children: [{key: "b", text: "Apple"}, {key: "c", text: "Pear"}]}, {key: "d", text: "Vegetables", children: [{key: "e", text: "Leek"}]}]
    }
    CTable {
        id: table
        x: 220
        width: 260
        height: 200
        isMultiple: true
        columns: [{title: "Name", role: "name"}, {title: "Number", role: "number", width: 80, isRight: true}]
        model: ListModel {
            ListElement { name: "One"; number: 1 }
            ListElement { name: "Two"; number: 2 }
            ListElement { name: "Three"; number: 3 }
        }
    }
    SignalSpy { id: menuOfTree; target: tree; signalName: "menuAsked" }
    SignalSpy { id: menuOfTable; target: table; signalName: "menuAsked" }
    // The key for the menu, and Shift+F10: the menu of a right click, at the row with the keyboard.
    function test_theKeysForTheMenuOfARow() {
        tree.setOpen("a", true)
        mouseClick(Outside.itemWith(tree.Window.window, "text", "Apple"))
        table.select(2, 0)
        table.currentIndex = 2
        for (const [list, spy, row, press] of [[tree, menuOfTree, "b", () => Outside.press(Qt.Key_Menu)], [tree, menuOfTree, "b", () => Outside.press(Qt.Key_F10, Qt.ShiftModifier)],
                                               [table, menuOfTable, 2, () => Outside.press(Qt.Key_Menu)], [table, menuOfTable, 2, () => Outside.press(Qt.Key_F10, Qt.ShiftModifier)]]) {
            list.view.forceActiveFocus()
            spy.clear()
            press()
            compare(spy.count, 1)
            compare(spy.signalArguments[0][0], row)
            const at = spy.signalArguments[0][1]
            verify(at.x > 0 && at.x < list.width && at.y > 0 && at.y <= list.height, "at " + at.x + ", " + at.y)
        }
        spyFree(Qt.Key_F10)
    }
    function spyFree(key) {
        menuOfTable.clear()
        Outside.press(key)
        compare(menuOfTable.count, 0)
    }
    CTabBar {
        id: tabs
        y: 220
        CTabButton { text: "First" }
        CTabButton { text: "Off"; enabled: false }
        CTabButton { text: "Third" }
    }
    CColourPicker { id: picker; onPicked: colour => test.told = colour }
    property color told
    function init() {
        test.Window.window.requestActivate()
        tryVerify(() => Outside.front() === test.Window.window)
    }
    function test_aClickInTheTree() {
        tree.setOpen("a", true)
        mouseClick(Outside.itemWith(tree.Window.window, "text", "Pear"))
        compare(tree.currentKey, "c")
        tree.setOpen("d", false)
        mouseDoubleClickSequence(Outside.itemWith(tree.Window.window, "text", "Vegetables"))
        tryVerify(() => Outside.itemWith(tree.Window.window, "text", "Leek"))
    }
    function test_aTreeStaysWhereItWasScrolled() {
        const many = []
        for (let index = 0; index < 60; ++index)
            many.push({key: "row" + index, text: "Row " + index, children: [{key: "under" + index, text: "Under"}]})
        const before = tree.nodes
        tree.nodes = many
        tree.goTo("row40")
        const at = tree.view.contentY
        verify(at > 100)
        tree.setOpen("row38", true)
        compare(tree.view.contentY, at)
        verify(Outside.itemWith(tree.Window.window, "text", "Row 38"))
        tree.nodes = before
    }
    CTextArea { id: longLine; x: 220; y: 220; width: 120; height: 60; wrapMode: TextEdit.NoWrap }
    function test_theChosenRowStaysWhenOthersMove() {
        table.select(1, 0)
        table.model.insert(0, {name: "Zero", number: 0})
        compare(table.selected, [2])
        table.model.remove(0)
        compare(table.selected, [1])
        table.model.move(1, 0, 1)
        compare(table.selected, [0])
        table.model.move(0, 1, 1)
    }
    CDialogBox {
        id: withNumber
        property int counted: 0
        transientParent: test.Window.window
        text: "How many?"
        buttons: [CStandardButton.Ok]
        CNumberField { id: amount; from: 1; to: 100; value: 5 }
        onFinished: counted = amount.value
    }
    function test_enterCountsTheTypedNumber() {
        withNumber.open()
        tryVerify(() => withNumber.activeFocusItem !== null)
        amount.contentItem.forceActiveFocus()
        const typed = withNumber.activeFocusItem
        typed.selectAll()
        Outside.type("42")
        Outside.press(Qt.Key_Return)
        tryCompare(withNumber, "visible", false)
        compare(withNumber.counted, 42)
    }
    function test_anotherListHasNoChosenRows() {
        const first = table.model
        table.select(1, 0)
        table.model = [{name: "Four", number: 4}, {name: "Five", number: 5}]
        compare(table.selected, [])
        table.model = first
    }
    function test_aLongLineFollowsTheCursor() {
        longLine.forceActiveFocus()
        Outside.type("a line that is much longer than the field is wide")
        const flickable = longLine.children.find(child => child.contentX !== undefined)
        verify(flickable.contentX > 0)
        keyClick(Qt.Key_Home)
        compare(flickable.contentX, 0)
    }
    SignalSpy { id: menus; signalName: "menuAsked" }
    function test_aHeldFingerAsksForTheMenu() {
        tree.setOpen("a", true)
        for (const [list, words] of [[tree, "Pear"], [table, "Two"]]) {
            menus.target = list
            menus.clear()
            const row = Outside.itemWith(list.Window.window, "text", words)
            const finger = touchEvent(row)
            finger.press(1, row, 5, 5).commit()
            tryCompare(menus, "count", 1, 3000)
            finger.release(1, row, 5, 5).commit()
        }
        compare(tree.currentKey, "c")
        compare(table.selected, [1])
    }
    function test_treeKeys() {
        tree.currentKey = "a"
        tree.forceActiveFocus()
        keyClick(Qt.Key_Down)
        compare(tree.currentKey, "b")
        keyClick(Qt.Key_Left)
        compare(tree.currentKey, "a")
        keyClick(Qt.Key_Left)
        keyClick(Qt.Key_Down)
        compare(tree.currentKey, "d")
        keyClick(Qt.Key_Right)
        keyClick(Qt.Key_Down)
        compare(tree.currentKey, "e")
    }
    function test_tableSelection() {
        table.forceActiveFocus()
        mouseClick(Outside.itemWith(test.Window.window, "text", "One"))
        compare(table.selected, [0])
        keyClick(Qt.Key_Down, Qt.ShiftModifier)
        compare(table.selected, [0, 1])
        keyClick(Qt.Key_End)
        compare(table.selected, [2])
        keyClick(Qt.Key_A, Qt.ControlModifier)
        compare(table.selected, [0, 1, 2])
    }
    function test_tabsStepOverADisabledOne() {
        tabs.currentIndex = 0
        tabs.itemAt(0).forceActiveFocus()
        keyClick(Qt.Key_Right)
        compare(tabs.currentIndex, 2)
    }
    function test_pickerGivesEveryColourBack() {
        for (const colour of ["#3daee9", "#803daee9", "#000000", "#ffffff", "#010203"]) {
            picker.askFor(colour)
            verify(CColourTools.isSame(picker.colour, colour), colour)
            picker.setHsv(CColourTools.hsvOf(colour))
            verify(CColourTools.isSame(picker.colour, colour), "through HSV " + colour)
            picker.finish(null)
        }
    }
    function test_pickerFields() {
        picker.askFor("#ff0000")
        tryVerify(() => picker.activeFocusItem !== null)
        picker.part(null, 255)
        verify(CColourTools.isSame(told, "#ffff00"))
        const code = Outside.itemWith(picker, "text", "#ffff00")
        verify(code)
        code.forceActiveFocus()
        code.selectAll()
        Outside.type("0f0")
        verify(CColourTools.isSame(picker.colour, "#00ff00"))
        Outside.press(Qt.Key_Return)
        verify(picker.visible, "Enter in the code field does not close")
        compare(code.text, "#00ff00")
        compare(CColourTools.fromCode("#12345"), undefined)
        verify(CColourTools.isSame(CColourTools.fromCode(" 11223344 "), "#44112233"))
        picker.finish(null)
    }
    function test_customColoursAreKept() {
        CColourTools.setCustomColour(3, "#80112233")
        compare(Outside.setting("colour-picker/custom-colours")[3], "#80112233")
        verify(Qt.colorEqual(CColourTools.customColours[3], "#80112233"))
    }
    Component {
        id: previewed
        Window {
            width: 600
            height: 300
            minimumWidth: 200
            property alias panel: panel
            CPreviewPanel {
                id: panel
                anchors.fill: parent
                panelSwitch: CPreviewSwitch { key: "test-preview" }
                list: Item { objectName: "list" }
                panel: Item {}
            }
        }
    }
    function test_previewPanelOpenedInAMaximizedWindow() {
        const window = createTemporaryObject(previewed, test)
        window.panel.panelSwitch.isOpen = false
        window.panel.panelSwitch.extra = 0
        window.show()
        tryVerify(() => window.panel.isSettled)
        const before = window.width
        window.showMaximized()
        tryVerify(() => window.width > 1000)
        window.panel.panelSwitch.toggle()
        verify(window.panel.panelWidth > 150)
        window.showNormal()
        tryCompare(window, "width", before)
        tryVerify(() => window.panel.panelWidth > 150, 2000, "as wide as it was")
        window.panel.panelSwitch.toggle()
        wait(0)
        compare(window.width, before)
    }
    function test_previewPanelInAWindowThatStartsMaximized() {
        const window = createTemporaryObject(previewed, test)
        window.panel.panelSwitch.isOpen = true
        window.show()
        tryVerify(() => window.panel.isSettled)
        window.showMaximized()
        window.hide()
        window.showMaximized()
        tryVerify(() => window.width > 1000 && window.panel.isSettled)
        window.showNormal()
        tryCompare(window, "width", 600)
        tryVerify(() => window.panel.panelWidth > 150, 2000, "as wide as it was left")
        window.panel.panelSwitch.toggle()
        tryVerify(() => window.width < 600)
    }
    function test_aWiderWindowGivesItsWidthToThePreview() {
        const window = createTemporaryObject(previewed, test)
        window.panel.panelSwitch.isOpen = false
        window.panel.panelSwitch.lines = 8
        window.show()
        tryVerify(() => window.panel.windowStands)
        window.panel.panelSwitch.toggle()
        tryVerify(() => window.panel.panelWidth > 120)
        const list = window.panel.listWidth, lines = window.panel.panelSwitch.lines
        window.width += 100
        tryVerify(() => window.panel.panelSwitch.lines > lines + 5, 2000, "the new width is kept")
        window.panel.panelSwitch.toggle()
        tryCompare(window, "width", 600)
        tryVerify(() => Math.abs(window.panel.room - list) <= 2, 2000, "the list keeps its width")
        window.panel.panelSwitch.lines = 16
    }
    function test_aPreviewIsNeverMoreThanHalfTheList() {
        const window = createTemporaryObject(previewed, test)
        window.panel.panelSwitch.isOpen = false
        window.show()
        tryVerify(() => window.panel.windowStands)
        const list = window.panel.room
        window.panel.panelSwitch.toggle()
        tryVerify(() => window.panel.panelWidth > 150)
        window.showMaximized()
        tryVerify(() => window.width > 1500)
        tryVerify(() => Math.abs(window.panel.panelWidth - list / 2) <= 2, 2000, "the list gets the rest")
        window.showNormal()
        tryVerify(() => window.width < 1000)
        window.panel.panelSwitch.isOpen = false
        window.panel.panelSwitch.lines = 16
    }
    function test_aPreviewStaysAsItIsWhenMinimized() {
        const window = createTemporaryObject(previewed, test)
        window.panel.panelSwitch.isOpen = true
        window.show()
        tryVerify(() => window.panel.isSettled && !window.panel.isGrowing)
        window.showMaximized()
        tryVerify(() => window.width > 1500)
        tryVerify(() => !window.panel.isSettling)
        const wide = window.panel.listWidth
        window.showMinimized()
        wait(50)
        window.showMaximized()
        tryVerify(() => window.width > 1500)
        wait(300)
        compare(window.panel.listWidth, wide)
    }
    function test_aPreviewThatFollowsItsPage() {
        const window = createTemporaryObject(previewed, test)
        window.panel.followsPage = true
        window.panel.panelSwitch.isOpen = true
        window.show()
        tryVerify(() => window.width > 700, 2000, "wider for the open panel")
        tryVerify(() => window.panel.isSettled && !window.panel.isGrowing)
        window.panel.visible = false
        tryCompare(window, "width", 600)
        window.panel.visible = true
        tryVerify(() => window.width > 700)
        window.panel.panelSwitch.toggle()
        tryCompare(window, "width", 600)
    }
    Component {
        id: twoPreviews
        Window {
            width: 600
            height: 300
            property alias first: first
            property alias second: second
            CPreviewSwitch { id: shared; key: "test-two-previews" }
            CPreviewPanel { id: second; anchors.fill: parent; panelSwitch: shared; visible: false }
            CPreviewPanel { id: first; anchors.fill: parent; panelSwitch: shared }
        }
    }
    function test_twoPreviewPanelsOnOneSwitch() {
        const window = createTemporaryObject(twoPreviews, test)
        window.show()
        tryVerify(() => window.first.isSettled)
        for (const [hidden, shown] of [[window.first, window.second], [window.second, window.first]]) {
            hidden.visible = false
            shown.visible = true
            tryVerify(() => shown.isSettled)
        }
        window.first.panelSwitch.toggle()
        tryVerify(() => window.width > 600)
        tryVerify(() => window.first.panelWidth > 150)
        const wide = window.first.panelWidth
        window.first.visible = false
        window.second.visible = true
        tryVerify(() => window.second.isSettled)
        tryVerify(() => Math.abs(window.second.panelWidth - wide) <= 2, 2000, "the same width on both pages")
        window.second.panelSwitch.lines = 12
        window.second.visible = false
        window.first.visible = true
        tryVerify(() => Math.abs(window.first.panelWidth - 12 * window.first.line) < 2, 2000, "the width of the other page")
        window.first.panelSwitch.toggle()
        tryCompare(window, "width", 600)
    }
    function test_aPreviewOnAPageThatShowsLaterWidensTheWindow() {
        const window = createTemporaryObject(twoPreviews, test)
        window.first.visible = false
        window.first.panelSwitch.isOpen = true
        window.show()
        tryVerify(() => window.first.windowStands)
        compare(window.width, 600)
        window.second.visible = true
        tryVerify(() => window.width > 600)
        window.second.panelSwitch.toggle()
        tryCompare(window, "width", 600)
    }
    function test_aWiderPreviewCanBeMadeNarrowerAgain() {
        const window = createTemporaryObject(previewed, test)
        window.show()
        const least = window.panel.implicitWidth
        window.width = 900
        tryCompare(window.panel, "width", 900)
        compare(window.panel.implicitWidth, least)
    }
    function test_previewPanelInAWindowThatOpensAgain() {
        const window = createTemporaryObject(previewed, test)
        window.panel.panelSwitch.isOpen = false
        window.show()
        tryVerify(() => window.panel.isSettled)
        window.panel.panelSwitch.toggle()
        tryVerify(() => window.width > 600)
        window.hide()
        window.width = 600
        window.show()
        tryVerify(() => window.panel.isSettled && window.panel.panelWidth > 150)
        window.panel.panelSwitch.toggle()
        tryVerify(() => window.panel.width < 400 && window.panel.listWidth > 0)
        window.panel.panelSwitch.toggle()
        tryVerify(() => window.panel.panelWidth > 150)
        window.panel.panelSwitch.toggle()
    }
    function test_previewPanelTakesItsOwnRoom() {
        let window = createTemporaryObject(previewed, test)
        window.show()
        tryVerify(() => window.panel.isSettled)
        verify(!window.panel.isOpen)
        const before = window.width, list = window.panel.listWidth
        window.panel.panelSwitch.toggle()
        tryVerify(() => window.width > before, 2000, "the window grows by the panel")
        verify(window.panel.panelWidth >= 100)
        window.panel.panelSwitch.toggle()
        tryCompare(window, "width", before)
        window.panel.panelSwitch.toggle()
        tryVerify(() => window.width > before)
        window.showMaximized()
        tryVerify(() => window.width > 1000)
        window.panel.panelSwitch.toggle()
        window.showNormal()
        tryCompare(window, "width", before)
        window.panel.panelSwitch.toggle()
        window.close()
        window = createTemporaryObject(previewed, test)
        window.show()
        tryVerify(() => window.panel.isOpen, 2000, "open is remembered")
    }
    CTable {
        id: resized
        visible: false
        width: 400
        height: 100
        columns: [{role: "name", title: "Name"}, {role: "size", title: "Size", width: 80}, {role: "kind", title: "Kind", width: 90}]
    }
    function test_theLineBetweenColumnsFollowsThePointer() {
        const widths = () => resized.columns.map(each => Math.round(resized.widthOf(each)))
        const first = widths()
        resized.moveLine(0, first, 30)
        compare(widths(), [first[0] + 30, 50, 90])
        resized.moveLine(1, widths(), 20)
        compare(widths(), [first[0] + 30, 70, 70])
        resized.moveLine(1, widths(), 500)
        compare(widths(), [first[0] + 30, 100, 40])
    }
}
