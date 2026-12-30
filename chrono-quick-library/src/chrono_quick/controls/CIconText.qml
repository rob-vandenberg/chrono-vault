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
import QtQuick.Controls.impl

// --- Version ------------------------------------------------------------
// CIconText.qml 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

// An icon and a text enlarged by exactly the UI scaling, as a button shows them: the icon alone, the text alone, or both beside each
// other. The letter after "&" is underlined while Alt is held.
Item {
    id: control
    property alias icon: picture.icon
    property string text
    property alias font: words.font
    property color color: CStyle.colours.text
    property real spacing: 0
    property bool mirrored: false
    property int display: IconLabel.TextBesideIcon
    property int alignment: Qt.AlignCenter

    readonly property bool hasIcon: display !== IconLabel.TextOnly && picture.implicitWidth > 0
    readonly property bool hasText: display !== IconLabel.IconOnly && text !== ""
    readonly property real gap: hasIcon && hasText ? spacing : 0
    readonly property real iconWidth: hasIcon ? Math.min(picture.implicitWidth, width) : 0
    readonly property real textWidth: hasText ? Math.max(0, Math.min(words.shownWidth, width - iconWidth - gap)) : 0
    readonly property real start: (alignment & Qt.AlignHCenter) ? (width - iconWidth - gap - textWidth) / 2
                                  : ((alignment & Qt.AlignRight) !== 0) !== mirrored ? width - iconWidth - gap - textWidth : 0
    implicitWidth: (hasIcon ? picture.implicitWidth : 0) + gap + (hasText ? words.shownWidth : 0)
    implicitHeight: Math.max(hasIcon ? picture.implicitHeight : 0, hasText ? words.shownHeight : 0)

    IconLabel {
        id: picture
        visible: control.hasIcon
        display: IconLabel.IconOnly
        color: control.color
        width: control.iconWidth
        height: Math.min(implicitHeight, control.height)
        // A picture begins at a whole pixel, so it stays sharp.
        x: Math.round(control.mirrored ? control.start + control.textWidth + control.gap : control.start)
        y: Math.round((control.height - height) / 2)
    }
    IconLabel {
        id: words
        readonly property real shownWidth: implicitWidth * CScale.factor
        readonly property real shownHeight: implicitHeight * CScale.factor
        visible: control.hasText
        display: IconLabel.TextOnly
        text: CMnemonics.shown(control.text, CMnemonics.areUnderlined && control.Window.active)
        color: control.color
        alignment: control.hasIcon ? Qt.AlignLeft : control.alignment
        mirrored: control.mirrored
        width: !control.hasIcon ? Math.max(control.width / CScale.factor, control.width > shownWidth - 1.1 ? implicitWidth : 0)
               : control.textWidth > shownWidth - 1.1 ? implicitWidth : control.textWidth / CScale.factor
        height: control.height / CScale.factor
        scale: CScale.factor
        transformOrigin: Item.TopLeft
        x: !control.hasIcon ? 0 : control.mirrored ? control.start : control.start + control.iconWidth + control.gap
    }
}
