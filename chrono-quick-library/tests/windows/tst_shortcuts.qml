import QtQuick
import QtTest
import Chrono.Quick

// The keyboard shortcuts: a new key, a key in use, pairs, taking away, and what is kept.
TestCase {
    id: test
    name: "Shortcuts"
    when: windowShown
    visible: true
    width: 400
    height: 300
    property CShortcutsWindow window: null
    Component { id: maker; CShortcutsWindow {} }
    function init() {
        CShortcuts.restoreDefaults()
        CShortcuts.save()
        window = createTemporaryObject(maker, test)
        window.open()
        tryVerify(() => window.active)
    }
    function cleanup() { window.closeWithoutAsking(); CShortcuts.revert() }
    function test_everyCommandShowsItsKeys() {
        for (const words of ["Open", "Ctrl+O", "Comment", "Ctrl+K, Ctrl+C", "no key"])
            verify(Outside.itemWith(window, "text", words), words)
    }
    function test_aNewKeyIsKeptWithApply() {
        CShortcuts.give("other", "F8")
        verify(window.applyButton.enabled)
        tryVerify(() => Outside.itemWith(window, "text", "F8"))
        mouseClick(window.applyButton)
        verify(!CShortcuts.hasChanges)
        verify(String(Outside.setting("shortcuts/other")).includes("F8"))
    }
    function test_aKeyInUseSaysOfWhom() {
        const found = CShortcuts.obstacle("other", "Ctrl+S")
        compare(found.kind, CShortcuts.Taken)
        verify(found.text.includes("Save"))
        verify(found.canBeTaken)
        CShortcuts.give("other", "Ctrl+S")
        compare(CShortcuts.keys("save"), [])
        compare(CShortcuts.keys("other"), ["Ctrl+S"])
    }
    function test_theFirstKeyOfAPairIsInTheWay() {
        compare(CShortcuts.obstacle("other", "Ctrl+K").kind, CShortcuts.StartsPairs)
        compare(CShortcuts.obstacle("other", "Ctrl+O, Ctrl+P").kind, CShortcuts.FirstTaken)
        compare(CShortcuts.obstacle("other", "Ctrl+K, Ctrl+P").kind, CShortcuts.None)
    }
    function test_aKeyIsTypedInItsQuestion() {
        const add = Outside.itemWith(window, "objectName", "add other")
        verify(add)
        mouseClick(add)
        tryVerify(() => Outside.front() !== window && Outside.front() !== null)
        Outside.press(Qt.Key_F9)
        const question = Outside.front()
        tryVerify(() => Outside.itemWith(question, "text", "F9"))
        waitForRendering(question.contentItem)
        const ok = Outside.itemWith(question, "text", "OK")
        verify(ok)
        mouseClick(ok)
        tryVerify(() => CShortcuts.keys("other").length === 1)
        compare(CShortcuts.keys("other"), ["F9"])
    }
    function test_restoreDefaults() {
        CShortcuts.take("open", 0)
        compare(CShortcuts.keys("open"), [])
        verify(CShortcuts.canRestoreDefaults)
        CShortcuts.restoreDefaults()
        compare(CShortcuts.keys("open"), ["Ctrl+O"])
    }
}
