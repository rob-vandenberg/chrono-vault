// SPDX-License-Identifier: AGPL-3.0-only
//
// The Chrono Quick library, shared by every Chrono program.
// Copyright (C) 2026 Rob Vandenberg <RobVandenberg64@gmail.com>
//
// This program is free software: you can redistribute it and/or modify it
// under the terms of the GNU Affero General Public License version 3 as
// published by the Free Software Foundation.
//
// This program is distributed in the hope that it will be useful, but
// WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero
// General Public License for more details.
//
// You should have received a copy of the GNU Affero General Public License
// along with this program. If not, see <https://www.gnu.org/licenses/>.
import QtQuick
import QtQuick.Layouts

// --- Version ------------------------------------------------------------
// CGeneralSection.qml 0.0.29

// --- Version history ----------------------------------------------------
// v0.0.29: "Check Now" stands below the dropdown, and "Import Theme..." below "Custom", where there is no room beside it
// v0.0.25: The spacing standard: 6 between controls, 18 from a frame to the next heading
// v0.0.17: The two sliders are equally long
// v0.0.14: The slider "Font scaling", which hasFontScaling: false leaves out
// v0.0.4: A name for the tests
// v0.0.2: Initial release

// The page General: Language, User-interface theme, User-interface scaling, Font scaling, Check for updates when the program has an updater, the
// program's own groups, and always last Factory reset.
CSettingsSection {
    id: page
    // What it shows and changes; a sample window gives something else with the same properties.
    property var program: CProgram
    default property alias ownGroups: own.data
    // What the factory reset deletes and what it keeps: the text of its warning.
    property string factoryResetText: qsTr("All settings are deleted, and the program starts again.")
    property bool hasFactoryReset: true
    // Whether the user can choose the size of the text here. Without it the program can still set CProgram.fontScaling itself.
    property bool hasFontScaling: true
    // What the program settles first, such as work that is not saved: function(go), which calls go() when the reset may go on.
    property var mayReset: null
    // Lets the user export before a reset.
    property var exportFirst: window && window.importExport ? () => window.importExport.exportFile(window) : null
    // The room both sliders keep for their value, so 100% and 0 points stand below each other.
    readonly property real valueWidth: hasFontScaling ? Math.max(uiScaling.neededTextWidth, fontScaling.neededTextWidth) : uiScaling.neededTextWidth
    title: qsTr("General")
    settings: page.program

    function save() {
        const file = page.program.save()
        if (file !== "") {
            failed.file = file
            failed.open()
        }
    }
    function askFactoryReset() { reset.open() }

    content: [
        CGroupBox {
            title: qsTr("Language")
            visible: page.program.languages.length > 0
            Layout.fillWidth: true
            CDropDown {
                model: page.program.languages
                textRole: "name"
                valueRole: "code"
                currentIndex: 0
                Accessible.name: qsTr("Language")
                onActivated: index => {
                    page.program.language = page.program.languages[index].code
                    // The language in use stands first.
                    currentIndex = 0
                }
            }
        },
        CGroupBox {
            title: qsTr("User-interface theme")
            Layout.fillWidth: true
            GridLayout {
                width: parent.width
                // Two columns of the same width, where the widest cell fits in half.
                columns: width / 2 >= importing.needed ? 2 : 1
                columnSpacing: 0
                rowSpacing: 6 * CScale.factor
                id: themes
                readonly property list<CRadioButton> all: [light_, contrastLight_, dark_, contrastDark_, system_, own_]
                component Choice: CRadioButton {
                    group: themes.all
                    required property int theme
                    checked: page.program.theme === theme
                    onClicked: {
                        page.program.theme = theme
                        checked = Qt.binding(() => page.program.theme === theme)
                    }
                }
                Choice { id: light_; theme: CProgram.Light; text: qsTr("Light"); Layout.fillWidth: true; Layout.preferredWidth: 1 }
                Choice { id: contrastLight_; theme: CProgram.HighContrastLight; text: qsTr("High-contrast light"); Layout.fillWidth: true; Layout.preferredWidth: 1 }
                Choice { id: dark_; theme: CProgram.Dark; text: qsTr("Dark"); Layout.fillWidth: true; Layout.preferredWidth: 1 }
                Choice { id: contrastDark_; theme: CProgram.HighContrastDark; text: qsTr("High-contrast dark"); Layout.fillWidth: true; Layout.preferredWidth: 1 }
                Choice { id: system_; theme: CProgram.System; text: qsTr("Follow the system"); Layout.fillWidth: true; Layout.preferredWidth: 1 }
                GridLayout {
                    id: importing
                    readonly property real needed: Math.ceil(own_.implicitWidth) + Math.ceil(importTheme.Layout.preferredWidth) + columnSpacing
                    // The button below the choice
                    readonly property bool isStacked: importTheme.visible && needed > themes.width
                    columns: isStacked ? 1 : 3
                    Layout.fillWidth: true
                    Layout.preferredWidth: 1
                    columnSpacing: 6 * CScale.factor
                    rowSpacing: 6 * CScale.factor
                    Choice { id: own_; theme: CProgram.Custom; text: qsTr("Custom"); enabled: page.program.hasCustomTheme }
                    CButton {
                        id: importTheme
                        visible: page.window !== null && page.window.importExport !== null
                        text: qsTr("Import Theme...")
                        onClicked: page.window.importExport.importFiles(page.window, CImportExport.UiTheme)
                    }
                    Item { visible: !importing.isStacked; Layout.fillWidth: true }
                }
            }
        },
        CGroupBox {
            title: qsTr("User-interface scaling")
            Layout.fillWidth: true
            CScaleSlider {
                id: uiScaling
                width: parent.width
                textWidth: page.valueWidth
                largerTick: 100
                value: page.program.scale
                slider.Accessible.name: qsTr("User-interface scaling")
                onChosen: value => page.program.scale = value
            }
        },
        CGroupBox {
            title: qsTr("Font scaling")
            visible: page.hasFontScaling
            Layout.fillWidth: true
            CScaleSlider {
                id: fontScaling
                width: parent.width
                textWidth: page.valueWidth
                from: -4
                to: 8
                step: 1
                tickEvery: 1
                largerTick: 0
                // The slider gives a number that can be a hair off the whole one.
                words: value => {
                    const points = Math.round(value)
                    const shown = points > 0 ? "+" + points : points < 0 ? "\u2212" + -points : "0"
                    return (Math.abs(points) === 1 ? qsTr("%1 point") : qsTr("%1 points")).arg(shown)
                }
                value: page.program.fontScaling
                slider.Accessible.name: qsTr("Font scaling")
                onChosen: value => page.program.fontScaling = Math.round(value)
            }
        },
        CGroupBox {
            title: qsTr("Check for updates")
            visible: page.program.updater !== null
            Layout.fillWidth: true
            GridLayout {
                id: updates
                width: parent.width
                // The answer goes below the button where there is no room beside it.
                readonly property bool isWide: width > 440 * CScale.textGrowth * CScale.factor
                columns: isWide ? 2 : 1
                columnSpacing: 6 * CScale.factor
                rowSpacing: 6 * CScale.factor
                // The button too, below the dropdown.
                readonly property bool isStacked: howOften.Layout.preferredWidth + checkNow.Layout.preferredWidth + asking.columnSpacing > width
                GridLayout {
                    id: asking
                    columns: updates.isStacked ? 1 : 2
                    columnSpacing: 6 * CScale.factor
                    rowSpacing: 6 * CScale.factor
                    Layout.fillWidth: false
                    CDropDown {
                        id: howOften
                        objectName: "updateInterval"
                        model: [qsTr("Daily"), qsTr("Weekly"), qsTr("Monthly"), qsTr("Quarterly"), qsTr("Never")]
                        currentIndex: page.program.howOften
                        // 30% wider than its longest choice needs.
                        Layout.preferredWidth: Math.round(implicitWidth * 1.3)
                        Accessible.name: qsTr("Check for updates")
                        onActivated: index => page.program.howOften = index
                        onModelChanged: currentIndex = Qt.binding(() => page.program.howOften)
                    }
                    CButton {
                        id: checkNow
                        text: qsTr("Check Now")
                        enabled: page.program.updater !== null && page.program.updater.canUpdate && !page.program.updater.isChecking
                        onClicked: { page.hasAsked = true; page.program.updater.checkNow() }
                    }
                }
                CText {
                    // A found update is offered in a window of its own; the other answers stand here. An opening window starts without one.
                    text: page.program.updater === null ? "" : !page.program.updater.canUpdate ? page.program.updater.notInstalledWords
                          : page.hasAsked ? page.program.updater.answer : ""
                    wrapMode: Text.Wrap
                    visible: updates.isWide || text !== ""
                    Layout.fillWidth: true
                }
            }
        },
        CExactColumn {
            id: own
            gap: 18 * CScale.factor
            visible: children.length > 0
            Layout.fillWidth: true
        },
        CGroupBox {
            title: qsTr("Factory reset")
            visible: page.hasFactoryReset
            Layout.fillWidth: true
            CButton {
                text: qsTr("Delete All Settings")
                onClicked: page.askFactoryReset()
            }
        }
    ]
    property bool hasAsked: false
    Connections {
        target: page.window
        function onOpened() { page.hasAsked = false }
    }
    CDialogBox {
        id: reset
        transientParent: page.window
        type: CDialogBox.Warning
        title: qsTr("Factory reset")
        text: page.factoryResetText
        leftButtons: [{text: qsTr("Reset"), icon: "delete", isDanger: true}]
        buttons: page.exportFirst ? [qsTr("Export First..."), CStandardButton.Cancel] : [CStandardButton.Cancel]
        defaultButton: CStandardButton.Cancel
        onFinished: button => {
            if (button === leftButtons[0].text) {
                page.mayReset ? page.mayReset(() => page.program.factoryReset()) : page.program.factoryReset()
            } else if (button !== CStandardButton.Cancel && page.exportFirst) {
                page.exportFirst()
            }
        }
    }
    CDialogBox {
        id: failed
        property string file
        transientParent: page.window
        type: CDialogBox.Critical
        title: qsTr("User-interface theme")
        text: qsTr("The imported colors can't be saved in the file %1. They are still shown.").arg(file)
    }
}
