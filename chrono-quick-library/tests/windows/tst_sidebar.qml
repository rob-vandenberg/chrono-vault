import QtQuick
import QtQuick.Layouts
import QtTest
import Chrono.Quick

// --- Version ------------------------------------------------------------
// tst_sidebar.qml 0.0.29

// --- Version history ----------------------------------------------------
// v0.0.29: Initial release

// The list of sections, 20 wider than what it holds, the row of buttons below it and the page, and "Check Now" on the page General: nothing is
// cut and nothing runs past an edge, in any language.
FontScalingCase {
    id: test
    name: "Sidebar"
    readonly property var languages: ["da", "de", "en_GB", "es", "fr", "it", "nl", "nb", "pt_PT", "fi", "sv", "ja", "en_US"]

    CImportExport { id: exchange }
    Component {
        id: maker
        CPreferencesWindow {
            id: window
            // As the page Vaults of a program: two buttons of its own in place of Restore Defaults.
            property bool hasOwnButtons: false
            property string longWords: ""
            importExport: exchange
            Binding { target: window.restoreDefaultsButton; property: "visible"; value: !window.hasOwnButtons }
            pageButtons: [
                CButton { visible: window.hasOwnButtons; text: CProgram.language === "de" ? "Tresor erstellen" : "Create vault" },
                CButton { visible: window.hasOwnButtons; text: window.longWords !== "" ? window.longWords : CProgram.language === "de" ? "Tresor öffnen" : "Open vault" }
            ]
            CGeneralSection {}
            CRegionalFormatsSection {}
        }
    }
    Component { id: shortcuts; CShortcutsWindow { importExport: exchange } }

    function place(item) {
        const at = item.mapToItem(item.Window.window.contentItem, 0, 0)
        return {left: at.x, top: at.y, right: at.x + item.width, bottom: at.y + item.height}
    }
    function all(item, is, found = []) {
        if (!item.visible)
            return found
        if (is(item))
            found.push(item)
        for (const child of item.children)
            all(child, is, found)
        return found
    }
    function groupBy(lefts) { return lefts.sort((one, other) => place(one).left - place(other).left) }

    // The buttons below the list, those below the page and those at the right, as they are drawn.
    function checkRow(window, where) {
        const factor = CScale.factor
        const buttons = all(window.contentItem, item => item instanceof CButton)
        const first = place(buttons.find(each => each.text === qsTranslate("CSettingsWindow", "Import..."))).top
        const row = groupBy(buttons.filter(each => Math.abs(place(each).top - first) < 1))
        const right = [window.okButton, window.applyButton, window.cancelButton]
        for (const button of row.concat(right)) {
            verify(button.width >= window.ownWidth(button) - 0.01 && cutOff(button).length === 0, where + ": " + button.text + " has " + button.width + " of " + window.ownWidth(button))
            verify(place(button).right <= window.width - window.edge + 0.51, where + ": " + button.text + " ends at " + place(button).right)
        }
        // Import and Export are as wide together as the sidebar.
        const list = place(window.searchField)
        fuzzyCompare(list.right - list.left, window.listWidth, 1, where)
        fuzzyCompare(place(row[0]).left, list.left, 0.51, where)
        fuzzyCompare(place(row[1]).right, list.right, 1, where)
        fuzzyCompare(place(row[2]).left - list.right, 18 * factor, 1, where)
        for (let index = 1; index < row.length; ++index)
            verify(place(row[index]).left - place(row[index - 1]).right >= 6 * factor - 1, where + ": " + row[index].text)
        // A layout works on whole pixels, for each of the three.
        fuzzyCompare(place(window.cancelButton).right, window.width - window.edge, 1.5, where)
        const below = row.filter(each => !right.includes(each)).pop()
        if (window.isInTwoRows)
            verify(place(window.okButton).top >= place(below).bottom + 6 * factor - 1, where)
        else
            verify(place(window.okButton).left - place(below).right >= 18 * factor - 1, where + ": " + (place(window.okButton).left - place(below).right))
    }

    function test_theRow_data() {
        return [{tag: "100", scale: 100, points: 0}, {tag: "90", scale: 90, points: 0}, {tag: "130", scale: 130, points: 0},
                {tag: "largest text", scale: 100, points: 8}, {tag: "larger text", scale: 100, points: 4}, {tag: "largest text at 130", scale: 130, points: 8}]
    }
    function test_theRow(data) {
        CProgram.scale = data.scale
        CProgram.fontScaling = data.points
        // All languages with normal text and with the largest; the longest ones elsewhere.
        const isWhole = data.scale === 100 && data.points !== 4
        for (const make of isWhole ? [maker, shortcuts] : [maker]) {
            const window = createTemporaryObject(make, test)
            window.open()
            window.width = window.minimumWidth
            compare(window.minimumWidth, Math.ceil(780 * CScale.factor))
            for (const language of isWhole ? languages : ["da", "de", "fr", "nl", "ja", "en_US"]) {
                CProgram.language = language
                let answers = null
                for (const own of make === maker && ["de", "nl", "en_US"].includes(language) ? [false, true] : [false]) {
                    if (make === maker)
                        window.hasOwnButtons = own
                    wait(20)
                    const where = [language, data.tag, own].join(" ")
                    compare(window.width, window.minimumWidth, where)
                    if (data.points === 0)
                        verify(!window.isInTwoRows, where)
                    checkRow(window, where)
                    // OK, Apply and Cancel are the same on every page.
                    const widths = [window.okButton, window.applyButton, window.cancelButton].map(each => each.width).join(" ")
                    compare(widths, answers ?? widths, where)
                    answers = widths
                    // 20 more than Import and Export need, where they need more than the names
                    if (language === "de" && data.points === 0 && data.scale === 100 && make === maker) {
                        const both = all(window.contentItem, item => item instanceof CButton && ["Importieren...", "Exportieren..."].includes(item.text))
                        compare(both.length, 2)
                        compare(window.listWidth, Math.ceil(both[0].implicitWidth) + 6 + Math.ceil(both[1].implicitWidth) + 20)
                    }
                }
            }
            window.closeWithoutAsking()
        }
        CProgram.language = "en_US"
    }
    // Too much for one row with normal text as well
    function test_aRowWithoutRoom() {
        const window = createTemporaryObject(maker, test, {hasOwnButtons: true, longWords: "Open another vault from a folder"})
        window.open()
        window.width = window.minimumWidth
        wait(50)
        verify(window.isInTwoRows)
        checkRow(window, "long words")
        window.width += 200
        tryVerify(() => !window.isInTwoRows)
        wait(50)
        checkRow(window, "long words in a wider window")
        window.closeWithoutAsking()
    }
    function test_theButtonsOfGeneral() {
        const window = createTemporaryObject(maker, test)
        window.open()
        window.width = window.minimumWidth
        for (const points of [0, 8]) {
            CProgram.fontScaling = points
            for (const language of languages) {
                CProgram.language = language
                wait(40)
                const where = language + " " + points
                const often = all(window.contentItem, item => item.objectName === "updateInterval")[0]
                const now = all(window.contentItem, item => item instanceof CButton && item.text === qsTranslate("CGeneralSection", "Check Now"))[0]
                let frame = now
                while (!(frame instanceof CGroupBox))
                    frame = frame.parent
                const room = place(frame.contentItem), before = place(often), after = place(now)
                verify(before.right <= room.right + 0.5 && after.right <= room.right + 0.5, where + ": " + after.right + " of " + room.right)
                verify(before.bottom <= room.bottom + 0.5 && after.bottom <= room.bottom + 0.5, where)
                verify(now.width >= window.ownWidth(now) - 0.01, where)
                if (points === 0 || before.right + 6 + now.width <= room.right) {
                    compare(after.left - before.right, 6, where)
                    fuzzyCompare(after.top, before.top, 3, where)
                } else {
                    compare(after.left, before.left, where)
                    compare(after.top - before.bottom, 6, where)
                }
                // The other buttons of the page end inside their frames too.
                for (const button of all(window.shownSection, item => item instanceof CButton)) {
                    let group = button
                    while (!(group instanceof CGroupBox))
                        group = group.parent
                    const inside = place(group.contentItem)
                    verify(place(button).right <= inside.right + 0.5 && place(button).bottom <= inside.bottom + 0.5, where + ": " + button.text + " ends at " + place(button).right)
                    verify(button.width >= window.ownWidth(button) - 0.01, where + ": " + button.text)
                }
                if (language === "de")
                    compare(after.top > before.bottom, points === 8, where)
            }
        }
        CProgram.language = "en_US"
        window.closeWithoutAsking()
    }
}
