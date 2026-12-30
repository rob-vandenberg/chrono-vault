import QtQuick
import QtTest
import Chrono.Quick

// The sliders UI scaling and Font scaling on the page General.
TestCase {
    id: test
    name: "GeneralSliders"
    when: windowShown
    visible: true
    width: 400
    height: 300
    Component { id: preferences; CPreferencesWindow { CGeneralSection {} } }
    Component { id: without; CPreferencesWindow { CGeneralSection { hasFontScaling: false } } }
    function init() {
        CProgram.restoreDefaults()
        CProgram.save()
        CProgram.scale = 100
    }
    function cleanup() { CProgram.revert() }

    // Every text in view that shows less than it says, or is higher than the item it stands in.
    function cutOff(item, found = []) {
        if (!item.visible)
            return found
        if (item.text !== undefined && item.truncated === true)
            found.push(item.text)
        for (const child of item.children)
            cutOff(child, found)
        return found
    }
    // The two sliders are equally long, so 100% and 0 points stand below each other; what changes while the page is open counts at once.
    function test_theSlidersAreEquallyLong() {
        const window = createTemporaryObject(preferences, test)
        window.open()
        tryVerify(() => window.active)
        const ui = Outside.itemWith(window, "largerTick", "100")
        const text = Outside.itemWith(window, "largerTick", "0")
        // Where the middle of the handle is at a value.
        const middle = (row, value) => {
            const slider = row.slider
            const part = (value - slider.from) / (slider.to - slider.from)
            return slider.mapToItem(window.contentItem, slider.leftPadding + slider.handle.width / 2 + part * (slider.availableWidth - slider.handle.width), 0).x
        }
        const handle = row => row.slider.handle.mapToItem(window.contentItem, row.slider.handle.width / 2, 0).x
        for (const language of ["en_US", "fi"]) {
            CProgram.language = language
            for (const scale of [100, 150]) {
                for (const points of [0, 8]) {
                    CProgram.scale = scale
                    CProgram.fontScaling = points
                    wait(50)
                    const what = language + " at " + scale + "% and " + points
                    verify(ui.slider.width > 0)
                    fuzzyCompare(ui.slider.width, text.slider.width, 0.01, what)
                    fuzzyCompare(middle(ui, 100), middle(text, 0), 0.01, what)
                    // The handles themselves, where they stand at 100% and at 0.
                    if (scale === 100)
                        fuzzyCompare(handle(ui), middle(text, 0), 0.01, what)
                    if (points === 0)
                        fuzzyCompare(handle(text), middle(ui, 100), 0.01, what)
                    compare(ui.textWidth, Math.max(ui.neededTextWidth, text.neededTextWidth), what)
                    verify(text.neededTextWidth > ui.neededTextWidth, what)
                    compare(cutOff(ui).concat(cutOff(text)).join(", "), "", what)
                }
            }
        }
        window.closeWithoutAsking()
    }
    // Alone, a slider keeps only the room of its own widest value.
    Component { id: alone; CWindow { property alias row: row; CScaleSlider { id: row; largerTick: 100 } } }
    function test_theSliderOfUiScalingAlone() {
        const window = createTemporaryObject(without, test)
        window.open()
        tryVerify(() => window.active)
        const ui = Outside.itemWith(window, "largerTick", "100")
        const other = createTemporaryObject(alone, test)
        other.open()
        for (const scale of [100, 150]) {
            for (const points of [0, 8]) {
                CProgram.scale = scale
                CProgram.fontScaling = points
                wait(30)
                // Only now: the scroll bar of the page can have come or gone.
                other.row.width = ui.width
                wait(30)
                compare(ui.textWidth, ui.neededTextWidth)
                fuzzyCompare(ui.slider.width, other.row.slider.width, 0.01)
                fuzzyCompare(ui.slider.width, ui.width - ui.spacing - ui.neededTextWidth, 1.01)
            }
        }
        other.hide()
        window.closeWithoutAsking()
    }
}
