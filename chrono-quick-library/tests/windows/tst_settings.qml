import QtQuick
import QtQuick.Layouts
import QtTest
import Chrono.Quick

// Preferences: Apply, OK, Cancel with its question, Restore Defaults, the search, and what is kept.
TestCase {
    id: test
    name: "Settings"
    when: windowShown
    visible: true
    width: 400
    height: 300
    property CPreferencesWindow window: null
    Component {
        id: maker
        CPreferencesWindow {
            CGeneralSection { CGroupBox { title: "Of the program"; Layout.fillWidth: true; CText { text: "Own" } } }
            CRegionalFormatsSection {}
        }
    }
    function init() {
        CProgram.restoreDefaults()
        CProgram.save()
        window = createTemporaryObject(maker, test)
        window.open()
        tryVerify(() => window.active)
    }
    function cleanup() {
        window.closeWithoutAsking()
        CProgram.revert()
    }
    function questionButton(name) {
        tryVerify(() => Outside.front() !== null && Outside.front() !== window)
        const button = Outside.itemWith(Outside.front(), "text", name)
        verify(button, "the question has the button " + name)
        return button
    }
    function test_applyWaitsForAChange() {
        verify(!window.applyButton.enabled)
        CProgram.scale = 130
        verify(window.applyButton.enabled)
        CProgram.scale = 100
        verify(!window.applyButton.enabled, "set back is no change")
        CProgram.scale = 120
        mouseClick(window.applyButton)
        verify(!window.applyButton.enabled)
        compare(Number(Outside.setting("program/scale")), 120)
        verify(window.visible)
    }
    function test_okKeepsAndCloses() {
        CProgram.theme = CProgram.Dark
        mouseClick(window.okButton)
        tryVerify(() => !window.visible)
        verify(!CProgram.hasChanges)
        compare(CProgram.theme, CProgram.Dark)
    }
    function test_cancelAsksOnlyWithChanges() {
        Outside.press(Qt.Key_Escape)
        tryVerify(() => !window.visible)
        window.open()
        CProgram.theme = CProgram.Dark
        Outside.press(Qt.Key_Escape)
        mouseClick(questionButton("Cancel"))
        verify(window.visible)
        compare(CProgram.theme, CProgram.Dark)
        tryVerify(() => window.active)
        mouseClick(window.cancelButton)
        mouseClick(questionButton("Discard"))
        tryVerify(() => !window.visible)
        compare(CProgram.theme, CProgram.System)
    }
    function test_everyChangeIsInUseAtOnce() {
        const before = String(window.color)
        CProgram.theme = CProgram.HighContrastDark
        verify(!Qt.colorEqual(window.color, before))
        CProgram.language = "nl"
        compare(window.okButton.Window.window.sections[0].title, "Algemeen")
        CProgram.language = "en_US"
        compare(window.sections[0].title, "General")
        const width = window.width
        CProgram.scale = 150
        tryVerify(() => window.width > width * 1.3)
    }
    function test_theSearchLeavesOnlyThePagesWithTheWords() {
        Outside.type("scaling")
        tryVerify(() => window.rows.length === 1)
        compare(window.sections[window.rows[0].index].title, "General")
        Outside.press(Qt.Key_Escape)
    }
    function test_theArrowKeysReachEveryTheme() {
        const system = Outside.itemWith(window, "text", "Follow the system")
        const dark = Outside.itemWith(window, "text", "Dark")
        system.click()
        system.forceActiveFocus(Qt.TabFocusReason)
        const before = CProgram.theme
        window.requestActivate()
        tryVerify(() => Outside.front() === window && system.activeFocus)
        Outside.press(Qt.Key_Up)
        verify(dark.checked)
        verify(CProgram.theme !== before, "the theme follows the arrow key")
        Outside.press(Qt.Key_Right)
        verify(Outside.itemWith(window, "text", "High-contrast dark").checked)
        system.click()
    }
    function test_theProgramAddsAGroupToGeneral() {
        const own = Outside.itemWith(window, "title", "Of the program")
        verify(own)
        verify(own.visible && own.width > 200 && own.height > 20)
    }
    function test_theSearchFindsWhatStandsOnAnotherPage() {
        const search = window.searchField
        Outside.type("kelvin")
        tryVerify(() => window.shownSection && window.shownSection.title === "Regional Formats")
        Outside.press(Qt.Key_Escape)
        for (const section of window.sections) {
            window.open_(section)
            tryVerify(() => section.pageItem.visible, 1000, section.title)
        }
    }
    function test_pageDownGoesToTheNextPage() {
        compare(window.shownSection.title, "General")
        Outside.press(Qt.Key_PageDown)
        tryVerify(() => window.shownSection.title === "Regional Formats")
        Outside.press(Qt.Key_PageUp)
        tryVerify(() => window.shownSection.title === "General")
    }
    // The same in every language, and its buttons fit, those of Import and Export too (D-041).
    CImportExport { id: exchange }
    Component { id: shortcutsMaker; CShortcutsWindow {} }
    function buttonsIn(item) {
        return (item instanceof CButton && item.visible ? [item] : []).concat(...Array.from(item.children).map(each => buttonsIn(each)))
    }
    function test_theWidthIsTheSameInEveryLanguage() {
        const keys = createTemporaryObject(shortcutsMaker, test)
        for (const one of [window, keys]) {
            one.importExport = exchange
            one.open()
            one.width = 780
            for (const language of ["da", "de", "en_GB", "es", "fr", "it", "nl", "nb", "pt_PT", "fi", "sv", "ja", "en_US"]) {
                CProgram.language = language
                waitForRendering(one.contentItem)
                compare(one.width, 780, language)
                compare(one.minimumWidth, 780, language)
                const row = buttonsIn(one.contentItem).filter(each => Math.abs(each.mapToItem(null, 0, 0).y - one.okButton.mapToItem(null, 0, 0).y) < 1)
                compare(row.length, 6, language)
                let end = 0
                for (const button of row) {
                    const from = button.mapToItem(null, 0, 0).x
                    tryVerify(() => button.width >= Math.floor(button.implicitWidth), 1000, language + ": " + button.text + " has " + button.width + " of " + button.implicitWidth
                              + ", the list " + one.listWidth + ", the names " + one.namesWidth + ", the answers " + one.answersWidth + ", all " + row.map(each => each.implicitWidth))
                    verify(from >= end, language + ": " + button.text)
                    end = from + button.width
                }
                verify(end <= one.width - one.edge + 1, language + ": the buttons end at " + end)
            }
        }
        keys.closeWithoutAsking()
    }
    function test_theSizeIsRemembered() {
        window.width = 900
        window.height = 640
        window.closeWithoutAsking()
        const again = createTemporaryObject(maker, test)
        again.open()
        tryCompare(again, "width", 900)
        compare(again.height, 640)
        again.closeWithoutAsking()
        window.width = 780
        window.height = 600
    }
}
