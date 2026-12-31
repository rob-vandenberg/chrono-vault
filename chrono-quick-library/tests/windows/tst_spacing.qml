import QtQuick
import QtQuick.Layouts
import QtQuick.Templates as T
import QtTest
import Chrono.Quick

// The gaps of the windows as they are drawn, each 6, 12, 18 or 24 at 100%, and the scroll bar at every scale.
TestCase {
    id: test
    name: "Spacing"
    when: windowShown
    visible: true
    width: 400
    height: 300
    function init() {
        CProgram.restoreDefaults()
        CProgram.save()
        CProgram.scale = 100
    }
    function cleanup() { CProgram.revert() }

    // Every item in view that is what "is" says, from top to bottom as they were made.
    function all(item, is, found = []) {
        if (!item.visible)
            return found
        if (is(item))
            found.push(item)
        for (const child of item.children)
            all(child, is, found)
        return found
    }
    function one(window, is) { return all(window.contentItem, is)[0] }
    function button(window, words) { return one(window, item => item instanceof CButton && CMnemonics.plain(item.text) === words) }
    // Where it is drawn in its window.
    function place(item) {
        const at = item.mapToItem(item.Window.window.contentItem, 0, 0)
        return {left: at.x, top: at.y, right: at.x + item.width, bottom: at.y + item.height}
    }

    CImportExport { id: exchange }
    Component { id: preferences; CPreferencesWindow { importExport: exchange; CGeneralSection {} } }
    function test_thePreferencesWindow() {
        const window = createTemporaryObject(preferences, test)
        window.open()
        tryVerify(() => window.active)
        window.height = 900 // the whole page without a scroll bar
        wait(100)
        const search = place(window.searchField), list = place(one(window, item => item instanceof ListView).parent)
        const cancel = place(window.cancelButton), apply = place(window.applyButton), ok = place(window.okButton)
        const restore = place(window.restoreDefaultsButton)
        // The edge
        compare(search.left, 12)
        compare(search.top, 12)
        compare(window.width - cancel.right, 12)
        compare(window.height - cancel.bottom, 12)
        // The buttons
        compare(ok.top - list.bottom, 24)
        compare(apply.left - ok.right, 6)
        compare(cancel.left - apply.right, 6)
        compare(place(button(window, "Export...")).left - place(button(window, "Import...")).right, 6)
        compare(list.top - search.bottom, 6)
        // The page
        const groups = all(window.contentItem, item => item instanceof CGroupBox)
        verify(groups.length >= 5)
        let above = null
        for (const group of groups) {
            const heading = place(group.label), frame = place(group.background)
            compare(frame.left - list.right, 18, group.title)
            compare(frame.left, restore.left, group.title)
            compare(window.width - frame.right, 12, group.title)
            compare(frame.top - heading.bottom, 6, group.title)
            if (above !== null)
                compare(heading.top - above, 18, group.title)
            above = frame.bottom
            // Between the outline, a pixel wide, and what stands in it
            compare(group.background.border.width, 1)
            const inside = place(group.contentItem)
            compare(inside.left - frame.left - 1, 12, group.title)
            compare(inside.top - frame.top - 1, 12, group.title)
            compare(frame.right - 1 - inside.right, 12, group.title)
            compare(frame.bottom - 1 - inside.bottom, 12, group.title)
            compare(group.contentHeight, group.contentItem.height, group.title)
        }
        // What stands in the frames
        const radio = words => one(window, item => item instanceof CRadioButton && item.text === words)
        const light = radio("Light"), dark = radio("Dark")
        compare(place(dark).top - place(light).bottom, 6)
        compare(place(light.indicator).left - place(groups[1].background).left - 1, 12)
        const now = button(window, "Check Now")
        compare(place(now).left - place(one(window, item => item.objectName === "updateInterval")).right, 6)
        const custom = place(radio("Custom"))
        compare(place(button(window, "Import Theme...")).left - custom.right, 6)
        const row = one(window, item => item instanceof CScaleSlider)
        compare(row.children[1].x - row.slider.x - row.slider.width, 12)
        window.closeWithoutAsking()
    }

    // The letters of a date format stay inside their frame in every language, beside the fields or below them.
    Component { id: regional; CPreferencesWindow { CRegionalFormatsSection { hasLongDate: true } } }
    function test_theLettersOfADate() {
        const window = createTemporaryObject(regional, test)
        CFormats.setFollowsSystem(CFormats.Date, false)
        CFormats.setPart("dateOrder", CFormats.CustomOrder)
        window.open()
        window.width = window.minimumWidth
        for (const points of [0, 8]) {
            CProgram.fontScaling = points
            for (const language of ["da", "de", "en_GB", "es", "fr", "it", "nl", "nb", "pt_PT", "fi", "sv", "ja", "en_US"]) {
                CProgram.language = language
                wait(30)
                const group = place(all(window.contentItem, item => item instanceof CGroupBox)[0].contentItem)
                const letters = one(window, item => item.objectName === "dateLetters"), fields = one(window, item => item.objectName === "dateFields")
                const where = language + " " + points
                verify(letters.opacity === 1, where)
                verify(place(letters).right <= group.right + 0.5, where + ": the letters end at " + place(letters).right + " of " + group.right)
                verify(place(letters).bottom <= group.bottom + 0.5, where)
                for (const text of all(fields, item => item instanceof CText || item instanceof CTextField || item instanceof CDropDown || item instanceof CTickBox)) {
                    const needs = text instanceof CText ? text.contentWidth : text.width
                    verify(place(text).left + needs <= (letters.parent.isStacked ? group.right : place(letters).left) + 0.5, where + ": " + text.text)
                }
                if (place(letters).left < place(fields).right)
                    compare(place(letters).top - place(fields).bottom, 18, where)
                if (language === "en_US")
                    compare(place(letters).top === place(fields).top, points === 0, where)
            }
        }
        CProgram.language = "en_US"
        CFormats.revert()
        window.closeWithoutAsking()
    }

    // On the page Keyboard Shortcuts a name breaks between words only: with larger text the keys stand below it where there is no room beside
    // it. The buttons below the list are whole, also of a list with a share of the room.
    Component { id: shortcutsWindow; CShortcutsWindow { importExport: exchange } }
    function test_theNamesOfTheCommands() {
        Outside.nameCommands({open: "Zwischenablage automatisch leeren", save: "Master-Passwort ändern", comment: "Tastenkombinationen anzeigen", other: "設定を開く"})
        const window = createTemporaryObject(shortcutsWindow, test)
        window.open()
        window.width = window.minimumWidth
        window.height = window.minimumHeight
        for (const scale of [100, 90, 130]) {
            CProgram.scale = scale
            for (const points of [0, 8]) {
                CProgram.fontScaling = points
                for (const language of scale === 100 ? ["da", "de", "en_GB", "es", "fr", "it", "nl", "nb", "pt_PT", "fi", "sv", "ja", "en_US"] : ["de", "fr", "ja"]) {
                    CProgram.language = language
                    for (const share of language === "de" ? [0, 15] : [0]) {
                        window.listShare = share
                        wait(20)
                        const where = [language, scale, points, share].join(" ")
                        const page = window.shownSection
                        for (const button of all(window.contentItem, item => item instanceof CButton && item.text !== "+" && item.text !== "\u00d7"))
                            verify(button.width >= button.implicitWidth - 1, where + ": " + button.text + " " + button.width + " of " + button.implicitWidth)
                        for (const name of ["Zwischenablage automatisch leeren", "Master-Passwort ändern", "Tastenkombinationen anzeigen"]) {
                            const text = one(window, item => item instanceof CText && item.text === name)
                            verify(text, where + ": " + name)
                            verify(text.width >= CWindowTools.widthOfWords([name], text.font) * CScale.factor - 1.1, where + ": " + name + " in " + text.width)
                            // A layout works on whole pixels.
                            let frame = text
                            while (!(frame instanceof CGroupBox))
                                frame = frame.parent
                            verify(place(text).right <= place(frame.contentItem).right + 1, where + ": " + name + " ends at " + place(text).right)
                            verify(text.contentWidth <= text.width + 1.1, where + ": " + name)
                        }
                        if (points === 0 && share === 0)
                            verify(!page.isStacked, where)
                        if (points === 8 && language === "de")
                            verify(page.isStacked, where)
                    }
                }
            }
        }
        window.closeWithoutAsking()
        CProgram.language = "en_US"
        Outside.nameCommands({})
    }

    // The button for a new command of the user stands below the rows.
    Component {
        id: own
        CPreferencesWindow { CKeyboardShortcutsSection { page: ({title: "Own", ids: ["open", "save"], isOwn: true, otherNames: []}) } }
    }
    function test_theCommandsOfTheUser() {
        const window = createTemporaryObject(own, test)
        window.open()
        wait(100)
        const rows = one(window, item => item.objectName === "rows"), add = one(window, item => item.objectName === "addOwn")
        verify(rows.height > 0)
        compare(place(add).top - place(rows).bottom, 6)
        window.closeWithoutAsking()
    }

    Component {
        id: box
        CDialogBox {
            property alias first: first
            property alias second: second
            type: CDialogBox.Confirmation
            text: "A question"
            buttons: [CStandardButton.Ok, CStandardButton.Cancel]
            CTickBox { id: first; text: "One" }
            CTickBox { id: second; text: "Two" }
        }
    }
    function test_aMessageBox() {
        const window = createTemporaryObject(box, test)
        window.open()
        wait(50)
        const icon = place(one(window, item => item instanceof CIcon)), words = place(one(window, item => item instanceof CText && item.text === "A question"))
        const ok = place(window.button(CStandardButton.Ok)), cancel = place(window.button(CStandardButton.Cancel))
        compare(icon.left, 12)
        compare(icon.top, 12)
        compare(words.left - icon.right, 18)
        compare(place(window.first).top - icon.bottom, 6)
        compare(place(window.first.indicator).left, 12)
        compare(place(window.second).top - place(window.first).bottom, 6)
        compare(ok.top - place(window.second).bottom, 24)
        compare(cancel.left - ok.right, 6)
        compare(window.width - cancel.right, 12)
        compare(window.height - cancel.bottom, 12)
        window.finish(null)
    }

    // Radio buttons and tick boxes have no room of their own; a click just beside them still counts, up to the next one.
    Component {
        id: choices
        CWindow {
            firstSize: Qt.size(300, 200)
            property alias one: one
            property alias two: two
            property alias tick: tick
            Column {
                x: 20; y: 20; spacing: 6
                CRadioButton { id: one; text: "One"; checked: true }
                CRadioButton { id: two; text: "Two" }
                CTickBox { id: tick; text: "Tick" }
            }
        }
    }
    function test_aClickBesideAChoice() {
        const window = createTemporaryObject(choices, test)
        window.open()
        tryVerify(() => window.active)
        compare(window.two.y - window.one.y - window.one.height, 6)
        mouseClick(window.contentItem, 16, 20 + window.two.y - 2)
        verify(window.two.checked)
        mouseClick(window.contentItem, 16, 20 + window.one.y + window.one.height + 2)
        verify(window.one.checked)
        mouseClick(window.contentItem, 16, 20 + window.tick.y - 2)
        verify(window.tick.checked && window.one.checked)
        mouseClick(window.contentItem, 5, 20 + window.tick.y + 5)
        verify(window.tick.checked)
        window.hide()
    }

    Component {
        id: bars
        CWindow {
            firstSize: Qt.size(700, 500)
            property alias standing: standing
            property alias lying: lying
            property alias wide: wide
            property alias drop: drop
            property alias menu: menu
            property alias area: area
            property alias table: table
            CScrollBar { id: standing; x: 10; y: 10; height: 200 * CScale.factor; policy: T.ScrollBar.AlwaysOn; size: 0.4 }
            CScrollBar { id: lying; orientation: Qt.Horizontal; x: 80; y: 10; width: 200 * CScale.factor; policy: T.ScrollBar.AlwaysOn; size: 0.4 }
            CScrollBar { id: wide; x: 80; y: 80; width: 31; height: 150 * CScale.factor; policy: T.ScrollBar.AlwaysOn; size: 0.01 }
            CDropDown { id: drop; x: 200; y: 80; model: 60 }
            CButton { x: 350; y: 80; text: "Menu"; CMenu { id: menu; Repeater { model: 60; CMenuItem { required property int index; text: "Entry " + index } } } }
            CTextArea { id: area; x: 200; y: 130; width: 200; height: 120; wrapMode: TextEdit.NoWrap; text: Array(30).fill("A line that is wider than its field, however wide").join("\n") }
            CTable { id: table; x: 420; y: 130; width: 200; height: 120; model: 60; columns: [{title: "Name", role: "name"}] }
        }
    }
    function test_theScrollBar_data() { return [{tag: "50", scale: 50}, {tag: "90", scale: 90}, {tag: "100", scale: 100}, {tag: "130", scale: 130}, {tag: "200", scale: 200}] }
    function test_theScrollBar(data) {
        CProgram.scale = data.scale
        const window = createTemporaryObject(bars, test)
        window.open()
        wait(50)
        const factor = data.scale / 100, thick = Math.round(14 * factor), margin = Math.round(2 * factor)
        for (const bar of [window.standing, window.lying, window.wide]) {
            const stands = bar.vertical, painted = bar.background, handle = bar.contentItem
            const across = stands ? "width" : "height", along = stands ? "height" : "width", start = stands ? "x" : "y", from = stands ? "y" : "x"
            const wanted = bar === window.wide ? 31 - 2 * margin : thick
            compare(bar[across], wanted + 2 * margin)
            compare(painted[across], wanted)
            compare(painted[start], margin)
            // The handle stands inside it, with 2 of the bar on either side, whatever width the bar has.
            const inner = Math.round(2 * factor)
            // None at the ends
            compare(painted[along], bar[along])
            compare(painted[from], 0)
            fuzzyCompare(painted.radius, 4 * factor, 0.001)
            compare(handle[across], wanted - 2 * inner)
            compare(handle[start], margin + inner)
            if (bar !== window.wide && data.scale === 100)
                compare(handle[across], 10)
            verify(handle[along] >= 32 * factor - 0.01)
            fuzzyCompare(handle.radius, Math.min(handle.width, handle.height) / 2, 0.001)
            // The handle runs between the arrows, which stand in the middle.
            verify(handle[from] >= thick && handle[from] + handle[along] <= bar[along] - thick + 0.01)
            const arrows = all(bar, item => item instanceof CArrow)
            compare(arrows.length, 2)
            for (const arrow of arrows) {
                const picture = arrow.children[0]
                const middle = picture.mapToItem(bar, picture.width / 2, picture.height / 2)
                fuzzyCompare(middle[start], bar[across] / 2, 0.001, "the arrow at " + data.scale)
            }
        }
        window.hide()
    }
    // Its handle is 32 long at least and shorter only where the bar is too short, so it can always be dragged to both ends; a press beside it
    // in the bar takes it too.
    function test_theHandleIsDragged_data() {
        const all = []
        for (const scale of [90, 100, 130])
            for (const length of [200, 64, 56, 40])
                all.push({tag: scale + " " + length, scale: scale, length: length})
        return all
    }
    function test_theHandleIsDragged(data) {
        CProgram.scale = data.scale
        const window = createTemporaryObject(bars, test)
        window.open()
        tryVerify(() => window.active)
        const bar = window.standing, factor = data.scale / 100
        bar.size = 0.01
        bar.height = Math.round(data.length * factor)
        wait(30)
        const handle = bar.contentItem, track = bar.height - 2 * bar.thickness
        if (track >= 40 * factor)
            verify(handle.height >= 32 * factor - 0.01, handle.height)
        verify(handle.height < track && handle.height > 0)
        // At its left edge: in the painted bar, beside the handle.
        const x = bar.x + bar.margin + 0.5, from = bar.y + handle.y + handle.height / 2
        verify(bar.margin + 0.5 < handle.x)
        mousePress(window.contentItem, x, from)
        verify(bar.pressed)
        compare(bar.position, 0)
        mouseMove(window.contentItem, x, from + track)
        fuzzyCompare(bar.position, 1 - bar.size, 0.001)
        fuzzyCompare(handle.y + handle.height, bar.height - bar.thickness, 0.01)
        mouseMove(window.contentItem, x, from - track)
        fuzzyCompare(bar.position, 0, 0.001)
        fuzzyCompare(handle.y, bar.thickness, 0.01)
        mouseRelease(window.contentItem, x, from - track)
        window.hide()
    }
    // The bar as it is painted: nothing in its margin, no border, and arrows that are the same to the left and to the right.
    function test_thePaintedScrollBar() {
        const window = createTemporaryObject(bars, test)
        window.open()
        wait(50)
        const picture = grabImage(window.contentItem)
        const isBehind = (x, y) => Qt.colorEqual(picture.pixel(x, y), window.color)
        for (const y of [30, 100, 180]) {
            for (const x of [10, 11, 26, 27])
                verify(isBehind(x, y), x + " " + y)
            for (const x of [12, 25])
                verify(!isBehind(x, y), x + " " + y)
        }
        // The corner is round.
        verify(isBehind(12, 10) && isBehind(25, 10) && isBehind(12, 209) && isBehind(25, 209))
        let marks = 0
        for (let y = 11; y < 24; ++y) {
            for (let x = 12; x < 19; ++x) {
                // A line that slants can be drawn a hair darker at one side.
                verify(Math.abs(picture.red(x, y) - picture.red(37 - x, y)) <= 3, x + " " + y)
                marks += Qt.colorEqual(picture.pixel(x, y), CProgram.colours.scrollbarGroove) ? 0 : 1
            }
        }
        verify(marks > 5)
        window.hide()
    }
    function test_nothingStandsUnderTheScrollBar() {
        const window = createTemporaryObject(bars, test)
        window.open()
        tryVerify(() => window.active)
        for (const popup of [window.drop.popup, window.menu]) {
            popup.open()
            tryVerify(() => popup.opened)
            wait(30)
            const list = popup.contentItem
            const bar = all(list.parent, item => item instanceof CScrollBar)[0]
            compare(bar.width, 18)
            const row = all(list, item => item instanceof CMenuItem)[0]
            compare(row.mapToItem(bar, row.width, 0).x, 0)
            compare(bar.x + bar.width, popup.width - 1)
            compare(bar.height, list.height)
            popup.close()
            tryVerify(() => !popup.visible)
        }
        const [standing, lying] = all(window.area, item => item instanceof CScrollBar)
        const view = all(window.area, item => item instanceof Flickable)[0]
        compare(view.width, 198 - 18)
        compare(view.height, 118 - 18)
        compare(standing.x, view.x + view.width)
        compare(standing.y + standing.height, lying.y)
        compare(lying.x + lying.width, standing.x)
        const bar = all(window.table, item => item instanceof CScrollBar)[0]
        compare(window.table.room, 198 - bar.width)
        // Without anything to scroll there is no bar and all the room is there.
        window.area.text = "Short"
        tryCompare(view, "width", 198)
        compare(view.height, 118)
        window.hide()
    }
}
