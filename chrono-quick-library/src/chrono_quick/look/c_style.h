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

#include "chrono_quick/look/c_colours.h"

#include <QQuickAttachedPropertyPropagator>
#include <QtQml/qqml.h>

// --- Version ------------------------------------------------------------
// c_style.h 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

namespace chrono_quick {

// CStyle.colours: the colours a control is painted with. They pass from a window to everything in it, its menus and dropdown lists
// too. A window given a table of its own (CStyle.colours: ...) keeps it when the program changes its theme.
class CStyle : public QQuickAttachedPropertyPropagator
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("CStyle is only attached")
    QML_ATTACHED(CStyle)

    Q_PROPERTY(chrono_quick::CColours* colours READ colours WRITE setColours RESET resetColours NOTIFY coloursChanged)

public:
    explicit CStyle(QObject* parent = nullptr);

    static CStyle* qmlAttachedProperties(QObject* object);

    CColours* colours() const { return m_colours; }
    void setColours(CColours* colours);
    void resetColours();

signals:
    void coloursChanged();

protected:
    void attachedParentChange(QQuickAttachedPropertyPropagator* newParent, QQuickAttachedPropertyPropagator* oldParent) override;

private:
    void inherit(CColours* colours);
    void pass(CColours* colours);

    CColours* m_colours;
    bool m_isOwn = false;
};

} // namespace chrono_quick
