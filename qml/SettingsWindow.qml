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
// SettingsWindow.qml 2.0.156

// --- Version history ----------------------------------------------------
// v2.0.156: Its texts and sizes follow the font scaling
// v2.0.154: The word on its button follows a change of language (D-091)
// v2.0.152: The library's own icon parts in place of Qt's private ones
// v2.0.151: On the library's Preferences window: its General page, themes, Apply, search, import and export
// v1.2.148: A vault card shows the full name of its file (the owner, D-084)
// v1.1.141: A vault card is dragged from anywhere but its three dots; the grip stays (the owner, D-087)
// v1.1.140: Opened again on Vaults, it looks for the vaults again (the owner)
// v1.1.138: The owner's decisions: sync before Lock, Close and Quit; Find vault…'s texts (D-085, D-086)
// v1.1.137: The vaults' order by dragging the grip at the left of a row (the owner, D-087)
// v1.1.136: Move… and Rename… on a locked vault, its password first; Rename… renames the file; Find vault… (D-086)
// v1.0.134: Rename… in a vault's menu: a name on this computer only (D-084)
// v0.8.131: Forget and Disconnect on a locked vault only, else refused as Delete; Continue next to Cancel (the owner, D-060)
// v0.8.130: Forget and Disconnect on a closed or locked vault: first the warning, then the password dialog (the owner, D-060)
// v0.8.129: Forget and Disconnect on a closed or locked vault: first the password dialog, then the warning (the owner, D-060)
// v0.8.128: The password dialog per action; Forget and Disconnect ask a closed or locked vault's password; the fingerprint for the primary only (D-043, D-060, D-073)
// v0.8.127: Make primary asks the master password, the current primary's, before the crown moves (D-074)
// v0.8.126: The standard master password dialog, the primary vault's, before the finger (D-043)
// v0.8.125: Ticking the fingerprint box first asks the open vault's master password (D-043)
// v0.8.122: Delete… in every vault's menu: the primary, open or closed say why not; a locked vault asks its password (D-083)
// v0.8.121: Buttons alike only inside a group, 28 high; the key question's first line bold (D-082)
// v0.8.120: The edge of every dialog, its buttons alike; the key dialogs and the paragraphs in the one design (D-082)
// v0.8.119: Disconnect deletes nothing, its new text (D-060); no minimize button (D-079); Check for updates above the clipboard
// v0.8.118: A double click on a vault's row opens it, as Open in its menu (D-071)
// v0.8.117: A cloud vault's line shows its account; the line was empty (arg takes one value in QML) (D-080 point 20)
// v0.8.115: Any storage in the vault lines and Disconnect; Move to Google Drive; Also delete the vault on Google Drive (D-080)
// v0.7.111: A vault row shows where it is kept; question dialogs fit their text (D-079)
// v0.7.110: Open with what is kept: the vault shown stays until the other one is open (D-078)
// v0.7.107: Set PIN…, Change PIN… and Remove PIN… in a vault's menu; the PIN line leaves Security (D-076)
// v0.6.106: Close and Lock per vault; the primary first; back to the vault after a lock (D-075)
// v0.6.105: Another primary vault; Remember my credentials; Open, Closed, Locked (D-074)
// v0.6.103: One standard dialog for a master password, a PIN or a finger (D-073)
// v0.6.102: An outdated kept password is said in Settings; the gear is "Options" (D-071)
// v0.6.100: Padlocks and Open in Settings > Vaults; round picture buttons (D-071)
// v0.6.99: The "?" of a key in use is scaled once (D-069)
// v0.6.98: The texts of Forget (the owner)
// v0.6.97: A long text breaks in a window of normal width (D-061)
// v0.6.95: UI scaling to 200%, Options in Tools, Lock vault in File, first sizes and headings (the owner)
// v0.6.94: The main window keeps its size, the others scale along (D-070)
// v0.6.92: Exact sizes (D-069)
// v0.6.91: More room for the last two lines of General; 720 by 640 inside (D-068)
// v0.6.89: 720 by 625 inside, opened and at least (the owner, D-066)
// v0.6.88: The topics Categories, Tags and Templates; Customize and Clipboard gone (D-066)
// v0.6.86: The check for leaked passwords (Security) (D-065)
// v0.5.83: showCustomize (D-063)
// v0.5.82: Vaults: Create vault and Open vault, the crown, no Restore defaults; its keys only while it has the keyboard (D-062)
// v0.5.78: Texts in dialogs wrap with the window (D-061)
// v0.5.77: Vaults: Import… and Export… for any vault, unlocked first with its master password (D-060)
// v0.5.75: Vaults: a menu per vault with Lock, Move…, Forget… and Disconnect…; vaults not found listed (D-060)
// v0.4.70: Security in the owner's order; the PIN line (D-059)
// v0.3.60: The Vaults topic: where each vault is kept, its last sync, Move to WebDAV… and Disconnect… (D-057)
// v0.2.53: Windows Hello: no popup on Windows, a red line at the bottom left while it is open (the owner)
// v0.2.52: The reminder text "again, once every"; Change right after its text; the clipboard field 40 narrower (the owner)
// v0.2.49: The reminder box as wide as its longest word; the minutes fields 40 narrower (the owner)
// v0.1.44: The key box and the question about a key in use as windows of their own, as Chrono Viewer's (D-053)
// v0.0.40: The reminder just below Change the Master Password (D-050)
// v0.0.39: Autolock tick boxes in a frame; the reminder a choice; the clipboard on one line; a normal scroll bar (D-049)
// v0.0.38: "Use the Esc key to exit the program" in General (D-048)
// v0.0.37: The shortcuts page as Chrono Viewer's, square × and +; a topic as tall as itself (D-047)
// v0.0.35: Keyboard shortcuts, after Chrono Viewer's page (D-045)
// v0.0.28: The fingerprint one check box for all vaults, its touch in a popup; the switches no longer mirrored (D-043)
// v0.0.27: General: Keep running in the tray last; the fingerprint a switch, its touch and outcome told here (D-042)
// v0.0.25: Security: Change the Master Password, Autolock when (D-040)
// v0.0.23: Unlocking with a fingerprint, and the yearly master password reminder (Security) (D-038)
// v0.0.20: Use website icons (Customize), off by default (D-036)
// v0.0.17: Hide sensitive fields (Security) and Show subtitles (Customize) (D-033)
// v0.0.14: The Customize topic: the categories and templates of the open vault (D-027)
// v0.0.13: Its size includes the title bar and frame (the owner)
// v0.0.12: Its size gives way to a screen too small for it (the owner)
// v0.0.11: Opens at 730 by 650 and is never smaller; the scaling slider's marks every 25% above it, room around it (the owner)
// v0.0.10: The program's colours from the start; the slider in steps of 5%; every size times the UI scaling (D-023)
// v0.0.9: Opened at General from the View menu (D-025)
// v0.0.8: "Keep Chrono Vault running in the system tray"
// v0.0.7: Theme and UI scaling in General, shown at once, kept with OK; the pages scroll (D-023)
// v0.0.6: The sidebar as a framed panel; OK, Cancel and Restore defaults (D-022)
// v0.0.5: "Check for updates" in General (D-021)
// v0.0.4: The version in the title; the General topic
// v0.0.3: Initial release

