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
import Chrono.Quick
import Chrono.UiThemeEditor

// --- Version ------------------------------------------------------------
// SamplePreferencesWindow.qml 0.0.25

// --- Version history ----------------------------------------------------
// v0.0.25: The spacing standard
// v0.0.15: A normal window: it no longer stays in front of the others, and can be minimized
// v0.0.14: Has a font scaling of its own, as its UI scaling
// v0.0.3: Initial release

// A window with settings as a program has it, in the colours that are edited: every kind of field, button and choice, and the pages the
// library itself has. It saves nothing.
CSectionsWindow {
    id: window
    readonly property bool isSample: true
    readonly property bool keepsMenusOpen: true
    readonly property CColours colours: ThemeEditor.colours
    CStyle.colours: colours
    title: "Sample Preferences window - UI Theme Editor"
    placeKey: "sample-settings-window"
    isBlocking: false
    // A dialog without a window it belongs to would stay in front of every window of the program.
    flags: Qt.Window
    firstSize: Qt.size(900, 600)
    abovePage: [Item { Layout.fillWidth: true }, MoreButton {}]
    pageButtons: [CButton { text: "Restore Defaults" }]
    rightButtons: [
        ButtonIcon { text: CStandardButton.words(CStandardButton.Ok); iconName: "ok" },
        CButton { text: CStandardButton.words(CStandardButton.Apply); enabled: false },
        ButtonIcon { text: CStandardButton.words(CStandardButton.Cancel); iconName: "cancel" }
    ]
    // The light or the dark edge of the old style of lines and frames, which some programs still use.
    component Edges: Item {
        readonly property var sampleElement: ({name: "Sunken frame", roles: ["FrameLight", "FrameDark"], isWhole: true})
        Rectangle { width: parent.width; height: 2; color: window.colours.frameDark }
        Rectangle { width: 2; height: parent.height; color: window.colours.frameDark }
        Rectangle { width: parent.width; height: 2; anchors.bottom: parent.bottom; color: window.colours.frameLight }
        Rectangle { width: 2; height: parent.height; anchors.right: parent.right; color: window.colours.frameLight }
    }
    component KeyButton: CButton {
        id: key
        property string role
        readonly property var sampleElement: ({name: "Shortcut key", isWhole: true, roles: ["ButtonTop", "ButtonBottom", "ButtonPressed", "ButtonPressedBottom", "ButtonBorder", "ButtonText",
                                                                                           "FocusRing"].concat(role === "" ? [] : [role])})
        contentItem: CText {
            text: key.text
            color: key.role === "KeyFree" ? window.colours.keyFree : key.role === "KeyTaken" ? window.colours.keyTaken : window.colours.buttonText
        }
    }

    CSection {
        title: "Buttons and fields"
        CGroupBox {
            title: "Buttons"
            Layout.fillWidth: true
            Row {
                spacing: 6 * CScale.factor
                ButtonIcon {
                    id: kinds
                    readonly property bool opensMenu: true
                    text: "New"
                    iconName: "folder-new"
                    onClicked: menu.opened ? menu.close() : menu.open()
                    CMenu { id: menu; y: kinds.height; SampleMenuItem { text: "Profile" } SampleMenuItem { text: "Service" } }
                }
                CButton { text: "Disabled button"; enabled: false }
            }
        }
        CGroupBox {
            title: "Fields"
            Layout.fillWidth: true
            Column {
                width: parent.width
                spacing: 6 * CScale.factor
                CTextField { width: parent.width; placeholderText: "Name of the profile" }
                CTextField { width: parent.width; text: "A disabled field"; enabled: false }
                Row {
                    spacing: 6 * CScale.factor
                    CNumberField { from: 1; to: 65535; value: 443 }
                    CNumberField { from: 1; to: 100; value: 20; enabled: false }
                }
                Row {
                    spacing: 6 * CScale.factor
                    CDropDown { model: ["Every 5 minutes", "Every hour", "Never"] }
                    CDropDown { model: ["Disabled dropdown"]; enabled: false }
                }
                CTextArea { width: parent.width; height: 70 * CScale.factor; text: "A field for several lines,\nwhich scrolls\nwhen the text\nis longer\nthan the field." }
            }
        }
        CGroupBox {
            title: "Lines and frames"
            Layout.fillWidth: true
            Column {
                width: parent.width
                spacing: 6 * CScale.factor
                Edges { width: parent.width; height: 4 }
                Edges { width: parent.width; height: (28 + CScale.moreLine) * CScale.factor; CText { x: 6 * CScale.factor; anchors.verticalCenter: parent.verticalCenter; text: "A sunken panel" } }
            }
        }
    }
    CSection {
        title: "Sliders and choices"
        CGroupBox {
            title: "Sliders"
            Layout.fillWidth: true
            Column {
                width: parent.width
                spacing: 6 * CScale.factor
                CScaleSlider { width: parent.width; largerTick: 100; value: 125; onChosen: given => value = given }
                CScaleSlider { width: parent.width; largerTick: 100; value: 100; enabled: false }
            }
        }
        CGroupBox {
            title: "Round buttons"
            Layout.fillWidth: true
            CExactColumn {
                CRadioButton { text: "Light" }
                CRadioButton { text: "Dark"; checked: true }
                CRadioButton { text: "As the desktop (disabled)"; enabled: false; autoExclusive: false }
                CRadioButton { text: "Chosen and disabled"; enabled: false; checked: true; autoExclusive: false }
            }
        }
        CGroupBox {
            title: "Tick boxes"
            Layout.fillWidth: true
            CExactColumn {
                CTickBox { text: "Check for updates"; checked: true }
                CTickBox { text: "Show the preview" }
                CTickBox { text: "Disabled tick box"; checked: true; enabled: false }
                CTickBox { text: "Disabled and not ticked"; enabled: false }
            }
        }
        CGroupBox {
            title: "Switches"
            Layout.fillWidth: true
            Row {
                spacing: 24 * CScale.factor
                CSwitch { text: "On"; checked: true }
                CSwitch { text: "Off" }
                CSwitch { text: "Disabled switch"; enabled: false }
            }
        }
    }
    CSection {
        title: "Keys and colors"
        CGroupBox {
            title: "Keyboard shortcuts"
            Layout.fillWidth: true
            Row {
                spacing: 6 * CScale.factor
                KeyButton { text: "Ctrl+O" }
                KeyButton { text: "Ctrl+K (can be taken)"; role: "KeyFree" }
                KeyButton { text: "Ctrl+S (in use)"; role: "KeyTaken" }
            }
        }
        CGroupBox {
            title: "Colors"
            Layout.fillWidth: true
            Column {
                spacing: 6 * CScale.factor
                Repeater {
                    model: ["information", "question", "success", "warning", "critical"]
                    Row {
                        id: message
                        required property string modelData
                        spacing: 6 * CScale.factor
                        CButton {
                            id: patch
                            readonly property var sampleElement: ({name: "Color button", isWhole: true, base: message.modelData,
                                                                   roles: ["ButtonTop", "ButtonBottom", "ButtonPressed", "ButtonPressedBottom", "ButtonBorder", "FocusRing", "FieldBorder"]})
                            width: 60 * CScale.factor
                            height: (26 + CScale.moreLine) * CScale.factor
                            Rectangle {
                                anchors.fill: parent
                                anchors.margins: 6 * CScale.factor
                                color: { ThemeEditor.revision; return ThemeEditor.colour("base/" + message.modelData) }
                                border.color: window.colours.fieldBorder
                            }
                        }
                        CIcon { name: "message-" + message.modelData; size: 24; anchors.verticalCenter: parent.verticalCenter }
                        CText { height: patch.height; verticalAlignment: Text.AlignVCenter; text: ThemeEditor.nameOf("base/" + message.modelData) }
                    }
                }
            }
        }
    }
    CSection {
        title: "Services"
        isFilling: true
        CGroupBox {
            title: "Services to check"
            Layout.fillWidth: true
            Layout.fillHeight: true
            CPreviewPanel {
                anchors.fill: parent
                implicitWidth: 300 * CScale.factor
                panelSwitch: CPreviewSwitch { key: "sample-settings-window-preview"; isOpenAtFirst: true }
                keepsWindowWidth: true
                list: SampleTree {
                    anchors.fill: parent
                    isFixed: false
                    columns: [{title: "Service", width: 230}, {title: "Port", width: 60}]
                    groups: [{name: "Web", rows: [{texts: ["Web page", "80"], isTicked: true, isChosen: true}, {texts: ["Secure web page", "443"]}]},
                             {name: "Files", rows: [{texts: ["Shared folders", "445"], isTicked: true}, {texts: ["File transfer (not in use)", "21"], isGrey: true}]}]
                }
                panel: SampleDetails {}
            }
        }
    }
    CGeneralSection {
        hasDividerAbove: true
        exportFirst: () => {}
        factoryResetText: "This is a sample: nothing is deleted."
        program: QtObject {
            property var languages: [{code: "en", name: "English (US)"}, {code: "de", name: "Deutsch"}, {code: "nl", name: "Nederlands"}]
            property string language: "en"
            property int theme: CProgram.System
            property bool hasCustomTheme: false
            property int scale: 100
            property int fontScaling: 0
            property int howOften: 1
            property bool hasChanges: false
            property var updater: QtObject {
                readonly property bool canUpdate: true
                readonly property bool isChecking: false
                readonly property string answer: "This is a sample: nothing is checked."
                readonly property string notInstalledWords: ""
                function checkNow() {}
            }
            function save() { return "" }
            function factoryReset() {}
        }
    }
    CRegionalFormatsSection { formats: ThemeEditor.sampleFormats }
    CKeyboardShortcutsSection {}
}
