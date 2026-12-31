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
// EditorWindow.qml 0.0.25

// --- Version history ----------------------------------------------------
// v0.0.25: The spacing standard
// v0.0.18: The windows of a program stand before About box, which is in the menu View too; a click in them finds their colours
// v0.0.15: A program can add its own windows, each with a button and an entry in the menu View
// v0.0.14: Follows the font scaling
// v0.0.3: Initial release

// The window of the editor. Its menus, the choice of Dark or Light and the ways to the sample windows are above the list of groups and
// the rows of the one that is open. Closing it closes the program.
CWindow {
    id: editor
    title: ThemeEditor.title
    placeKey: "editor-window"
    firstSize: Qt.size(870 * CScale.factor, 900 * CScale.factor)
    // The row at the top with text of 10 points: larger text makes no window larger, its buttons then stand in a row of their own.
    minimumWidth: 570 * CScale.factor
    minimumHeight: 360 * CScale.factor
    // Windows of the program that opens the editor, each {name: "...", window: ...}: a button between those of the sample windows and an entry
    // in the menu View bring it back, and a click in it finds its colours. From C++ a QVariantList of QVariantMaps.
    property var ownWindows: []
    onOwnWindowsChanged: takeOwnWindows()
    function takeOwnWindows() { ThemeEditor.takeWindows(Array.from(ownWindows, each => each.window)) }
    readonly property alias codeTip: codeTip
    property bool isClosingAll: false
    property string foundFolder: CFiles.kept("ui-theme-files/last-used-folder", "")

    Component.onCompleted: {
        EditorWork.window = editor
        takeOwnWindows()
        placeWindows()
        const problem = ThemeEditor.openLast()
        open()
        preferencesSample.openQuietly()
        mainSample.open()
        if (problem !== "") {
            lastProblem = problem
            Qt.callLater(askForMissingTheme)
        }
    }
    onClosing: close => {
        if (isClosingAll)
            return
        close.accepted = false
        settleAll(() => { isClosingAll = true; Qt.quit() })
    }

    // The first start: the editor at the left, the sample Preferences window at the right, the sample main window in front of both.
    function placeWindows() {
        const room = Qt.rect(screen.virtualX, screen.virtualY, screen.desktopAvailableWidth, screen.desktopAvailableHeight)
        firstPlace = Qt.point(room.x, room.y)
        preferencesSample.firstPlace = Qt.point(room.x + room.width - preferencesSample.firstSize.width * CScale.factor, room.y)
        mainSample.firstPlace = Qt.point(room.x + Math.max(firstSize.width, minimumWidth) + 39 * CScale.factor, room.y + 142 * CScale.factor)
    }
    function bringBack(window) {
        // A window of the program can be gone.
        if (!window)
            return
        if (window.visibility === Window.Minimized)
            CWindowTools.endMinimized(window)
        if (!window.visible)
            window.open ? window.open() : window.show()
        window.raise()
        window.requestActivate()
    }
    function found(row) { page.find(row) }

    // --- Questions ---
    // One box asks them all: ask({title, text, type, left, buttons, usual}, button => ...).
    function ask(question, then) {
        asking.title = question.title ?? "UI Theme Editor"
        asking.text = question.text
        asking.type = question.type ?? CDialogBox.Warning
        asking.leftButtons = question.left ?? []
        asking.buttons = question.buttons ?? [CStandardButton.Ok]
        asking.defaultButton = question.usual ?? CStandardButton.Ok
        asking.then = then ?? null
        asking.open()
    }
    function tell(title, text, then) { ask({title: title, text: text}, then) }
    CDialogBox {
        id: asking
        property var then: null
        transientParent: editor
        onFinished: button => {
            const next = then
            then = null
            if (next)
                Qt.callLater(() => next(button))
        }
    }
    function confirm(situation, question, then) {
        ask({title: "Confirmation", text: situation + "\n" + question, type: CDialogBox.Confirmation, buttons: [CStandardButton.Ok, CStandardButton.Cancel]},
            button => then(button === CStandardButton.Ok))
    }
    // OK saves the changes first, Discard leaves them, Cancel keeps them; "then" when it may go on, else "otherwise".
    function askToSave(question, then, otherwise) {
        ask({text: question, type: CDialogBox.Confirmation, left: [CStandardButton.Discard], buttons: [CStandardButton.Ok, CStandardButton.Cancel]}, button => {
            if (button === CStandardButton.Discard)
                then()
            else if (button === CStandardButton.Ok)
                save(isSaved => isSaved ? then() : otherwise ? otherwise() : undefined)
            else if (otherwise)
                otherwise()
        })
    }
    function settle(isDark, then, otherwise) {
        if (!ThemeEditor.isUnsaved(isDark)) {
            then()
            return
        }
        // The theme the question is about is the one shown.
        ThemeEditor.isDark = isDark
        askToSave("Save the changes to the UI theme?", then, otherwise)
    }
    function settleAll(then, otherwise) { settle(true, () => settle(false, then, otherwise), otherwise) }
    // Before another theme takes the place of this one, or, with "both", of both.
    function settleBeforeLoading(isDark, both, then, otherwise) {
        const shown = ThemeEditor.isDark
        const back = () => { ThemeEditor.isDark = shown; if (otherwise) otherwise() }
        both ? settleAll(then, back) : settle(isDark, then, back)
    }

    // --- The theme of a side that has none yet ---
    property string lastProblem
    // A question about the other side shows that side: the theme goes to the side it was asked for.
    function loadLibraryTheme() {
        const isDark = ThemeEditor.isDark
        settleBeforeLoading(isDark, ThemeEditor.editsApplication, () => {
            ThemeEditor.isDark = isDark
            ThemeEditor.openBuiltIn()
        })
    }
    function useSide(isDark) {
        ThemeEditor.isDark = isDark
        if (ThemeEditor.isSettled(isDark))
            return
        lastProblem = ThemeEditor.openLast()
        if (lastProblem !== "")
            Qt.callLater(askForMissingTheme)
    }
    function askForMissingTheme() {
        const isDark = ThemeEditor.isDark
        if (ThemeEditor.isSettled(isDark))
            return
        // From here on Cancel leaves it with the built-in theme.
        ThemeEditor.setSettled(isDark, true)
        // A file that is no UI theme says so, and the Open window comes back.
        const again = () => openTheme(end => {
            if (end === "failed")
                again()
            else if (ThemeEditor.isDark !== isDark)
                ThemeEditor.setSettled(isDark, false)
        })
        if (lastProblem !== "none" && lastProblem !== "")
            tell("Open a UI theme", lastProblem, again)
        else
            again()
    }

    // --- Files ---
    readonly property list<string> spaces: ["HSV", "RGB"]
    function lastFolder() { return foundFolder !== "" && CFiles.isFolder(foundFolder) ? foundFolder : CFiles.home() }
    function keepFolder(folder) { foundFolder = folder; CFiles.keep("ui-theme-files/last-used-folder", folder) }
    // then("opened", "cancelled" or "failed")
    function openTheme(then) {
        opening.space = ThemeEditor.colourSpace
        opening.then = then ?? null
        opening.folder = lastFolder()
        opening.ask()
    }
    function openFile(path, space, then) {
        const answer = end => { if (then) then(end) }
        const failed = problem => tell("Open a UI theme", problem, () => answer("failed"))
        // A file that is no UI theme is refused before any question about its tables.
        const about = ThemeEditor.about(path)
        if (!about.isTheme) {
            failed(about.problem)
            return
        }
        const back = () => { opening.space = space; opening.folder = lastFolder(); opening.then = then ?? null; opening.ask() }
        const load = table => settleBeforeLoading(about.isDark, ThemeEditor.editsApplication, () => {
            const problem = ThemeEditor.open(path, table)
            problem === "" ? answer("opened") : failed(problem)
        }, () => answer("cancelled"))
        if (space === 0 && !about.hasHsvTable)
            confirm("This UI theme file does not have an HSV color table.", "Do you want to import the RGB table instead?", isYes => isYes ? load(1) : back())
        else if (about.savedIn >= 0 && about.savedIn !== space)
            confirm("This theme was created using the %1 color space.".arg(spaces[about.savedIn]),
                    "Are you sure you want to import it using the %1 color space?".arg(spaces[space]), isYes => isYes ? load(space) : back())
        else
            load(space)
    }
    CFileDialog {
        id: opening
        property int space: 0
        property var then: null
        transientParent: editor
        placeKey: "open-theme-window"
        title: "Open a UI theme"
        nameFilters: ["UI theme files (*.json *.xml *.ini)", "All files (*)"]
        extra: CExactRow {
            gap: 18 * CScale.factor
            SpaceChoice { space: opening.space; onChosen: space => opening.space = space }
            CText {
                readonly property int savedIn: opening.highlighted === "" ? -1 : ThemeEditor.savedIn(opening.highlighted)
                text: savedIn < 0 ? "" : "This file was saved as %1".arg(editor.spaces[savedIn])
            }
        }
        onChosen: paths => {
            const next = then
            then = null
            editor.keepFolder(shownFolder)
            Qt.callLater(() => editor.openFile(paths[0], space, next))
        }
        onRejected: { const next = then; then = null; if (next) next("cancelled") }
    }

    // then(whether it was saved)
    function save(then) {
        const file = ThemeEditor.file
        if (ThemeEditor.editsApplication)
            written(ThemeEditor.saveApplication(ThemeEditor.isDark), then)
        // An .ini or .xml is never written over, so it has no file to save to yet.
        else if (file !== "" && ThemeEditor.jsonPath(file) === file)
            written(ThemeEditor.save(file, ThemeEditor.colourSpace), then)
        else
            saveAs(then)
    }
    function written(problem, then) {
        if (problem !== "")
            tell("Save the UI theme", problem, () => { if (then) then(false) })
        else if (then)
            then(true)
    }
    // Both files of an application, each when it has changes.
    function saveBoth() {
        for (const isDark of [true, false]) {
            const problem = ThemeEditor.isUnsaved(isDark) ? ThemeEditor.saveApplication(isDark) : ""
            if (problem !== "") {
                tell("Save the UI theme", problem)
                return
            }
        }
    }
    function saveAs(then) {
        const file = ThemeEditor.file
        saving.space = ThemeEditor.colourSpace
        saving.fileName = file !== "" ? ThemeEditor.fileName(ThemeEditor.jsonPath(file)) : ""
        saving.folder = file !== "" && CFiles.isFolder(CFiles.above(file)) ? CFiles.above(file) : lastFolder()
        saving.then = then ?? null
        saving.ask()
    }
    function saveIn(typed, space, then) {
        // The file that is really written; back in the window after Cancel, it has that name.
        const path = ThemeEditor.jsonPath(typed)
        const name = ThemeEditor.fileName(path)
        keepFolder(CFiles.above(path))
        const back = () => { saving.fileName = name; saving.folder = CFiles.above(path); saving.space = space; saving.then = then; saving.ask() }
        const write = () => written(ThemeEditor.save(path, space), then)
        const replace = () => {
            if (!ThemeEditor.exists(path)) {
                write()
                return
            }
            ask({title: "Save the UI theme", text: "%1 already exists. Do you want to replace it?".arg(name), type: CDialogBox.Confirmation,
                 buttons: [CStandardButton.Ok, CStandardButton.Cancel], usual: CStandardButton.Cancel}, button => button === CStandardButton.Ok ? write() : back())
        }
        if (space !== ThemeEditor.colourSpace)
            confirm("You are working in the %1 color space.".arg(spaces[ThemeEditor.colourSpace]),
                    "Are you sure you want to save this theme using the %1 color space?".arg(spaces[space]), isYes => isYes ? replace() : back())
        else
            replace()
    }
    CFileDialog {
        id: saving
        property int space: 0
        property var then: null
        transientParent: editor
        placeKey: "save-theme-window"
        mode: CFileDialog.Save
        title: "Save the UI theme"
        nameFilters: ["UI theme files (*.json)", "All files (*)"]
        // The editor asks about the file it really writes, which can have another ending than the name that was typed.
        overwriteQuestion: (path, answer) => answer("replace")
        extra: SpaceChoice { space: saving.space; onChosen: space => saving.space = space }
        onChosen: paths => { const next = then; then = null; Qt.callLater(() => editor.saveIn(paths[0], space, next)) }
        onRejected: { const next = then; then = null; if (next) next(false) }
    }

    // --- The theme of an application ---
    CFileDialog {
        id: applicationFolder
        transientParent: editor
        placeKey: "application-folder-window"
        mode: CFileDialog.Folder
        title: "Load application theme"
        onChosen: paths => Qt.callLater(() => editor.loadApplication(paths[0]))
    }
    function askLoadApplication() {
        const last = CFiles.kept("ui-theme-files/last-applications-folder", "")
        applicationFolder.folder = last !== "" && CFiles.isFolder(last) ? last : CFiles.home()
        applicationFolder.ask()
    }
    function loadApplication(folder) {
        const problem = ThemeEditor.applicationProblem(folder)
        if (problem !== "") {
            tell("Load application theme", problem)
            return
        }
        // Next time the window starts beside this application.
        CFiles.keep("ui-theme-files/last-applications-folder", CFiles.above(folder))
        settleBeforeLoading(ThemeEditor.isDark, true, () => ThemeEditor.openApplication(folder))
    }

    // --- The colour picker ---
    function choose(key) {
        picker.key = key
        picker.before = ThemeEditor.hsv(key)
        picker.title = ThemeEditor.nameOf(key)
        picker.askForHsv(picker.before)
    }
    CColourPicker {
        id: picker
        property string key
        property var before: null
        transientParent: editor
        worksWithHsv: ThemeEditor.colourSpace === 0
        // Every colour it shows, at once in the editor and the sample windows.
        onPicked: if (visible) ThemeEditor.tryColour(key, pickedHsv)
        onFinished: button => {
            ThemeEditor.tryColour(key, button === CStandardButton.Ok ? pickedHsv : before)
            ThemeEditor.keep()
        }
    }

    EditorPreferences { id: preferences; transientParent: editor; importExport: exchange; general.mayReset: go => editor.settleAll(() => { editor.isClosingAll = true; go() }) }
    CImportExport { id: exchange; preferences: preferences }
    CAboutBox { id: about; transientParent: editor }
    // Windows of their own: they stay when the editor asks before it closes, and don't stand in front of it.
    SampleMainWindow { id: mainSample; transientParent: null; aboutBox: aboutSample }
    SamplePreferencesWindow { id: preferencesSample; transientParent: null }
    SampleAbout { id: aboutSample; transientParent: null }

    // --- The window itself ---
    component Entry: CMenuItem {
        id: entry
        property string keys
        property list<string> otherKeys: []
        signal chosen()
        action: T.Action { text: entry.words; shortcut: entry.keys; enabled: entry.canChoose; onTriggered: entry.chosen() }
        property string words
        property bool canChoose: true
    }
    CMenuBar {
        id: menuBar
        width: parent.width
        CMenu {
            title: "&File"
            Entry { words: "&Open..."; keys: "Ctrl+O"; onChosen: editor.openTheme() }
            Entry { words: "&Load library theme"; onChosen: editor.loadLibraryTheme() }
            Entry { words: "Load a&pplication theme..."; onChosen: editor.askLoadApplication() }
            Entry { words: "&Save"; keys: "Ctrl+S"; onChosen: ThemeEditor.editsApplication ? editor.saveBoth() : editor.save() }
            Entry { words: "Save &as..."; keys: "Ctrl+Shift+S"; canChoose: !ThemeEditor.editsApplication; onChosen: editor.saveAs() }
            CMenuSeparator {}
            Entry { words: "&Factory reset"; onChosen: preferences.general.askFactoryReset() }
            CMenuSeparator {}
            Entry { words: "&Quit"; keys: "Ctrl+Q"; onChosen: editor.close() }
        }
        CMenu {
            title: "&Edit"
            Entry { words: "&Undo"; keys: "Ctrl+Z"; canChoose: ThemeEditor.canUndo; onChosen: ThemeEditor.undo() }
            Entry { words: "&Redo"; keys: "Ctrl+Y"; canChoose: ThemeEditor.canRedo; onChosen: ThemeEditor.redo() }
            CMenuSeparator {}
            Entry { words: "&Tick all"; keys: "Ctrl+A"; canChoose: ThemeEditor.canTick; onChosen: ThemeEditor.tickAll(true) }
            Entry { words: "U&ntick all"; keys: "Ctrl+Shift+A"; canChoose: ThemeEditor.canTick; onChosen: ThemeEditor.tickAll(false) }
            CMenuSeparator {}
            Entry {
                words: "Reset &defaults"
                canChoose: ThemeEditor.canReset
                onChosen: editor.askToSave("Save the changes to the UI theme before it goes back to its defaults?", () => ThemeEditor.resetToDefaults())
            }
            CMenuSeparator {}
            Entry { words: "&Preferences"; onChosen: preferences.open() }
        }
        CMenu {
            id: viewMenu
            title: "&View"
            Entry { words: "&Main window"; onChosen: editor.bringBack(mainSample) }
            Entry { words: "&Preferences window"; onChosen: editor.bringBack(preferencesSample) }
            Instantiator {
                model: editor.ownWindows
                delegate: Entry {
                    required property var modelData
                    // Null once the program deletes the window; in the list itself it would stay.
                    property QtObject target: modelData.window
                    words: CMnemonics.escaped(modelData.name)
                    onChosen: editor.bringBack(target)
                }
                onObjectAdded: (index, entry) => viewMenu.insertItem(2 + index, entry)
                onObjectRemoved: (index, entry) => viewMenu.removeItem(entry)
            }
            Entry { words: "&About box"; onChosen: editor.bringBack(aboutSample) }
        }
        CMenu {
            title: "&Help"
            Entry { words: "&About..."; keys: "F1"; onChosen: about.open() }
        }
    }
    Shortcut { sequence: "Ctrl+Shift+Z"; enabled: ThemeEditor.canRedo; onActivated: ThemeEditor.redo() }
    CogwheelButton {
        anchors.right: parent.right
        y: (menuBar.height - height) / 2
        z: 1
        onClicked: preferences.open()
    }
    ColumnLayout {
        anchors.top: menuBar.bottom
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.margins: 12 * CScale.factor
        spacing: 6 * CScale.factor
        RowLayout {
            id: top
            readonly property bool isTooWide: (CScale.textGrowth > 1 || editor.ownWindows.length > 0) && themeChoice.Layout.minimumWidth + windowButtons.inOneRow + 30 * CScale.factor > editor.width
            spacing: 6 * CScale.factor
            RowLayout {
                id: themeChoice
                spacing: 6 * CScale.factor
                Layout.minimumWidth: groups.Layout.preferredWidth
                CText { text: "Theme:" }
                CRadioButton {
                    text: "&Dark"
                    checked: ThemeEditor.isDark
                    onClicked: { editor.useSide(true); checked = Qt.binding(() => ThemeEditor.isDark) }
                }
                CRadioButton {
                    text: "&Light"
                    Layout.leftMargin: 12 * CScale.factor
                    checked: !ThemeEditor.isDark
                    onClicked: { editor.useSide(false); checked = Qt.binding(() => !ThemeEditor.isDark) }
                }
                Item { Layout.fillWidth: true }
            }
            GridLayout {
                id: windowButtons
                columnSpacing: 6 * CScale.factor
                rowSpacing: 6 * CScale.factor
                // One row; with many windows as many rows as they need.
                readonly property var widths: Array.from(children).filter(each => each instanceof CButton).map(each => each.implicitWidth)
                readonly property real inOneRow: widths.reduce((sum, each) => sum + each + columnSpacing, -columnSpacing)
                readonly property real room: editor.width - 24 * CScale.factor
                columns: inOneRow <= room ? Math.max(1, widths.length) : Math.max(1, Math.floor((room + columnSpacing) / (Math.max(...widths) + columnSpacing)))
                CButton { text: "Main window"; onClicked: editor.bringBack(mainSample) }
                CButton { text: "Preferences window"; onClicked: editor.bringBack(preferencesSample) }
                Repeater {
                    model: editor.ownWindows
                    CButton {
                        required property var modelData
                        property QtObject target: modelData.window
                        text: CMnemonics.escaped(modelData.name)
                        onClicked: editor.bringBack(target)
                    }
                }
                CButton { text: "About box"; onClicked: editor.bringBack(aboutSample) }
            }
            Item { id: restOfRow; Layout.fillWidth: true }
            // The rest of the row always comes last.
            onIsTooWideChanged: {
                windowButtons.parent = isTooWide ? secondRow : top
                restOfRow.parent = null
                restOfRow.parent = top
            }
        }
        RowLayout {
            id: secondRow
            visible: top.isTooWide
        }
        RowLayout {
            spacing: 6 * CScale.factor
            Layout.fillWidth: true
            Layout.fillHeight: true
            T.Control {
                id: groups
                readonly property var names: ThemeEditor.groups
                Layout.preferredWidth: {
                    let most = 0
                    for (const each of names)
                        most = Math.max(most, CWindowTools.widthOf(each.name, Qt.font({family: CScale.font.family, pixelSize: CScale.font.pixelSize, bold: true})))
                    return Math.max(190, Math.ceil(most) + 32) * CScale.factor
                }
                Layout.fillHeight: true
                focusPolicy: Qt.StrongFocus
                padding: 1
                Accessible.role: Accessible.List
                Accessible.name: "Groups"
                background: Rectangle {
                    color: editor.CStyle.colours.listRowBackground
                    border.width: groups.activeFocus && editor.CStyle.colours.isHighContrast ? 2 : 1
                    border.color: groups.activeFocus ? editor.CStyle.colours.focusRing : editor.CStyle.colours.listBorder
                }
                Keys.onUpPressed: ThemeEditor.group = Math.max(0, ThemeEditor.group - 1)
                Keys.onDownPressed: ThemeEditor.group = Math.min(names.length - 1, ThemeEditor.group + 1)
                contentItem: ListView {
                    id: list
                    clip: true
                    boundsBehavior: Flickable.StopAtBounds
                    keyNavigationEnabled: false
                    model: groups.names
                    currentIndex: ThemeEditor.group
                    highlightMoveDuration: 0
                    T.ScrollBar.vertical: CScrollBar { id: listBar }
                    delegate: CListRow {
                        required property var modelData
                        required property int index
                        width: list.width - (listBar.visible ? listBar.width : 0)
                        text: modelData.name
                        font.bold: modelData.isBold
                        isSelected: index === ThemeEditor.group
                        highlighted: isSelected && groups.activeFocus
                        focusPolicy: Qt.NoFocus
                        onClicked: { groups.forceActiveFocus(Qt.MouseFocusReason); ThemeEditor.group = index }
                    }
                }
            }
            Rectangle {
                Layout.fillWidth: true
                Layout.fillHeight: true
                color: "transparent"
                border.color: editor.CStyle.colours.groupBorder
                ThemePage {
                    id: page
                    anchors { fill: parent; margins: 1; rightMargin: 1 + standingRoom; bottomMargin: 1 + lyingRoom }
                }
            }
        }
        CText {
            Layout.fillWidth: true
            wrapMode: Text.Wrap
            opacity: ThemeEditor.canChange ? 1 : 0
            text: ThemeEditor.editsApplication ? "Click a color to choose it." : "Click a color to choose it. Every change shows at once in the sample windows."
        }
    }
    CodeNameTip { id: codeTip }

    // For the pictures: shows a window, a group or a question by its name, and gives its window.
    function forPicture(name) {
        const windows = {main: mainSample, preferences: preferencesSample, about: aboutSample}
        const own = {settings: preferences, picker: picker, open: opening}
        if (asking.visible)
            asking.finish(null)
        if (opening.visible)
            opening.finish(null)
        const [which, part] = name.split(":")
        if (windows[which]) {
            if (!windows[which].visible)
                windows[which].open()
            if (part && which === "preferences")
                windows[which].currentSection = Number(part)
            return windows[which]
        }
        if (which === "message")
            return mainSample.showMessage(Number(part))
        if (which === "group")
            ThemeEditor.group = Number(part)
        if (which === "picker")
            choose("base/accent")
        else if (which === "open")
            openTheme()
        else if (own[which])
            own[which].open()
        return own[which] ?? editor
    }
}
