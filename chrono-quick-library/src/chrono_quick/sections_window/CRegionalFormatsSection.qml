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
// CRegionalFormatsSection.qml 0.0.26

// --- Version history ----------------------------------------------------
// v0.0.26: The letters of a format stand below the fields when there is no room beside them
// v0.0.25: The spacing standard: 6 between controls and lines under one another
// v0.0.14: Its fields are wider with larger text
// v0.0.2: Initial release

// The page Regional Formats: how the program writes dates, times, numbers and measurements. It shows only the groups the program uses.
CSettingsSection {
    id: page
    property var formats: CFormats
    // Of CFormats.Date, Time, Numbers, FirstDay, Measurement and Temperature.
    property var groups: [CFormats.Date, CFormats.Time, CFormats.Numbers, CFormats.FirstDay, CFormats.Measurement, CFormats.Temperature]
    property bool hasCurrency: true
    property bool hasLongDate: false
    readonly property var parts: page.formats.parts
    title: qsTr("Regional Formats")
    settings: page.formats
    function restoreDefaults() { page.formats.restoreDefaults(groups) }
    function follows(group) { return page.formats.revision >= 0 && page.formats.followsSystem(group) }
    function example(group) { return qsTr("Example: %1").arg(page.formats.revision >= 0 ? page.formats.example(group, hasCurrency) : "") }

    component Group: CGroupBox {
        id: box
        required property int group
        property bool hasExample: true
        default property alias inside: parts.data
        visible: page.groups.includes(group)
        Layout.fillWidth: true
        CExactColumn {
            width: parent.width
            gap: 6 * CScale.factor
            Follow { group: box.group }
            CExactColumn {
                id: parts
                gap: 6 * CScale.factor
                enabled: !page.follows(box.group)
                Layout.fillWidth: true
            }
            Example { group: box.group; visible: box.hasExample }
        }
    }
    component Follow: CTickBox {
        required property int group
        visible: page.formats.isSupplied(group)
        text: qsTr("Follow the system")
        checked: page.follows(group)
        onClicked: {
            page.formats.setFollowsSystem(group, checked)
            checked = Qt.binding(() => page.follows(group))
        }
    }
    component Example: CText {
        required property int group
        readonly property bool isLeftOutOfSearch: true
        text: page.example(group)
        textFormat: Text.PlainText
        wrapMode: Text.Wrap
        Layout.fillWidth: true
    }
    component Choice: CRadioButton {
        required property string part
        required property var value
        checked: page.parts[part] === value
        onClicked: {
            page.formats.setPart(part, value)
            checked = Qt.binding(() => page.parts[part] === value)
        }
    }
    // While a field that must hold something is empty, the last value stays in use; it is back when the field is left.
    component Field: CTextField {
        required property string part
        property bool mayBeEmpty: false
        property real wide: 48
        text: page.parts[part]
        Layout.preferredWidth: Math.round(wide * CScale.textGrowth * CScale.factor)
        onTextEdited: if (mayBeEmpty || text !== "") page.formats.setPart(part, text)
        onEditingFinished: text = Qt.binding(() => page.parts[part])
    }
    component PartHeading: CText {
        font.bold: true
        Layout.columnSpan: 2
        Layout.topMargin: 12 * CScale.factor
    }

    content: [
        CGroupBox {
            title: qsTr("Date")
            visible: page.groups.includes(CFormats.Date)
            Layout.fillWidth: true
            GridLayout {
                id: dateParts
                // Larger text, or the longer words of a language, can leave no room for the letters beside the fields.
                readonly property bool isStacked: width < fields.implicitWidth + legend.implicitWidth + 2 * columnSpacing
                width: parent.width
                columns: isStacked ? 1 : 3
                columnSpacing: 18 * CScale.factor
                rowSpacing: 18 * CScale.factor
                CExactColumn {
                    id: fields
                    objectName: "dateFields"
                    Layout.fillWidth: dateParts.isStacked
                    gap: 6 * CScale.factor
                    Layout.alignment: Qt.AlignTop
                    Follow { group: CFormats.Date }
                    GridLayout {
                        Layout.fillWidth: true
                        columns: 2
                        columnSpacing: 6 * CScale.factor
                        rowSpacing: 6 * CScale.factor
                        readonly property bool isCustom: page.parts.dateOrder === CFormats.CustomOrder
                        id: dates
                        PartHeading { text: qsTr("Short date") }
                        CText { text: qsTr("Order"); enabled: !page.follows(CFormats.Date) }
                        CDropDown {
                            enabled: !page.follows(CFormats.Date)
                            model: [qsTr("DD-MM-YYYY"), qsTr("MM-DD-YYYY"), qsTr("YYYY-MM-DD"), qsTr("Custom")]
                            currentIndex: page.parts.dateOrder
                            Accessible.name: qsTr("Order")
                            onActivated: index => {
                                page.formats.setPart("dateOrder", index)
                                currentIndex = Qt.binding(() => page.parts.dateOrder)
                            }
                            onModelChanged: currentIndex = Qt.binding(() => page.parts.dateOrder)
                        }
                        // With Custom the format takes the place of the separator, and the fields never move.
                        CText {
                            text: dates.isCustom ? qsTr("Format") : qsTr("Separator")
                            enabled: !page.follows(CFormats.Date)
                            Layout.minimumWidth: Math.max(implicitWidth, both.implicitWidth)
                            CText { id: both; visible: false; text: dates.isCustom ? qsTr("Separator") : qsTr("Format") }
                        }
                        Item {
                            implicitWidth: 160 * CScale.textGrowth * CScale.factor
                            // Narrower only where the frame has no room for it.
                            Layout.fillWidth: true
                            Layout.maximumWidth: implicitWidth
                            implicitHeight: separator.implicitHeight
                            enabled: !page.follows(CFormats.Date)
                            Field { id: separator; part: "dateSeparator"; visible: !dates.isCustom; width: 48 * CScale.textGrowth * CScale.factor; Accessible.name: qsTr("Separator") }
                            Field { part: "dateFormat"; visible: dates.isCustom; width: parent.width; Accessible.name: qsTr("Format") }
                        }
                        Example { group: CFormats.Date; Layout.columnSpan: 2 }
                        PartHeading { visible: page.hasLongDate; text: qsTr("Long date") }
                        CText { visible: page.hasLongDate; text: qsTr("Format"); enabled: !page.follows(CFormats.Date) }
                        Field {
                            visible: page.hasLongDate
                            enabled: !page.follows(CFormats.Date)
                            part: "longDateFormat"
                            wide: 160
                            Layout.fillWidth: true
                            Layout.maximumWidth: Layout.preferredWidth
                            Accessible.name: qsTr("Format")
                        }
                        Example { visible: page.hasLongDate; group: CFormats.LongDate; Layout.columnSpan: 2 }
                    }
                }
                Item { visible: !dateParts.isStacked; Layout.fillWidth: true }
                // The letters of a format with what they give, while there is a format to type.
                GridLayout {
                    id: legend
                    objectName: "dateLetters"
                    readonly property bool isLeftOutOfSearch: true
                    readonly property var names: { page.title; page.formats.revision; return page.formats.letterNames() }
                    // Beside the fields it keeps its room, so the group has one height.
                    opacity: !page.follows(CFormats.Date) && (dates.isCustom || page.hasLongDate) ? 1 : 0
                    visible: opacity > 0 || (page.hasLongDate && !dateParts.isStacked)
                    columns: 2
                    columnSpacing: 18 * CScale.factor
                    rowSpacing: 6 * CScale.factor
                    Layout.alignment: Qt.AlignTop
                    Repeater {
                        model: ["d", "1 \u2026 31", "dd", "01 \u2026 31", "ddd", legend.names[0], "dddd", legend.names[1], "m", "1 \u2026 12",
                                "mm", "01 \u2026 12", "mmm", legend.names[2], "mmmm", legend.names[3], "yy", "26", "yyyy", "2026"]
                        CText { required property string modelData; text: modelData }
                    }
                }
            }
        },
        Group {
            group: CFormats.Time
            title: qsTr("Time")
            Choice { part: "is24Hour"; value: false; text: qsTr("12-hour clock") }
            Choice { part: "is24Hour"; value: true; text: qsTr("24-hour clock") }
        },
        Group {
            group: CFormats.Numbers
            title: qsTr("Numbers")
            GridLayout {
                columns: 2
                columnSpacing: 6 * CScale.factor
                rowSpacing: 6 * CScale.factor
                CText { text: qsTr("Thousands separator") }
                Field { part: "thousands"; mayBeEmpty: true; Accessible.name: qsTr("Thousands separator") }
                CText { text: qsTr("Decimal separator") }
                Field { part: "decimal"; Accessible.name: qsTr("Decimal separator") }
                CText { visible: page.hasCurrency; text: qsTr("Currency") }
                Field { visible: page.hasCurrency; part: "currency"; wide: 72; Accessible.name: qsTr("Currency") }
                CText { visible: page.hasCurrency; text: qsTr("Currency position") }
                RowLayout {
                    visible: page.hasCurrency
                    spacing: 18 * CScale.factor
                    Choice { part: "currencyBefore"; value: true; text: qsTr("Before") }
                    Choice { part: "currencyBefore"; value: false; text: qsTr("After") }
                }
            }
            CTickBox {
                visible: page.hasCurrency
                text: qsTr("Space between currency and number")
                checked: page.parts.currencySpace
                onClicked: {
                    page.formats.setPart("currencySpace", checked)
                    checked = Qt.binding(() => page.parts.currencySpace)
                }
            }
        },
        Group {
            group: CFormats.FirstDay
            title: qsTr("First day of the week")
            hasExample: false
            Choice { part: "firstDay"; value: 6; text: qsTr("Saturday") }
            Choice { part: "firstDay"; value: 7; text: qsTr("Sunday") }
            Choice { part: "firstDay"; value: 1; text: qsTr("Monday") }
        },
        Group {
            group: CFormats.Measurement
            title: qsTr("Measurement system")
            Choice { part: "isMetric"; value: true; text: qsTr("Metric system") }
            Choice { part: "isMetric"; value: false; text: qsTr("Imperial system") }
        },
        Group {
            group: CFormats.Temperature
            title: qsTr("Temperature")
            Choice { part: "temperature"; value: 0; text: qsTr("Celsius") }
            Choice { part: "temperature"; value: 1; text: qsTr("Fahrenheit") }
            Choice { part: "temperature"; value: 2; text: qsTr("Kelvin") }
        }
    ]
}
