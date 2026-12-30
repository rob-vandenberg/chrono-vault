import QtQuick
import QtQuick.Layouts
import QtTest
import Chrono.Quick

// A window with something of every kind that holds text.
CWindow {
    firstSize: Qt.size(1000, 700)
    property alias menu: menu
    property alias drop: drop
    property alias tip: tip
    property alias table: table
    property alias tree: tree
    property alias tab: tab
    property alias sign: sign
    ColumnLayout {
        anchors.fill: parent
        CMenuBar { CMenu { id: menu; title: "&File"; CMenuItem { text: "In the menu" } } }
        CTabBar { Layout.leftMargin: 300; CTabButton { id: tab; text: "In the tab" } CTabButton { text: "Another" } }
        RowLayout {
            Layout.leftMargin: 300
            CButton { text: "On the button"; CToolTip { id: tip; text: "In the tooltip"; delay: 0 } }
            CIconButton { id: sign; text: "?" }
            CTickBox { text: "At the tick box" }
            CDropDown { id: drop; model: ["In the list", "Second"] }
        }
        CTree { id: tree; Layout.preferredWidth: 300; Layout.fillHeight: true; nodes: [{key: "a", text: "In the tree"}] }
        CTable {
            id: table
            Layout.fillWidth: true
            Layout.fillHeight: true
            columns: [{title: "Name", role: "name"}, {title: "Number", role: "number", width: 80}]
            model: ListModel { ListElement { name: "In the table"; number: 12345678 } }
        }
    }
}
