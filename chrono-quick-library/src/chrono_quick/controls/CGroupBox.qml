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
// CGroupBox.qml 0.0.25

// --- Version history ----------------------------------------------------
// v0.0.25: 12 between the outline and what stands in it
// v0.0.4: Its content on whole pixels
// v0.0.2: Initial release

// A group of a settings page: its title above a filled frame.
T.GroupBox {
    id: control
    implicitWidth: Math.max(contentWidth + leftPadding + rightPadding, implicitLabelWidth + leftPadding + rightPadding)
    implicitHeight: contentHeight + topPadding + bottomPadding
    Layout.preferredWidth: CScale.whole(implicitWidth)
    Layout.preferredHeight: CScale.whole(implicitHeight)
    spacing: 6 * CScale.factor
    // From the outline, which is a pixel wide at every scale; on whole pixels, or the edges of what stands in it get lost.
    padding: 1 + Math.round(12 * CScale.factor)
    topPadding: padding + (title === "" ? 0 : Math.round(implicitLabelHeight + spacing))
    label: CText {
        width: control.width
        text: control.title
        font: control.font
        color: control.CStyle.colours.groupTitle
        elide: Text.ElideRight
    }
    background: Rectangle {
        y: control.topPadding - control.padding
        width: control.width
        height: control.height - y
        radius: 2 * CScale.factor
        color: control.CStyle.colours.groupBackground
        border.color: control.CStyle.colours.groupBorder
    }
}