// Every setting in one window, the library's own (D-011): General with the look
// and the updates, then Chrono Vault's pages. OK and Apply keep the changes of
// every page, Cancel asks what to do with them, Restore Defaults puts back the
// page being shown (D-022).
CPreferencesWindow {
    id: settingsWindow
    objectName: "settingsWindow"
    placeKey: "windows/settings"
    // The main window stays in use beside it.
    isBlocking: false
    // Forget and Disconnect, on a locked vault only, ask its password when its
    // file is on this computer; one that is not here cannot be proven (the owner, D-060).
    function needsVaultPassword(file) {
        return VaultController.foundVaults.indexOf(file) >= 0
    }

    onAboutToOpen: vaultSettings.revert()
    function showWindow() {
        if (!visible) {
            open()
        } else {
            raise()
            requestActivate()
        }
    }
    function showPage(section) {
        showWindow()
        setCurrent(sections.indexOf(section))
    }
    // From the audit (D-065) and the vault's counts (D-063).
    function showSecurity() { showPage(securitySection) }
    function showCategories() { showPage(categoriesSection) }
    function showTags() { showPage(tagsSection) }
    // Closed by the program itself: nothing is asked, what was not kept goes.
    function drop() {
        if (!visible)
            return
        revert()
        closeWithoutAsking()
    }
    // Esc is Cancel; while a vault is dragged, it puts it back (D-087).
    function pressEscape() {
        if (dragFrom >= 0)
            dragFrom = -1
        else
            settleChanges(() => finish(CStandardButton.Cancel))
    }

    // Security > Change the Master Password, opened by the main window.
    signal changeMasterPasswordRequested()
    // Import… and Export… of a vault's menu, once that vault is unlocked (D-060).
    signal createVaultRequested()
    signal openVaultRequested()
    readonly property bool onVaults: shownSection === vaultsSection
    signal importRequested()
    // Open of a vault's menu, once an edit has been asked about (D-071): at once
    // with the password kept in the primary, else its master password is asked.
    signal openKnownRequested(string vaultFile)
    signal closeVaultRequested(string vaultFile)
    Connections {
        target: VaultController
        function onVaultMenuProblem(text) { settingsWindow.problem = text }
    }
    // Forget…, Disconnect… and Delete… only on a locked vault (the owner, D-060,
    // D-083): the checks first, in the owner's order; true when one refuses.
    function refuses(action, vaultFile, storageName) {
        settingsWindow.problem = ""
        let refusal = 0
        if (action === "delete") {
            refusal = VaultController.deleteRefusal(vaultFile)
        } else {
            const state = VaultController.vaultStateOf(vaultFile)
            refusal = state === 2 ? 2 : state === 1 ? 3 : 0
        }
        if (refusal === 0)
            return false
        refusalWindow.action = action
        refusalWindow.storageName = storageName
        refusalWindow.vaultFile = vaultFile
        refusalWindow.refusal = refusal
        refusalWindow.open()
        return true
    }
    // Find vault… (D-086): thenOpen when asked from opening it.
    function findVault(vaultFile, thenOpen) {
        problem = ""
        findFlow.vaultFile = vaultFile
        findFlow.thenOpen = thenOpen
        findChoice.open()
    }
    // Forget… of a vault not found, from its dialog (D-086).
    function askForget(vaultFile) {
        if (refuses("forget", vaultFile, ""))
            return
        forgetWindow.vaultFile = vaultFile
        forgetWindow.onWebDav = VaultController.vaultPlace(vaultFile).inCloud === true
        forgetWindow.open()
    }
    function askDelete(vaultFile) {
        if (!refuses("delete", vaultFile, ""))
            deleteVaultWindow.askVault(vaultFile)
    }
    function openKnown(vaultFile) {
        problem = ""
        unlockFirst.ask(vaultFile, "open")
    }
    // With the kept key or password; then what it was opened for.
    property string openingFor: ""
    function openKept(vaultFile, what) {
        problem = ""
        opening = vaultFile
        openingFor = what
        VaultController.switchToVault(vaultFile)
        if (VaultController.vaultPath !== vaultFile && !VaultController.switching) {
            opening = ""
            problem = VaultController.message
        }
    }
    // The vault being opened with a kept password: when that no longer opens it,
    // the reason is said here too (D-071).
    property string opening: ""
    Connections {
        target: VaultController
        enabled: settingsWindow.opening !== ""
        function onStateChanged() {
            if (VaultController.state !== VaultController.Unlocked)
                return
            settingsWindow.opening = ""
            if (settingsWindow.openingFor === "import")
                settingsWindow.importRequested()
            else if (settingsWindow.openingFor === "export")
                settingsWindow.exportRequested()
        }
        function onMessageChanged() {
            if (VaultController.state !== VaultController.Locked || VaultController.message === "")
                return
            if (VaultController.vaultPath === settingsWindow.opening)
                settingsWindow.problem = VaultController.message
            settingsWindow.opening = ""
        }
        // The vault shown stayed: the reason is said here (D-078).
        function onSwitchFailed(vaultFile) {
            if (vaultFile === settingsWindow.opening)
                settingsWindow.problem = VaultController.message
            settingsWindow.opening = ""
        }
    }
    signal exportRequested()

    // A vault's row dragged by its grip (the owner, D-087): from where, to
    // where, how far it is moved, and one row's height with its gap.
    property int dragFrom: -1
    property int dragTo: -1
    property real dragOffset: 0
    property real dragStep: 0
    // Chrono Vault's own settings as the window shows them; OK and Apply keep them.
    parts: [vaultSettings]
    readonly property alias own: vaultSettings
    // Asked before a factory reset: gets what to do when it may go on.
    property alias mayReset: generalSection.mayReset
    readonly property alias general: generalSection
    okButton.objectName: "okButton"
    cancelButton.objectName: "cancelButton"
    restoreDefaultsButton.objectName: "restoreDefaultsButton"
    QtObject {
        id: vaultSettings
        readonly property list<string> names: ["keepInTray", "startAtStartup", "startMinimized", "escapeExits", "autoLockMinutes", "idleLockOn", "lockWhenClosed", "lockOnSleep", "systemIdleLockOn", "systemIdleMinutes", "clipboardClearSeconds", "hideSensitive", "showSubtitles", "useWebsiteIcons", "checkLeaks", "masterPasswordReminder"]
        // The names of those on the page Security.
        readonly property list<string> ofSecurity: ["autoLockMinutes", "idleLockOn", "lockWhenClosed", "lockOnSleep",
                                                    "systemIdleLockOn", "systemIdleMinutes", "hideSensitive", "checkLeaks",
                                                    "masterPasswordReminder"]
        property bool keepInTray: false
        property bool startAtStartup: false
        property bool startMinimized: false
        property bool escapeExits: false
        property int autoLockMinutes: 0
        // Autolock when (D-040).
        property bool idleLockOn: true
        property bool lockWhenClosed: false
        property bool lockOnSleep: false
        property bool systemIdleLockOn: false
        property int systemIdleMinutes: 10
        property int clipboardClearSeconds: 0
        property bool hideSensitive: true
        property bool showSubtitles: true
        property bool useWebsiteIcons: false
        property bool checkLeaks: false
        property int masterPasswordReminder: 2
        // Counts as a change, so the window stays open and can say it.
        property bool isRefused: false
        readonly property bool hasChanges: isRefused || names.some(name => vaultSettings[name] !== VaultController[name])

        // Each as it was when last looked at. One changed elsewhere meanwhile, such as Hide Sensitive in the View menu, is
        // followed; one the person changed here stays as they set it.
        property var asWas: ({})
        readonly property var now: names.map(name => VaultController[name])
        onNowChanged: follow()
        // Export and import of the shortcuts window use them too, also when this window was never opened.
        Component.onCompleted: revert()
        function follow() {
            for (const name of names) {
                if (vaultSettings[name] === asWas[name])
                    vaultSettings[name] = VaultController[name]
                asWas[name] = VaultController[name]
            }
        }

        function save() {
            settingsWindow.problem = ""
            for (const name of names) {
                if (VaultController[name] !== vaultSettings[name])
                    VaultController[name] = vaultSettings[name]
            }
            // Starting at startup is written outside Chrono Vault and can fail:
            // the window stays open and says so, showing the setting as it is.
            if (VaultController.startAtStartup !== startAtStartup) {
                startAtStartup = VaultController.startAtStartup
                settingsWindow.showPage(generalSection)
                settingsWindow.problem = qsTr("Chrono Vault could not be set to start at startup. The other settings are kept.")
                isRefused = true
                Qt.callLater(() => vaultSettings.isRefused = false)
            }
        }
        function revert() {
            for (const name of names) {
                vaultSettings[name] = VaultController[name]
                asWas[name] = VaultController[name]
            }
        }
        function restore(those) {
            const defaults = VaultController.settingsDefaults()
            for (const name of those) {
                // A setting the person cannot change here is left as it is.
                if (name !== "keepInTray" || VaultController.trayAvailable)
                    vaultSettings[name] = defaults[name]
            }
        }
        function values() {
            const all = {}
            for (const name of names)
                all["chrono-vault/" + name] = vaultSettings[name]
            return all
        }
        function use(given) {
            for (const name of names) {
                const value = given["chrono-vault/" + name]
                if (value !== undefined)
                    vaultSettings[name] = typeof vaultSettings[name] === "boolean" ? value === true || value === "true" : Number(value)
            }
        }
    }

    // What went wrong, above the page.
    property string problem: ""
    onVisibleChanged: {
        if (!visible) {
            problem = ""
            // A finger still asked for turning it on: the reader is given back.
            VaultController.cancelQuickUnlockSetup()
            VaultController.clearQuickUnlockMessage() // nothing left over for the next opening
        } else if (onVaults) {
            VaultController.checkVaults()
        }
    }
    abovePage: [
        CText {
            id: problemLine
            objectName: "problemLabel"
            text: settingsWindow.problem !== "" ? settingsWindow.problem : settingsWindow.helloOnTheLine ? helloLine.text : ""
            color: CStyle.colours.textAlarm
            visible: text !== ""
            wrapMode: Text.Wrap
            Layout.fillWidth: true
        }
    ]
    CText {
        id: helloLine
        objectName: "helloLine"
        visible: false
        text: VaultController.quickUnlockBusy ? qsTr("Waiting for Windows Hello fingerprint...")
                                              : VaultController.quickUnlockMessage
    }
    // On Windows, Windows Hello shows its own window with its own Cancel: no
    // popup here, only a line at the bottom left while it is open and what
    // came of it (the owner, D-038).
    property bool helloOnTheLine: Qt.platform.os === "windows"

    // Ticking the fingerprint: "Touch the fingerprint reader…" with Cancel,
    // then what came of it, in a popup (the owner, D-043).
    T.Popup {
        objectName: "quickUnlockPopup"
        parent: settingsWindow.contentItem
        anchors.centerIn: parent
        modal: true
        closePolicy: T.Popup.NoAutoClose
        visible: settingsWindow.visible && !settingsWindow.helloOnTheLine
                 && (VaultController.quickUnlockBusy || VaultController.quickUnlockMessage !== "")
        padding: 16 * CScale.factor
        implicitWidth: contentWidth + leftPadding + rightPadding
        implicitHeight: contentHeight + topPadding + bottomPadding
        background: CPopupPanel {}
        contentItem: CExactColumn {
            gap: 12 * CScale.factor
            CText {
                objectName: "quickUnlockMessage"
                text: VaultController.quickUnlockMessage
                font.bold: VaultController.quickUnlockTrouble
                wrapMode: Text.Wrap
                Layout.maximumWidth: 360 * CScale.textGrowth * CScale.factor
            }
            CButton {
                objectName: "quickUnlockCancel"
                text: VaultController.quickUnlockBusy ? qsTr("Cancel") : qsTr("OK")
                Layout.alignment: Qt.AlignRight
                onClicked: VaultController.quickUnlockBusy ? VaultController.cancelQuickUnlockSetup()
                                                           : VaultController.clearQuickUnlockMessage()
            }
        }
    }

    // The Vaults page's own buttons, at the page's left edge (D-062).
    pageButtons: [
        CButton {
            objectName: "createVaultButton"
            visible: settingsWindow.onVaults
            text: qsTr("Create vault")
            onClicked: settingsWindow.createVaultRequested()
        },
        CButton {
            objectName: "openVaultButton"
            visible: settingsWindow.onVaults
            text: qsTr("Open vault")
            onClicked: settingsWindow.openVaultRequested()
        }
    ]
    // Nothing to put back on the pages of the vaults and of the open vault (D-062).
    Binding {
        target: settingsWindow.restoreDefaultsButton
        property: "visible"
        value: settingsWindow.shownSection === generalSection || settingsWindow.shownSection === securitySection
    }

    CGeneralSection {
        id: generalSection
        // As with --reset (D-026): the vaults are in a file of their own.
        factoryResetText: qsTr("All settings are deleted, and Chrono Vault starts again. Your vaults stay, and so does the list of them.")
        settings: QtObject {
            readonly property bool hasChanges: CProgram.hasChanges
            function save() {}
            function revert() { CProgram.revert() }
            function restoreDefaults() {
                CProgram.restoreDefaults()
                vaultSettings.restore(vaultSettings.names.filter(name => !vaultSettings.ofSecurity.includes(name)))
            }
            function values() { return CProgram.values() }
            function use(given) { CProgram.use(given) }
        }
        CGroupBox {
            title: qsTr("Starting and closing")
            Layout.fillWidth: true
            CExactColumn {
                anchors.fill: parent
                gap: 8 * CScale.factor
                WrappingTickBox {
                    objectName: "startAtStartupBox"
                    text: qsTr("Start Chrono Vault at startup")
                    checked: vaultSettings.startAtStartup
                    onToggled: vaultSettings.startAtStartup = checked
                }
                WrappingTickBox {
                    objectName: "startMinimizedBox"
                    text: qsTr("Start Chrono Vault minimized")
                    checked: vaultSettings.startMinimized
                    onToggled: vaultSettings.startMinimized = checked
                }
                WrappingTickBox {
                    objectName: "keepInTrayBox"
                    text: qsTr("Keep Chrono Vault running in the system tray")
                    checked: vaultSettings.keepInTray
                    enabled: VaultController.trayAvailable
                    onToggled: vaultSettings.keepInTray = checked
                }
                WrappingTickBox {
                    objectName: "escapeExitsBox"
                    text: qsTr("Use the Esc key to exit the program")
                    checked: vaultSettings.escapeExits
                    onToggled: vaultSettings.escapeExits = checked
                }
                CText {
                    visible: !VaultController.trayAvailable
                    text: qsTr("This desktop has no system tray, so closing the window ends Chrono Vault.")
                    wrapMode: Text.Wrap
                    opacity: 0.7
                    Layout.fillWidth: true
                }
            }
        }
        CGroupBox {
            title: qsTr("Items")
            Layout.fillWidth: true
            CExactColumn {
                anchors.fill: parent
                gap: 8 * CScale.factor
                WrappingTickBox {
                    objectName: "showSubtitlesBox"
                    text: qsTr("Show subtitles in the item list")
                    checked: vaultSettings.showSubtitles
                    onToggled: vaultSettings.showSubtitles = checked
                }
                WrappingTickBox {
                    objectName: "websiteIconsBox"
                    text: qsTr("Use website icons")
                    checked: vaultSettings.useWebsiteIcons
                    onToggled: vaultSettings.useWebsiteIcons = checked
                }
                CText {
                    objectName: "websiteIconsRemark"
                    text: qsTr("Each website in your vault is asked for its own icon, which that website can then see. The icons are kept only while the vault is unlocked, never on the disk.")
                    wrapMode: Text.Wrap
                    opacity: 0.7
                    Layout.topMargin: -6 * CScale.factor // close to its tick box
                    leftPadding: 28 * CScale.factor
                    Layout.fillWidth: true
                }
            }
        }
        CGroupBox {
            title: qsTr("Clipboard")
            Layout.fillWidth: true
            CExactColumn {
                anchors.fill: parent
                gap: 8 * CScale.factor
                // One line; 0 shows as "Never" (D-049).
                CExactRow {
                    Layout.topMargin: 5 * CScale.factor
                    CText {
                        text: qsTr("Clear the clipboard after")
                        wrapMode: CScale.textGrowth > 1 ? Text.Wrap : Text.NoWrap
                        Layout.fillWidth: true
                        Layout.preferredWidth: CScale.whole(implicitWidth)
                        Layout.maximumWidth: CScale.whole(implicitWidth)
                        Layout.minimumWidth: CScale.textGrowth > 1 ? 0 : CScale.whole(implicitWidth)
                    }
                    CNumberField {
                        objectName: "clipboardBox"
                        // 40 narrower than its own width (the owner).
                        Layout.preferredWidth: implicitWidth - 40 * CScale.factor
                        from: 0
                        to: 600
                        value: vaultSettings.clipboardClearSeconds
                        editable: true
                        textFromValue: function(value) { return value === 0 ? qsTr("Never") : String(value) }
                        // An emptied field keeps the value it had.
                        valueFromText: function(text) {
                            if (text === qsTr("Never"))
                                return 0
                            const seconds = parseInt(text, 10)
                            return isNaN(seconds) ? value : seconds
                        }
                        validator: RegularExpressionValidator {
                            regularExpression: new RegExp("^(\\d{1,3}|" + qsTr("Never") + ")$")
                        }
                        onValueModified: vaultSettings.clipboardClearSeconds = value
                    }
                    CText { text: qsTr("seconds") }
                }
            }
        }
    }

    CSettingsSection {
        id: securitySection
        title: qsTr("Security")
        function restoreDefaults() { vaultSettings.restore(vaultSettings.ofSecurity) }
        // Change the Master Password, as a row of its own
        // (the reference program's settings).
        CExactRow {
            Layout.fillWidth: true
            // The button right after the text (the owner).
            CText {
                text: qsTr("Change the Master Password")
                wrapMode: CScale.textGrowth > 1 ? Text.Wrap : Text.NoWrap
                Layout.fillWidth: true
                Layout.preferredWidth: CScale.whole(implicitWidth)
                Layout.maximumWidth: CScale.whole(implicitWidth)
                Layout.minimumWidth: CScale.textGrowth > 1 ? 0 : CScale.whole(implicitWidth)
            }
            CButton {
                objectName: "changeMasterPasswordButton"
                text: qsTr("Change")
                enabled: VaultController.state === VaultController.Unlocked
                onClicked: settingsWindow.changeMasterPasswordRequested()
            }
        }
        // How often the master password is asked though a finger
        // would do; Quarter by default (D-049).
        CExactRow {
            Layout.fillWidth: true
            CText {
                text: qsTr("Ask for the master password again, once every")
                wrapMode: CScale.textGrowth > 1 ? Text.Wrap : Text.NoWrap
                Layout.fillWidth: true
                Layout.preferredWidth: CScale.whole(implicitWidth)
                Layout.maximumWidth: CScale.whole(implicitWidth)
                Layout.minimumWidth: CScale.textGrowth > 1 ? 0 : CScale.whole(implicitWidth)
            }
            CDropDown {
                id: reminderBox
                objectName: "reminderBox"
                model: [qsTr("Day"), qsTr("Month"), qsTr("Quarter"), qsTr("Year"), qsTr("Never")]
                currentIndex: vaultSettings.masterPasswordReminder
                onActivated: function(index) { vaultSettings.masterPasswordReminder = index }
            }
        }
        // Autolock when (D-040): four tick boxes in a frame of
        // their own, the title on its border (D-049).
        CGroupBox {
            objectName: "autolockGroup"
            title: qsTr("Autolock when")
            Layout.fillWidth: true
            Layout.topMargin: 8 * CScale.factor
            CExactColumn {
                anchors.fill: parent
                gap: 8 * CScale.factor
                WrappingTickBox {
                    objectName: "lockWhenClosedBox"
                    text: qsTr("Main window is closed")
                    checked: vaultSettings.lockWhenClosed
                    onToggled: vaultSettings.lockWhenClosed = checked
                }
                WrappingTickBox {
                    objectName: "lockOnSleepBox"
                    text: qsTr("System sleeps")
                    checked: vaultSettings.lockOnSleep
                    onToggled: vaultSettings.lockOnSleep = checked
                }
                CExactRow {
                    Layout.fillWidth: true
                    WrappingTickBox {
                        objectName: "idleLockBox"
                        text: qsTr("Chrono Vault is idle for")
                        checked: vaultSettings.idleLockOn
                        onToggled: vaultSettings.idleLockOn = checked
                        Layout.maximumWidth: Number.POSITIVE_INFINITY
                        Layout.minimumWidth: 0
                    }
                    CNumberField {
                        objectName: "autoLockBox"
                        from: 1
                        to: 240
                        value: vaultSettings.autoLockMinutes
                        editable: true
                        enabled: vaultSettings.idleLockOn
                        onValueModified: vaultSettings.autoLockMinutes = value
                        // 40 pixels narrower (the owner, 23 November 2026).
                        Layout.preferredWidth: implicitWidth - 40 * CScale.factor
                    }
                    CText { text: qsTr("Minutes") }
                }
                CExactRow {
                    Layout.fillWidth: true
                    WrappingTickBox {
                        objectName: "systemIdleLockBox"
                        text: qsTr("System inactive for")
                        checked: vaultSettings.systemIdleLockOn
                        enabled: VaultController.systemIdleAvailable
                        onToggled: vaultSettings.systemIdleLockOn = checked
                        Layout.maximumWidth: Number.POSITIVE_INFINITY
                        Layout.minimumWidth: 0
                    }
                    CNumberField {
                        objectName: "systemIdleBox"
                        from: 1
                        to: 240
                        value: vaultSettings.systemIdleMinutes
                        editable: true
                        enabled: VaultController.systemIdleAvailable && vaultSettings.systemIdleLockOn
                        onValueModified: vaultSettings.systemIdleMinutes = value
                        Layout.preferredWidth: implicitWidth - 40 * CScale.factor
                    }
                    CText { text: qsTr("Minutes") }
                }
                CText {
                    objectName: "systemIdleUnknown"
                    visible: !VaultController.systemIdleAvailable
                    text: qsTr("This desktop does not tell how long the system has been inactive.")
                    wrapMode: Text.Wrap
                    opacity: 0.7
                    Layout.fillWidth: true
                }
            }
        }
        // One line, for all vaults (the owner, D-043): ticked, it
        // first asks the master password, typed, and only
        // then one touch in a popup, at once, not with OK.
        WrappingTickBox {
            id: quickUnlockBox
            objectName: "quickUnlockToggle"
            text: Qt.platform.os === "windows" ? qsTr("Use Windows Hello to unlock vault")
                                               : qsTr("Use fingerprint to unlock vault")
            checked: VaultController.quickUnlockEnabled || VaultController.quickUnlockBusy
            // No vault needs to be open: the master password is asked (the owner, D-043).
            enabled: VaultController.quickUnlockAvailable && !VaultController.quickUnlockBusy
            Layout.topMargin: 8 * CScale.factor
            onToggled: {
                // The primary open: its owner is the administrator, nothing asked.
                if (checked && VaultController.vaultPath === VaultController.primaryVault
                        && VaultController.state === VaultController.Unlocked)
                    VaultController.setQuickUnlock(true)
                else if (checked)
                    fingerPasswordWindow.askVault(VaultController.primaryVault)
                else
                    VaultController.setQuickUnlock(false)
                checked = Qt.binding(function() {
                    return VaultController.quickUnlockEnabled || VaultController.quickUnlockBusy
                })
            }
        }
        WrappingTickBox {
            objectName: "hideSensitiveBox"
            text: qsTr("Hide sensitive fields: show them as dots until asked")
            checked: vaultSettings.hideSensitive
            onToggled: vaultSettings.hideSensitive = checked
            Layout.topMargin: 8 * CScale.factor
        }
        WrappingTickBox {
            objectName: "checkLeaksBox"
            text: qsTr("Check for leaked passwords and breached websites")
            checked: vaultSettings.checkLeaks
            onToggled: vaultSettings.checkLeaks = checked
            Layout.topMargin: 8 * CScale.factor
        }
        CText {
            text: qsTr("With Have I Been Pwned. Of each password only the first 5 characters of its hash are sent, never the password itself. The list of breached websites is fetched whole.")
            wrapMode: Text.Wrap
            opacity: 0.7
            leftPadding: 28 * CScale.factor
            Layout.fillWidth: true
        }
    }

    // Vaults (ref, D-057): where each vault is kept and when it was last
    // synchronized; a menu per vault with only what can be done to it now (the
    // owner, D-060).
    CSettingsSection {
        id: vaultsSection
        title: qsTr("Vaults")
        canRestoreDefaults: false
        // Vaults not found are listed so they can be forgotten.
        onIsOpenChanged: if (isOpen && settingsWindow.visible) VaultController.checkVaults()
        CExactColumn {
            id: vaultsPage
            objectName: "vaultsPage"
            gap: 8 * CScale.factor
            Layout.fillWidth: true
            Repeater {
                model: VaultController.vaults
                delegate: Framed {
                    id: vaultRow
                    required property string modelData
                    required property int index
                    // Dragged: it follows the pointer, the rows it passes make room (D-087).
                    readonly property real shift: settingsWindow.dragFrom < 0 ? 0
                        : index === settingsWindow.dragFrom ? settingsWindow.dragOffset
                        : settingsWindow.dragFrom < index && index <= settingsWindow.dragTo ? -settingsWindow.dragStep
                        : settingsWindow.dragTo <= index && index < settingsWindow.dragFrom ? settingsWindow.dragStep
                        : 0
                    transform: Translate { y: vaultRow.shift }
                    z: index === settingsWindow.dragFrom ? 1 : 0
                    // Read again whenever the vaults or their syncs change.
                    property var place: VaultController.vaultPlace(modelData)
                    readonly property string name: VaultController.vaultNameOf(modelData, VaultController.vaultNamesRevision)
                    readonly property bool found: VaultController.foundVaults.indexOf(modelData) >= 0
                    readonly property bool primary: VaultController.primaryVault === modelData
                    readonly property bool unlocked: VaultController.vaultPath === modelData
                                                     && VaultController.state === VaultController.Unlocked
                    // Opens without a password (D-075).
                    readonly property bool kept: VaultController.keptRevision >= 0 && VaultController.vaults.length >= 0
                                                 && VaultController.isKept(modelData)
                    readonly property bool closed: VaultController.keptRevision >= 0 && !unlocked
                                                   && VaultController.vaults.length >= 0
                                                   && VaultController.vaultStateOf(modelData) === 1
                    readonly property bool canClose: unlocked && kept
                    readonly property bool canLock: unlocked ? !kept : closed
                    readonly property bool canOpen: found && !unlocked
                    readonly property bool canMove: found
                    readonly property bool canForget: !primary
                    readonly property bool canDisconnect: found && place.inCloud === true
                    readonly property bool canImport: found
                    readonly property bool canExport: found
                    Layout.fillWidth: true
                    TapHandler {
                        acceptedButtons: Qt.RightButton
                        onTapped: vaultMenu.popup()
                    }
                    // A double click opens the vault, as Open in its menu (the owner,
                    // 27 November 2026); never on the three dots.
                    TapHandler {
                        objectName: "vaultRowOpener_" + vaultRow.name
                        acceptedButtons: Qt.LeftButton
                        onDoubleTapped: function(eventPoint) {
                            const onDots = vaultMenuButton.contains(vaultMenuButton.mapFromItem(vaultRow, eventPoint.position))
                            if (vaultRow.canOpen && !onDots)
                                settingsWindow.openKnownRequested(vaultRow.modelData)
                        }
                    }
                    // The whole card can be dragged, the grip shows it can (the owner, D-087).
                    DragHandler {
                        id: cardDrag
                        objectName: "vaultDrag_" + vaultRow.name
                        // Never takes a press from the three dots (the owner).
                        grabPermissions: PointerHandler.CanTakeOverFromHandlersOfDifferentType
                                         | PointerHandler.ApprovesTakeOverByAnything
                        target: null
                        xAxis.enabled: false
                        onActiveChanged: {
                            if (active) {
                                settingsWindow.dragStep = vaultRow.height + vaultsPage.gap
                                settingsWindow.dragOffset = 0
                                settingsWindow.dragTo = vaultRow.index
                                settingsWindow.dragFrom = vaultRow.index
                                return
                            }
                            const from = settingsWindow.dragFrom
                            const to = settingsWindow.dragTo
                            // Let go outside the list: it goes back.
                            const at = vaultRow.mapToItem(vaultsPage, centroid.position.x, centroid.position.y)
                            const inside = at.x >= 0 && at.x <= vaultsPage.width && at.y >= 0
                                           && at.y <= vaultsPage.height
                            settingsWindow.dragFrom = -1
                            settingsWindow.dragOffset = 0
                            if (from >= 0 && inside && to !== from)
                                VaultController.moveVaultInList(from, to)
                        }
                        onTranslationChanged: {
                            if (settingsWindow.dragFrom !== vaultRow.index)
                                return
                            settingsWindow.dragOffset = translation.y
                            const last = VaultController.vaults.length - 1
                            settingsWindow.dragTo = Math.max(0, Math.min(last,
                                vaultRow.index + Math.round(translation.y / Math.max(1, settingsWindow.dragStep))))
                        }
                    }
                    Connections {
                        target: VaultController
                        function onSyncChanged() { vaultRow.place = VaultController.vaultPlace(vaultRow.modelData) }
                        function onVaultsChanged() { vaultRow.place = VaultController.vaultPlace(vaultRow.modelData) }
                    }
                    CExactRow {
                        anchors.left: parent.left
                        anchors.right: parent.right
                        gap: 8 * CScale.factor
                        // The grip: the sign that the card can be dragged (the owner, D-087).
                        CText {
                            id: vaultGrip
                            objectName: "vaultGrip_" + vaultRow.name
                            text: "⠿"
                            opacity: overGrip.hovered || cardDrag.active ? 0.9 : 0.5
                            font.pixelSize: Math.round(20 * CScale.factor)
                            Layout.alignment: Qt.AlignVCenter
                            HoverHandler {
                                id: overGrip
                                cursorShape: cardDrag.active ? Qt.ClosedHandCursor : Qt.OpenHandCursor
                            }
                            CToolTip { visible: overGrip.hovered && !cardDrag.active; text: qsTr("Drag to change the order") }
                        }
                        // Where it is kept (the owner, D-079).
                        CIconText {
                            icon.source: vaultRow.place.placePicture
                            icon.color: CStyle.colours.text
                            icon.width: Math.round(32 * CScale.factor)
                            icon.height: Math.round(32 * CScale.factor)
                            Layout.preferredWidth: Math.round(32 * CScale.factor)
                            Layout.preferredHeight: Math.round(32 * CScale.factor)
                            Layout.alignment: Qt.AlignVCenter
                        }
                        CExactColumn {
                            gap: 2 * CScale.factor
                            Layout.fillWidth: true
                            CExactRow {
                                gap: 6 * CScale.factor
                                Layout.fillWidth: true
                                CText {
                                    objectName: "vaultFileName_" + vaultRow.name
                                    text: VaultController.fullFileNameOf(vaultRow.modelData, VaultController.vaultNamesRevision)
                                    textFormat: Text.PlainText
                                    font.bold: true
                                    font.strikeout: !vaultRow.found
                                    elide: Text.ElideRight
                                    Layout.fillWidth: true
                                    Layout.maximumWidth: implicitWidth
                                }
                                // The primary vault: a gold crown after its name (D-062).
                                Image {
                                    objectName: "primaryCrown_" + vaultRow.name
                                    visible: vaultRow.primary
                                    source: "qrc:/icons/crown.svg"
                                    sourceSize: Qt.size(Math.round(18 * CScale.factor), Math.round(18 * CScale.factor))
                                    Layout.preferredWidth: Math.round(18 * CScale.factor)
                                    Layout.preferredHeight: Math.round(18 * CScale.factor)
                                    HoverHandler { id: overCrown }
                                    CToolTip { visible: overCrown.hovered; text: qsTr("Primary vault") }
                                }
                                // Open or locked, seen by shape and color (the owner, D-071).
                                Padlock {
                                    objectName: "padlock_" + vaultRow.name
                                    vaultFile: vaultRow.modelData
                                    paper: CStyle.colours.windowBackground
                                    ink: CStyle.colours.text
                                    Layout.preferredWidth: Math.round(wide)
                                    Layout.preferredHeight: Math.round(18 * CScale.factor)
                                }
                                Item { Layout.fillWidth: true }
                            }
                            CText {
                                objectName: "placeLine_" + vaultRow.name
                                // A cloud vault's account (the owner, 27 November 2026); arg()
                                // takes one value in QML, two make the line empty.
                                text: !vaultRow.place.inCloud ? qsTr("This computer: %1").arg(vaultRow.place.address)
                                      : vaultRow.place.account ? qsTr("%1: %2").arg(vaultRow.place.storageName).arg(vaultRow.place.account)
                                      : vaultRow.place.storageName
                                textFormat: Text.PlainText
                                opacity: 0.7
                                elide: Text.ElideMiddle
                                Layout.fillWidth: true
                            }
                            CText {
                                visible: vaultRow.found && vaultRow.place.inCloud === true
                                text: qsTr("Last synchronized: %1").arg(vaultRow.place.lastSynced || "")
                                opacity: 0.7
                                Layout.fillWidth: true
                            }
                            CText {
                                objectName: "notFound_" + vaultRow.name
                                visible: !vaultRow.found
                                text: qsTr("Not found")
                                color: CStyle.colours.textAlarm
                                Layout.fillWidth: true
                            }
                        }
                        PictureButton {
                            id: vaultMenuButton
                            objectName: "vaultMenuButton_" + vaultRow.name
                            dots: true
                            menuOpen: vaultMenu.visible
                            // Always: Delete… is in every vault's menu (D-083).
                            Accessible.name: qsTr("Vault menu")
                            onClicked: vaultMenu.popup(this, 0, height)
                            CMenu {
                                id: vaultMenu
                                objectName: "vaultMenu_" + vaultRow.name
                                // Open, Close and Lock, by the vault's state (the owner, D-071, D-075).
                                CMenuItem {
                                    objectName: "openVault_" + vaultRow.name
                                    text: qsTr("Open")
                                    visible: vaultRow.canOpen
                                    height: visible ? implicitHeight : 0
                                    onTriggered: settingsWindow.openKnownRequested(vaultRow.modelData)
                                }
                                CMenuItem {
                                    objectName: "closeVault_" + vaultRow.name
                                    text: qsTr("Close")
                                    visible: vaultRow.canClose
                                    height: visible ? implicitHeight : 0
                                    onTriggered: {
                                        settingsWindow.problem = ""
                                        settingsWindow.closeVaultRequested(vaultRow.modelData)
                                    }
                                }
                                CMenuItem {
                                    objectName: "lockVault_" + vaultRow.name
                                    text: qsTr("Lock")
                                    visible: vaultRow.canLock
                                    height: visible ? implicitHeight : 0
                                    onTriggered: {
                                        settingsWindow.problem = ""
                                        VaultController.lockVault(vaultRow.modelData)
                                    }
                                }
                                // A PIN of its own (the owner, D-076).
                                CMenuItem {
                                    objectName: "setPin_" + vaultRow.name
                                    readonly property bool has: VaultController.pinRevision >= 0
                                                                && VaultController.hasPin(vaultRow.modelData)
                                    text: has ? qsTr("Change PIN…") : qsTr("Set PIN…")
                                    visible: vaultRow.found
                                    height: visible ? implicitHeight : 0
                                    onTriggered: {
                                        settingsWindow.problem = ""
                                        pinWindow.changesPin = has
                                        pinWindow.askVault(vaultRow.modelData)
                                    }
                                }
                                CMenuItem {
                                    objectName: "removePin_" + vaultRow.name
                                    visible: vaultRow.found && VaultController.pinRevision >= 0
                                             && VaultController.hasPin(vaultRow.modelData)
                                    text: qsTr("Remove PIN…")
                                    height: visible ? implicitHeight : 0
                                    onTriggered: {
                                        removePinWindow.vaultFile = vaultRow.modelData
                                        removePinWindow.open()
                                    }
                                }
                                CMenuItem {
                                    objectName: "primaryVault_" + vaultRow.name
                                    text: qsTr("Make primary vault")
                                    visible: vaultRow.found && !vaultRow.primary
                                    height: visible ? implicitHeight : 0
                                    onTriggered: {
                                        primaryWindow.vaultFile = vaultRow.modelData
                                        primaryWindow.open()
                                    }
                                }
                                CMenuItem {
                                    objectName: "moveVault_" + vaultRow.name
                                    text: qsTr("Move…")
                                    visible: vaultRow.canMove
                                    height: visible ? implicitHeight : 0
                                    // Locked only; its password, then it is synced first (the owner, D-086).
                                    onTriggered: {
                                        if (settingsWindow.refuses("move", vaultRow.modelData, ""))
                                            return
                                        moveAsk.askVault(vaultRow.modelData)
                                    }
                                }
                                // The file itself, here or on the server (the owner, D-086).
                                CMenuItem {
                                    objectName: "renameVault_" + vaultRow.name
                                    text: qsTr("Rename…")
                                    visible: vaultRow.found
                                    height: visible ? implicitHeight : 0
                                    onTriggered: {
                                        if (settingsWindow.refuses("rename", vaultRow.modelData, ""))
                                            return
                                        renameWindow.ask(vaultRow.modelData)
                                    }
                                }
                                // Not found: where it is now (the owner, D-086).
                                CMenuItem {
                                    objectName: "findVault_" + vaultRow.name
                                    text: qsTr("Find vault…")
                                    visible: !vaultRow.found
                                    height: visible ? implicitHeight : 0
                                    onTriggered: settingsWindow.findVault(vaultRow.modelData, false)
                                }
                                CMenuItem {
                                    objectName: "forgetVault_" + vaultRow.name
                                    text: qsTr("Forget…")
                                    visible: vaultRow.canForget
                                    height: visible ? implicitHeight : 0
                                    onTriggered: {
                                        if (settingsWindow.refuses("forget", vaultRow.modelData, ""))
                                            return
                                        forgetWindow.vaultFile = vaultRow.modelData
                                        forgetWindow.onWebDav = vaultRow.place.inCloud === true
                                        forgetWindow.open()
                                    }
                                }
                                CMenuItem {
                                    objectName: "importVault_" + vaultRow.name
                                    text: qsTr("Import…")
                                    visible: vaultRow.canImport
                                    height: visible ? implicitHeight : 0
                                    onTriggered: unlockFirst.ask(vaultRow.modelData, "import")
                                }
                                CMenuItem {
                                    objectName: "exportVault_" + vaultRow.name
                                    text: qsTr("Export…")
                                    visible: vaultRow.canExport
                                    height: visible ? implicitHeight : 0
                                    onTriggered: unlockFirst.ask(vaultRow.modelData, "export")
                                }
                                CMenuItem {
                                    objectName: "disconnect_" + vaultRow.name
                                    text: qsTr("Disconnect…")
                                    visible: vaultRow.canDisconnect
                                    height: visible ? implicitHeight : 0
                                    onTriggered: {
                                        if (settingsWindow.refuses("disconnect", vaultRow.modelData,
                                                                   vaultRow.place.storageName || ""))
                                            return
                                        disconnectWindow.vaultFile = vaultRow.modelData
                                        disconnectWindow.storageName = vaultRow.place.storageName || ""
                                        disconnectWindow.open()
                                    }
                                }
                                // Every vault, every state (the owner, D-083).
                                CMenuItem {
                                    objectName: "deleteVault_" + vaultRow.name
                                    text: qsTr("Delete…")
                                    onTriggered: settingsWindow.askDelete(vaultRow.modelData)
                                }
                            }
                        }
                    }
                }
            }
            // Import… and Export… work on the vault that is unlocked: another
            // vault is unlocked first with its master password (D-060).
            AskWindow {
                id: unlockFirst
                objectName: "unlockFirstWindow"
                transientParent: settingsWindow
                withList: true
                mayRemember: true
                property string afterwards: ""
                function ready(file) {
                    return VaultController.vaultPath === file && VaultController.state === VaultController.Unlocked
                }
                // A vault that needs no password: done at once, without asking.
                function ask(file, what) {
                    afterwards = what
                    if (ready(file)) {
                        goOn()
                    } else if (VaultController.opensAtOnce(file)) {
                        if (visible)
                            reject()
                        settingsWindow.openKept(file, what)
                    } else {
                        askVault(file)
                    }
                }
                function goOn() {
                    if (visible)
                        accept()
                    if (afterwards === "import")
                        settingsWindow.importRequested()
                    else if (afterwards === "export")
                        settingsWindow.exportRequested()
                }
                onPicked: function(file) { ask(file, afterwards) }
                // Right: the vault is opened with it, and only now the other one closes.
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
                    goOn()
                }
                Connections {
                    target: VaultController
                    enabled: unlockFirst.openedFile !== ""
                    function onStateChanged() {
                        if (unlockFirst.ready(unlockFirst.openedFile))
                            unlockFirst.openedIt()
                    }
                    function onMessageChanged() {
                        if (unlockFirst.openedFile !== "" && VaultController.state === VaultController.Locked
                                && VaultController.message !== "") {
                            unlockFirst.problem = VaultController.message
                            unlockFirst.openedFile = ""
                        }
                    }
                }
            }
            // Only the crown moves (the owner, D-074).
            DialogWindow {
                id: primaryWindow
                fitsContent: true // only asks: as tall as its text (D-079)
                objectName: "primaryWindow"
                memoryName: "makePrimary"
                transientParent: settingsWindow
                property string vaultFile: ""
                title: qsTr("Make primary vault")
                standardButtons: CStandardButton.Cancel
                ownAtRight: CButton {
                    objectName: "makePrimaryButton"
                    text: qsTr("Make primary")
                    onClicked: {
                        primaryPasswordWindow.newPrimary = primaryWindow.vaultFile
                        primaryWindow.accept()
                        primaryPasswordWindow.askVault(VaultController.primaryVault)
                    }
                }
                CText {
                    Layout.fillWidth: true
                    text: qsTr("Are you sure you want to make “%1” your primary vault? No passwords are moved: what is remembered in “%2” stays there.")
                          .arg(VaultController.vaultNameOf(primaryWindow.vaultFile, VaultController.vaultNamesRevision))
                          .arg(VaultController.vaultNameOf(VaultController.primaryVault, VaultController.vaultNamesRevision))
                    wrapMode: Text.Wrap
                }
            }
            // Set PIN… and Change PIN…: the vault's own master password, typed
            // now, and the new PIN (D-076).
            AskWindow {
                id: pinWindow
                objectName: "pinWindow"
                transientParent: settingsWindow
                withNewPin: true
                action: "pin"
                onRight: function(file) {
                    VaultController.setPinFor(file, newPinText)
                    accept()
                }
            }
            // Make primary: the standard dialog that asks the master password,
            // the current primary's, before the crown moves (the owner, D-074).
            AskWindow {
                id: primaryPasswordWindow
                objectName: "primaryPasswordWindow"
                transientParent: settingsWindow
                typedOnly: true
                action: "primary"
                newPrimaryName: VaultController.vaultNameOf(newPrimary, VaultController.vaultNamesRevision)
                property string newPrimary: ""
                onRight: function(file) {
                    VaultController.makePrimary(newPrimary)
                    accept()
                }
            }
            // The fingerprint turned on: the standard dialog that asks the
            // master password, typed, never a finger (the owner, D-043).
            AskWindow {
                id: fingerPasswordWindow
                objectName: "fingerPasswordWindow"
                transientParent: settingsWindow
                typedOnly: true
                action: "fingerprint"
                onRight: function(file) {
                    VaultController.setQuickUnlock(true)
                    accept()
                }
            }
            DialogWindow {
                id: removePinWindow
                fitsContent: true // only asks: as tall as its text (D-079)
                objectName: "removePinWindow"
                memoryName: "removePin"
                transientParent: settingsWindow
                property string vaultFile: ""
                title: qsTr("Remove PIN")
                standardButtons: CStandardButton.Cancel
                ownAtRight: CButton {
                    objectName: "removePinButton"
                    text: qsTr("Remove")
                    onClicked: {
                        VaultController.removePinFor(removePinWindow.vaultFile)
                        removePinWindow.accept()
                    }
                }
                CText {
                    Layout.fillWidth: true
                    text: qsTr("Are you sure you want to remove the PIN of “%1”? After a lock, its password is asked instead.")
                          .arg(VaultController.vaultNameOf(removePinWindow.vaultFile, VaultController.vaultNamesRevision))
                    wrapMode: Text.Wrap
                }
            }
            // Rename…: the name this computer shows for the vault; its file
            // stays as it is (the owner, D-084).
            DialogWindow {
                id: renameWindow
                fitsContent: true
                objectName: "renameVaultWindow"
                memoryName: "renameVault"
                transientParent: settingsWindow
                property string vaultFile: ""
                title: qsTr("Rename vault")
                standardButtons: CStandardButton.Ok | CStandardButton.Cancel
                Component.onCompleted: renameWindow.standardButton(CStandardButton.Ok).text = Qt.binding(() => qsTr("Rename"))
                function ask(chosen) {
                    vaultFile = chosen
                    vaultNameField.text = VaultController.vaultNameOf(chosen, VaultController.vaultNamesRevision)
                    open()
                    vaultNameField.forceActiveFocus()
                    vaultNameField.selectAll()
                }
                CTextField {
                    id: vaultNameField
                    objectName: "vaultNameField"
                    Layout.fillWidth: true
                    onAccepted: renameWindow.accept()
                }
                // Then its password; it is synced first and renamed (the owner, D-086).
                onAccepted: {
                    renameAsk.newName = vaultNameField.text
                    renameAsk.askVault(vaultFile)
                }
            }
            AskWindow {
                id: renameAsk
                objectName: "renameAskWindow"
                transientParent: settingsWindow
                typedOnly: true
                action: "rename"
                property string newName: ""
                onRight: function(file) {
                    accept()
                    moveStatus.start(file, "rename")
                    VaultController.renameVault(file, newName)
                }
            }
            AskWindow {
                id: moveAsk
                objectName: "moveAskWindow"
                transientParent: settingsWindow
                typedOnly: true
                action: "move"
                onRight: function(file) {
                    accept()
                    moveStatus.start(file, "sync")
                    VaultController.prepareMove(file)
                }
            }
            // Move…: where to, then the file here or the WebDAV folder (D-060).
            StorageWindow {
                id: moveChoice
                objectName: "moveStorageWindow"
                transientParent: settingsWindow
                mode: "move"
                property string vaultFile: ""
                onChosen: function(storage) {
                    if (storage === "device") {
                        movePicker.vaultFile = moveChoice.vaultFile
                        movePicker.open()
                    } else if (storage === "googledrive") {
                        moveToDriveWindow.mode = "move"
                        moveToDriveWindow.moveVault = moveChoice.vaultFile
                        moveToDriveWindow.open()
                    } else {
                        moveWindow.mode = "move"
                        moveWindow.moveVault = moveChoice.vaultFile
                        moveWindow.open()
                    }
                }
            }
            FilePicker {
                id: movePicker
                property string vaultFile: ""
                memoryName: "SettingsWindow.movePicker"
                parentWindow: settingsWindow
                title: qsTr("Where should the vault be moved to?")
                saves: true
                defaultSuffix: "chronovault"
                nameFilters: [qsTr("Chrono Vault vaults (*.chronovault)")]
                onAccepted: {
                    moveStatus.start(movePicker.vaultFile, "move")
                    VaultController.moveVaultTo(movePicker.vaultFile, selectedFile)
                }
            }
            DialogWindow {
                id: moveStatus
                fitsContent: true // only asks: as tall as its text (D-079)
                objectName: "moveStatusWindow"
                memoryName: "moveVault2"
                transientParent: settingsWindow
                property string vaultFile: ""
                property bool busy: false
                property string problem: ""
                // "sync" before Move's where to, "move", or "rename" (D-086).
                property string step: "move"
                title: step === "rename" ? qsTr("Rename the vault") : qsTr("Move the vault")
                standardButtons: CStandardButton.Close
                function start(file, what) {
                    vaultFile = file
                    step = what
                    problem = ""
                    busy = true
                    open()
                }
                Connections {
                    target: VaultController
                    function onMoveReady(file) {
                        if (!moveStatus.busy || moveStatus.step !== "sync")
                            return
                        moveStatus.busy = false
                        moveStatus.accept()
                        moveChoice.vaultFile = file
                        moveChoice.open()
                    }
                    function onMoveDone(ok, problem) {
                        if (!moveStatus.busy)
                            return
                        moveStatus.busy = false
                        if (ok)
                            moveStatus.accept()
                        else
                            moveStatus.problem = problem
                    }
                }
                CExactColumn {
                    gap: 8 * CScale.factor
                    Layout.fillWidth: true
                    CText {
                        visible: moveStatus.busy
                        readonly property string name: VaultController.vaultNameOf(moveStatus.vaultFile, VaultController.vaultNamesRevision)
                        text: moveStatus.step === "sync" ? qsTr("Synchronizing “%1”…").arg(name)
                              : moveStatus.step === "rename" ? qsTr("Renaming “%1”…").arg(name)
                              : qsTr("Moving “%1”…").arg(name)
                        wrapMode: Text.Wrap
                        Layout.fillWidth: true
                    }
                    CText {
                        objectName: "moveProblem"
                        visible: moveStatus.problem !== ""
                        text: moveStatus.problem
                        color: CStyle.colours.textAlarm
                        wrapMode: Text.Wrap
                        Layout.fillWidth: true
                    }
                }
            }
            WebDavWindow {
                id: moveWindow
                objectName: "moveToWebDavWindow"
                transientParent: settingsWindow
            }
            GoogleDriveWindow {
                id: moveToDriveWindow
                objectName: "moveToGoogleDriveWindow"
                transientParent: settingsWindow
            }
            // Find vault…: where it is now, then its password; taken only
            // when it is the same vault (the owner, D-086).
            QtObject {
                id: findFlow
                property string vaultFile: ""
                property bool thenOpen: false
                property string storage: ""
                property var candidate: ""
            }
            StorageWindow {
                id: findChoice
                objectName: "findStorageWindow"
                transientParent: settingsWindow
                mode: "find"
                onChosen: function(storage) {
                    findFlow.storage = storage
                    if (storage === "device") {
                        findPicker.open()
                    } else if (storage === "googledrive") {
                        findOnDriveWindow.mode = "find"
                        findOnDriveWindow.moveVault = findFlow.vaultFile
                        findOnDriveWindow.open()
                    } else {
                        findOnWebDavWindow.mode = "find"
                        findOnWebDavWindow.moveVault = findFlow.vaultFile
                        findOnWebDavWindow.open()
                    }
                }
            }
            FilePicker {
                id: findPicker
                memoryName: "SettingsWindow.findPicker"
                parentWindow: settingsWindow
                title: qsTr("Where is the vault now?")
                nameFilters: [qsTr("Chrono Vault vaults (*.chronovault)")]
                onAccepted: {
                    findFlow.candidate = selectedFile
                    findAsk.ask("", "")
                }
            }
            WebDavWindow {
                id: findOnWebDavWindow
                objectName: "findOnWebDavWindow"
                transientParent: settingsWindow
                onFindChosen: function(name) {
                    findFlow.candidate = name
                    findAsk.ask("", "")
                }
            }
            GoogleDriveWindow {
                id: findOnDriveWindow
                objectName: "findOnGoogleDriveWindow"
                transientParent: settingsWindow
                onFindChosen: function(name) {
                    findFlow.candidate = name
                    findAsk.ask("", "")
                }
            }
            AskWindow {
                id: findAsk
                objectName: "findAskWindow"
                transientParent: settingsWindow
                typedOnly: true
                action: "find"
                onRejected: {
                    findOnWebDavWindow.waitingFor = ""
                    findOnDriveWindow.waitingFor = ""
                }
                onEntered: function(text) {
                    accept()
                    findStatus.problem = ""
                    findStatus.busy = true
                    if (findFlow.storage === "device") {
                        findStatus.open()
                        VaultController.findVault(findFlow.vaultFile, findFlow.candidate, text)
                    } else if (findFlow.storage === "googledrive") {
                        VaultController.findGoogleDriveVault(findFlow.vaultFile, findFlow.candidate, text)
                    } else {
                        VaultController.findWebDavVault(findFlow.vaultFile, findFlow.candidate, text)
                    }
                }
            }
            DialogWindow {
                id: findStatus
                fitsContent: true
                objectName: "findStatusWindow"
                memoryName: "findVault"
                transientParent: settingsWindow
                property bool busy: false
                property string problem: ""
                title: qsTr("Find vault")
                standardButtons: CStandardButton.Close
                Connections {
                    target: VaultController
                    function onFindDone(ok, problem, file) {
                        if (!findStatus.busy)
                            return
                        findStatus.busy = false
                        if (ok) {
                            findStatus.close()
                            findOnWebDavWindow.close()
                            findOnDriveWindow.close()
                            if (findFlow.thenOpen)
                                VaultController.switchToVault(file)
                        } else if (findFlow.storage === "device") {
                            findStatus.problem = problem
                        }
                    }
                }
                CExactColumn {
                    gap: 8 * CScale.factor
                    Layout.fillWidth: true
                    CText {
                        visible: findStatus.busy
                        text: qsTr("Checking the vault...")
                        Layout.fillWidth: true
                    }
                    CText {
                        objectName: "findProblem"
                        visible: findStatus.problem !== ""
                        text: findStatus.problem
                        color: CStyle.colours.textAlarm
                        wrapMode: Text.Wrap
                        Layout.fillWidth: true
                    }
                }
            }
            // Forget…, Disconnect… and Delete…: first why it cannot be done
            // now, in the owner's order; only a locked vault goes on (D-060, D-083).
            DialogWindow {
                id: refusalWindow
                fitsContent: true // only says: as tall as its text (D-079)
                objectName: "refusalWindow"
                transientParent: settingsWindow
                property string action: "delete"
                property string storageName: ""
                property string vaultFile: ""
                property int refusal: 0
                title: action === "forget" ? qsTr("Forget the vault")
                       : action === "disconnect" ? qsTr("Disconnect from %1").arg(storageName)
                       : action === "move" ? qsTr("Move the vault")
                       : action === "rename" ? qsTr("Rename the vault")
                       : qsTr("Delete the vault")
                standardButtons: CStandardButton.Close
                CText {
                    objectName: "dialogText"
                    Layout.fillWidth: true
                    textFormat: Text.PlainText
                    readonly property string name: VaultController.vaultNameOf(refusalWindow.vaultFile, VaultController.vaultNamesRevision)
                    text: refusalWindow.refusal === 1
                          ? qsTr("“%1” is your primary vault and cannot be deleted while you have other vaults. To delete it, first make another vault primary with Make primary.").arg(name)
                          : (refusalWindow.refusal === 2 ? qsTr("The vault “%1” is currently open.").arg(name)
                                                         : qsTr("The vault “%1” is currently closed.").arg(name))
                            + " " + (refusalWindow.action === "forget" ? qsTr("The vault must be locked before it can be forgotten.")
                                     : refusalWindow.action === "disconnect" ? qsTr("The vault must be locked before it can be disconnected.")
                                     : refusalWindow.action === "move" ? qsTr("The vault must be locked before it can be moved.")
                                     : refusalWindow.action === "rename" ? qsTr("The vault must be locked before it can be renamed.")
                                     : qsTr("The vault must be locked before it can be deleted."))
                    wrapMode: Text.Wrap
                }
            }
            DeleteVaultWindow {
                id: deleteVaultWindow
                transientParent: settingsWindow
            }
            DialogWindow {
                id: forgetWindow
                fitsContent: true // only asks: as tall as its text (D-079)
                objectName: "forgetWindow"
                memoryName: "forgetVault2"
                transientParent: settingsWindow
                property string vaultFile: ""
                property bool onWebDav: false
                title: qsTr("Forget the vault")
                standardButtons: CStandardButton.Cancel
                // Continue next to Cancel, the default: Enter cancels (the owner, D-060).
                defaultButton: CStandardButton.Cancel
                ownAtRight: CButton {
                    objectName: "forgetContinue"
                    text: qsTr("Continue")
                    // Then the locked vault's password, in the standard
                    // dialog, where Forget acts (the owner, D-060).
                    onClicked: {
                        const file = forgetWindow.vaultFile
                        forgetWindow.accept()
                        if (settingsWindow.needsVaultPassword(file))
                            forgetAsk.askVault(file)
                        else
                            VaultController.forgetVault(file)
                    }
                }
                CText {
                    objectName: "dialogText"
                    Layout.fillWidth: true
                    // Its paragraphs half a line apart (D-082).
                    textFormat: Text.RichText
                    text: forgetWindow.paragraphs([
                        qsTr("Chrono Vault remembers every vault you have opened. If you no longer use a vault, you can tell Chrono Vault to forget it.") + " "
                          + (forgetWindow.onWebDav
                             ? qsTr("The vault in the remote location is not deleted, but the local copy on this computer is, together with any changes that are not synced yet.")
                             : qsTr("Nothing is deleted, only the name of the vault is removed from the list of vaults.")),
                        qsTr("Are you sure you want Chrono Vault to forget “%1”?").arg(VaultController.vaultNameOf(forgetWindow.vaultFile, VaultController.vaultNamesRevision))])
                    wrapMode: Text.Wrap
                }
            }
            // A locked vault: first the warning, then its password in the
            // standard dialog (the owner, D-060). A vault whose file is not
            // here: only the warning.
            AskWindow {
                id: forgetAsk
                objectName: "forgetAskWindow"
                transientParent: settingsWindow
                typedOnly: true
                action: "forget"
                onRight: function(file) {
                    VaultController.forgetVault(file)
                    accept()
                }
            }
            DialogWindow {
                id: disconnectWindow
                fitsContent: true // only asks: as tall as its text (D-079)
                objectName: "disconnectWindow"
                memoryName: "disconnectWebDav2"
                transientParent: settingsWindow
                property string vaultFile: ""
                property string storageName: ""
                title: qsTr("Disconnect from %1").arg(storageName)
                standardButtons: CStandardButton.Cancel
                // Continue next to Cancel, the default: Enter cancels (the owner, D-060).
                defaultButton: CStandardButton.Cancel
                ownAtRight: CButton {
                    objectName: "disconnectContinue"
                    text: qsTr("Continue")
                    // Then the locked vault's password, in the standard
                    // dialog, where Disconnect acts (the owner, D-060).
                    onClicked: {
                        const file = disconnectWindow.vaultFile
                        disconnectWindow.accept()
                        if (settingsWindow.needsVaultPassword(file))
                            disconnectAsk.askVault(file)
                        else
                            VaultController.disconnectVault(file)
                    }
                }
                CText {
                    objectName: "dialogText"
                    Layout.fillWidth: true
                    // Three paragraphs; Disconnect deletes nothing, on any storage (D-060).
                    textFormat: Text.RichText
                    text: disconnectWindow.paragraphs([
                        qsTr("Chrono Vault keeps a local copy of every vault that is stored in a remote location, like %1, so you can keep working while you are offline. Changes are synced automatically once your connection is restored.").arg(disconnectWindow.storageName),
                        qsTr("Disconnecting from the remote vault makes the local copy a separate individual vault. Both vaults continue to exist and nothing is deleted, but changes in one vault are no longer synced with the other vault."),
                        qsTr("This action cannot be undone. Are you sure you want to disconnect from “%1”?").arg(VaultController.vaultNameOf(disconnectWindow.vaultFile, VaultController.vaultNamesRevision))])
                    wrapMode: Text.Wrap
                }
            }
            AskWindow {
                id: disconnectAsk
                objectName: "disconnectAskWindow"
                transientParent: settingsWindow
                typedOnly: true
                action: "disconnect"
                onRight: function(file) {
                    VaultController.disconnectVault(file)
                    accept()
                }
            }
        }
    }

    CSettingsSection {
        id: categoriesSection
        title: qsTr("Categories")
        canRestoreDefaults: false
        CategoriesPage { Layout.fillWidth: true }
    }
    CSettingsSection {
        id: tagsSection
        title: qsTr("Tags")
        canRestoreDefaults: false
        TagsPage { Layout.fillWidth: true }
    }
    CSettingsSection {
        title: qsTr("Templates")
        canRestoreDefaults: false
        TemplatesPage { Layout.fillWidth: true }
    }

    // While another vault opens, nothing here reaches the vault shown (D-078).
    MouseArea {
        objectName: "settingsSwitchingShield"
        parent: settingsWindow.contentItem
        anchors.fill: parent
        z: 1000
        visible: VaultController.switching
        hoverEnabled: true
        acceptedButtons: Qt.AllButtons
        onWheel: function(wheel) { wheel.accepted = true }
        Keys.onPressed: function(event) { event.accepted = true }
        onVisibleChanged: if (visible) forceActiveFocus()
    }
}
