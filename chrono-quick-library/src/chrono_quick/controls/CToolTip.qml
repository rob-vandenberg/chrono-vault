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

// --- Version ------------------------------------------------------------
// CToolTip.qml 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

// The words that show while the mouse rests on something.
T.ToolTip {
    id: control
    popupType: T.Popup.Item
    x: parent ? (parent.width - implicitWidth) / 2 : 0
    y: parent ? parent.height + 4 * CScale.factor : 0
    implicitWidth: Math.min(contentItem.implicitWidth, 400 * CScale.factor) + leftPadding + rightPadding
    implicitHeight: contentItem.implicitHeight + topPadding + bottomPadding
    margins: 6
    padding: 6 * CScale.factor
    delay: 600
    closePolicy: T.Popup.CloseOnEscape | T.Popup.CloseOnPressOutsideParent | T.Popup.CloseOnReleaseOutsideParent
    contentItem: CText {
        text: control.text
        font: control.font
        wrapMode: Text.Wrap
        color: control.CStyle.colours.tooltipText
    }
    background: CPopupPanel { color: CStyle.colours.tooltipBackground }
}
