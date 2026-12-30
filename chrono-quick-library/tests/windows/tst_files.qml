import QtQuick
import QtTest
import Chrono.Quick

// The file windows: open, save, folder, the question before replacing, and the folder used last.
TestCase {
    id: test
    name: "Files"
    when: windowShown
    visible: true
    width: 400
    height: 300
    readonly property string folder: Outside.folder + "/files"
    property CFileDialog dialog: null
    property var given: null
    Component { id: maker; CFileDialog { folder: test.folder; onChosen: paths => test.given = paths } }
    function initTestCase() {
        Outside.write(folder + "/one.txt", "1")
        Outside.write(folder + "/two.md", "2")
        Outside.write(folder + "/.hidden.txt", "3")
        Outside.write(folder + "/below/three.txt", "3")
    }
    function show(properties) {
        given = null
        dialog = createTemporaryObject(maker, test, properties)
        dialog.ask()
        tryVerify(() => dialog.active)
        tryVerify(() => Outside.itemWith(dialog, "text", "below"))
    }
    // Every head of the list, whole: in every language, at 100% and at 150%, in the smallest window.
    function test_theHeadsCanBeReadInEveryLanguage() {
        for (const scale of [100, 150]) {
            CProgram.scale = scale
            show({mode: CFileDialog.Open})
            const table = tableIn(dialog.contentItem)
            compare(table.columns.length, 4)
            for (const language of ["da", "de", "en_GB", "es", "fr", "it", "nl", "nb", "pt_PT", "fi", "sv", "ja", "en_US"]) {
                CProgram.language = language
                dialog.width = dialog.minimumWidth
                waitForRendering(dialog.contentItem)
                for (const column of table.columns) {
                    const head = Outside.itemWith(dialog, "text", column.title)
                    verify(head, language + ": " + column.title)
                    verify(!head.truncated, language + " at " + scale + "%: " + column.title)
                }
            }
            dialog.finish(null)
        }
        CProgram.revert()
    }
    function tableIn(item) {
        if (item.columns !== undefined && item.sortedBy !== undefined)
            return item
        for (const child of item.children) {
            const found = tableIn(child)
            if (found)
                return found
        }
        return null
    }
    function cleanup() { if (dialog && dialog.visible) dialog.finish(null) }
    function test_open() {
        show({mode: CFileDialog.Open, nameFilters: ["Texts (*.txt)", "All files (*)"]})
        verify(Outside.itemWith(dialog, "text", "one.txt"))
        verify(!Outside.itemWith(dialog, "text", "two.md"), "the filter")
        // A dot in front hides a file everywhere but on Windows.
        compare(!!Outside.itemWith(dialog, "text", ".hidden.txt"), Qt.platform.os === "windows")
        const row = Outside.itemWith(dialog, "text", "one.txt")
        mouseDoubleClickSequence(row)
        tryVerify(() => given !== null)
        compare(given, [folder + "/one.txt"])
        verify(!dialog.visible)
    }
    function test_openGoesIntoTheChosenFolder() {
        show({mode: CFileDialog.Open})
        verify(!dialog.hasChoice)
        mouseClick(Outside.itemWith(dialog, "text", "below"))
        verify(dialog.hasChoice)
        dialog.press(CStandardButton.Ok)
        tryVerify(() => Outside.itemWith(dialog, "text", "three.txt"))
        verify(dialog.visible)
    }
    function test_saveGoesIntoTheChosenFolder() {
        show({mode: CFileDialog.Save, fileName: "new.txt"})
        mouseClick(Outside.itemWith(dialog, "text", "below"))
        dialog.press(CStandardButton.Ok)
        tryVerify(() => Outside.itemWith(dialog, "text", "three.txt"))
        verify(dialog.visible)
        compare(given, null)
        compare(Outside.itemWith(dialog, "objectName", "fileName").text, "new.txt")
    }
    function test_typedNameThatIsNotThere() {
        show({mode: CFileDialog.Open})
        dialog.firstItem.forceActiveFocus()
        const field = Outside.itemWith(dialog, "objectName", "fileName")
        verify(field)
        field.forceActiveFocus()
        Outside.type("nothing.txt")
        Outside.press(Qt.Key_Return)
        verify(dialog.visible)
        compare(given, null)
        verify(dialog.problem.includes("nothing.txt"))
    }
    function test_aChangeInTheFolderKeepsWhatWasTyped() {
        show({mode: CFileDialog.Open})
        const field = Outside.itemWith(dialog, "objectName", "fileName")
        field.forceActiveFocus()
        Outside.type("one.t")
        Outside.write(folder + "/later.txt", "4")
        tryVerify(() => Outside.itemWith(dialog, "text", "later.txt"))
        compare(field.text, "one.t")
        mouseClick(Outside.itemWith(dialog, "text", "two.md"))
        Outside.write(folder + "/first.txt", "5")
        tryVerify(() => Outside.itemWith(dialog, "text", "first.txt"))
        compare(dialog.highlighted, folder + "/two.md")
        compare(field.text, "two.md")
    }
    function test_aNameTypedWhileAFolderIsReadStays() {
        show({mode: CFileDialog.Open})
        const field = Outside.itemWith(dialog, "objectName", "fileName")
        field.forceActiveFocus()
        dialog.go(folder + "/below")
        Outside.type("three")
        tryVerify(() => Outside.itemWith(dialog, "text", "three.txt"))
        compare(field.text, "three")
    }
    function test_aFolderThatCannotBeReadSaysSo() {
        show({mode: CFileDialog.Open})
        dialog.go(folder + "/gone")
        tryVerify(() => Outside.itemWith(dialog, "text", "This folder can't be read."))
    }
    function test_aTypedFolderIsOpened() {
        show({mode: CFileDialog.Open})
        const field = Outside.itemWith(dialog, "objectName", "fileName")
        field.forceActiveFocus()
        Outside.type("below")
        Outside.press(Qt.Key_Return)
        tryCompare(dialog, "shownFolder", folder + "/below")
        verify(dialog.visible)
        dialog.goBack()
        tryCompare(dialog, "shownFolder", folder)
    }
    function test_saveAddsTheSuffixAndAsksBeforeReplacing() {
        show({mode: CFileDialog.Save, fileName: "new", defaultSuffix: "txt"})
        Outside.press(Qt.Key_Return)
        tryVerify(() => given !== null)
        compare(given, [folder + "/new.txt"])
        show({mode: CFileDialog.Save, fileName: "one.txt"})
        Outside.press(Qt.Key_Return)
        tryVerify(() => Outside.front() !== dialog && Outside.front() !== null)
        compare(given, null)
        const replace = Outside.itemWith(Outside.front(), "text", "Replace")
        verify(replace)
        mouseClick(replace)
        tryVerify(() => given !== null)
        compare(given, [folder + "/one.txt"])
        compare(Outside.read(folder + "/one.txt"), "1", "the window itself never writes")
    }
    function test_aFolder() {
        show({mode: CFileDialog.Folder})
        verify(!Outside.itemWith(dialog, "text", "one.txt"))
        mouseClick(Outside.itemWith(dialog, "text", "below"))
        dialog.defaultButton
        Outside.press(Qt.Key_Return)
        tryVerify(() => given !== null || dialog.shownFolder === folder + "/below")
    }
    function test_namesThatNoSystemTakes() {
        for (const name of ["a/b", "", "..", "con", "a?b"])
            verify(!CFiles.isGoodName(name), name)
        verify(CFiles.isGoodName("My letter 2.txt"))
        verify(CFiles.makeFolder(folder, "below") !== "")
        compare(CFiles.makeFolder(folder, "fresh"), "")
        verify(CFiles.isFolder(folder + "/fresh"))
    }
}
