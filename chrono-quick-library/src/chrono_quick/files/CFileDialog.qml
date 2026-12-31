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
import QtQuick.Templates as T
import QtQuick.Layouts

// --- Version ------------------------------------------------------------
// CFileDialog.qml 0.0.25

// --- Version history ----------------------------------------------------
// v0.0.25: 6 between everything; the scroll bar of the places covers no name
// v0.0.14: The places are wider with larger text
// v0.0.11: Every head of the list can be read in every language
// v0.0.2: Initial release

// The window to open files, to save a file, or to choose a folder. It opens at "folder", keeps its size and place under "placeKey", and
// gives the full paths of what was chosen in "chosen". On a phone or tablet the system's own window comes in its place.
CDialog {
    id: dialog
    enum Mode { Open, OpenSeveral, Save, Folder }
    property int mode: CFileDialog.Open
    // "Settings (*.json *.xml)"; the first one is in use.
    property list<string> nameFilters: [qsTr("All files (*)")]
    property int filter: 0
    // Added to a name without an extension when saving, without the dot.
    property string defaultSuffix
    property string folder: CFiles.documents()
    // The name that is proposed.
    property string fileName
    // The word on the button; empty: Open, Save or Choose.
    property string actionText
    // Asks in its own way about a file that is there already: function(path, answer), where answer gets "replace", "stay" or "leave".
    property var overwriteQuestion: null
    // What a program adds, between the list and the name.
    property alias extra: extraArea.data
    // The path of the one row that is chosen; empty when there is none, or more.
    readonly property string highlighted: table.selected.length === 1 ? files.pathAt(table.selected[0]) : ""
    readonly property alias shownFolder: files.folder
    readonly property bool saves: mode === CFileDialog.Save
    readonly property bool choosesFolder: mode === CFileDialog.Folder

    signal chosen(var paths)

    placeKey: "file-window"
    title: saves ? qsTr("Save file") : choosesFolder ? qsTr("Choose folder") : mode === CFileDialog.Open ? qsTr("Open file") : qsTr("Open files")
    firstSize: Qt.size(760, 480)
    // Beside the places, the heads of the list can be read in every language, with text of 10 points: larger text makes no window larger.
    minimumWidth: Math.min(CWindowTools.roomFor(dialog).width, Math.max(520 * CScale.factor, Math.ceil(headsWidth + 298 * CScale.factor + 2 * edge)))
    // Wider with larger text, but never so that the list has no room.
    readonly property real placesWidth: CScale.textGrowth === 1 ? 160 * CScale.factor : Math.max(160 * CScale.factor, Math.min(160 * CScale.textGrowth * CScale.factor, width * 0.3))
    FontMetrics { id: standardFont; font.family: CScale.font.family; font.pointSize: 10 }
    readonly property real headsWidth: table.columns.reduce((all, each) => each.width !== undefined ? all + table.headWidth(each, standardFont) : all, 0)
    minimumHeight: Math.min(CWindowTools.roomFor(dialog).height, 320 * CScale.factor)
    flags: CWindowTools.dialogFlags(true)
    firstItem: saves ? nameField : table
    readonly property string action: actionText !== "" ? actionText : saves ? CStandardButton.words(CStandardButton.Save)
                                     : choosesFolder ? qsTr("Choose") : CStandardButton.words(CStandardButton.Open)
    // Open goes into the folder that is chosen, as a double click does.
    readonly property bool opensFolder: !choosesFolder && table.selected.length === 1
                                        && (saves ? CFiles.isFolder(CFiles.resolved(files.nameAt(table.selected[0]), files.folder)) : nameField.text.trim() === "")
    readonly property bool hasChoice: choosesFolder || opensFolder || nameField.text.trim() !== ""
    buttons: [{button: CStandardButton.Ok, text: action, icon: "ok", enabled: hasChoice}, CStandardButton.Cancel]

    property var before: []
    property var after: []
    property string problem

    // On a phone the system has its own window for files.
    readonly property bool isOnPhone: Qt.platform.os === "android" || Qt.platform.os === "ios"
    property QtObject phoneWindow: null
    function ask() {
        if (isOnPhone) {
            askPhone()
            return
        }
        before = []
        after = []
        problem = ""
        table.clear()
        files.folder = CFiles.isFolder(folder) ? folder : CFiles.documents()
        files.readAgain()
        filter = 0
        nameField.text = saves ? fileName : ""
        places.model = CFiles.places()
        open()
        if (saves) {
            // The name without its extension, ready to type over.
            const dot = nameField.text.lastIndexOf(".")
            nameField.select(0, dot > 0 ? dot : nameField.text.length)
        }
    }
    function askPhone() {
        phoneWindow = Qt.createComponent("Chrono.Quick", choosesFolder ? "CPhoneFolderWindow" : "CPhoneFileWindow").createObject(dialog)
        phoneWindow.title = title
        phoneWindow.currentFolder = CFiles.url(folder)
        if (!choosesFolder) {
            phoneWindow.fileMode = saves ? 2 : mode === CFileDialog.OpenSeveral ? 1 : 0
            phoneWindow.nameFilters = nameFilters
            phoneWindow.defaultSuffix = defaultSuffix
            if (saves && fileName !== "")
                phoneWindow.selectedFile = CFiles.url(CFiles.resolved(fileName, folder))
        }
        phoneWindow.accepted.connect(() => {
            const urls = choosesFolder ? [phoneWindow.selectedFolder] : phoneWindow.selectedFiles
            chosen(Array.from(urls).map(url => CFiles.path(url) || url.toString()))
            phoneWindow.destroy()
        })
        phoneWindow.rejected.connect(() => phoneWindow.destroy())
        phoneWindow.open()
    }
    function go(path) {
        if (path === "" || path === files.folder)
            return
        before = before.concat([files.folder])
        after = []
        enter(path)
    }
    function enter(path) {
        problem = ""
        table.clear()
        files.folder = path
        if (!saves)
            nameField.text = ""
    }
    function goBack() {
        if (before.length === 0)
            return
        const to = before[before.length - 1]
        after = after.concat([files.folder])
        before = before.slice(0, -1)
        enter(to)
    }
    function goForward() {
        if (after.length === 0)
            return
        const to = after[after.length - 1]
        before = before.concat([files.folder])
        after = after.slice(0, -1)
        enter(to)
    }
    function goUp() { go(CFiles.above(files.folder)) }
    // What the name field says, as full paths: one name, or more between double quotes.
    function typedPaths() {
        const text = nameField.text.trim()
        const names = mode === CFileDialog.OpenSeveral && text.startsWith("\"") ? Array.from(text.matchAll(/"([^"]+)"/g), found => found[1]) : [text]
        return names.map(name => CFiles.resolved(name, files.folder))
    }
    mayClose: function(button) {
        if (button !== CStandardButton.Ok)
            return true
        problem = ""
        if (choosesFolder) {
            const typed = nameField.text.trim()
            return give([typed === "" ? files.folder : CFiles.resolved(typed, files.folder)])
        }
        const paths = opensFolder ? [CFiles.resolved(files.nameAt(table.selected[0]), files.folder)] : typedPaths()
        if (paths.length === 1 && CFiles.isFolder(paths[0])) {
            // Save goes into the chosen folder too, and keeps the name.
            if (!opensFolder || !saves)
                nameField.text = ""
            go(paths[0])
            return false
        }
        if (!saves)
            return give(paths)
        let path = paths[0]
        const name = CFiles.nameOf(path)
        if (!CFiles.isFolder(CFiles.above(path)))
            problem = qsTr("The folder %1 isn't there.").arg(CFiles.shown(CFiles.above(path)))
        else if (!CFiles.isGoodName(name) && !CFiles.exists(path))
            problem = qsTr("A file can't have this name.")
        if (problem !== "")
            return false
        if (defaultSuffix !== "" && !name.includes("."))
            path += "." + defaultSuffix
        if (!CFiles.exists(path)) {
            finishWith([path])
        } else if (overwriteQuestion) {
            overwriteQuestion(path, answer => {
                if (answer === "replace")
                    finishWith([path])
                else if (answer === "leave")
                    finish(CStandardButton.Cancel)
                else
                    nameField.forceActiveFocus()
            })
        } else {
            replacing.path = path
            replacing.open()
        }
        return false
    }
    function give(paths) {
        const missing = paths.find(path => choosesFolder ? !CFiles.isFolder(path) : !CFiles.exists(path))
        if (missing !== undefined) {
            problem = choosesFolder ? qsTr("The folder %1 isn't there.").arg(CFiles.shown(missing)) : qsTr("The file %1 isn't there.").arg(CFiles.shown(missing))
            return false
        }
        finishWith(paths)
        return false
    }
    function finishWith(paths) {
        folder = choosesFolder ? paths[0] : CFiles.above(paths[0])
        finish(CStandardButton.Ok)
        chosen(paths)
    }

    CFolderModel {
        id: files
        showsFiles: !dialog.choosesFolder
        isWatching: dialog.visible
        showsHidden: CFiles.kept("file-window/shows-hidden", false) === true || CFiles.kept("file-window/shows-hidden", false) === "true"
        patterns: CFiles.patternsOf(dialog.nameFilters[dialog.filter] ?? "")
        property string toChoose
        // The folder that is listed: the same one read again, after a change in it, keeps what was typed and chosen.
        property string listed_
        property var chosenNames: []
        property real scrolledTo: 0
        // While the rows change, what was typed stays.
        property bool isFilling: false
        onModelAboutToBeReset: { note(); isFilling = true }
        onLayoutAboutToBeChanged: note()
        function note() {
            chosenNames = table.selected.map(row => nameAt(row))
            scrolledTo = table.view.contentY
        }
        onListed: {
            isFilling = false
            if (folder === listed_) {
                table.selected = chosenNames.map(name => rowOf(name)).filter(row => row >= 0)
                table.currentIndex = table.selected.length > 0 ? table.selected[table.selected.length - 1] : -1
                table.anchor = Math.max(0, table.currentIndex)
                table.view.contentY = Math.max(0, Math.min(scrolledTo, table.view.contentHeight - table.view.height))
            } else {
                listed_ = folder
                // A name typed while a slow folder was read stays.
                isFilling = table.selected.length === 0
                table.clear()
                isFilling = false
            }
            if (toChoose !== "" && rowOf(toChoose) >= 0)
                table.select(rowOf(toChoose), 0)
            toChoose = ""
        }
    }
    Shortcut { sequences: ["Alt+Left"]; onActivated: dialog.goBack() }
    Shortcut { sequences: ["Alt+Right"]; onActivated: dialog.goForward() }
    Shortcut { sequences: ["Alt+Up"]; onActivated: dialog.goUp() }
    Shortcut { sequences: ["Ctrl+H"]; onActivated: dialog.showHidden(!files.showsHidden) }
    Shortcut { sequences: ["Ctrl+L"]; onActivated: { pathField.forceActiveFocus(); pathField.selectAll() } }
    Shortcut { sequences: ["F5"]; onActivated: files.readAgain() }
    function showHidden(shows) {
        files.showsHidden = shows
        CFiles.keep("file-window/shows-hidden", shows)
    }

    RowLayout {
        Layout.fillWidth: true
        spacing: 6 * CScale.factor
        CIconButton { icon.source: CIcons.source("go-back", dialog.CStyle.colours.isDark); tip: qsTr("Back"); enabled: dialog.before.length > 0; onClicked: dialog.goBack() }
        CIconButton { icon.source: CIcons.source("go-forward", dialog.CStyle.colours.isDark); tip: qsTr("Forward"); enabled: dialog.after.length > 0; onClicked: dialog.goForward() }
        CIconButton { icon.source: CIcons.source("folder-up", dialog.CStyle.colours.isDark); icon.color: "transparent"; tip: qsTr("One folder up"); enabled: CFiles.above(files.folder) !== files.folder; onClicked: dialog.goUp() }
        CTextField {
            id: pathField
            text: CFiles.shown(files.folder)
            Layout.fillWidth: true
            Accessible.name: qsTr("Folder")
            Keys.onReturnPressed: event => goThere(event)
            Keys.onEnterPressed: event => goThere(event)
            function goThere(event) {
                const path = CFiles.resolved(text, files.folder)
                if (CFiles.isFolder(path)) {
                    dialog.go(path)
                    table.forceActiveFocus()
                } else {
                    dialog.problem = qsTr("The folder %1 isn't there.").arg(text)
                }
                text = Qt.binding(() => CFiles.shown(files.folder))
            }
        }
        CIconButton { icon.source: CIcons.source("folder-new", dialog.CStyle.colours.isDark); icon.color: "transparent"; tip: qsTr("New folder"); onClicked: { newName.text = ""; naming.wrong = ""; naming.open() } }
    }
    RowLayout {
        Layout.fillWidth: true
        Layout.fillHeight: true
        spacing: 6 * CScale.factor
        Rectangle {
            Layout.preferredWidth: dialog.placesWidth
            Layout.fillHeight: true
            radius: 2 * CScale.factor
            color: dialog.CStyle.colours.sidebarBackground
            border.width: places.activeFocus && dialog.CStyle.colours.isHighContrast ? 2 : 1
            border.color: places.activeFocus ? dialog.CStyle.colours.focusRing : dialog.CStyle.colours.listBorder
            ListView {
                id: places
                anchors.fill: parent
                anchors.margins: 1
                clip: true
                activeFocusOnTab: true
                boundsBehavior: Flickable.StopAtBounds
                highlightMoveDuration: 0
                Accessible.name: qsTr("Places")
                Accessible.role: Accessible.List
                Keys.onReturnPressed: if (currentItem) dialog.go(currentItem.modelData.path)
                Keys.onSpacePressed: if (currentItem) dialog.go(currentItem.modelData.path)
                T.ScrollBar.vertical: CScrollBar { id: placesBar }
                delegate: CListRow {
                    required property var modelData
                    width: ListView.view.width - (placesBar.visible ? placesBar.width : 0)
                    text: modelData.name
                    icon.source: CIcons.source(modelData.icon, highlighted ? true : dialog.CStyle.colours.isDark)
                    icon.color: "transparent"
                    isSelected: modelData.path === files.folder
                    highlighted: ListView.isCurrentItem && ListView.view.activeFocus
                    focusPolicy: Qt.NoFocus
                    onClicked: { ListView.view.currentIndex = index; dialog.go(modelData.path) }
                    required property int index
                }
            }
        }
        CTable {
            id: table
            Layout.fillWidth: true
            Layout.fillHeight: true
            model: files
            iconRole: "iconName"
            isMultiple: dialog.mode === CFileDialog.OpenSeveral
            sortedBy: files.sortedBy
            isDescending: files.isDescending
            textOf: row => files.nameAt(row)
            emptyText: files.isReading ? "" : files.isRefused ? qsTr("This folder can't be read.") : qsTr("Nothing to show here")
            Accessible.name: qsTr("Files")
            columns: dialog.choosesFolder ? [{title: qsTr("Name"), role: "name"}, {title: qsTr("Date modified"), role: "modified", width: 130}]
                                          : [{title: qsTr("Name"), role: "name"}, {title: qsTr("Size"), role: "size", width: 80, isRight: true},
                                             {title: qsTr("Type"), role: "kind", width: 110}, {title: qsTr("Date modified"), role: "modified", width: 130}]
            onSortAsked: role => {
                if (files.sortedBy === role)
                    files.isDescending = !files.isDescending
                else {
                    files.isDescending = false
                    files.sortedBy = role
                }
            }
            onChosen: {
                if (files.isFilling)
                    return
                const names = selected.filter(row => dialog.choosesFolder || !files.isFolderAt(row)).map(row => files.nameAt(row))
                if (names.length === 1)
                    nameField.text = names[0]
                else if (names.length > 1)
                    nameField.text = names.map(name => "\"" + name + "\"").join(" ")
                else if (!dialog.saves)
                    nameField.text = ""
            }
            onActivated: row => {
                if (files.isFolderAt(row))
                    dialog.go(files.pathAt(row))
                else
                    dialog.press(CStandardButton.Ok)
            }
            Keys.onPressed: event => {
                if (event.key === Qt.Key_Backspace) {
                    event.accepted = true
                    dialog.goUp()
                }
            }
        }
    }
    CExactColumn {
        id: extraArea
        visible: children.length > 0
        Layout.fillWidth: true
    }
    GridLayout {
        Layout.fillWidth: true
        columns: 2
        columnSpacing: 6 * CScale.factor
        rowSpacing: 6 * CScale.factor
        CText { text: dialog.choosesFolder ? qsTr("Folder:") : qsTr("File name:") }
        CTextField {
            id: nameField
            objectName: "fileName"
            Layout.fillWidth: true
            Accessible.name: dialog.choosesFolder ? qsTr("Folder") : qsTr("File name")
            onTextEdited: {
                dialog.problem = ""
                // A name typed after a folder was chosen is for the folder that is shown.
                if (dialog.saves)
                    table.selected = []
            }
        }
        CText { visible: !dialog.choosesFolder; text: qsTr("Files of type:") }
        CDropDown {
            visible: !dialog.choosesFolder
            Layout.fillWidth: true
            model: dialog.nameFilters
            currentIndex: dialog.filter
            Accessible.name: qsTr("Files of type")
            onActivated: index => dialog.filter = index
        }
        Item { visible: hidden.visible; implicitWidth: 1; implicitHeight: 1 }
        CTickBox {
            id: hidden
            text: qsTr("Show hidden files")
            checked: files.showsHidden
            onClicked: { dialog.showHidden(checked); checked = Qt.binding(() => files.showsHidden) }
        }
    }
    CText {
        visible: text !== ""
        text: dialog.problem
        color: dialog.CStyle.colours.textAlarm
        wrapMode: Text.Wrap
        Layout.fillWidth: true
    }
    CDialogBox {
        id: replacing
        property string path
        transientParent: dialog
        type: CDialogBox.Warning
        title: qsTr("Replace the file?")
        text: qsTr("There is already a file \"%1\". Its content is lost when you replace it.").arg(CFiles.nameOf(path))
        leftButtons: [qsTr("Replace")]
        buttons: [CStandardButton.Cancel]
        defaultButton: CStandardButton.Cancel
        onFinished: button => { if (button === leftButtons[0]) dialog.finishWith([path]) }
    }
    CDialogBox {
        id: naming
        property string wrong
        transientParent: dialog
        type: CDialogBox.Generic
        title: qsTr("New folder")
        text: qsTr("The name of the new folder:")
        buttons: [{button: CStandardButton.Ok, enabled: CFiles.isGoodName(newName.text)}, CStandardButton.Cancel]
        mayClose: function(button) {
            if (button !== CStandardButton.Ok)
                return true
            wrong = CFiles.makeFolder(files.folder, newName.text)
            return wrong === ""
        }
        onFinished: button => {
            if (button !== CStandardButton.Ok)
                return
            files.toChoose = newName.text.trim()
            files.readAgain()
        }
        CTextField { id: newName; Layout.fillWidth: true; Accessible.name: naming.text; onTextEdited: naming.wrong = "" }
        CText { visible: text !== ""; text: naming.wrong; color: naming.CStyle.colours.textAlarm; wrapMode: Text.Wrap; Layout.fillWidth: true }
    }
}
