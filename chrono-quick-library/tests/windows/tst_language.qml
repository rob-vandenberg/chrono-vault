import QtQuick
import QtQuick.Layouts
import QtTest
import Chrono.Quick

// The language changes while the windows are there: also the texts that C++ makes are in the new one at once.
TestCase {
    id: test
    name: "Language"
    when: windowShown
    visible: true
    width: 400
    height: 300
    Component { id: settingsMaker; CPreferencesWindow { CGeneralSection {} CRegionalFormatsSection {} } }
    Component { id: shortcutsMaker; CShortcutsWindow {} }
    Component { id: aboutMaker; CAboutBox {} }
    Component { id: boxMaker; CDialogBox { text: "A question"; buttons: [CStandardButton.Retry, CStandardButton.Cancel] } }
    Component { id: filesMaker; CFileDialog { mode: CFileDialog.Open } }
    Component { id: ownMaker; CButton { text: CStandardButton.words(CStandardButton.Close) } }
    function cleanup() { CProgram.revert() }

    function test_theButtonsOfAnOpenWindow() {
        const window = createTemporaryObject(settingsMaker, test)
        window.open()
        tryVerify(() => window.active)
        compare(window.cancelButton.text, "Cancel")
        CProgram.language = "de"
        compare(window.cancelButton.text, "Abbrechen")
        compare(window.applyButton.text, "Anwenden")
        // Qt has no words of its own in Portuguese of Portugal.
        CProgram.language = "pt_PT"
        compare(window.cancelButton.text, "Cancelar")
        CProgram.language = "en_US"
        compare(window.cancelButton.text, "Cancel")
        window.closeWithoutAsking()
    }
    function test_theExamplesOfTheFormats() {
        const window = createTemporaryObject(settingsMaker, test)
        window.open()
        CFormats.setFollowsSystem(CFormats.Date, false)
        const monday = CFormats.letterNames()[1]
        const before = CFormats.revision
        CProgram.language = "de"
        verify(CFormats.revision > before)
        compare(monday, "Monday")
        compare(CFormats.letterNames()[1], "Montag")
        window.closeWithoutAsking()
        CFormats.revert()
    }
    function test_theNamesOfTheKeys() {
        const window = createTemporaryObject(shortcutsMaker, test)
        window.open()
        tryVerify(() => Outside.itemWith(window, "text", "Ctrl+O"))
        CProgram.language = "de"
        verify(Outside.itemWith(window, "text", "Strg+O"))
        verify(!CShortcuts.hasChanges)
        CProgram.language = "en_US"
        verify(Outside.itemWith(window, "text", "Ctrl+O"))
        window.closeWithoutAsking()
    }
    function test_windowsMadeEarlier() {
        const about = createTemporaryObject(aboutMaker, test)
        const box = createTemporaryObject(boxMaker, test)
        const files = createTemporaryObject(filesMaker, test)
        const own = createTemporaryObject(ownMaker, test)
        compare(files.action, "Open")
        CProgram.language = "de"
        compare(files.action, "Öffnen")
        compare(own.text, "Schließen")
        compare(box.button(CStandardButton.Cancel).text, "Abbrechen")
        about.open()
        verify(Outside.itemWith(about, "text", "Schließen"))
        about.close()
    }
    function test_whatTheUpdaterSays() {
        const window = createTemporaryObject(settingsMaker, test)
        window.open()
        const english = CProgram.updater.notInstalledWords
        const says = createTemporaryQmlObject("import QtQuick; import Chrono.Quick; QtObject { property string words: CProgram.updater.notInstalledWords }", test)
        compare(says.words, english)
        CProgram.language = "de"
        verify(says.words !== english)
        compare(says.words, CProgram.updater.notInstalledWords)
        window.closeWithoutAsking()
    }
}
