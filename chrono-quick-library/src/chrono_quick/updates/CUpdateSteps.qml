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
// CUpdateSteps.qml 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

// The windows of an update, one step after another: Update available, Downloading, Update downloaded, Installing and Update complete. A
// program makes one, in its main window. One that is found unasked waits without blocking and without taking the keyboard.
Item {
    id: steps
    property var window: Window.window
    readonly property CUpdater updater: CProgram.updater
    property bool isWaiting: false
    // The program was asked to end for the setup. When the person keeps it open, the downloaded update is offered again.
    property bool isLeaving: false
    // The step that the box shows.
    property int step: CUpdater.Idle
    readonly property bool isBusy: step === CUpdater.Downloading || step === CUpdater.Installing
    visible: false

    function offer(byHand) {
        if (byHand) {
            isWaiting = false
            step = updater.state
            // The quiet box of an earlier offer can be open already.
            if (box.visible) {
                box.block()
            } else {
                box.isBlocking = true
                box.open()
            }
            box.raise()
            box.requestActivate()
        } else if (!box.visible) {
            isWaiting = true
            offerWaiting()
        }
    }
    function offerWaiting() {
        if (!isWaiting || (updater.state !== CUpdater.Available && updater.state !== CUpdater.Installed
                           && updater.state !== CUpdater.Downloaded)) {
            isWaiting = false
            return
        }
        // Only while the main window is on the screen and no other window waits for an answer.
        if (!window || !window.visible || window.visibility === Window.Minimized || CWindowBlocker.current) {
            again.start()
            return
        }
        isWaiting = false
        step = updater.state
        box.isBlocking = false
        box.openQuietly()
    }
    function follow() {
        if (!box.visible)
            return // closed or put aside: only an offer brings it back
        const state = updater.state
        if (state === step)
            return
        if (![CUpdater.Available, CUpdater.Downloading, CUpdater.Downloaded, CUpdater.Installing, CUpdater.Installed].includes(state)) {
            box.finish(null)
            return
        }
        step = state
        // Every step after the first is a decision that is under way.
        box.block()
        if (box.active)
            Qt.callLater(box.focusFirst)
    }
    function tell(title, text) {
        said.title = title
        said.text = text
        said.open()
    }
    Timer { id: again; interval: 1000; onTriggered: steps.offerWaiting() }
    Connections {
        target: steps.updater
        function onOffered(byHand) { steps.offer(byHand) }
        function onStateChanged() { steps.follow() }
        function onQuitRequested() { steps.isLeaving = steps.updater.state === CUpdater.Downloaded }
    }
    CDialogBox {
        id: box
        readonly property string skip: qsTr("Skip This Update")
        readonly property string update: qsTr("Update")
        readonly property string stop: qsTr("Stop")
        readonly property string install: qsTr("Install")
        readonly property string restart: qsTr("Restart")
        readonly property string close_: steps.step === CUpdater.Installed ? qsTr("Later") : qsTr("Close")
        transientParent: steps.window
        type: steps.step === CUpdater.Downloaded ? CDialogBox.Confirmation : steps.step === CUpdater.Installed ? CDialogBox.Success : CDialogBox.Information
        title: ({[CUpdater.Downloading]: qsTr("Downloading update"), [CUpdater.Downloaded]: qsTr("Update downloaded"),
                 [CUpdater.Installing]: qsTr("Installing update"), [CUpdater.Installed]: qsTr("Update complete")})[steps.step] ?? qsTr("Update available")
        text: steps.updater ? steps.updater.message : ""
        leftButtons: steps.step === CUpdater.Available ? [skip] : []
        buttons: {
            const closing = {button: CStandardButton.Close, text: close_}
            switch (steps.step) {
            case CUpdater.Downloading: return [stop]
            case CUpdater.Downloaded: return [install, closing]
            case CUpdater.Installing: return [{button: CStandardButton.Cancel, enabled: steps.updater.canCancelInstall}]
            case CUpdater.Installed: return [restart, closing]
            default: return [update, closing]
            }
        }
        defaultButton: ({[CUpdater.Downloading]: stop, [CUpdater.Downloaded]: install, [CUpdater.Installing]: CStandardButton.Cancel,
                         [CUpdater.Installed]: restart})[steps.step] ?? update
        // Only Stop while it downloads, only Cancel while it installs: Esc and the title bar do nothing then.
        isClosable: !steps.isBusy
        mayClose: function(button) {
            switch (button) {
            case update:
                block()
                steps.updater.download()
                return false
            case install:
                block()
                steps.updater.install()
                return false
            case restart:
                steps.updater.restart()
                return false
            case CStandardButton.Cancel:
                // Gone too far to be cancelled: the box stays, and the button is grey from now on.
                if (!steps.updater.cancelInstall())
                    return false
                finish(null)
                steps.tell(qsTr("Installation cancelled"), qsTr("The installation has been cancelled.\nThe update has not been installed."))
                return false
            case stop:
                finish(null)
                steps.updater.stopDownload()
                steps.tell(qsTr("Download stopped"), qsTr("The download has been stopped.\nThe partially downloaded file has been removed."))
                return false
            }
            return true
        }
        onFinished: button => {
            if (button === skip)
                steps.updater.skipThisVersion()
            else if (steps.isLeaving) {
                steps.isLeaving = false
                steps.isWaiting = true
                again.start()
            } else if (button === CStandardButton.Close && steps.updater.state !== CUpdater.Installed)
                steps.updater.putAside()
        }
        CText {
            id: link
            readonly property string address: !steps.updater ? "" : steps.step === CUpdater.Available ? steps.updater.releasePage
                                              : steps.step === CUpdater.Downloaded ? CFiles.url(steps.updater.downloadFolder).toString() : ""
            visible: address !== ""
            textFormat: Text.StyledText
            wrapMode: Text.Wrap
            Layout.fillWidth: true
            text: "<a href=\"" + address + "\">" + (steps.step === CUpdater.Available ? qsTr("What is new in version %1 (on GitHub)").arg(steps.updater.newVersion)
                  : steps.updater ? qsTr("Saved in %1").arg(steps.updater.downloadFolder.replace(/&/g, "&amp;").replace(/</g, "&lt;")) : "") + "</a>"
            activeFocusOnTab: true
            Accessible.role: Accessible.Link
            Keys.onSpacePressed: Qt.openUrlExternally(address)
            onLinkActivated: address => Qt.openUrlExternally(address)
            Rectangle {
                visible: link.activeFocus
                anchors.fill: parent
                anchors.margins: -2
                color: "transparent"
                border.color: box.CStyle.colours.focusRing
            }
        }
        CProgressBar {
            visible: steps.isBusy
            indeterminate: steps.step === CUpdater.Installing
            value: steps.updater ? steps.updater.progress : 0
            Layout.fillWidth: true
        }
        CText {
            visible: text !== ""
            text: steps.updater ? steps.updater.problem : ""
            textFormat: Text.PlainText
            wrapMode: Text.Wrap
            Layout.fillWidth: true
        }
    }
    CDialogBox {
        id: said
        transientParent: steps.window
        buttons: [CStandardButton.Close]
    }
}
