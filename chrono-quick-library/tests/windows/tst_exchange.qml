import QtQuick
import QtTest
import Chrono.Quick

// Import and export: what is in a file, the preview of a theme, activating it, and a file of another program.
TestCase {
    id: test
    name: "Exchange"
    when: windowShown
    visible: true
    width: 400
    height: 300
    CExchange { id: exchange }
    function cleanup() { exchange.preview([]); CProgram.restoreDefaults(); CProgram.save() }
    function written() {
        const path = Outside.folder + "/export.json"
        exchange.collect(CProgram.values(), CShortcuts.values())
        exchange.choose([CExchange.Settings, CExchange.Shortcuts])
        compare(exchange.write(path, false), "")
        return path
    }
    function test_whatIsWrittenComesBack() {
        CProgram.scale = 140
        CShortcuts.give("other", "F7")
        const path = written()
        CProgram.scale = 100
        CShortcuts.revert()
        const found = exchange.look(path, true, true)
        verify(!found.problem, found.problem)
        compare(found.parts.map(each => each.part).sort(), [CExchange.Settings, CExchange.Shortcuts].sort())
        const settings = exchange.valuesIn(CExchange.Settings)
        CProgram.use(settings.values)
        compare(CProgram.scale, 140)
        CShortcuts.use(exchange.valuesIn(CExchange.Shortcuts).values)
        compare(CShortcuts.keys("other"), ["F7"])
        CShortcuts.revert()
    }
    function test_anotherFileIsRefusedWithAReason() {
        const path = Outside.folder + "/letter.json"
        Outside.write(path, "Dear reader")
        verify(exchange.look(path, true, true).problem !== "")
        verify(exchange.look(Outside.folder + "/nowhere.json", true, true).problem !== "")
    }
    function test_aThemeIsShownFirstAndPutBack() {
        const path = Outside.folder + "/theme.json"
        Outside.write(path, themeText())
        const found = exchange.look(path, true, true)
        verify(!found.problem, Outside.read(path).slice(0, 300))
        compare(found.themes, [CExchange.UiTheme])
        const before = CProgram.theme
        exchange.preview([CExchange.UiTheme])
        compare(CProgram.theme, CProgram.Custom)
        verify(Qt.colorEqual(CProgram.colours.windowBackground, "#123456"))
        exchange.preview([])
        compare(CProgram.theme, before)
        compare(exchange.takeTheme(false, true), "")
        compare(CProgram.theme, CProgram.Custom)
        verify(!CProgram.hasChanges, "activated and kept at once")
        verify(Qt.colorEqual(CProgram.colours.windowBackground, "#123456"))
    }
    function themeText() {
        const theme = JSON.parse(Outside.read(":/chrono_quick/ui-themes/ui-theme-dark.json"))
        return JSON.stringify(theme).replace(/"background":"#[^"]*"/, '"background":"#123456"')
    }
}
