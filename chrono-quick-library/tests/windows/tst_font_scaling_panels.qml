import QtQuick
import QtQuick.Layouts
import QtTest
import Chrono.Quick

// The font scaling and the panel beside a list.
FontScalingCase {
    id: test
    name: "FontScalingPanels"
    Component {
        id: withPanel
        CWindow {
            firstSize: Qt.size(1000, 400)
            property alias panel: panel
            CPreviewPanel {
                id: panel
                anchors.fill: parent
                keepsWindowWidth: true
                panelSwitch: CPreviewSwitch { key: "font-scaling-panel"; isOpenAtFirst: true }
                list: CText { text: "The list" }
                panel: CText { text: "The panel" }
            }
        }
    }
    function test_anOpenPreviewPanel() {
        const window = createTemporaryObject(withPanel, test)
        window.open()
        wait(300)
        const before = window.panel.panelWidth
        verify(before > 0)
        CProgram.fontScaling = 8
        tryVerify(() => window.panel.panelWidth > 1.5 * before)
        compare(window.width, 1000)
        CProgram.fontScaling = 0
        tryCompare(window.panel, "panelWidth", before)
        window.hide()
    }
    // What the text added to the panel came from the list, so closing the panel doesn't take it off the window.
    function test_aPanelThatClosesAfterLargerText_data() { return [{tag: "larger", from: 0, to: 8}, {tag: "smaller", from: 8, to: 0}] }
    function test_aPanelThatClosesAfterLargerText(data) {
        CProgram.fontScaling = data.from
        const window = createTemporaryObject(growingPanel, test)
        window.open()
        wait(300)
        window.panel.panelSwitch.isOpen = true
        wait(600)
        const grown = window.width - 700
        verify(grown > 0)
        CProgram.fontScaling = data.to
        wait(200)
        compare(window.width, 700 + grown)
        window.width += 20
        wait(600)
        window.panel.panelSwitch.isOpen = false
        wait(200)
        verify(window.width >= 700 && window.width <= 720, window.width)
        window.hide()
    }
    Component {
        id: growingPanel
        CWindow {
            firstSize: Qt.size(700, 400)
            placeKey: "font-scaling-growing-window"
            property alias panel: panel
            CPreviewPanel {
                id: panel
                anchors.fill: parent
                panelSwitch: CPreviewSwitch { key: "font-scaling-growing-panel"; isOpenAtFirst: false }
                list: CText { text: "The list" }
                panel: CText { text: "The panel" }
            }
        }
    }
}
