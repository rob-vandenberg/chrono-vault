import QtQuick
import QtQuick.Layouts
import QtQuick.Templates as T
import QtTest
import Chrono.Quick

// What a program adds to the library's windows itself: buttons in a dialog, and a row above the pages of the settings.
TestCase {
    id: test
    name: "OwnParts"
    when: windowShown
    visible: true
    width: 400
    height: 300
    property CDialog dialog: null
    property int pressed: 0
    property int answered: 0
    Component {
        id: dialogMaker
        CDialog {
            id: made
            property alias own: own
            property alias field: field
            title: "Own"
            buttons: [CStandardButton.Cancel]
            CTextField { id: field; Layout.preferredWidth: 200 }
            ownAtRight: CButton { id: own; text: "Go on"; onClicked: ++test.pressed }
            defaultItem: own
            onFinished: ++test.answered
        }
    }
    Component {
        id: settingsMaker
        CSettingsWindow {
            property string problem
            property alias page: page
            id: made
            abovePage: [CText { text: made.problem; visible: text !== ""; Layout.fillWidth: true }]
            CSettingsSection { id: page; title: "Page"; CTickBox { text: "Tick" } }
        }
    }
    property CSettingsWindow settings: null
    CSwitch { id: toggle; y: 200 }
    property int setting: 5
    CNumberField { id: number; y: 280; from: 1; to: 100; value: test.setting; onValueModified: test.setting = value }
    CButton { id: named; y: 240; text: "&Go && stay" }
    CListRow { id: listed; y: 320; width: 200; text: "R&D"; icon.source: CIcons.source("folder") }
    CDropDown { id: choices; y: 360; model: ["R&D", "Bills & Taxes"] }
    CAboutBox { id: about }
    function init() {
        pressed = 0
        answered = 0
    }
    // What an item shows; the sign for Qt's label is a doubled "&".
    function wordsIn(item) {
        const found = item.text !== undefined && item.children.length === 0 ? [item.text] : []
        for (const child of item.children)
            found.push(...wordsIn(child))
        return found
    }
    function test_aNameWithAnAmpersandInAList() {
        verify(wordsIn(listed.contentItem).includes("R&&D"))
        choices.popup.open()
        tryCompare(choices.popup, "opened", true)
        const row = choices.popup.contentItem.itemAtIndex(1)
        verify(wordsIn(row.contentItem).includes("Bills && Taxes"))
        choices.popup.close()
    }
    function cleanup() {
        for (const window of [dialog, settings]) {
            if (window) {
                window.hide()
                window.destroy()
            }
        }
        dialog = null
        settings = null
    }
    function openDialog() {
        dialog = dialogMaker.createObject(test)
        dialog.open()
        tryVerify(() => Outside.front() === dialog && dialog.activeFocusItem !== null)
    }
    function test_anOwnButtonIsTheOneOfEnter() {
        openDialog()
        Outside.press(Qt.Key_Return)
        compare(pressed, 1)
        verify(dialog.visible)
        compare(answered, 0)
    }
    function test_enterPressesNothingWithoutAButton() {
        openDialog()
        dialog.enterNeedsButton = true
        dialog.field.forceActiveFocus()
        Outside.press(Qt.Key_Return)
        compare(pressed, 0)
        dialog.own.forceActiveFocus()
        Outside.press(Qt.Key_Return)
        compare(pressed, 1)
    }
    // Off: the knob at the left; on: at the right, in the accent color.
    function test_aSwitchShowsItsState() {
        const track = toggle.indicator
        const knob = track.children[0]
        toggle.checked = false
        tryVerify(() => knob.x + knob.width < track.width * 0.6)
        toggle.checked = true
        tryVerify(() => knob.x > track.width * 0.4)
        compare(track.color, toggle.colours.sliderFill)
    }
    // Under the mouse, or reached with the keyboard: the colors of hover, with the border of active when it is on. Pressed: active alone.
    function test_aRoundButtonShowsItsState() {
        const colours = round.colours
        const looks = (what, fill, border) => { compare(round.background.color, fill, what); compare(round.background.border.color, border, what) }
        round.checked = false
        mouseMove(test, 390, 290)
        tag.forceActiveFocus()
        looks("off", colours.iconButtonBackground, colours.iconButtonBorder)
        mouseMove(round, round.width / 2, round.height / 2)
        tryVerify(() => round.hovered)
        looks("hover", colours.iconButtonHoverBackground, colours.iconButtonHoverBorder)
        round.checked = true
        looks("on, hover", colours.iconButtonHoverBackground, colours.iconButtonActiveBorder)
        mousePress(round)
        looks("pressed", colours.iconButtonActiveBackground, colours.iconButtonActiveBorder)
        mouseRelease(round)
        round.checked = true
        mouseMove(test, 390, 290)
        tryVerify(() => !round.hovered)
        looks("on", colours.iconButtonActiveBackground, colours.iconButtonActiveBorder)
        round.checked = false
        test.Window.window.requestActivate()
        tryVerify(() => Outside.front() === test.Window.window)
        tag.forceActiveFocus() // the click gave it the keyboard
        round.forceActiveFocus(Qt.TabFocusReason)
        looks("keyboard", colours.iconButtonHoverBackground, colours.iconButtonHoverBorder)
        tag.forceActiveFocus()
    }
    CIconButton { id: round; x: 250; y: 200; text: "\u25CF"; tip: "Round"; checkable: true }
    CButton { id: tag; x: 250; y: 240; text: "Tag" }
    CProgressBar { id: busy; x: 250; y: 280; width: 100; indeterminate: true }
    // The whole bar in the selection color, with stripes that move along it.
    function test_aBusyBarHasMovingStripes() {
        const stripes = Outside.itemWith(test.Window.window, "objectName", "stripes")
        verify(stripes)
        compare(stripes.width, busy.width)
        const run = stripes.run
        tryVerify(() => stripes.run !== run)
        busy.indeterminate = false
        verify(!stripes.visible)
        busy.indeterminate = true
    }
    // After a number is typed and Enter, the field still follows its setting.
    function test_aNumberFieldGoesOnFollowingItsSetting() {
        number.contentItem.forceActiveFocus()
        keyClick(Qt.Key_A, Qt.ControlModifier)
        keyClick(Qt.Key_6)
        keyClick(Qt.Key_0)
        keyClick(Qt.Key_Return)
        compare(test.setting, 60)
        test.setting = 7
        compare(number.value, 7)
        compare(number.contentItem.text, "7")
    }
    // The "&" names a letter and is never drawn; two of them, which Qt itself reads, draw one.
    function test_theAmpersandIsNotDrawn() {
        const drawn = Array.from(named.contentItem.children).map(each => String(each.text ?? "").replace(/<[^>]*>/g, "").replace("&&", "&"))
        verify(drawn.includes("Go & stay"), drawn.join("|"))
    }
    // The license: the program's own file and nothing else, read with the keys, which stop at its ends; Esc closes.
    function test_theLicenseIsReadWithTheKeys() {
        about.open()
        tryVerify(() => Outside.front() === about && about.activeFocusItem !== null)
        const license = about.activeFocusItem
        compare(license.text, CProgram.licenseText)
        license.text = "A line\n".repeat(400)
        const page = license.parent.parent
        tryVerify(() => page.contentHeight > page.height * 3)
        compare(page.contentY, 0)
        Outside.press(Qt.Key_Up)
        compare(page.contentY, 0)
        Outside.press(Qt.Key_Down)
        verify(page.contentY > 0)
        const line = page.contentY
        Outside.press(Qt.Key_PageDown)
        verify(page.contentY > line + page.height / 2)
        Outside.press(Qt.Key_End)
        compare(page.contentY, page.contentHeight - page.height)
        Outside.press(Qt.Key_Home)
        compare(page.contentY, 0)
        // The scroll bar stands beside the text, never over it.
        const bar = page.T.ScrollBar.vertical
        verify(bar.mapToItem(null, 0, 0).x >= page.mapToItem(null, page.width, 0).x)
        Outside.press(Qt.Key_Escape)
        tryVerify(() => !about.visible)
    }
    // Enter is OK, but after words typed in the search it closes nothing.
    function test_enterInTheSearchClosesNothing() {
        settings = settingsMaker.createObject(test)
        settings.open()
        tryVerify(() => Outside.front() === settings && settings.searchField.activeFocus)
        settings.searchField.text = "tick"
        Outside.press(Qt.Key_Return)
        verify(settings.visible)
        settings.searchField.text = ""
        Outside.press(Qt.Key_Return)
        tryVerify(() => !settings.visible)
    }
    // With nothing to say the row above the page takes no room at all.
    function test_theRowAboveThePageTakesNoRoomWhileEmpty() {
        settings = settingsMaker.createObject(test)
        settings.open()
        tryVerify(() => settings.page.height > 0)
        const from = () => settings.page.mapToItem(null, 0, 0).y
        const field = settings.searchField.mapToItem(null, 0, 0).y
        tryVerify(() => Math.abs(from() - field) < 2, 1000, "the page starts at " + from() + ", the search field at " + field)
        settings.problem = "Something went wrong"
        tryVerify(() => from() > field + 10 && from() < field + 60)
        settings.problem = ""
        tryVerify(() => Math.abs(from() - field) < 2)
    }
}
