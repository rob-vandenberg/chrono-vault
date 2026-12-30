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
// CText.qml 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

// A text drawn at its size at 100% and enlarged by exactly the UI scaling: a font itself only comes in whole pixels, so 110% would
// draw 115%. Its paddings and its sizes are those seen on the screen.
Item {
    id: control
    property alias text: words.text
    property alias font: words.font
    property color color: enabled ? CStyle.colours.text : CStyle.colours.textDisabled
    property alias linkColor: words.linkColor
    property alias textFormat: words.textFormat
    property alias wrapMode: words.wrapMode
    property alias elide: words.elide
    property alias maximumLineCount: words.maximumLineCount
    property alias horizontalAlignment: words.horizontalAlignment
    property int verticalAlignment: Text.AlignTop
    property real padding: 0
    property real leftPadding: padding
    property real rightPadding: padding
    property real topPadding: padding
    property real bottomPadding: padding
    readonly property alias truncated: words.truncated
    readonly property alias lineCount: words.lineCount
    readonly property alias hoveredLink: words.hoveredLink
    readonly property real contentWidth: words.contentWidth * CScale.factor
    readonly property real contentHeight: words.contentHeight * CScale.factor
    signal linkActivated(string link)

    // Noted when the text says them: asked for inside a binding, a text works them out there and then, and the binding goes in a circle.
    property real wordsWidth: 0
    property real wordsHeight: 0
    implicitWidth: wordsWidth * CScale.factor + leftPadding + rightPadding
    implicitHeight: wordsHeight * CScale.factor + topPadding + bottomPadding
    baselineOffset: topPadding + words.baselineOffset * CScale.factor
    // A text that breaks never asks for its whole length on one line: a window would open that wide.
    Layout.preferredWidth: wrapMode === Text.NoWrap ? CScale.whole(implicitWidth)
                                                    : Math.min(CScale.whole(implicitWidth), 400 * CScale.factor)
    Layout.preferredHeight: CScale.whole(implicitHeight)

    Accessible.role: Accessible.StaticText
    Accessible.name: text

    // A layout gives whole pixels, so up to one too few is no reason to cut or break the text.
    function fit() {
        const own = (width - leftPadding - rightPadding) / CScale.factor
        words.width = own < wordsWidth && own > wordsWidth - 1.1 / CScale.factor ? wordsWidth : own
    }
    // A text that breaks grows in height with its room: after the layout that gave the room, never in the middle of it.
    onWidthChanged: wrapMode === Text.NoWrap ? fit() : Qt.callLater(fit)
    onWordsWidthChanged: fit()
    onLeftPaddingChanged: Qt.callLater(fit)
    onRightPaddingChanged: Qt.callLater(fit)

    T.Label {
        id: words
        x: control.leftPadding
        y: control.topPadding + (control.verticalAlignment === Text.AlignVCenter ? (control.height - control.implicitHeight) / 2
                                 : control.verticalAlignment === Text.AlignBottom ? control.height - control.implicitHeight : 0)
        scale: CScale.factor
        onScaleChanged: Qt.callLater(control.fit)
        transformOrigin: Item.TopLeft
        onImplicitWidthChanged: control.wordsWidth = implicitWidth
        onImplicitHeightChanged: control.wordsHeight = implicitHeight
        Component.onCompleted: {
            control.wordsWidth = implicitWidth
            control.wordsHeight = implicitHeight
            control.fit()
        }
        color: control.color
        linkColor: control.CStyle.colours.textLink
        Accessible.ignored: true
        onLinkActivated: link => control.linkActivated(link)
        HoverHandler {
            enabled: words.hoveredLink !== ""
            cursorShape: Qt.PointingHandCursor
        }
    }
}
