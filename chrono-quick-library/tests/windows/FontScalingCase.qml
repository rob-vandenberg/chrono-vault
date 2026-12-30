import QtQuick
import QtQuick.Layouts
import QtTest
import Chrono.Quick

// What the tests of the font scaling share: each begins at 10 points, and looks for text of another size or cut off.
TestCase {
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
    // Every text in view that has another size than the program's now.
    function otherSizes(item, found = []) {
        if (!item.visible || item instanceof CIconButton)
            return found
        if (item.text !== undefined && item.text !== "" && item.font !== undefined && item.font.pointSize !== CScale.font.pointSize)
            found.push(item.text + " " + item.font.pointSize)
        for (const child of item.children)
            otherSizes(child, found)
        return found
    }
    function check(window, what) {
        wait(30)
        compare(otherSizes(window.contentItem).join(", "), "", what + " at " + CProgram.fontScaling)
        compare(cutOff(window.contentItem).join(", "), "", what + " cut off at " + CProgram.fontScaling)
    }
}
