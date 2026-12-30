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

#include <QColor>
#include <QObject>
#include <QQuickItem>
#include <QVariantMap>
#include <QtQml/qqmlregistration.h>

// --- Version ------------------------------------------------------------
// c_colour_tools.h 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

namespace chrono_quick {

// What the colour picker (CColourPicker) and other windows with colours ask.
class CColourTools : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    // The squares behind a see-through colour, and the cross in the colour field: the same in every theme.
    Q_PROPERTY(QColor chequerLight READ chequerLight CONSTANT)
    Q_PROPERTY(QColor chequerDark READ chequerDark CONSTANT)
    Q_PROPERTY(QColor cross READ cross CONSTANT)
    // The 16 colours the user keeps.
    Q_PROPERTY(QList<QColor> customColours READ customColours NOTIFY customColoursChanged)
    Q_PROPERTY(QList<QColor> basicColours READ basicColours CONSTANT)
    Q_PROPERTY(QList<QColor> hues READ hues CONSTANT)

public:
    explicit CColourTools(QObject* parent = nullptr);

    static QColor chequerLight() { return ownColour("chequer_light"); }
    static QColor chequerDark() { return ownColour("chequer_dark"); }
    static QColor cross() { return ownColour("picker_cross"); }
    QList<QColor> customColours() const { return m_custom; }
    Q_INVOKABLE void setCustomColour(int cell, const QColor& colour);
    static QList<QColor> basicColours();
    // Red over magenta, blue, cyan, green and yellow to red again: the top of the colour field, at value 200.
    static QList<QColor> hues();

    // {hue, saturation, value, alpha}
    Q_INVOKABLE static QVariantMap hsvOf(const QColor& colour);
    Q_INVOKABLE static QColor colourOf(const QVariantMap& hsv);
    // "#rrggbb", or "#rrggbbaa" for a colour that is partly see-through, in lower case.
    Q_INVOKABLE static QString code(const QColor& colour);
    // Undefined when the text is no colour: three, six or eight hex digits, with or without "#".
    Q_INVOKABLE static QVariant fromCode(const QString& text);
    Q_INVOKABLE static bool isSame(const QColor& a, const QColor& b) { return a.rgba() == b.rgba(); }
    Q_INVOKABLE static bool isSameWithoutAlpha(const QColor& a, const QColor& b) { return a.rgb() == b.rgb(); }
    Q_INVOKABLE static QColor withAlpha(QColor colour, int alpha) { colour.setAlpha(alpha); return colour; }
    // Drags the colour from the item, to this program or another one.
    Q_INVOKABLE static void drag(QQuickItem* source, const QColor& colour);

signals:
    void customColoursChanged();

private:
    static QColor ownColour(const char* name);

    QList<QColor> m_custom;
};

} // namespace chrono_quick
