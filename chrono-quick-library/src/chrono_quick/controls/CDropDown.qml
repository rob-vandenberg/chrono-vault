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

// --- Version ------------------------------------------------------------
// CDropDown.qml 0.0.25

// --- Version history ----------------------------------------------------
// v0.0.25: The scroll bar of a long list stands beside the rows
// v0.0.6: An "&" in a choice is shown
// v0.0.2: Initial release

// A dropdown: the choice made, and the list of choices below it, inside the window.
T.ComboBox {
    id: control
    implicitWidth: Math.max(implicitBackgroundWidth, (editable ? implicitContentWidth : widest * CScale.factor) + leftPadding + rightPadding)
    implicitHeight: Math.max(implicitBackgroundHeight, implicitContentHeight + topPadding + bottomPadding)
    Layout.preferredWidth: CScale.whole(implicitWidth)
    Layout.preferredHeight: CScale.whole(implicitHeight)
    // As wide as its widest choice.
    readonly property real widest: {
        let most = 0
        for (let index = 0; index < count; ++index)
            most = Math.max(most, CWindowTools.widthOf(textAt(index), font))
        return Math.ceil(most) + 4
    }
    padding: 4 * CScale.factor
    rightPadding: padding + (mirrored ? 0 : indicator.width)
    leftPadding: padding + (mirrored ? indicator.width : 0)
    hoverEnabled: true
    // The wheel over a page scrolls the page; it never changes a choice in passing.
    wheelEnabled: false
    delegate: CMenuItem {
        // A row is made before it stands in the list, so it doesn't get the colors of the window by itself.
        CStyle.colours: control.CStyle.colours
        required property var model
        required property int index
        width: ListView.view.width
        text: CMnemonics.escaped(control.textRole ? (model[control.textRole] ?? model.modelData?.[control.textRole] ?? "") : model.modelData ?? model.display ?? "")
        font.bold: control.currentIndex === index
        highlighted: control.highlightedIndex === index
        hoverEnabled: control.hoverEnabled
    }
    indicator: CArrow {
        x: control.mirrored ? 0 : control.width - width
        y: (control.height - height) / 2
        color: control.enabled ? control.CStyle.colours.buttonText : control.CStyle.colours.buttonTextDisabled
    }
    contentItem: CText {
        leftPadding: 2 * CScale.factor
        rightPadding: 2 * CScale.factor
        text: control.displayText
        font: control.font
        textFormat: Text.PlainText
        color: control.enabled ? control.CStyle.colours.buttonText : control.CStyle.colours.buttonTextDisabled
        verticalAlignment: Text.AlignVCenter
        elide: Text.ElideRight
        Accessible.ignored: true
    }
    background: CButtonPanel {
        implicitWidth: 120 * CScale.factor
        implicitHeight: (control.Window.window !== null && control.Window.window.dialogDesign === true ? 28 : 24) * CScale.factor
        pressed: control.down
        hovered: control.hovered
        focused: control.visualFocus || control.activeFocus
        visible: !control.flat || control.down
    }
    popup: T.Popup {
        id: list
        popupType: T.Popup.Item
        y: control.height
        width: Math.max(control.width, 40)
        // As tall as its list, at most what its window has room for; above the box when there is more room.
        height: Math.min(contentItem.implicitHeight + topPadding + bottomPadding, room)
        readonly property real room: control.Window.window ? control.Window.window.height - 2 * margins : 400
        margins: 6 * CScale.factor
        padding: 1
        // Beside the rows, never over them.
        readonly property real barRoom: bar.visible ? bar.width : 0
        rightPadding: padding + (Application.layoutDirection === Qt.RightToLeft ? 0 : barRoom)
        leftPadding: padding + (Application.layoutDirection === Qt.RightToLeft ? barRoom : 0)
        contentItem: ListView {
            clip: true
            implicitHeight: contentHeight
            model: control.delegateModel
            currentIndex: control.highlightedIndex
            highlightMoveDuration: 0
            boundsBehavior: Flickable.StopAtBounds
            T.ScrollBar.vertical: CScrollBar {
                id: bar
                parent: list.contentItem.parent
                x: Application.layoutDirection === Qt.RightToLeft ? list.padding : list.width - list.padding - width
                y: list.topPadding
                height: list.availableHeight
            }
        }
        background: CPopupPanel {}
        Connections {
            target: CScale
            enabled: list.visible && !(control.Window.window && control.Window.window.keepsMenusOpen === true)
            function onFocusWindowChanged() {
                if (CScale.focusWindow !== control.Window.window)
                    list.close()
            }
        }
    }
}
