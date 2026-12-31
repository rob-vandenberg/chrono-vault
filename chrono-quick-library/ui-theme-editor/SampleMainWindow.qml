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
import Chrono.UiThemeEditor

// --- Version ------------------------------------------------------------
// SampleMainWindow.qml 0.0.25

// --- Version history ----------------------------------------------------
// v0.0.25: The spacing standard
// v0.0.14: Follows the font scaling
// v0.0.3: Initial release

// A main window as a program has it, in the colours that are edited: menus, a toolbar, tabs, a list with a preview panel, buttons that
// open message boxes, and a status bar. Nothing in it does anything else.
CWindow {
    id: window
    readonly property bool isSample: true
    // Its menus and lists stay open while the person works in the editor.
    readonly property bool keepsMenusOpen: true
    property var aboutBox: null
    readonly property CColours colours: ThemeEditor.colours
    CStyle.colours: colours
    title: "Sample main window - UI Theme Editor"
    placeKey: "sample-main-window"
    firstSize: Qt.size(1000 * CScale.factor, 680 * CScale.factor)
    minimumWidth: 640 * CScale.factor
    minimumHeight: 420 * CScale.factor
    readonly property int answering: 60

    function showMessage(which) {
        const box = [information, question, discard, warning, critical][which]
        if (!box.visible)
            box.open()
        box.raise()
        box.requestActivate()
        return box
    }
    SampleMessage { id: information; transientParent: window; type: CDialogBox.Information; text: "The scan found 62 devices." }
    SampleMessage { id: question; transientParent: window; type: CDialogBox.Confirmation; text: "Remove the device from the list?"; buttons: [CStandardButton.Yes, CStandardButton.No] }
    SampleMessage {
        id: discard
        transientParent: window
        type: CDialogBox.Confirmation
        text: "Save the changes to the list?"
        leftButtons: [CStandardButton.Discard]
        buttons: [CStandardButton.Ok, CStandardButton.Cancel]
    }
    SampleMessage { id: warning; transientParent: window; type: CDialogBox.Warning; text: "The list has changes that are not saved." }
    SampleMessage { id: critical; transientParent: window; type: CDialogBox.Critical; text: "The list cannot be saved: the disk is full." }

    component Line: Rectangle { color: window.colours.windowSeparator }
    CMenuBar {
        id: menuBar
        width: parent.width
        CMenu {
            title: "&File"
            SampleMenuItem { text: "&Open list..."; iconName: "folder" }
            SampleMenuItem { text: "&Save list"; iconName: "file" }
            CMenuSeparator {}
            CMenu {
                title: "&Recent lists"
                SampleMenuItem { text: "home.list" }
                SampleMenuItem { text: "office.list" }
            }
            CMenuSeparator {}
            SampleMenuItem { text: "&Quit"; enabled: false }
        }
        CMenu {
            title: "&View"
            SampleMenuItem { text: "&Toolbar"; checkable: true; checked: true }
            SampleMenuItem { text: "&Status bar"; checkable: true; checked: true }
            SampleMenuItem { text: "Show &details"; checkable: true; checked: details.isOpen; onToggled: { details.isOpen = checked; checked = Qt.binding(() => details.isOpen) } }
            CMenuSeparator {}
            SampleMenuItem { id: small; text: "S&mall icons"; checkable: true; checked: true; onTriggered: { checked = true; large.checked = false } }
            SampleMenuItem { id: large; text: "&Large icons"; checkable: true; onTriggered: { checked = true; small.checked = false } }
        }
        CMenu {
            title: "&Dialogs"
            SampleMenuItem { text: "&Information..."; onTriggered: window.showMessage(0) }
            SampleMenuItem { text: "&Question..."; onTriggered: window.showMessage(1) }
            SampleMenuItem { text: "&Discard..."; onTriggered: window.showMessage(2) }
            SampleMenuItem { text: "&Warning..."; onTriggered: window.showMessage(3) }
            SampleMenuItem { text: "&Critical..."; onTriggered: window.showMessage(4) }
        }
        CMenu { title: "&Help"; SampleMenuItem { text: "&About"; shownKeys: "F1"; onTriggered: EditorWork.window.bringBack(window.aboutBox) } }
        CMenu { title: "Disa&bled menu"; enabled: false; SampleMenuItem { text: "&Nothing" } }
    }
    Shortcut { sequence: "F1"; onActivated: EditorWork.window.bringBack(window.aboutBox) }
    Rectangle {
        id: toolbar
        readonly property var sampleElement: ({name: "Toolbar", roles: ["ToolbarBackground", "WindowSeparator", "Text"]})
        y: menuBar.height
        width: parent.width
        height: (34 + CScale.moreLine) * CScale.factor
        color: window.colours.toolbarBackground
        clip: true
        Line { width: parent.width; height: 1; anchors.bottom: parent.bottom }
        Row {
            x: 6 * CScale.factor
            height: parent.height
            spacing: 6 * CScale.factor
            component InBar: Item {
                default property alias held: holder.data
                width: holder.childrenRect.width
                height: toolbar.height
                Item { id: holder; width: childrenRect.width; height: childrenRect.height; y: (parent.height - height) / 2 }
            }
            InBar { ButtonIcon { text: "Scan"; flat: true } }
            InBar { ButtonIcon { text: "Find"; flat: true; iconName: "search" } }
            InBar { ButtonIcon { text: "Live"; flat: true; iconName: "view-detail"; checkable: true; checked: true } }
            InBar { Line { width: 1; height: 20 * CScale.factor } }
            InBar { CTextField { placeholderText: "Address range"; width: 170 * CScale.textGrowth * CScale.factor } }
            InBar { CDropDown { model: ["All devices", "Only answering", "Only new"] } }
            InBar { CDropDown { model: ["Disabled dropdown"]; enabled: false } }
            InBar { CSearchField { width: 150 * CScale.textGrowth * CScale.factor } }
        }
    }
    CTabBar {
        id: tabs
        x: 12 * CScale.factor
        y: toolbar.y + toolbar.height + 6 * CScale.factor
        width: parent.width - 2 * x - corner.width - 6 * CScale.factor
        CTabButton { text: "Devices" }
        CTabButton { text: "History" }
        CTabButton { text: "Disabled tab"; enabled: false }
    }
    Row {
        id: corner
        anchors.right: parent.right
        anchors.rightMargin: 12 * CScale.factor
        y: tabs.y + (tabs.height - height) / 2
        spacing: 6 * CScale.factor
        CIconButton { text: "\u2023"; tip: "Play"; checkable: true; checked: true }
        CIconButton { text: checked ? "\u{1F512}" : "\u{1F513}"; tip: "Lock"; checkable: true }
        CIconButton { text: "\u{1F5A8}\uFE0F"; tip: "Print" }
        CIconButton {
            tip: "Details"
            checkable: true
            checked: details.isOpen
            icon.source: CIcons.source("message-information", window.colours.isDark)
            icon.color: "transparent"
            onClicked: { details.isOpen = checked; checked = Qt.binding(() => details.isOpen) }
        }
        MoreButton {}
    }
    CPreviewSwitch { id: details; key: "sample-main-window-preview"; isOpenAtFirst: true }
    StackLayout {
        x: 12 * CScale.factor
        y: tabs.y + tabs.height
        width: parent.width - x
        height: buttons.y - y - 6 * CScale.factor
        currentIndex: tabs.currentIndex
        CPreviewPanel {
            panelSwitch: details
            keepsWindowWidth: true
            list: SampleTree {
                id: tree
                anchors.fill: parent
                columns: [{title: "Address", width: 180}, {title: "Name", width: 140}, {title: "Answer time", width: 100}]
                groups: [
                    {name: "Answering", rows: [{texts: ["192.0.2.1", "router", "1 ms"]}, {texts: ["192.0.2.20", "hall-printer", "4 ms"], isBlue: true}]
                        .concat(Array.from({length: window.answering - 2}, (_, at) => ({texts: ["192.0.2." + (30 + at), "laptop-" + (30 + at), (30 + at) % 7 + 2 + " ms"],
                                                                                      isChosen: at <= 2 || at === 4})))},
                    {name: "Not answering", rows: [{texts: ["192.0.2.80", "old-phone", "-"], isGrey: true}, {texts: ["192.0.2.81", "tv", "-"], isGrey: true}]}
                ]
                TapHandler { acceptedButtons: Qt.RightButton; onTapped: point => rightClick.popup(tree, point.position.x, point.position.y) }
                CMenu {
                    id: rightClick
                    SampleMenuItem { text: "&Check again"; iconName: "search" }
                    SampleMenuItem { text: "Copy &address" }
                    CMenuSeparator {}
                    SampleMenuItem { text: "&Remove"; iconName: "delete"; enabled: false }
                }
            }
            panel: SampleDetails {}
        }
        Loader {
            active: tabs.currentIndex === 1
            sourceComponent: CPreviewPanel {
                panelSwitch: details
                keepsWindowWidth: true
                list: SampleTree {
                    anchors.fill: parent
                    columns: [{title: "Scans", width: 300}]
                    groups: [{name: "This week", rows: [{texts: ["Today 10:12, 62 devices"]}, {texts: ["Yesterday 18:40, 41 devices"]}]}]
                }
                panel: SampleDetails {}
            }
        }
    }
    Row {
        id: buttons
        x: 12 * CScale.factor
        y: statusBar.y - height - 6 * CScale.factor
        spacing: 6 * CScale.factor
        Repeater {
            model: ["Information...", "Question...", "Discard...", "Warning...", "Critical..."]
            CButton { required property string modelData; required property int index; text: modelData; onClicked: window.showMessage(index) }
        }
        CBusyIndicator { height: parent.height; width: height }
    }
    Rectangle {
        id: statusBar
        readonly property var sampleElement: ({name: "Status bar", roles: ["WindowBackground", "WindowSeparator", "Text"]})
        width: parent.width
        height: (26 + CScale.moreLine) * CScale.factor
        anchors.bottom: parent.bottom
        color: window.colours.windowBackground
        Line { width: parent.width; height: 1 }
        CText { id: count; x: 12 * CScale.factor; anchors.verticalCenter: parent.verticalCenter; text: "62 devices, %1 answering".arg(window.answering) }
        CText {
            readonly property var sampleElement: ({name: "Alarm text", roles: ["TextAlarm"], isWhole: true})
            x: count.x + count.width + 24 * CScale.factor
            anchors.verticalCenter: parent.verticalCenter
            text: "2 devices stopped answering"
            color: window.colours.textAlarm
        }
        CProgressBar { anchors.right: parent.right; anchors.rightMargin: 12 * CScale.factor; anchors.verticalCenter: parent.verticalCenter; width: 160 * CScale.factor; value: 0.6 }
    }
}
