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
// CSectionsWindow.qml 0.0.29

// --- Version history ----------------------------------------------------
// v0.0.29: The list and the window are 20 wider; no button in the row below is cut: those at the right go to the second row first
// v0.0.27: A list with a share of the room is never narrower than the buttons below it
// v0.0.25: The spacing standard: 18 beside the list, 6 between the buttons and below the search field
// v0.0.14: A higher message line with larger text, and the buttons in two rows where one has no room for them
// v0.0.11: Never wider in another language (D-041)
// v0.0.4: A row above the page takes no room while it shows nothing
// v0.0.2: Initial release

// A window with a list of sections on the left, the page of the open section on the right, and a row of buttons below. Above the list
// stands a search field: typing leaves the sections that match, opens the first and marks the words on its page. The field and the list
// are one: the field has the keyboard, and Up, Down, PgUp and PgDn go through the sections.
CDialogWindow {
    id: window
    // The sections, and the dialogs and other things without a place of their own that belong to the window.
    default property list<QtObject> things
    property var sections: Array.from(things).filter(each => each instanceof CSection)
    // -1 while a search finds nothing.
    property int currentSection: 0
    readonly property CSection shownSection: currentSection >= 0 && currentSection < sections.length ? sections[currentSection] : null
    property bool hasSearch: true
    property alias searchField: search
    // Says itself whether a section has the words: function(section, words). The pages are not searched then.
    property var finds: null
    // A sentence above the buttons, below the page; "messageHint" tells more.
    property string message
    property string messageHint
    // Buttons below the list, at the left below the page, and at the right.
    property alias listButtons: underList.data
    property alias pageButtons: underPage.data
    property alias rightButtons: atRight.data
    // What holds for every section: a row above the page, level with the search field.
    property alias abovePage: aboveRow.data
    // Keys as texts ("F3"), also of two in a row.
    property list<string> searchKeys: ["F3", "Ctrl+F"]
    property list<string> previousKeys: ["PgUp"]
    property list<string> nextKeys: ["PgDown"]
    // More keys of the program that work here, as CWindowKeys has them.
    property var otherKeys: []
    // The percentage of the room for the list and the page that the list gets, but never less than the buttons below it need; 0: 20 more
    // than its longest name or the buttons below it need.
    property real listShare: 0
    // The rows of the list, as {section, index, isParent, isDivider}.
    property var rows: []
    property var found: []
    buttons: []
    // The same in every language: its texts are not measured for it (D-041).
    readonly property real leastWidth: 780
    smallestSize: Qt.size(leastWidth, 420)
    firstSize: Qt.size(leastWidth, 600)
    firstItem: hasSearch ? search : list

    function setCurrent(index) {
        if (index < 0 || index >= sections.length)
            return
        // A section with sub-sections shows its first one.
        const child = sections.findIndex(each => each.parentSection === sections[index] && isListed(sections.indexOf(each)))
        currentSection = child >= 0 ? child : index
    }
    function open_(section) { setCurrent(sections.indexOf(section)) }
    function isListed(index) { return sections[index].isAvailable && (search.text.trim() === "" || found[index] === true) }
    function hasChildren(section) { return sections.some(each => each.parentSection === section && each.isAvailable) }
    // The next or previous section in the list; the keyboard is in the search field then.
    function step(by) {
        const open = rows.filter(row => !row.isDivider && !row.isParent).map(row => row.index)
        const at = open.indexOf(currentSection)
        const next = at < 0 ? (by > 0 ? 0 : open.length - 1) : at + by
        if (next >= 0 && next < open.length)
            currentSection = open[next]
        takeKeyboard()
    }
    function takeKeyboard() { (hasSearch ? search : list).forceActiveFocus() }
    function goToSearch() {
        if (!hasSearch)
            return
        search.forceActiveFocus()
        search.selectAll()
    }
    function has(index, words) {
        const section = sections[index]
        if (section.title.toLocaleLowerCase().includes(words.toLocaleLowerCase()))
            return true
        if (finds)
            return finds(section, words)
        return section.alsoFoundBy.some(name => name.toLocaleLowerCase().includes(words.toLocaleLowerCase()))
               || CPageSearch.matches(section.pageItem, words)
    }
    // Works out again what the list shows. "opens": the first section with the words opens.
    function look(opens) {
        const words = search.text.trim()
        if (words !== "") {
            const all = sections.map((section, index) => section.isAvailable && !hasChildren(section) && has(index, words))
            // The section above a found one shows too.
            sections.forEach((section, index) => {
                if (all[index] && section.parentSection)
                    all[sections.indexOf(section.parentSection)] = true
            })
            found = all
        }
        const list = []
        sections.forEach((section, index) => {
            if (!isListed(index))
                return
            if (section.hasDividerAbove && list.length > 0 && words === "")
                list.push({section: null, index: -1, isParent: false, isDivider: true})
            list.push({section: section, index: index, isParent: hasChildren(section), isDivider: false})
        })
        rows = list
        const open = list.filter(row => !row.isDivider && !row.isParent)
        if (open.length === 0) {
            currentSection = -1
        } else if (words !== "" && opens) {
            // The words as a whole name first, then as a whole text on a page.
            const exact = open.find(row => row.section.title.toLocaleLowerCase() === words.toLocaleLowerCase())
                          ?? (finds ? undefined : open.find(row => CPageSearch.matchesWhole(row.section.pageItem, words)))
                          ?? (finds ? open.find(row => row.section.title.toLocaleLowerCase().includes(words.toLocaleLowerCase())) : undefined)
            currentSection = (exact ?? open[0]).index
        } else if (!open.some(row => row.index === currentSection)) {
            currentSection = open[0].index
        }
        Qt.callLater(mark, opens)
    }
    property var marks: []
    function mark(goes) {
        for (const each of marks)
            each.destroy()
        marks = []
        const words = search.text.trim()
        if (words === "" || !shownSection || !visible)
            return
        const made = []
        let first = null
        for (const place of CPageSearch.places(shownSection.pageItem, words)) {
            first = first ?? place.item
            if (place.places === undefined)
                made.push(ring.createObject(place.item, {}))
            for (const at of place.places ?? [])
                made.push(patch.createObject(place.item, {x: at.x, y: at.y, width: at.width, height: at.height}))
        }
        marks = made
        if (goes && first)
            shownSection.show(first)
    }
    Component {
        id: patch
        Rectangle { z: -1; radius: 2; color: CStyle.colours.foundWords }
    }
    Component {
        id: ring
        Rectangle {
            anchors.fill: parent
            anchors.margins: -2
            z: 5
            radius: 4
            color: "transparent"
            border.width: 2
            border.color: Qt.alpha(CStyle.colours.foundWords, 1)
        }
    }
    onCurrentSectionChanged: { showOpen(); Qt.callLater(mark, false) }
    onRowsChanged: showOpen()
    function showOpen() {
        sections.forEach((section, index) => section.isOpen = index === currentSection)
        list.currentIndex = rows.findIndex(row => row.index === currentSection && !row.isDivider)
    }
    onOpened: look(false)
    onSectionsChanged: Qt.callLater(place)
    function place() {
        for (const section of sections) {
            section.parent = pages
            section.window = window
        }
        look(false)
    }
    Component.onCompleted: {
        for (const section of sections) {
            section.titleChanged.connect(() => Qt.callLater(look, false))
            section.isAvailableChanged.connect(() => Qt.callLater(look, false))
        }
        place()
    }
    CWindowKeys {
        window: window
        keys: {
            const all = []
            for (const key of window.searchKeys)
                all.push({keys: key, run: window.goToSearch})
            for (const key of window.previousKeys)
                all.push({keys: key, run: () => window.step(-1), isPage: key === "PgUp"})
            for (const key of window.nextKeys)
                all.push({keys: key, run: () => window.step(1), isPage: key === "PgDown"})
            return all.concat(window.otherKeys)
        }
    }

    contentGap: 0
    contents.data: [
        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 18 * CScale.factor
            CExactColumn {
                gap: 6 * CScale.factor
                Layout.fillHeight: true
                Layout.fillWidth: false
                Layout.preferredWidth: window.listWidth
                Layout.maximumWidth: window.listWidth
                CSearchField {
                    id: search
                    visible: window.hasSearch
                    Layout.fillWidth: true
                    Accessible.description: list.currentItem ? list.currentItem.text : ""
                    onTextEdited: window.look(true)
                    Keys.onUpPressed: window.step(-1)
                    Keys.onDownPressed: window.step(1)
                    // Enter after typed words is the end of the search, never the OK of the window.
                    Keys.onReturnPressed: event => event.accepted = text !== ""
                    Keys.onEnterPressed: event => event.accepted = text !== ""
                }
                Rectangle {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    color: window.CStyle.colours.sidebarBackground
                    border.color: window.CStyle.colours.listBorder
                    radius: 2 * CScale.factor
                    ListView {
                        id: list
                        anchors.fill: parent
                        anchors.margins: 1
                        clip: true
                        boundsBehavior: Flickable.StopAtBounds
                        highlightMoveDuration: 0
                        model: window.rows
                        activeFocusOnTab: !window.hasSearch
                        keyNavigationEnabled: false
                        Accessible.role: Accessible.List
                        Keys.onUpPressed: window.step(-1)
                        Keys.onDownPressed: window.step(1)
                        delegate: CListRow {
                            id: row
                            required property var modelData
                            readonly property CSection section: modelData.section
                            width: ListView.view.width - (bar.visible ? bar.width : 0)
                            height: modelData.isDivider ? 9 * CScale.factor : implicitHeight
                            text: section ? section.title : ""
                            enabled: !modelData.isDivider
                            verticalPadding: 3 * CScale.factor
                            leftPadding: (section && section.parentSection ? 20 : 6) * CScale.factor
                            rightPadding: (end.item ? end.width + 6 * CScale.factor : 0) + 6 * CScale.factor
                            font.bold: modelData.isParent
                            highlighted: ListView.isCurrentItem
                            focusPolicy: Qt.NoFocus
                            Accessible.role: Accessible.ListItem
                            onPressed: window.setCurrent(modelData.index)
                            onClicked: window.takeKeyboard()
                            Rectangle {
                                visible: row.modelData.isDivider
                                anchors.verticalCenter: parent.verticalCenter
                                x: 6 * CScale.factor
                                width: parent.width - 2 * x
                                height: 1
                                color: window.CStyle.colours.windowSeparator
                            }
                            Loader {
                                id: end
                                readonly property CSection section: row.section
                                anchors.right: parent.right
                                anchors.rightMargin: 6 * CScale.factor
                                anchors.verticalCenter: parent.verticalCenter
                                sourceComponent: row.section ? row.section.rowEnd : null
                            }
                        }
                        T.ScrollBar.vertical: CScrollBar { id: bar }
                    }
                    CText {
                        anchors.left: parent.left
                        anchors.right: parent.right
                        anchors.margins: 6 * CScale.factor
                        y: 6 * CScale.factor
                        visible: window.rows.length === 0
                        text: qsTr("Nothing found")
                        wrapMode: Text.Wrap
                        color: window.CStyle.colours.textSecondary
                    }
                }
            }
            ColumnLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                spacing: 0
                RowLayout {
                    id: aboveRow
                    visible: children.length > 0
                    Layout.fillWidth: true
                    // Only as high as what it shows; with nothing it takes no room, its distance to the page included.
                    Layout.fillHeight: false
                    Layout.bottomMargin: implicitHeight > 0 ? 6 * CScale.factor : 0
                    spacing: 6 * CScale.factor
                }
                Item {
                    id: pages
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                }
            }
        },
        Item {
            Layout.fillWidth: true
            Layout.preferredHeight: (24 + CScale.moreLine) * CScale.factor
            CText {
                id: messageLine
                anchors.left: parent.left
                anchors.leftMargin: window.listWidth + 18 * CScale.factor
                anchors.right: parent.right
                anchors.verticalCenter: parent.verticalCenter
                text: window.message
                elide: Text.ElideRight
                HoverHandler { id: over }
                CToolTip {
                    visible: over.hovered && text !== ""
                    text: window.messageHint !== "" ? window.messageHint : messageLine.truncated ? window.message : ""
                }
            }
        },
        RowLayout {
            id: firstRow
            Layout.fillWidth: true
            spacing: 0
            RowLayout {
                id: underList
                visible: children.length > 0
                spacing: 6 * CScale.factor
                Layout.minimumWidth: window.listWidth
                Layout.preferredWidth: window.listWidth
                Layout.maximumWidth: window.listWidth
                Layout.rightMargin: 18 * CScale.factor
            }
            RowLayout {
                id: underPage
                Layout.fillWidth: false
                spacing: 6 * CScale.factor
            }
            Item { Layout.fillWidth: true }
            RowLayout {
                id: atRight
                parent: window.isInTwoRows ? secondRow : firstRow
                Layout.fillWidth: false
                spacing: 6 * CScale.factor
            }
        },
        RowLayout {
            id: secondRow
            visible: window.isInTwoRows
            Layout.fillWidth: true
            Layout.topMargin: 6 * CScale.factor
            Item { Layout.fillWidth: true }
        }
    ]
    // Neither larger text nor another language makes the window wider: where the buttons have no room in one row, with 18 between those below
    // the page and those at the right, the last get a row of their own.
    readonly property real pageButtonsWidth: underPage.implicitWidth
    readonly property bool isInTwoRows: (underList.visible ? listWidth + 18 * CScale.factor : 0) + pageButtonsWidth
                                        + atRight.implicitWidth + 18 * CScale.factor > width - 2 * edge + 0.5
    // The names are measured, not the rows: a list that is searched keeps its width.
    readonly property real namesWidth: {
        CScale.factor
        let most = 0
        for (const section of sections) {
            most = Math.max(most, CWindowTools.widthOf(section.title, search.font) + (section.parentSection ? 14 : 0))
        }
        return (most + 6 + 6 + 2 + 18) * CScale.factor
    }
    // The buttons below the list are always whole.
    readonly property real listWidth: Math.round(listShare > 0 ? Math.max(underList.implicitWidth, (width - 2 * edge - 18 * CScale.factor) * listShare / 100)
                                                 : leastList)
    readonly property real leastList: Math.max(namesWidth, underList.implicitWidth, 130 * CScale.factor) + 20 * CScale.factor
}
