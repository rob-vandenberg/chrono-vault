// SPDX-License-Identifier: AGPL-3.0-only
//
// Chrono Vault, a password manager.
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
// Main.qml 2.1.158

// --- Version history ----------------------------------------------------
// v2.1.158: A smallest size that grows with the UI scaling (D-094)
// v2.1.157: The spacing standard: every gap 6, 12, 18 or 24 (D-093)
// v2.0.156: Its texts and sizes follow the font scaling
// v2.0.154: An edit in the tray survives a logout on Wayland (D-092)
// v2.0.151: The library's window, About box and update steps
// v1.2.148: Delete Permanently… on any item, with a key of its own (D-089)
// v1.1.138: Quit syncs first; a vault gone from the server while open asks at once (the owner, D-085, D-086)
// v1.1.136: A vault not found asks: Forget, Find vault…, Retry, Cancel (the owner, D-086)
// v0.8.128: The password dialog's action: webdav (D-073)
// v0.8.120: The questions in the one width (D-082)
// v0.8.119: The title is Chrono Vault and its version only (D-017); the top bar's two spaces alike (D-074); a copy or the website opened is a use (D-081)
// v0.8.115: Sync Now for any storage; the Google sign-in renewed (D-080)
// v0.7.113: The lock button shows the solid padlock; lock and gear pictures 24 by 24
// v0.7.111: Question dialogs fit their text (D-079)
// v0.7.110: The vault shown stays, unchangeable, until the other one is open (D-078)
// v0.7.108: Open a vault: a known vault opened as in Settings > Vaults (D-077)
// v0.6.106: Close and Lock per vault; the primary first; back to the vault after a lock (D-075)
// v0.6.103: One standard dialog for a master password, a PIN or a finger (D-073)
// v0.6.102: An outdated kept password is said in Settings; the gear is "Options" (D-071)
// v0.6.101: A menu fits its entries and closes with its window (D-072)
// v0.6.100: Padlocks and Open in Settings > Vaults; round picture buttons (D-071)
// v0.6.97: A long text breaks in a window of normal width (D-061)
// v0.6.95: UI scaling to 200%, Options in Tools, Lock vault in File, first sizes and headings (the owner)
// v0.6.94: The main window keeps its size, the others scale along (D-070)
// v0.6.93: A start on a locked vault has the keyboard in its field (D-068)
// v0.6.92: Exact sizes (D-069)
// v0.6.90: The menus' colour from the style (D-067)
// v0.6.88: Settings > Categories and Settings > Tags (D-066)
// v0.6.86: View > Audit; an item left out of the audit (D-065)
// v0.5.83: The Item menu holds every action on the selected items (D-063)
// v0.5.82: Delete, several items, the keyboard never nowhere; new and opened vaults from Settings (D-062)
// v0.5.78: The menus' own colour; texts in dialogs wrap with the window (D-061)
// v0.5.77: After an import, the Sync conflicts dialog when items differ (D-060)
// v0.5.76: Tools > Sync Conflicts… and the Sync conflicts dialog (D-060)
// v0.3.60: Tools > Sync Now; the questions of a WebDAV sync: a certificate to trust, the server's password (D-057)
// v0.2.50: While typing, only keys a text field uses stand aside; every other key is a command (the owner)
// v0.2.46: The shortcuts only while the main window has the keyboard (P33); 5 pixels more above and below the top bar
// v0.1.44: Every shortcut stands aside while the settings wait for a new key (D-053)
// v0.1.42: Esc through the window's own keys, not a shortcut; the keyboard back to the content after a menu, as Chrono Viewer (D-052)
// v0.0.39: Esc in the main window only while it has the keys, so Esc closes the About box (D-049)
// v0.0.38: Esc closes the main window when "Use the Esc key to exit the program" is ticked (D-048)
// v0.0.35: The keys of every action set by the person; Ctrl+B the sidebar (D-045)
// v0.0.25: Autolock when the main window is closed; Settings > Security opens Change the Master Password (D-040)
// v0.0.24: The menus after the reference program's, with their shortcuts (D-039)
// v0.0.22: File > Export… (D-037)
// v0.0.19: File > Import… (D-035)
// v0.0.17: Item > Move to Trash in place of Delete item (D-033)
// v0.0.16: New Item shows a ring when it has the keyboard focus (P12)
// v0.0.15: New vault and Open vault also with a vault unlocked; Change master password or keyfile (D-030, D-031)
// v0.0.14: New Item lists every category with its templates (D-027)
// v0.0.10: The program's colours from the start (D-023); New Item a flat fill in the program's blue
// v0.0.9: The update's windows as in Chrono Mail in place of the line at the bottom (D-024); one bar with the
//         menus and the buttons (D-025)
// v0.0.8: The About window can be found by its name (tests)
// v0.0.7: The program's font, so the UI scaling reaches every control (D-023)
// v0.0.5: F1 opens About; the Update window; a Quit for an update waits for the editor or a save and goes on
// v0.0.4: The version in the title; hiding to the tray, Quit and Ctrl+Q
// v0.0.3: The start, unlock and vault pages, the tool bar, the message line with Try saving again
// v0.0.1: Initial release

