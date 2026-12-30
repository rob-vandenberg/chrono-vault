import QtQuick
import QtQuick.Layouts
import QtTest
import Chrono.Quick

// The font scaling, changed while windows are open: all text follows at once, rows and windows grow with it, and nothing is cut off.
FontScalingCase {
    id: test
    name: "FontScaling"
    CImportExport { id: exchange }
    Component { id: main; FontScalingWindow {} }
    Component { id: preferences; CPreferencesWindow { importExport: exchange; property alias general: general; CGeneralSection { id: general } CRegionalFormatsSection {} } }
    Component { id: without; CPreferencesWindow { CGeneralSection { hasFontScaling: false } } }
    Component { id: shortcuts; CShortcutsWindow { importExport: exchange } }
    Component { id: about; CAboutBox {} }
    Component { id: colour; CColourPicker {} }
    Component { id: keyQuestion; CKeyQuestion {} }
    Component { id: box; CDialogBox { title: "Question"; text: "In the question"; buttons: [CStandardButton.Yes, CStandardButton.No] } }

    function test_everythingOpenFollowsAtOnce_data() { return [{tag: "100%", scale: 100}, {tag: "150%", scale: 150}] }
    function test_everythingOpenFollowsAtOnce(data) {
        CProgram.scale = data.scale
        const window = createTemporaryObject(main, test)
        window.open()
        tryVerify(() => window.active)
        const given = window.table.widthOf(window.table.columns[1])
        for (const opened of [window.menu, window.drop.popup, window.tip]) {
            opened.open()
            tryVerify(() => opened.opened)
            for (const points of [8, -4, 0]) {
                CProgram.fontScaling = points
                compare(CScale.font.pointSize, 10 + points)
                check(window, "the window")
                compare(otherSizes(opened.contentItem).join(", "), "", "what is open at " + points)
                compare(cutOff(opened.contentItem).join(", "), "")
                verify(opened.visible, "it stays open")
                compare(window.sign.font.pointSize, 10)
                const f = CScale.factor
                fuzzyCompare(window.table.rowHeight, (24 + CScale.moreLine) * f, 0.01)
                fuzzyCompare(window.tree.rowHeight, (22 + CScale.moreLine) * f, 0.01)
                fuzzyCompare(window.tab.height, (28 + CScale.moreLine) * f, 0.01)
                fuzzyCompare(window.table.widthOf(window.table.columns[1]), given * CScale.textGrowth, 1.01)
                verify(points > 0 ? CScale.moreLine > 8 && CScale.textGrowth >= 1.8 : CScale.moreLine === 0 && CScale.textGrowth === 1)
            }
            opened.close()
        }
        CProgram.fontScaling = 8
        window.menu.open()
        compare(otherSizes(window.menu.contentItem).join(", "), "", "opened later")
        window.hide()
    }
    function test_everyWindowOfTheLibrary() {
        for (const [maker, what] of [[preferences, "Preferences"], [shortcuts, "Keyboard shortcuts"], [colour, "the color picker"], [box, "a question"]]) {
            const window = createTemporaryObject(maker, test)
            window.open()
            tryVerify(() => window.visible)
            for (const points of [8, -4, 0, 8]) {
                CProgram.fontScaling = points
                check(window, what)
            }
            CProgram.fontScaling = 0
            window.closeWithoutAsking ? window.closeWithoutAsking() : window.finish(null)
        }
    }
    function test_textsWithASizeOfTheirOwn() {
        const window = createTemporaryObject(about, test)
        window.open()
        tryVerify(() => window.active)
        // The CText itself, not the label in it.
        const name = Outside.itemWith(window, "text", "Chrono Example 1.0.0")
        const rights = Array.from(name.parent.children).find(item => String(item.text).startsWith("Copyright"))
        const link = Array.from(name.parent.children).find(item => String(item.text).startsWith("<a href"))
        for (const points of [8, -4, 0]) {
            CProgram.fontScaling = points
            wait(20)
            compare(name.font.pixelSize, 20 + CScale.morePixels)
            compare(rights.font.pixelSize, 15 + CScale.morePixels)
            compare(link.font.pixelSize, 15 + CScale.morePixels)
            compare(Math.sign(CScale.morePixels), Math.sign(points))
            verify(rights.y >= name.y + name.height - 0.01 && link.y >= rights.y + rights.height - 0.01, "the lines stand below each other")
            verify(link.y + link.height <= link.parent.height + 0.01)
        }
        window.close()
    }
    // A part of the font that a program sets itself leaves the size following.
    Component { id: bold; CWindow { CLabel { text: "Bold"; font.bold: true } } }
    function test_aBoldLabel() {
        const window = createTemporaryObject(bold, test)
        window.open()
        CProgram.fontScaling = 8
        check(window, "a bold label")
        window.hide()
    }
    // The slider stays under the hand of the user, though everything above it grows.
    function test_theSliderStaysInItsPlace() {
        const window = createTemporaryObject(preferences, test)
        window.open()
        tryVerify(() => window.active)
        const slider = Outside.itemWith(window, "largerTick", "0").slider
        slider.forceActiveFocus()
        wait(100)
        const place = () => slider.mapToItem(window.contentItem, 0, 0).y
        const before = place()
        for (let points = 1; points <= 8; ++points) {
            Outside.press(Qt.Key_Right)
            wait(60)
        }
        compare(CProgram.fontScaling, 8)
        wait(250)
        verify(Math.abs(place() - before) <= 1, place() + " and " + before)
        window.closeWithoutAsking()
    }
    // The longest texts of a box: a tick box doesn't wrap.
    Component {
        id: boxWithChoice
        CDialogBox { boxWidth: 420; isTextVisible: false; buttons: [CStandardButton.Ok, CStandardButton.Cancel]; CTickBox { id: choice; text: "Ota teema käyttöön tuonnin jälkeen" } }
    }
    function test_aBoxWithAChoice() {
        const window = createTemporaryObject(boxWithChoice, test)
        window.open()
        for (const points of [0, 8, 0]) {
            CProgram.fontScaling = points
            wait(100)
            check(window, "the box with a choice")
            verify(window.wantedWidth <= window.width, window.wantedWidth + " in " + window.width)
        }
        compare(window.width, 420)
        window.finish(null)
    }
    // A long link goes on in a next line.
    function test_theLinkOfTheAboutBox() {
        const window = createTemporaryObject(about, test)
        window.open()
        CProgram.fontScaling = 8
        wait(100)
        const link = Outside.itemWith(window, "text", "<a href=\"%1\">%1</a>".arg(CProgram.repositoryUrl))
        verify(link)
        verify(link.mapToItem(window.contentItem, link.width, 0).x <= window.width)
        verify(link.contentWidth <= link.width + 1)
        window.finish(null)
    }
    function test_theSlider() {
        const window = createTemporaryObject(preferences, test)
        window.open()
        tryVerify(() => window.active)
        verify(Outside.itemWith(window, "title", "Font scaling"))
        verify(Outside.itemWith(window, "text", "0 points"))
        const slider = Outside.itemWith(window, "largerTick", "0").slider
        compare(slider.from, -4)
        compare(slider.to, 8)
        slider.forceActiveFocus()
        // Every stop, there and back.
        for (const points of [1, 2, 3, 4, 5, 6, 7, 8, 8]) {
            Outside.press(Qt.Key_Right)
            compare(CProgram.fontScaling, points)
            verify(Outside.itemWith(window, "text", "+" + points + (points === 1 ? " point" : " points")))
        }
        for (const points of [7, 6, 5, 4, 3, 2, 1, 0, -1, -2, -3, -4, -4, -3, -2, -1, 0, 1, 2]) {
            Outside.press(points > CProgram.fontScaling ? Qt.Key_Right : Qt.Key_Left)
            compare(CProgram.fontScaling, points)
        }
        verify(Outside.itemWith(window, "text", "+2 points"))
        mouseClick(window.applyButton)
        compare(Number(Outside.setting("program/fontScaling")), 2)
        CProgram.fontScaling = -4
        verify(Outside.itemWith(window, "text", "\u22124 points"))
        CProgram.revert()
        compare(CProgram.fontScaling, 2)
        CProgram.restoreDefaults()
        compare(CProgram.fontScaling, 0)
        window.closeWithoutAsking()
    }
    function test_aProgramWithoutTheSlider() {
        const window = createTemporaryObject(without, test)
        window.open()
        tryVerify(() => window.active)
        verify(!Outside.itemWith(window, "title", "Font scaling"))
        verify(Outside.itemWith(window, "title", "User-interface scaling"))
        CProgram.fontScaling = 3
        check(window, "without the slider")
        window.closeWithoutAsking()
    }
    function test_theLimits() {
        CProgram.fontScaling = 20
        compare(CProgram.fontScaling, 8)
        CProgram.fontScaling = -20
        compare(CProgram.fontScaling, -4)
    }
    // A column as wide as its head, and the file window that is as wide as its heads.
    function test_theHeadsOfATable() {
        const window = createTemporaryObject(main, test)
        window.open()
        tryVerify(() => window.active)
        window.table.columns = [{title: "Name", role: "name"}, {title: "A long head of a column", role: "number", width: 20}]
        const before = window.table.widthOf(window.table.columns[1])
        for (const points of [8, -4, 0]) {
            CProgram.fontScaling = points
            check(window, "the heads")
            verify(points === 0 ? window.table.widthOf(window.table.columns[1]) === before
                                : (window.table.widthOf(window.table.columns[1]) > before) === points > 0)
        }
        window.hide()
    }
    // A width the user gave is kept as it is at 10 points.
    function test_aWidthOfTheUser() {
        const window = createTemporaryObject(main, test)
        window.open()
        tryVerify(() => window.active)
        CProgram.fontScaling = 8
        window.table.widths = {number: 100}
        fuzzyCompare(window.table.widthOf(window.table.columns[1]), 100 * CScale.textGrowth, 1.01)
        CProgram.fontScaling = 0
        fuzzyCompare(window.table.widthOf(window.table.columns[1]), 100, 0.01)
        window.hide()
    }
}
