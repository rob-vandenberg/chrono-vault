import QtQuick
import QtQuick.Layouts
import QtTest
import Chrono.Quick

// What the font scaling does to the size of a window, also of one that is open.
FontScalingCase {
    id: test
    name: "FontScalingWindows"
    CImportExport { id: exchange }
    Component { id: main; FontScalingWindow {} }
    Component { id: preferences; CPreferencesWindow { importExport: exchange; property alias general: general; CGeneralSection { id: general } CRegionalFormatsSection {} } }
    Component { id: shortcuts; CShortcutsWindow { importExport: exchange } }
    Component { id: about; CAboutBox {} }
    Component { id: box; CDialogBox { title: "Question"; text: "In the question"; buttons: [CStandardButton.Yes, CStandardButton.No] } }
    Component { id: files; CFileDialog {} }
    Component {
        id: byContents
        CDialogWindow {
            property alias extra: extra
            CText { text: "The name of the file that is open" }
            CTextField { text: "In a field"; Layout.fillWidth: true }
            CTickBox { text: "A choice in the window" }
            CText { id: extra; visible: false; text: "More to read" }
        }
    }
    // A window that can be resized keeps its size, whatever the text does, and also what it is at least.
    function test_aResizableWindowKeepsItsSize_data() {
        return [{tag: "main window", maker: main}, {tag: "Preferences", maker: preferences}, {tag: "shortcuts", maker: shortcuts}, {tag: "About", maker: about},
                {tag: "files", maker: files}, {tag: "by its contents", maker: byContents}]
    }
    function test_aResizableWindowKeepsItsSize(data) {
        const window = createTemporaryObject(data.maker, test)
        window.open()
        tryVerify(() => window.active)
        const size = () => [window.width, window.height].join(" ")
        const before = size()
        const least = Qt.size(window.minimumWidth, window.minimumHeight)
        for (const points of [8, -4, 0, 8, 0]) {
            CProgram.fontScaling = points
            compare(size(), before, "at once at " + points)
            wait(150)
            compare(size(), before, "at " + points)
            verify(window.minimumWidth <= least.width && window.minimumHeight <= least.height)
        }
        window.closeWithoutAsking ? window.closeWithoutAsking() : window.finish ? window.finish(null) : window.hide()
    }
    // More in it still makes it larger, and it opens fitted to its text.
    function test_aWindowByItsContents() {
        const window = createTemporaryObject(byContents, test)
        window.open()
        const before = Qt.size(window.width, window.height)
        CProgram.fontScaling = 8
        wait(150)
        // Chosen again while it is open: only to the front.
        window.open()
        wait(150)
        compare(Qt.size(window.width, window.height), before)
        window.extra.visible = true
        tryVerify(() => window.height > before.height)
        compare(window.width, before.width)
        window.extra.visible = false
        window.finish(null)
        window.open()
        verify(window.width > before.width && window.height > before.height)
        check(window, "opened with larger text")
        window.finish(null)
    }
    // The size the user gave a window stays, also when it opens again with larger text, and it can be made smaller once the text is.
    function test_aSizeOfTheUser() {
        const window = createTemporaryObject(byContents, test, {placeKey: "sized-by-the-user"})
        window.open()
        const least = Qt.size(window.minimumWidth, window.minimumHeight)
        window.width += 10
        window.height += 10
        wait(450)
        const own = Qt.size(window.width, window.height)
        window.finish(null)
        CProgram.fontScaling = 8
        window.open()
        compare(Qt.size(window.width, window.height), own)
        window.finish(null)
        const other = createTemporaryObject(byContents, test)
        other.open()
        verify(other.minimumWidth > least.width)
        CProgram.fontScaling = 0
        tryVerify(() => other.minimumWidth === least.width && other.minimumHeight === least.height)
        other.finish(null)
    }
    // A dialog box can't be resized, so it fits its text at every size, also while it is open.
    function test_aDialogBoxFitsItsText() {
        const window = createTemporaryObject(box, test, {text: "A question of some words, so many that they need more than one line in the box that asks it, also with small text."})
        window.open()
        tryVerify(() => window.active)
        const heights = {}
        for (const points of [0, 8, -4, 0]) {
            CProgram.fontScaling = points
            wait(150)
            check(window, "the box")
            compare(window.height, Math.ceil(window.wantedHeight))
            verify(window.width >= window.buttonsWidth + 2 * window.edge)
            if (heights[points] !== undefined)
                compare(window.height, heights[points])
            heights[points] = window.height
        }
        verify(heights[8] > heights[0] && heights[0] > heights[-4])
        window.finish(null)
    }
}