CWindow {
    id: mainWindow
    // Its size stays when the UI scaling changes: only its contents scale (D-070).
    placeKey: "windows/main"
    onVisibleChanged: if (visible) VaultController.dropEditAside()
    closesOthersFirst: false // onClosing below settles it
    property real scaleAtStart: 1
    firstSize: Qt.size(960 * scaleAtStart, 640 * scaleAtStart)
    Component.onCompleted: scaleAtStart = CScale.factor
    // Never smaller than its three parts need at this UI scaling, nor larger than its screen has room for (D-094).
    readonly property size screenRoom: { screen; visibility; active; return CWindowTools.roomFor(mainWindow) }
    minimumWidth: Math.min(vaultPage.leastWidth, screenRoom.width)
    minimumHeight: Math.min(Math.ceil(400 * CScale.factor), screenRoom.height)
    onMinimumWidthChanged: Qt.callLater(growWhole)
    onMinimumHeightChanged: Qt.callLater(growWhole)
    // No longer maximized. The system can give the old place back a moment later than it says so.
    onVisibilityChanged: if (mainWindow.visibility === Window.Windowed) restored.restart()
    Timer {
        id: restored
        interval: 200
        onTriggered: mainWindow.minimumWidth !== mainWindow.fitsFor ? mainWindow.growWhole() : mainWindow.grow()
    }
    // The smallest width it was last brought to: only another one moves the window.
    property int fitsFor: 0
    function grow() {
        if (visibility !== Window.Windowed)
            return
        if (width < minimumWidth)
            width = minimumWidth
        if (height < minimumHeight)
            height = minimumHeight
    }
    // What it grows by stays on the screen.
    function growWhole() {
        if (visibility !== Window.Windowed)
            return
        grow()
        fitsFor = minimumWidth
        const area = CWindowTools.areaOf(mainWindow)
        if (width === minimumWidth && x + width > area.x + area.width)
            x = Math.max(area.x, area.x + area.width - width)
        if (height === minimumHeight && y + height > area.y + area.height)
            y = Math.max(area.y, area.y + area.height - height)
    }
    // A Quit that was held up and then given up: no restart follows it.
    signal quitAbandoned()
    onQuitAbandoned: {
        settingsGone = false
        CProgram.stay()
    }

    // Shown by the program as it starts: normally, minimized, or not at all
    // when "Start Chrono Vault minimized" keeps it in the tray (D-019).
    visible: false
    // The program and its version, nothing else, also with a vault open (the owner, D-017).
    title: qsTr("Chrono Vault %1").arg(VaultController.version)

    readonly property bool busy: VaultController.state === VaultController.Busy

    readonly property bool unlocked: VaultController.state === VaultController.Unlocked
    // Open and not being left for another vault: only then can it be changed (D-078).
    readonly property bool free: unlocked && !VaultController.switching
    // Also with no vault open, while others open without a password (D-075).
    readonly property bool lockable: unlocked || (VaultController.keyStoreOpen && VaultController.state !== VaultController.Busy)

    // A text field has the keyboard: the menus' shortcuts stand aside, so
    // Backspace deletes a letter, never the item (D-039).
    readonly property bool typing: activeFocusItem !== null && activeFocusItem.cursorPosition !== undefined
    // The main window itself has the keyboard: not the settings window or
    // another window of ours in front of it (P33). Only then do its shortcuts
    // answer, Quit excepted.
    readonly property bool holdsKeyboard: active && activeFocusItem !== null
    // A key a text field uses itself (D-039): typing, moving and deleting,
    // and its own Ctrl combinations. Only those stand aside while a text
    // field has the keyboard; every other key is a command (the owner).
    function editsText(sequence) {
        const key = sequence.split(", ")[0] // of two in a row the first
        const plus = key.endsWith("++")
        const parts = plus ? key.slice(0, -2).split("+").concat(["+"]) : key.split("+")
        const name = parts[parts.length - 1]
        const modifiers = parts.slice(0, -1)
        if (modifiers.indexOf("Alt") >= 0 || modifiers.indexOf("Meta") >= 0)
            return false
        const moving = ["Backspace", "Del", "Left", "Right", "Up", "Down", "Home", "End"]
        if (modifiers.indexOf("Ctrl") < 0)
            return name.length === 1 || moving.indexOf(name) >= 0
                   || ["Space", "Return", "Enter", "Tab", "Backtab", "PgUp", "PgDown", "Ins"].indexOf(name) >= 0
        if (moving.indexOf(name) >= 0)
            return true
        if (modifiers.indexOf("Shift") >= 0)
            return name === "Z"
        return ["A", "C", "V", "X", "Z", "Y", "Ins"].indexOf(name) >= 0
    }
    // The keys of every action, as the person set them (D-045): the menus
    // show the first; each action answers to all of them.
    function firstKey(actionId) {
        CShortcuts.revision
        return CShortcuts.shown(actionId)
    }
    // The sidebar's collapse and expand, an action of its own with a key.
    T.Action {
        id: action_sidebar
        property string actionId: "sidebar"
        text: qsTr("Collapse or expand the sidebar")
        enabled: mainWindow.free
        onTriggered: vaultPage.setCollapsed(!vaultPage.collapsed)
    }
    readonly property var keyedActions: [
        action_newVault, action_openVault, action_lock, action_changeMasterPassword, action_import, action_export,
        action_quit, action_showItemCounts, action_hideSidebar, action_sidebar,
        action_hideSensitive, action_showCategories, action_showTags, action_showAudit, action_showOthers, action_archive,
        action_moveToTrash, action_deletePermanently, action_copyUsername, action_copyEmail, action_copyPassword, action_showPasswords,
        action_copyUrl, action_copyOtp, action_launchUrl, action_syncNow, action_clearClipboard,
        action_generatePassword, action_preferences, action_checkUpdates, action_supportWebsite, action_shortcuts, action_about
    ]
    // One shortcut per action, from its keys as they are now. Keys a text
    // field uses stand aside while one is typed in; Quit answers in every
    // window.
    Instantiator {
        model: mainWindow.keyedActions
        delegate: Shortcut {
            required property var modelData
            readonly property bool quit: modelData.actionId === "quit"
            // Also with a dialog in front; not while the window of the shortcuts can be asking for a key.
            readonly property bool worksBehind: quit && !shortcutsWindow.visible
            sequences: {
                CShortcuts.revision
                if (!quit && !mainWindow.holdsKeyboard)
                    return []
                const keys = CShortcuts.keys(modelData.actionId)
                return mainWindow.typing && !quit
                       ? keys.filter(function(key) { return !mainWindow.editsText(key) }) : keys
            }
            context: quit ? Qt.ApplicationShortcut : Qt.WindowShortcut
            onActivated: {
                const action = modelData.enabled || !modelData.inTheTrash ? modelData : modelData.inTheTrash
                if (action.enabled)
                    action.trigger()
            }
        }
    }

    // Keeping the keyboard in the window's content, as Chrono Viewer does
    // (D-052): when a menu closes, or nothing has the focus, the menu bar
    // would otherwise keep it, and a menu bar keeps Esc for itself.
    function focusContent() {
        if (VaultController.state === VaultController.Unlocked) {
            const list = vaultPage.listItem()
            if (list)
                list.forceActiveFocus()
            else
                pages.forceActiveFocus()
        } else if (unlockPage.visible) {
            unlockPage.focusPassword()
        } else {
            pages.forceActiveFocus()
        }
    }
    function inMenuBar(item) {
        for (let it = item; it; it = it.parent) {
            if (it === topMenuBar)
                return true
        }
        return false
    }
    function aMenuIsOpen() {
        for (let index = 0; index < topMenuBar.count; ++index) {
            const menu = topMenuBar.menuAt(index)
            if (menu && menu.visible)
                return true
        }
        return false
    }
    onActiveFocusItemChanged: keepFocus()
    // Back from another window: never with the keyboard nowhere (D-062).
    onActiveChanged: keepFocus()
    // At a start the pages as a whole have it, and a locked vault's field not.
    function keyboardNowhere() {
        return activeFocusItem === null || activeFocusItem === contentItem || inMenuBar(activeFocusItem)
               || (activeFocusItem === pages && unlockPage.visible)
    }
    function keepFocus() {
        if (!active || aMenuIsOpen())
            return
        if (keyboardNowhere())
            Qt.callLater(function() {
                if (mainWindow.active && !mainWindow.aMenuIsOpen() && mainWindow.keyboardNowhere())
                    mainWindow.focusContent()
            })
    }

    readonly property string supportWebsite: "https://github.com/rob-vandenberg/chrono-vault"

    // The item the Item menu acts on: the one shown, while the editor is not
    // open (D-039).
    readonly property bool itemFree: free && vaultPage.chosenItemId !== "" && !vaultPage.editing
    readonly property bool itemsFree: free && vaultPage.selectedIds.length > 0 && !vaultPage.editing
    readonly property var chosenItem: itemFree && VaultController.revision >= 0
                                      ? VaultController.item(vaultPage.chosenItemId) : ({})
    readonly property bool hasSensitive: (chosenItem.fields || []).some(function(field) {
        return !field.deleted && field.kind !== "hidden" && field.sensitive && field.value !== ""
    })
    // The value of the chosen item's first field of a kind: "username",
    // "email", "password", "url" or "totp"; empty when it has none.
    function fieldValue(kind) {
        const fields = (chosenItem.fields || []).filter(function(field) {
            return !field.deleted && field.kind !== "hidden" && field.kind !== "section" && field.value !== ""
        })
        const matches = {
            username: function(field) { return field.kind === "username" || field.role === "username" },
            email: function(field) { return field.kind === "email" },
            password: function(field) { return field.kind === "password" || field.role === "password" },
            url: function(field) { return field.kind === "url" },
            totp: function(field) { return field.kind === "totp" }
        }
        let found = fields.find(matches[kind])
        // A password of an imported item is a sensitive text field.
        if (!found && kind === "password")
            found = fields.find(function(field) { return field.kind === "text" && field.sensitive })
        return found ? found.value : ""
    }
    // An address without its scheme opens as https; "nas.local:5000" is a
    // host and a port, not a scheme.
    function addressToOpen(given) {
        const address = given.trim()
        return /^[a-z][a-z0-9+.-]*:\/\//i.test(address) || /^(mailto|tel):/i.test(address)
               ? address : "https://" + address
    }
    // A field of the chosen item copied: a use of it (D-081).
    function copyOfItem(text) {
        VaultController.copyToClipboard(text)
        VaultController.usedItem(vaultPage.chosenItemId)
    }
    function launch(address) {
        Qt.openUrlExternally(addressToOpen(address))
    }
    function changeMasterPassword() {
        vaultPage.whenEditorFree(function() { masterPasswordWindow.ask() })
    }

    // The categories the left column shows, each with its templates; one
    // without a template is left out (D-027).
    readonly property var newItemGroups: {
        if (VaultController.revision < 0)
            return []
        const templates = VaultController.templates()
        return VaultController.categories()
            .filter(function(category) { return !category.hidden })
            .map(function(category) {
                return { id: category.id, name: category.name,
                         templates: templates.filter(function(one) { return one.categoryId === category.id }) }
            })
            .filter(function(group) { return group.templates.length > 0 })
    }

    // A menu of the bar: the style's own entries, with the shortcut at the
    // right (D-039).
    component MainMenu: CMenu {
        delegate: CMenuItem {}
    }

    // One bar at the top (D-025): the menus on the left, the buttons on the
    // right. What needs an unlocked vault is greyed until then.
    // A new or another vault: with a vault unlocked, an edit not saved yet is
    // asked about first (D-030).
    // In front of this window, or of another one that asked (Settings).
    function newVault() { newVaultOver(null) }
    function newVaultOver(over) {
        if (unlocked)
            vaultPage.whenEditorFree(function() { welcomePage.newVault(over) })
        else
            welcomePage.newVault(over)
    }
    function openVault() { openVaultOver(null) }
    function openVaultOver(over) {
        if (unlocked)
            vaultPage.whenEditorFree(function() { welcomePage.openVault(over) })
        else
            welcomePage.openVault(over)
    }

    AskWindow {
        id: openKnownAsk
        objectName: "openKnownAsk"
        // In front of the window Open a vault was opened over (Settings), else the main window.
        transientParent: welcomePage.overWindow || mainWindow
        withList: true
        mayRemember: true
        function ready(file) {
            return VaultController.vaultPath === file && VaultController.state === VaultController.Unlocked
        }
        function ask(file) {
            if (ready(file))
                return
            if (VaultController.opensAtOnce(file)) {
                if (visible)
                    reject()
                VaultController.switchToVault(file)
            } else {
                askVault(file)
            }
        }
        onPicked: function(file) { ask(file) }
        // Right: opened with it; the window stays until it is open, or says why not.
        property string openedFile: ""
        onRight: function(file) {
            openedFile = file
            if (!VaultController.openProven(remembers))
                openedFile = ""
            else if (ready(file))
                openedIt()
        }
        function openedIt() {
            openedFile = ""
            if (visible)
                accept()
        }
        Connections {
            target: VaultController
            enabled: openKnownAsk.openedFile !== ""
            function onStateChanged() {
                if (openKnownAsk.ready(openKnownAsk.openedFile))
                    openKnownAsk.openedIt()
            }
            function onMessageChanged() {
                if (openKnownAsk.openedFile !== "" && VaultController.state === VaultController.Locked
                        && VaultController.message !== "") {
                    openKnownAsk.problem = VaultController.message
                    openKnownAsk.openedFile = ""
                }
            }
        }
    }

    ImportWindow {
        id: importWindow
        transientParent: mainWindow
        // What differs from the vault's, settled at once (the owner, D-060).
        onConflictsToSettle: syncConflicts.open()
    }

    ExportWindow {
        id: exportWindow
    }

    MasterPasswordWindow {
        id: masterPasswordWindow
        objectName: "masterPasswordWindow"
    }

    // Tools > Sync Conflicts… (D-060).
    SyncConflictsWindow {
        id: syncConflicts
        transientParent: mainWindow
    }
    function showConflict(itemId) { syncConflicts.showItem(itemId) }

    // The generator on its own (Tools, the bar): its password is copied.
    GeneratorDialog {
        id: toolsGenerator
        Component.onCompleted: standardButton(CStandardButton.Ok).text = Qt.binding(() => qsTr("Copy"))
        onUsePassword: function(password) { VaultController.copyToClipboard(password) }
    }

    Rectangle {
        id: topBar
        objectName: "topBar"
        width: parent.width
        // 6 pixels more above and below (the owner, D-093).
        height: barRow.implicitHeight + 12 * CScale.factor
        color: CStyle.colours.menuBarBackground
        // Never seen: as wide as the two buttons are with their words, to the pixel.
        CButton {
            id: generateWords
            visible: false
            text: generateButton.text
            icon.source: generateButton.icon.source
            onImplicitWidthChanged: Qt.callLater(barRow.settle)
        }
        CButton {
            id: newItemWords
            visible: false
            text: newItemButton.text
            icon.source: newItemButton.icon.source
            onImplicitWidthChanged: Qt.callLater(barRow.settle)
        }
        CExactRow {
            id: barRow
            anchors.fill: parent
            anchors.topMargin: 6 * CScale.factor
            anchors.bottomMargin: 6 * CScale.factor
            anchors.rightMargin: 12 * CScale.factor
            gap: 6 * CScale.factor

            // Larger text, or a small screen: where the menus would lose room to the two buttons, Generate Password leaves out its words, then
            // New Item too. Settled after the layout, as what the row needs depends on it.
            property int without: 0
            function settle() {
                // What a button is wider with its words: without them it is still as wide as its background asks.
                const more = button => CScale.whole(button.implicitWidth) - CScale.whole(button.implicitBackgroundWidth)
                const second = more(generateWords), first = more(newItemWords)
                const needs = implicitWidth + (without > 0 ? second : 0) + (without > 1 ? first : 0)
                without = needs <= width ? 0 : needs - second <= width ? 1 : 2
            }
            onImplicitWidthChanged: Qt.callLater(settle)
            onWidthChanged: Qt.callLater(settle)

            // The menus after the reference program's, with only what Chrono
            // Vault does (D-039). A shortcut never acts while a text field is
            // being typed in.
            CMenuBar {
                id: topMenuBar
                objectName: "menuBar"
                background: Item {}
                // The menus take the free room, so the buttons stand at the right.
                Layout.fillWidth: true
                MainMenu {
                    objectName: "fileMenu"
                    title: qsTr("&File")
                    T.Action {
                        id: action_newVault
                        property string actionId: "newVault"
                        property string shownKeys: mainWindow.firstKey(actionId)
                        text: qsTr("New vault")
                        enabled: !mainWindow.busy
                        onTriggered: mainWindow.newVault()
                    }
                    T.Action {
                        id: action_openVault
                        property string actionId: "openVault"
                        property string shownKeys: mainWindow.firstKey(actionId)
                        text: qsTr("Open vault")
                        enabled: !mainWindow.busy
                        onTriggered: mainWindow.openVault()
                    }
                    T.Action {
                        id: action_lock
                        property string actionId: "lock"
                        property string shownKeys: mainWindow.firstKey(actionId)
                        objectName: "lockAction"
                        text: qsTr("Lock vault")
                        enabled: mainWindow.lockable
                        onTriggered: VaultController.lock()
                    }
                    T.Action {
                        id: action_changeMasterPassword
                        property string actionId: "changeMasterPassword"
                        property string shownKeys: mainWindow.firstKey(actionId)
                        text: qsTr("Change Master Password")
                        enabled: mainWindow.free
                        onTriggered: mainWindow.changeMasterPassword()
                    }
                    CMenuSeparator {}
                    // Not built yet.
                    T.Action {
                        id: action_backup
                        property string actionId: "backup"
                        property string shownKeys: mainWindow.firstKey(actionId)
                        text: qsTr("Backup")
                        enabled: false
                    }
                    T.Action {
                        id: action_restore
                        property string actionId: "restore"
                        property string shownKeys: mainWindow.firstKey(actionId)
                        text: qsTr("Restore")
                        enabled: false
                    }
                    CMenuSeparator {}
                    T.Action {
                        id: action_import
                        property string actionId: "import"
                        property string shownKeys: mainWindow.firstKey(actionId)
                        text: qsTr("Import")
                        enabled: mainWindow.free
                        onTriggered: vaultPage.whenEditorFree(function() { importWindow.start() })
                    }
                    T.Action {
                        id: action_export
                        property string actionId: "export"
                        property string shownKeys: mainWindow.firstKey(actionId)
                        text: qsTr("Export")
                        enabled: mainWindow.free
                        onTriggered: vaultPage.whenEditorFree(function() { exportWindow.ask() })
                    }
                    CMenuSeparator {}
                    T.Action {
                        id: action_quit
                        property string actionId: "quit"
                        property string shownKeys: mainWindow.firstKey(actionId)
                        objectName: "quitAction"
                        text: qsTr("Quit")
                        onTriggered: mainWindow.requestQuit()
                    }
                }
                MainMenu {
                    objectName: "viewMenu"
                    title: qsTr("&View")
                    T.Action {
                        id: action_showItemCounts
                        property string actionId: "showItemCounts"
                        property string shownKeys: mainWindow.firstKey(actionId)
                        objectName: "showItemCountsAction"
                        text: qsTr("Show Item Counts")
                        checkable: true
                        checked: VaultController.showItemCounts
                        onToggled: {
                            VaultController.showItemCounts = checked
                            checked = Qt.binding(function() { return VaultController.showItemCounts })
                        }
                    }
                    T.Action {
                        id: action_hideSidebar
                        property string actionId: "hideSidebar"
                        property string shownKeys: mainWindow.firstKey(actionId)
                        objectName: "hideSidebarAction"
                        text: qsTr("Hide Sidebar")
                        checkable: true
                        checked: VaultController.sidebarHidden
                        onToggled: {
                            VaultController.sidebarHidden = checked
                            checked = Qt.binding(function() { return VaultController.sidebarHidden })
                        }
                    }
                    T.Action {
                        id: action_hideSensitive
                        property string actionId: "hideSensitive"
                        property string shownKeys: mainWindow.firstKey(actionId)
                        objectName: "hideSensitiveAction"
                        text: qsTr("Hide Sensitive")
                        checkable: true
                        checked: VaultController.hideSensitive
                        onToggled: {
                            VaultController.hideSensitive = checked
                            checked = Qt.binding(function() { return VaultController.hideSensitive })
                        }
                    }
                    CMenuSeparator {}
                    T.Action {
                        id: action_showCategories
                        property string actionId: "showCategories"
                        property string shownKeys: mainWindow.firstKey(actionId)
                        objectName: "showCategoriesAction"
                        text: qsTr("Categories")
                        checkable: true
                        checked: VaultController.showCategories
                        onToggled: {
                            VaultController.showCategories = checked
                            checked = Qt.binding(function() { return VaultController.showCategories })
                        }
                    }
                    T.Action {
                        id: action_showTags
                        property string actionId: "showTags"
                        property string shownKeys: mainWindow.firstKey(actionId)
                        objectName: "showTagsAction"
                        text: qsTr("Tags")
                        checkable: true
                        checked: VaultController.showTags
                        onToggled: {
                            VaultController.showTags = checked
                            checked = Qt.binding(function() { return VaultController.showTags })
                        }
                    }
                    T.Action {
                        id: action_showAudit
                        property string actionId: "showAudit"
                        property string shownKeys: mainWindow.firstKey(actionId)
                        objectName: "showAuditAction"
                        text: qsTr("Audit")
                        checkable: true
                        checked: VaultController.showAudit
                        onToggled: {
                            VaultController.showAudit = checked
                            checked = Qt.binding(function() { return VaultController.showAudit })
                        }
                    }
                    T.Action {
                        id: action_showOthers
                        property string actionId: "showOthers"
                        property string shownKeys: mainWindow.firstKey(actionId)
                        objectName: "showOthersAction"
                        text: qsTr("Others")
                        checkable: true
                        checked: VaultController.showOthers
                        onToggled: {
                            VaultController.showOthers = checked
                            checked = Qt.binding(function() { return VaultController.showOthers })
                        }
                    }
                }
                MainMenu {
                    objectName: "itemMenu"
                    title: qsTr("&Item")
                    // On the selected items, never on an entry of the
                    // sidebar (D-063).
                    T.Action {
                        objectName: "favoriteAction"
                        text: vaultPage.allFavourite ? qsTr("Remove from Favorites") : qsTr("Add to Favorites")
                        enabled: mainWindow.itemsFree && !vaultPage.anyTrashed
                        onTriggered: vaultPage.favouriteChosen()
                    }
                    T.Action {
                        id: action_archive
                        property string actionId: "archive"
                        property string shownKeys: mainWindow.firstKey(actionId)
                        objectName: "archiveAction"
                        text: vaultPage.allArchived ? qsTr("Unarchive") : qsTr("Archive")
                        enabled: mainWindow.itemsFree && !vaultPage.anyTrashed
                        onTriggered: vaultPage.archiveChosen()
                    }
                    CategoryMenu {
                        objectName: "categoryAction"
                        enabled: mainWindow.itemsFree && !vaultPage.anyTrashed
                        onChosen: function(categoryId) { vaultPage.changeCategory(categoryId) }
                    }
                    T.Action {
                        objectName: "auditAction"
                        text: vaultPage.allExcluded ? qsTr("Include in Audit") : qsTr("Exclude from Audit")
                        enabled: mainWindow.itemsFree && !vaultPage.anyTrashed
                        onTriggered: vaultPage.excludeChosen()
                    }
                    T.Action {
                        id: action_moveToTrash
                        property string actionId: "moveToTrash"
                        property string shownKeys: mainWindow.firstKey(actionId)
                        // In the Trash its keys delete for good (D-062).
                        readonly property T.Action inTheTrash: action_deletePermanently
                        objectName: "moveToTrashAction"
                        text: qsTr("Move to Trash")
                        enabled: mainWindow.itemsFree && !vaultPage.anyTrashed
                        onTriggered: vaultPage.deleteChosen()
                    }
                    T.Action {
                        objectName: "restoreAction"
                        text: qsTr("Restore")
                        enabled: mainWindow.itemsFree && vaultPage.anyTrashed
                        onTriggered: vaultPage.restoreChosen()
                    }
                    T.Action {
                        id: action_deletePermanently
                        property string actionId: "deletePermanently"
                        property string shownKeys: mainWindow.firstKey(actionId)
                        objectName: "deletePermanentlyAction"
                        text: qsTr("Delete Permanently…")
                        enabled: mainWindow.itemsFree
                        onTriggered: vaultPage.deletePermanentlyChosen()
                    }
                    CMenuSeparator {}
                    T.Action {
                        id: action_copyUsername
                        property string actionId: "copyUsername"
                        property string shownKeys: mainWindow.firstKey(actionId)
                        objectName: "copyUsernameAction"
                        text: qsTr("Copy Username")
                        enabled: mainWindow.itemFree && mainWindow.fieldValue("username") !== ""
                        onTriggered: mainWindow.copyOfItem(mainWindow.fieldValue("username"))
                    }
                    T.Action {
                        id: action_copyEmail
                        property string actionId: "copyEmail"
                        property string shownKeys: mainWindow.firstKey(actionId)
                        objectName: "copyEmailAction"
                        text: qsTr("Copy E-mail")
                        enabled: mainWindow.itemFree && mainWindow.fieldValue("email") !== ""
                        onTriggered: mainWindow.copyOfItem(mainWindow.fieldValue("email"))
                    }
                    T.Action {
                        id: action_copyPassword
                        property string actionId: "copyPassword"
                        property string shownKeys: mainWindow.firstKey(actionId)
                        objectName: "copyPasswordAction"
                        text: qsTr("Copy Password")
                        enabled: mainWindow.itemFree && mainWindow.fieldValue("password") !== ""
                        onTriggered: mainWindow.copyOfItem(mainWindow.fieldValue("password"))
                    }
                    T.Action {
                        id: action_showPasswords
                        property string actionId: "showPasswords"
                        property string shownKeys: mainWindow.firstKey(actionId)
                        objectName: "showPasswordsAction"
                        text: qsTr("Show Passwords")
                        // Shows them, and hides them again when chosen once more.
                        enabled: mainWindow.itemFree && VaultController.hideSensitive && mainWindow.hasSensitive
                        onTriggered: vaultPage.revealAll = !vaultPage.revealAll
                    }
                    T.Action {
                        id: action_copyUrl
                        property string actionId: "copyUrl"
                        property string shownKeys: mainWindow.firstKey(actionId)
                        objectName: "copyUrlAction"
                        text: qsTr("Copy URL")
                        enabled: mainWindow.itemFree && mainWindow.fieldValue("url") !== ""
                        onTriggered: mainWindow.copyOfItem(mainWindow.fieldValue("url"))
                    }
                    T.Action {
                        id: action_copyOtp
                        property string actionId: "copyOtp"
                        property string shownKeys: mainWindow.firstKey(actionId)
                        objectName: "copyOtpAction"
                        text: qsTr("Copy OTP")
                        // Greyed too when the secret makes no code (a damaged import).
                        enabled: mainWindow.itemFree && mainWindow.fieldValue("totp") !== ""
                                 && VaultController.oneTimeCode(mainWindow.fieldValue("totp")) !== ""
                        onTriggered: mainWindow.copyOfItem(VaultController.oneTimeCode(mainWindow.fieldValue("totp")))
                    }
                    T.Action {
                        id: action_launchUrl
                        property string actionId: "launchUrl"
                        property string shownKeys: mainWindow.firstKey(actionId)
                        objectName: "launchUrlAction"
                        text: qsTr("Launch URL")
                        enabled: mainWindow.itemFree && mainWindow.fieldValue("url") !== ""
                        onTriggered: {
                            mainWindow.launch(mainWindow.fieldValue("url"))
                            VaultController.usedItem(vaultPage.chosenItemId) // its website opened (D-081)
                        }
                    }
                }
                MainMenu {
                    objectName: "toolsMenu"
                    title: qsTr("&Tools")
                    T.Action {
                        id: action_syncNow
                        property string actionId: "syncNow"
                        property string shownKeys: mainWindow.firstKey(actionId)
                        objectName: "syncNowAction"
                        text: qsTr("Sync Now")
                        enabled: mainWindow.free && VaultController.inCloud
                        onTriggered: VaultController.syncNow()
                    }
                    T.Action {
                        objectName: "syncConflictsAction"
                        text: qsTr("Sync Conflicts…")
                        enabled: mainWindow.free && VaultController.conflictCount > 0
                        onTriggered: syncConflicts.open()
                    }
                    T.Action {
                        id: action_clearClipboard
                        property string actionId: "clearClipboard"
                        property string shownKeys: mainWindow.firstKey(actionId)
                        objectName: "clearClipboardAction"
                        text: qsTr("Clear Clipboard")
                        onTriggered: VaultController.clearClipboard()
                    }
                    T.Action {
                        id: action_generatePassword
                        property string actionId: "generatePassword"
                        property string shownKeys: mainWindow.firstKey(actionId)
                        objectName: "generatePasswordAction"
                        text: qsTr("Generate Password")
                        onTriggered: toolsGenerator.open()
                    }
                    CMenuSeparator {}
                    T.Action {
                        id: action_preferences
                        property string actionId: "preferences"
                        property string shownKeys: mainWindow.firstKey(actionId)
                        text: qsTr("Options")
                        onTriggered: settingsWindow.showWindow()
                    }
                }
                MainMenu {
                    objectName: "helpMenu"
                    title: qsTr("&Help")
                    T.Action {
                        id: action_checkUpdates
                        property string actionId: "checkUpdates"
                        property string shownKeys: mainWindow.firstKey(actionId)
                        text: qsTr("Check for updates")
                        onTriggered: {
                            aboutWindow.open()
                            CProgram.updater.checkNow()
                        }
                    }
                    T.Action {
                        id: action_supportWebsite
                        property string actionId: "supportWebsite"
                        property string shownKeys: mainWindow.firstKey(actionId)
                        objectName: "supportWebsiteAction"
                        text: qsTr("Support website")
                        onTriggered: Qt.openUrlExternally(mainWindow.supportWebsite)
                    }
                    T.Action {
                        id: action_shortcuts
                        property string actionId: "shortcuts"
                        property string shownKeys: mainWindow.firstKey(actionId)
                        objectName: "shortcutsAction"
                        text: qsTr("Keyboard shortcuts…")
                        onTriggered: shortcutsWindow.open()
                    }
                    T.Action {
                        id: action_about
                        property string actionId: "about"
                        property string shownKeys: mainWindow.firstKey(actionId)
                        text: qsTr("About")
                        onTriggered: aboutWindow.open()
                    }
                }
            }

            CButton {
                id: newItemButton
                objectName: "newItemButton"
                text: qsTr("New Item")
                display: barRow.without > 1 ? T.AbstractButton.IconOnly : T.AbstractButton.TextBesideIcon
                CToolTip { visible: parent.hovered && barRow.without > 1; text: parent.text }
                icon.source: "qrc:/icons/plus.svg"
                icon.color: textColor
                textColor: enabled ? CStyle.colours.selectionText : Qt.alpha(CStyle.colours.selectionText, 0.6)
                // A flat fill in the program's blue, as the main action: darker
                // under the mouse and when pressed, greyed without a vault.
                background: Rectangle {
                    objectName: "newItemFill"
                    implicitWidth: 80 * CScale.factor
                    implicitHeight: 28 * CScale.factor
                    radius: Math.round(3 * CScale.factor)
                    color: !parent.enabled ? CStyle.colours.fieldBorder
                           : parent.down ? Qt.darker(CStyle.colours.selectionBackground, 1.3)
                           : parent.hovered ? Qt.darker(CStyle.colours.selectionBackground, 1.15)
                           : CStyle.colours.selectionBackground
                    // The keyboard focus, seen as a ring in the text's colour (P12).
                    border.width: parent.visualFocus ? Math.max(2, Math.round(2 * CScale.factor)) : 0
                    border.color: CStyle.colours.selectionText
                }
                Layout.preferredHeight: barRow.without > 1 ? (28 + CScale.moreLine) * CScale.factor : -1
                enabled: mainWindow.free
                onClicked: newItemMenu.popup(this, 0, height)
                // Every category shown in the left column, with its templates
                // (D-027).
                CMenu {
                    id: newItemMenu
                    objectName: "newItemMenu"
                    Instantiator {
                        model: mainWindow.newItemGroups
                        delegate: CMenu {
                            id: categoryMenu
                            required property var modelData
                            title: CMnemonics.escaped(modelData.name)
                            Instantiator {
                                model: categoryMenu.modelData.templates
                                delegate: CMenuItem {
                                    required property var modelData
                                    text: CMnemonics.escaped(modelData.name)
                                    onTriggered: vaultPage.newItem(modelData.id)
                                }
                                onObjectAdded: function(index, object) { categoryMenu.insertItem(index, object) }
                                onObjectRemoved: function(index, object) { categoryMenu.removeItem(object) }
                            }
                        }
                        onObjectAdded: function(index, object) { newItemMenu.insertMenu(index, object) }
                        onObjectRemoved: function(index, object) { newItemMenu.removeMenu(object) }
                    }
                }
            }
            Rectangle {
                Layout.preferredWidth: Math.max(1, Math.round(CScale.factor))
                Layout.preferredHeight: 20 * CScale.factor
                color: CStyle.colours.fieldBorder
            }
            CButton {
                id: generateButton
                objectName: "generateButton"
                text: qsTr("Generate Password")
                display: barRow.without > 0 ? T.AbstractButton.IconOnly : T.AbstractButton.TextBesideIcon
                CToolTip { visible: parent.hovered && barRow.without > 0; text: parent.text }
                Layout.preferredHeight: barRow.without > 0 ? (28 + CScale.moreLine) * CScale.factor : -1 // as high as with its words
                icon.source: "qrc:/icons/generate.svg"
                icon.color: CStyle.colours.buttonText
                onClicked: toolsGenerator.open()
            }
            PictureButton {
                objectName: "lockButton"
                // The space from Generate Password to the padlock as seen equals
                // the space from the padlock to the gear as seen (the owner,
                // D-074): the padlock fills 4 to 20 of its 24 on both sides, so
                // what differs is the gear's empty edge in its circle: the
                // circle's room around the picture and the gear's own edge,
                // 3.3 of 24 less half its 1.8 line.
                Layout.leftMargin: (32 * CScale.factor - icon.width) / 2 + 2.4 * icon.width / 24
                icon.width: Math.round(24 * CScale.factor) // the top bar's two pictures (the owner)
                icon.height: Math.round(24 * CScale.factor)
                icon.source: "qrc:/icons/padlock-locked.svg"
                icon.color: CStyle.colours.buttonText
                enabled: mainWindow.lockable
                onClicked: VaultController.lock()
                CToolTip { visible: parent.hovered; text: qsTr("Lock the vault") }
            }
            PictureButton {
                objectName: "preferencesButton"
                icon.width: Math.round(24 * CScale.factor) // the top bar's two pictures (the owner)
                icon.height: Math.round(24 * CScale.factor)
                icon.source: "qrc:/icons/settings.svg"
                icon.color: CStyle.colours.buttonText
                onClicked: settingsWindow.showWindow()
                CToolTip { visible: parent.hovered; text: qsTr("Options") }
            }
        }
    }

    StackLayout {
        id: pages
        objectName: "pages"
        anchors { left: parent.left; right: parent.right; top: topBar.bottom; bottom: messages.top }
        focus: true
        enabled: !mainWindow.busy
        // "Use the Esc key to exit the program" (D-048): Esc is not a
        // shortcut, as in Chrono Viewer (D-052). It reaches the window's own
        // keys only when nothing in it (a menu, a popup, a field, a dialog)
        // took it first, never from another window, and then works as the
        // close button: to the tray when Chrono Vault keeps running there,
        // otherwise the program ends. Not in edit mode.
        Keys.onPressed: function(event) {
            if (event.key === Qt.Key_Escape && event.modifiers === Qt.NoModifier && !event.isAutoRepeat
                    && VaultController.escapeExits && !vaultPage.editing) {
                event.accepted = true
                mainWindow.closeItself()
            }
        }
        currentIndex: VaultController.state === VaultController.Unlocked ? 2
                      : (VaultController.vaultPath === "" ? 0 : 1)

        WelcomePage {
            id: welcomePage
            // A known vault from Open a vault: a Closed one at once, a Locked one in
            // the standard dialog, as Open in Settings > Vaults (D-077).
            onKnownVaultChosen: function(vaultFile) { openKnownAsk.ask(vaultFile) }
        }
        UnlockPage {
            id: unlockPage
            onOpenRequested: welcomePage.openVault(null, false) // its own list has them (D-077)
            onCreateRequested: welcomePage.newVault()
        }
        VaultPage {
            id: vaultPage
            onNewVaultRequested: mainWindow.newVault()
            onOpenVaultRequested: mainWindow.openVault()
            onConflictRequested: function(itemId) { mainWindow.showConflict(itemId) }
            onCategoriesRequested: settingsWindow.showCategories()
            onTagsRequested: settingsWindow.showTags()
            onLeakSettingRequested: settingsWindow.showSecurity()
        }
    }

    // While another vault opens, the one shown stays as it is: the mouse and the
    // keys reach it no more, and nothing about it changes on the screen (D-078).
    MouseArea {
        id: switchingShield
        objectName: "switchingShield"
        anchors.fill: parent
        visible: VaultController.switching
        hoverEnabled: true
        acceptedButtons: Qt.AllButtons
        onWheel: function(wheel) { wheel.accepted = true }
        Keys.onPressed: function(event) { event.accepted = true }
        onVisibleChanged: if (visible) forceActiveFocus()
    }

    CBusyIndicator {
        anchors.centerIn: parent
        running: mainWindow.busy
        visible: running
    }

    // Quit, from the tray or with Ctrl+Q: asks about unsaved work like every
    // close (D-016), then ends the program.
    property bool quitting: false
    // Closes also while a dialog waits for an answer, which refuses the close of a person.
    function closeItself() { CWindowBlocker.close(mainWindow) }
    function requestQuit() {
        quitting = true
        if (!visible)
            showAgain()
        closeItself()
    }



    // Settings and Keyboard Shortcuts go with the main window; nothing is asked any more.
    function dropSettings() {
        settingsWindow.drop()
        if (shortcutsWindow.visible) {
            shortcutsWindow.revert()
            shortcutsWindow.closeWithoutAsking()
        }
    }
    // Everything has been asked: also a box that can't be closed now, such as that of a download, holds nothing up.
    function endProgram() {
        if (CWindowBlocker.closeFrom(null))
            Qt.quit()
        else
            Qt.exit(0)
    }
    // After a factory reset there is nothing left to save.
    property bool settingsGone: false
    // Closing never drops work without asking (OR-15).
    property bool quitAnyway: false
    property bool closeWhenSaved: false
    property bool closeWhenSavedQuits: false
    property bool closeWhenSyncedQuits: false
    // The quit dialog stands in the way of a Quit (not of a close to the tray).
    property bool quitDialogFromQuit: false
    onClosing: function(close) {
        // Logging out or shutting down: never hold it up. What is being typed is
        // stored, and a running save finishes before the program ends (OR-15).
        if (VaultController.isSessionEnding()) {
            if (vaultPage.hasUnsavedEdit())
                vaultPage.storeEdit()
            dropSettings()
            endProgram()
            return
        }
        // An installation that runs is not cut off: its box comes to the front.
        if (CProgram.updater && CProgram.updater.state === CUpdater.Installing) {
            quitting = false
            close.accepted = false
            if (CWindowBlocker.current) {
                CWindowBlocker.current.raise()
                CWindowBlocker.current.requestActivate()
            }
            return
        }
        // Changes in Settings or Keyboard Shortcuts that are not saved yet: asked about first (D-090).
        const waiting = quitAnyway || settingsGone ? undefined
                        : [settingsWindow, shortcutsWindow].find(one => one.visible && one.hasChanges)
        if (waiting) {
            const wasQuitting = quitting
            quitting = false
            close.accepted = false
            waiting.settleChanges(function() {
                waiting.closeWithoutAsking()
                wasQuitting ? mainWindow.requestQuit() : mainWindow.closeItself()
            }, function() { if (wasQuitting) mainWindow.quitAbandoned() })
            return
        }
        // Closing the window keeps Chrono Vault running in the tray (D-019).
        if (!quitting && !quitAnyway && VaultController.keepInTray && VaultController.trayAvailable) {
            close.accepted = false
            dropSettings()
            hide()
            // Autolock when the main window is closed (D-040); a finger still
            // asked for is no longer asked: the reader is given back (D-042).
            VaultController.stopQuickUnlock()
            VaultController.mainWindowClosed()
            vaultPage.setEditAside()
            return
        }
        if (!quitAnyway) {
            // A close that is held up leaves no "quitting" mark behind: a Quit
            // that is cancelled must not turn the next close into a Quit. What
            // follows remembers whether it was one.
            const wasQuit = quitting
            quitting = false
            // A Quit that waits for the editor or a running save goes on by
            // itself afterwards, so an update stays armed; only a Quit the
            // person abandons (Cancel in the editor's box, Retry or Cancel in
            // the quit dialog) disarms it.
            if (vaultPage.hasUnsavedEdit()) {
                close.accepted = false
                vaultPage.whenEditorFree(function() { wasQuit ? mainWindow.requestQuit() : mainWindow.closeItself() },
                                         function() { if (wasQuit) mainWindow.quitAbandoned() })
                return
            }
            if (VaultController.saveFailed || VaultController.hasKeptChanges) {
                close.accepted = false
                quitDialogFromQuit = wasQuit
                quitDialog.open()
                return
            }
            if (VaultController.unsavedChanges) {
                // A save is still running: close once it has finished.
                close.accepted = false
                closeWhenSaved = true
                closeWhenSavedQuits = wasQuit
                return
            }
            // What is not on the server yet goes there first, "Syncing
            // changes..." meanwhile; then the close goes on (the owner, D-085).
            if (VaultController.syncBeforeQuit()) {
                close.accepted = false
                closeWhenSyncedQuits = wasQuit
                return
            }
        }
        // The close is accepted: the program ends (it never ends by itself when
        // its last window goes, D-019).
        dropSettings()
        endProgram()
    }

    Connections {
        target: VaultController
        // What was being typed when the window went to the tray is stored too.
        function onSessionEnding() {
            if (vaultPage.hasUnsavedEdit())
                vaultPage.storeEdit()
        }
        function onReadyToQuit() {
            if (mainWindow.closeWhenSyncedQuits)
                mainWindow.requestQuit()
            else
                mainWindow.closeItself()
        }
        function onUnsavedChangesChanged() {
            if (mainWindow.closeWhenSaved && !VaultController.unsavedChanges) {
                mainWindow.closeWhenSaved = false
                mainWindow.closeWhenSavedQuits ? mainWindow.requestQuit() : mainWindow.closeItself()
            }
        }
        function onSaveFailedChanged() {
            if (mainWindow.closeWhenSaved && VaultController.saveFailed) {
                mainWindow.closeWhenSaved = false
                mainWindow.quitDialogFromQuit = mainWindow.closeWhenSavedQuits
                quitDialog.open()
            }
        }
    }

    DialogWindow {

        id: quitDialog
        fitsContent: true // only asks: as tall as its text (D-079)

        memoryName: "quit"
        objectName: "quitDialog"
        title: qsTr("A change is not saved")
        standardButtons: VaultController.state === VaultController.Unlocked
                         ? CStandardButton.Retry | CStandardButton.Discard | CStandardButton.Cancel
                         : CStandardButton.Discard | CStandardButton.Cancel
        CExactColumn {
            CText {
                text: VaultController.state === VaultController.Unlocked
                      ? qsTr("Your last change could not be saved. If you quit now, it is lost. The vault on disk is unchanged.")
                      : qsTr("This vault holds a change that could not be saved yet; unlocking it saves it. If you quit now, it is lost.")
                wrapMode: Text.Wrap
                Layout.fillWidth: true
            }
        }
        // Retry or Cancel abandon the Quit: an update armed by it is not set
        // off at a later, ordinary quit. Discard goes on with the Quit.
        // A factory reset that waits for the answer; Cancel and Retry drop it.
        property var afterDiscard: null
        function quitAbandoned() {
            afterDiscard = null
            if (mainWindow.quitDialogFromQuit)
                mainWindow.quitAbandoned()
            mainWindow.quitDialogFromQuit = false
        }
        onAccepted: {
            quitAbandoned()
            VaultController.retrySave()
        }
        onRejected: quitAbandoned()
        onDiscarded: {
            quitDialog.close()
            mainWindow.quitAnyway = true
            VaultController.discardEditAside()
            const then = afterDiscard
            afterDiscard = null
            then ? then() : mainWindow.closeItself()
        }
    }

    CExactColumn {
        id: messages
        gap: 0
        anchors { left: parent.left; right: parent.right; bottom: parent.bottom }
        height: visible ? implicitHeight : 0
        visible: VaultController.message !== ""
                 || (VaultController.saveFailed && VaultController.state === VaultController.Unlocked)
        CText {
            visible: VaultController.message !== ""
            text: VaultController.message
            font.bold: VaultController.messageIsTrouble
            wrapMode: Text.Wrap
            padding: 12 * CScale.factor
            Layout.fillWidth: true
        }
        CExactRow {
            visible: VaultController.saveFailed && VaultController.state === VaultController.Unlocked
            Layout.fillWidth: true
            CText {
                text: qsTr("A change is not saved yet. The vault on disk is unchanged.")
                font.bold: true
                wrapMode: Text.Wrap
                padding: 12 * CScale.factor
                Layout.fillWidth: true
            }
            CButton {
                text: qsTr("Try saving again")
                onClicked: VaultController.retrySave()
                Layout.rightMargin: 12 * CScale.factor
            }
        }
    }

    // A vault asked for that is not found, from any list or at the start
    // (the owner, D-086): Forget, Find vault…, Retry, Cancel.
    DialogWindow {
        id: notFoundWindow
        objectName: "notFoundWindow"
        fitsContent: true
        memoryName: "vaultNotFound"
        transientParent: mainWindow
        property string vaultFile: ""
        // The open vault gone from its server: Find vault…, Retry or Close (the owner, D-086).
        property bool gone: false
        readonly property string name: VaultController.vaultNameOf(vaultFile, VaultController.vaultNamesRevision)
        title: qsTr("Vault not found")
        function closeIt() {
            vaultPage.closeEditor()
            if (VaultController.isKept(vaultFile))
                VaultController.closeOpenVault(vaultFile)
            else
                VaultController.lockVault(vaultFile)
        }
        standardButtons: CStandardButton.NoButton
        defaultItem: notFoundFindButton
        ownAtRight: [
            CButton {
                objectName: "notFoundForget"
                text: qsTr("Forget")
                visible: !notFoundWindow.gone && notFoundWindow.vaultFile !== VaultController.primaryVault
                onClicked: {
                    notFoundWindow.accept()
                    settingsWindow.askForget(notFoundWindow.vaultFile)
                }
            },
            CButton {
                id: notFoundFindButton
                objectName: "notFoundFind"
                text: qsTr("Find vault…")
                onClicked: {
                    notFoundWindow.accept()
                    if (notFoundWindow.gone)
                        notFoundWindow.closeIt()
                    settingsWindow.findVault(notFoundWindow.vaultFile, true)
                }
            },
            CButton {
                objectName: "notFoundRetry"
                text: qsTr("Retry")
                onClicked: {
                    notFoundWindow.accept()
                    VaultController.retryNotFound(notFoundWindow.vaultFile)
                }
            },
            CButton {
                objectName: "notFoundClose"
                text: qsTr("Close")
                visible: notFoundWindow.gone
                onClicked: {
                    notFoundWindow.accept()
                    notFoundWindow.closeIt()
                }
            },
            CButton {
                objectName: "notFoundCancel"
                text: qsTr("Cancel")
                visible: !notFoundWindow.gone
                onClicked: notFoundWindow.reject()
            }
        ]
        CText {
            objectName: "dialogText"
            Layout.fillWidth: true
            textFormat: Text.PlainText
            wrapMode: Text.Wrap
            text: notFoundWindow.gone
                  ? qsTr("The vault “%1” is no longer on the server. It may have been moved, renamed or deleted on another device.").arg(notFoundWindow.name)
                  : qsTr("The vault “%1” is not found. It may have been moved, renamed or deleted, or the drive or storage it is on cannot be reached now.").arg(notFoundWindow.name)
        }
        Connections {
            target: VaultController
            function onVaultNotFound(file) {
                notFoundWindow.vaultFile = file
                notFoundWindow.gone = false
                notFoundWindow.open()
            }
            function onVaultGone(file) {
                notFoundWindow.vaultFile = file
                notFoundWindow.gone = true
                notFoundWindow.open()
            }
        }
    }

    SettingsWindow {
        id: settingsWindow
        importExport: importExport
        // An item being edited, and a change that could not be saved, are asked about before the settings are deleted, not after.
        mayReset: go => {
            const reset = function() {
                if (!mainWindow.quitAnyway && (VaultController.saveFailed || VaultController.hasKeptChanges)) {
                    quitDialog.afterDiscard = reset
                    quitDialog.open()
                    return
                }
                mainWindow.settingsGone = true
                go()
            }
            if (mainWindow.unlocked)
                vaultPage.whenEditorFree(function() { vaultPage.closeEditor(); reset() })
            else
                reset()
        }
        onChangeMasterPasswordRequested: mainWindow.changeMasterPassword()
        // A vault's menu in Settings > Vaults, its vault now unlocked (D-060).
        // In front of the settings, which stay open (D-062).
        onCreateVaultRequested: mainWindow.newVaultOver(settingsWindow)
        onOpenVaultRequested: mainWindow.openVaultOver(settingsWindow)
        // As another vault chosen in the sidebar, or on the unlock page.
        onOpenKnownRequested: function(vaultFile) {
            if (mainWindow.unlocked)
                vaultPage.whenEditorFree(function() {
                    vaultPage.closeEditor()
                    settingsWindow.openKnown(vaultFile)
                })
            else if (vaultFile === VaultController.vaultPath || VaultController.keepsChangesOf(vaultFile))
                settingsWindow.openKnown(vaultFile)
            else
                unlockPage.leaveForAnother(function() { settingsWindow.openKnown(vaultFile) })
        }
        onCloseVaultRequested: function(vaultFile) {
            vaultPage.whenEditorFree(function() {
                vaultPage.closeEditor()
                VaultController.closeOpenVault(vaultFile)
            })
        }
        onImportRequested: vaultPage.whenEditorFree(function() { importWindow.start() })
        onExportRequested: vaultPage.whenEditorFree(function() { exportWindow.ask() })
    }

    // About, with F1 (D-021), and the steps of an update (D-024).
    CShortcutsWindow {
        id: shortcutsWindow
        objectName: "shortcutsWindow"
        transientParent: mainWindow
        importExport: importExport
    }
    CImportExport {
        id: importExport
        preferences: settingsWindow
        shortcuts: shortcutsWindow
    }

    CAboutBox {
        id: aboutWindow
        objectName: "aboutWindow"
        transientParent: mainWindow
    }
    CUpdateSteps { window: mainWindow }

    // The questions of a WebDAV sync (D-057): a certificate the system does
    // not trust, and the server's password when the system's store lacks it.
    DialogWindow {
        id: certificateWindow
        fitsContent: true // only asks: as tall as its text (D-079)
        objectName: "certificateWindow"
        memoryName: "certificate2"
        transientParent: mainWindow
        title: qsTr("Trust this certificate?")
        standardButtons: CStandardButton.Ok | CStandardButton.Cancel
        Component.onCompleted: certificateWindow.standardButton(CStandardButton.Ok).text = Qt.binding(() => qsTr("Trust it"))
        onAccepted: VaultController.trustCertificate(true)
        onRejected: VaultController.trustCertificate(false)
        CExactColumn {
            gap: 6 * CScale.factor
            Layout.fillWidth: true
            CText {
                text: qsTr("The WebDAV server's certificate is not trusted by this system. Trust it only when it is your server's. Its SHA-256 fingerprint:")
                wrapMode: Text.Wrap
                Layout.fillWidth: true
            }
            CText {
                text: VaultController.certificateAsked
                font.family: "Noto Sans Mono"
                wrapMode: Text.WrapAnywhere
                Layout.fillWidth: true
            }
        }
    }

    AskWindow {
        id: webDavPasswordWindow
        objectName: "webDavPasswordWindow"
        transientParent: mainWindow
        action: "webdav"
        onEntered: function(text) {
            accept()
            VaultController.giveWebDavPassword(text)
        }
    }

    // Google's sign-in of the vault shown must be renewed (D-080).
    DialogWindow {
        id: googleSignInWindow
        fitsContent: true // only asks: as tall as its text (D-079)
        objectName: "googleSignInWindow"
        memoryName: "googleSignIn"
        transientParent: mainWindow
        title: qsTr("Sign in to Google Drive")
        standardButtons: CStandardButton.Ok | CStandardButton.Cancel
        Component.onCompleted: googleSignInWindow.standardButton(CStandardButton.Ok).text = Qt.binding(() => qsTr("Sign in with Google"))
        onAccepted: VaultController.signInToCloudAgain()
        CText {
            text: qsTr("“%1” is kept on Google Drive, and Chrono Vault must sign in to Google again to synchronize it. Sign in with Google opens your web browser.").arg(VaultController.vaultName)
            wrapMode: Text.Wrap
            Layout.fillWidth: true
        }
    }

    Connections {
        target: VaultController
        function onSyncChanged() {
            if (VaultController.cloudSignInNeeded && !googleSignInWindow.visible)
                googleSignInWindow.open()
            if (VaultController.certificateAsked !== "" && !certificateWindow.visible)
                certificateWindow.open()
            if (VaultController.webDavPasswordNeeded && !webDavPasswordWindow.visible)
                webDavPasswordWindow.ask(VaultController.vaultPlace(VaultController.vaultPath).address || VaultController.vaultName, "")
        }
    }
}
