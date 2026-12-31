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
import QtQuick.Templates as T
import Chrono.Quick

// --- Version ------------------------------------------------------------
// Main.qml 0.0.25

// --- Version history ----------------------------------------------------
// v0.0.25: The spacing standard
// v0.0.14: A CWindow now, so it follows the font scaling; its lists are wider with larger text
// v0.0.2: Initial release

CWindow {
    id: window
    firstSize: Qt.size(860 * CScale.factor, 560 * CScale.factor)
    title: "Chrono Quick Library"
    Component.onCompleted: open()
    ColumnLayout {
        anchors.fill: parent
        spacing: 0
        CMenuBar {
            Layout.fillWidth: true
            CMenu {
                title: "&File"
                CMenuItem { text: "&Import..."; onTriggered: exchange.importFiles(window) }
                CMenuItem { text: "&Export..."; onTriggered: exchange.exportFile(window) }
                CMenuSeparator {}
                CMenuItem { text: "&Open files..."; onTriggered: files.ask() }
                CMenuItem { text: "&Save file..."; onTriggered: saving.ask() }
                CMenuItem { text: "&Choose folder..."; onTriggered: folders.ask() }
            }
            CMenu {
                title: "&Settings"
                CMenuItem { text: "&Preferences..."; onTriggered: preferences.open() }
                CMenuItem { text: "&Keyboard shortcuts..."; onTriggered: shortcuts.open() }
            }
            CMenu { title: "&Help"; CMenuItem { text: "&About"; onTriggered: about.open() } }
        }
        GridLayout {
            Layout.margins: 12 * CScale.factor
            columns: 3
            columnSpacing: 18 * CScale.factor
            rowSpacing: 18 * CScale.factor
            CGroupBox {
                title: "Buttons"
                Layout.fillHeight: true
                CExactColumn {
                    CButton { text: "&Normal" }
                    CButton { text: "Default"; isDefault: true }
                    CButton { text: "Switched on"; checkable: true; checked: true }
                    CButton { text: "Disabled"; enabled: false }
                    CExactRow {
                        CIconButton { text: "?"; tip: "Help" }
                        CIconButton { icon.source: CIcons.source("search", CStyle.colours.isDark); checkable: true; checked: true }
                    }
                }
            }
            CGroupBox {
                title: "Choices"
                Layout.fillHeight: true
                CExactColumn {
                    CTickBox { text: "&Ticked"; checked: true }
                    CTickBox { text: "Partly"; tristate: true; checkState: Qt.PartiallyChecked }
                    CTickBox { text: "Off and disabled"; enabled: false }
                    CRadioButton { text: "Chosen"; checked: true }
                    CRadioButton { text: "Not chosen" }
                    CSwitch { text: "Switch"; checked: true }
                }
            }
            CGroupBox {
                title: "Fields"
                Layout.fillHeight: true
                CExactColumn {
                    CTextField { text: "A text"; Layout.preferredWidth: 220 * CScale.factor }
                    CTextField { placeholderText: "A placeholder"; Layout.preferredWidth: 220 * CScale.factor }
                    CSearchField { text: "found"; Layout.preferredWidth: 220 * CScale.factor }
                    CDropDown { model: ["First choice", "Second choice"]; Layout.preferredWidth: 220 * CScale.factor }
                    CNumberField { value: 42 }
                }
            }
            CGroupBox {
                title: "Sliders and progress"
                Layout.alignment: Qt.AlignTop
                CExactColumn {
                    CSlider { from: 50; to: 200; value: 120; tickEvery: 10; largerTick: 100; Layout.preferredWidth: 220 * CScale.factor }
                    CSlider { value: 0.4; enabled: false }
                    CProgressBar { value: 0.6 }
                    CBusyIndicator {}
                }
            }
            CGroupBox {
                title: "A list"
                Layout.alignment: Qt.AlignTop
                Column {
                    CListRow { width: 180 * CScale.textGrowth * CScale.factor; text: "Row with the keyboard"; highlighted: true }
                    CListRow { width: 180 * CScale.textGrowth * CScale.factor; text: "Selected row"; isSelected: true }
                    CListRow { width: 180 * CScale.textGrowth * CScale.factor; text: "Row" }
                }
            }
            CGroupBox {
                title: "Lines of text"
                Layout.alignment: Qt.AlignTop
                CTextArea {
                    implicitWidth: 220 * CScale.factor
                    implicitHeight: 110 * CScale.factor
                    text: "A text of several lines.\n2\n3\n4\n5\n6\n7\n8\n9"
                }
            }
        }
        Item { Layout.fillHeight: true }
    }

    // For the pictures: opens one of the windows by its name.
    function show_(name) {
        const windows = {preferences: preferences, shortcuts: shortcuts, about: about, question: question, parts: parts}
        const files_ = {open: files, save: saving, folder: folders}
        if (windows[name])
            windows[name].open()
        else if (files_[name])
            files_[name].ask()
        else if (name === "color")
            colour.askFor("#803daee9")
        else if (name === "export")
            exchange.exportFile(window)
        return windows[name] ?? files_[name] ?? (name === "color" ? colour : window)
    }
    CPreferencesWindow {
        id: preferences
        transientParent: window
        importExport: exchange
        CGeneralSection {}
        CRegionalFormatsSection {}
    }
    CShortcutsWindow { id: shortcuts; transientParent: window; importExport: exchange }
    CImportExport { id: exchange; preferences: preferences; shortcuts: shortcuts }
    CAboutBox { id: about; transientParent: window }
    CColourPicker { id: colour; transientParent: window }
    CUpdateSteps { window: window }
    CFileDialog { id: files; transientParent: window; mode: CFileDialog.OpenSeveral; nameFilters: [qsTr("Texts (*.txt *.md)"), qsTr("All files (*)")] }
    CFileDialog { id: saving; transientParent: window; mode: CFileDialog.Save; fileName: "example.txt"; defaultSuffix: "txt" }
    CFileDialog { id: folders; transientParent: window; mode: CFileDialog.Folder }
    CDialogBox {
        id: question
        transientParent: window
        type: CDialogBox.Confirmation
        title: "A question"
        text: "Is this the answer to the question?"
        buttons: [CStandardButton.Yes, CStandardButton.No, CStandardButton.Cancel]
    }
    CDialogWindow {
        id: parts
        transientParent: window
        title: "Larger parts"
        firstSize: Qt.size(760, 460)
        smallestSize: Qt.size(500, 300)
        contentGap: 0
        CTabBar {
            id: tabs
            Layout.fillWidth: true
            CTabButton { text: "Details" }
            CTabButton { text: "Another tab" }
            CTabButton { text: "Disabled"; enabled: false }
        }
        CPreviewPanel {
            Layout.fillWidth: true
            // Its tab stands in the margin of the window.
            Layout.rightMargin: -12 * CScale.factor
            Layout.fillHeight: true
            panelSwitch: CPreviewSwitch { key: "example-preview"; isOpenAtFirst: true }
            list: CSplitView {
                anchors.fill: parent
                CTree {
                    T.SplitView.preferredWidth: 190 * CScale.factor
                    currentKey: "b"
                    nodes: [{key: "a", text: "Fruit", icon: "folder", isOpen: true, children: [{key: "b", text: "Apple", icon: "file"}, {key: "c", text: "Pear", icon: "file"}]},
                            {key: "d", text: "Vegetables", icon: "folder", children: [{key: "e", text: "Leek", icon: "file"}]}]
                }
                CTable {
                    T.SplitView.fillWidth: true
                    hasAlternateRows: true
                    sortedBy: "name"
                    selected: [1]
                    columns: [{title: "Name", role: "name"}, {title: "Number", role: "number", width: 80, isRight: true}]
                    model: ListModel {
                        ListElement { name: "One"; number: 1 }
                        ListElement { name: "Two"; number: 2 }
                        ListElement { name: "Three"; number: 3 }
                    }
                }
            }
            panel: CText { x: 6 * CScale.factor; y: x; text: "The preview" }
        }
    }
}
