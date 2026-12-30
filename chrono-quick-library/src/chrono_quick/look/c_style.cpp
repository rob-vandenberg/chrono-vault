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

#include "chrono_quick/look/c_style.h"

// --- Version ------------------------------------------------------------
// c_style.cpp 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

namespace chrono_quick {

CStyle::CStyle(QObject* parent) : QQuickAttachedPropertyPropagator(parent), m_colours(CColours::ofProgram())
{
    initialize();
}

CStyle* CStyle::qmlAttachedProperties(QObject* object)
{
    return new CStyle(object);
}

void CStyle::setColours(CColours* colours)
{
    if (colours == nullptr) {
        resetColours();
        return;
    }
    m_isOwn = true;
    pass(colours);
}

void CStyle::resetColours()
{
    if (!m_isOwn)
        return;
    m_isOwn = false;
    const auto* above = qobject_cast<CStyle*>(attachedParent());
    pass(above != nullptr ? above->colours() : CColours::ofProgram());
}

void CStyle::inherit(CColours* colours)
{
    if (!m_isOwn)
        pass(colours);
}

void CStyle::pass(CColours* colours)
{
    if (colours == m_colours)
        return;
    m_colours = colours;
    const auto below = attachedChildren();
    for (QQuickAttachedPropertyPropagator* child : below) {
        if (auto* style = qobject_cast<CStyle*>(child))
            style->inherit(colours);
    }
    emit coloursChanged();
}

void CStyle::attachedParentChange(QQuickAttachedPropertyPropagator* newParent, QQuickAttachedPropertyPropagator* oldParent)
{
    Q_UNUSED(oldParent);
    if (const auto* above = qobject_cast<CStyle*>(newParent))
        inherit(above->colours());
}

} // namespace chrono_quick
