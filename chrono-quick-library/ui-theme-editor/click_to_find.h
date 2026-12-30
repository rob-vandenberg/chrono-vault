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
#pragma once

#include <QObject>

// --- Version ------------------------------------------------------------
// click_to_find.h 0.0.18

// --- Version history ----------------------------------------------------
// v0.0.18: The windows of a program too
// v0.0.3: Initial release

class QWindow;
class ThemeEditor;

// A click with the left button on an element of a sample window shows its colours in the editor; the element gets the click too. A
// sample window has "isSample", is one of the windows a program added to the editor, or belongs to such a window.
class ClickToFind : public QObject
{
    Q_OBJECT

public:
    explicit ClickToFind(ThemeEditor& editor);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    bool isSample(const QWindow* window) const;

    ThemeEditor& m_editor;
};
