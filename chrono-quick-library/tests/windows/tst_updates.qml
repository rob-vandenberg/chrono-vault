import QtQuick
import QtTest
import Chrono.Quick

// The steps of an update: the offer, Skip This Update, the downloaded file, and the end of the install.
TestCase {
    id: test
    name: "Updates"
    when: windowShown
    visible: true
    width: 400
    height: 300
    CUpdateSteps { id: steps; window: test.Window.window }
    function button(name) {
        let found = null
        tryVerify(() => (found = Outside.itemWith(Outside.front(), "text", name)) !== null, 3000, name)
        return found
    }
    function test_1_theOfferSaysTheVersion() {
        Outside.offerUpdate("1.4.0")
        tryVerify(() => Outside.front() !== test.Window.window)
        compare(CProgram.updater.newVersion, "1.4.0")
        mouseClick(button("Skip This Update"))
        tryCompare(CProgram.updater, "state", CUpdater.Idle)
    }
    function test_2_afterTheDownloadItAsksToInstall() {
        Outside.offerUpdate("1.5.0")
        tryVerify(() => Outside.front() !== test.Window.window)
        Outside.downloaded(Outside.folder + "/chrono-example_1.5.0_amd64.deb")
        button("Install")
        Outside.installed(true)
        button("Restart")
        CProgram.updater.putAside()
    }
}
