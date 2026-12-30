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
#include "chrono_quick/color_picker/c_colour_tools.h"

#include "chrono_quick/color_picker/hsv_colour.h"
#include "chrono_quick/look/c_colours.h"
#include "chrono_quick/look/c_scale.h"
#include "chrono_quick/look/ui_theme_file.h"
#include "chrono_quick/program/program_settings.h"

#include <QDrag>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMimeData>
#include <QPainter>
#include <QPixmap>
#include <QRegularExpression>
#include <QSettings>

// --- Version ------------------------------------------------------------
// c_colour_tools.cpp 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

namespace chrono_quick {

namespace {

constexpr int cells = 16;
constexpr int fieldValue = 200;
const QString key = QStringLiteral("colour-picker/custom-colours");

} // namespace

CColourTools::CColourTools(QObject* parent) : QObject(parent)
{
    const QSettings* settings = programSettings();
    const QStringList texts = settings != nullptr ? settings->value(key).toStringList() : QStringList();
    for (int cell = 0; cell < cells; ++cell) {
        const QColor colour = QColor::fromString(texts.value(cell));
        // A cell without a colour is white, as in every colour picker.
        m_custom.append(colour.isValid() ? colour : QColor(Qt::white));
    }
}

QColor CColourTools::ownColour(const char* name)
{
    static const QJsonObject colours = [] {
        QFile file(QStringLiteral(":/chrono_quick/picker-colors.json"));
        return file.open(QIODevice::ReadOnly) ? QJsonDocument::fromJson(file.readAll()).object() : QJsonObject();
    }();
    return QColor::fromString(colours.value(QLatin1String(name)).toString());
}

void CColourTools::setCustomColour(int cell, const QColor& colour)
{
    if (cell < 0 || cell >= cells)
        return;
    m_custom[cell] = colour;
    if (QSettings* settings = programSettings(); settings != nullptr) {
        QStringList texts;
        for (const QColor& each : std::as_const(m_custom))
            texts.append(each.name(QColor::HexArgb));
        settings->setValue(key, texts);
    }
    emit customColoursChanged();
}

QList<QColor> CColourTools::basicColours()
{
    QList<QColor> colours;
    for (int green = 0; green < 4; ++green) {
        for (int red = 0; red < 4; ++red) {
            for (int blue = 0; blue < 3; ++blue)
                colours.append(QColor(red * 255 / 3, green * 255 / 3, blue * 255 / 2));
        }
    }
    return colours;
}

QList<QColor> CColourTools::hues()
{
    QList<QColor> colours;
    for (int step = 0; step <= 6; ++step)
        colours.append(QColor::fromHsv((360 - step * 60) % 360, 255, fieldValue));
    return colours;
}

QVariantMap CColourTools::hsvOf(const QColor& colour)
{
    return HsvColour::of(colour).map();
}

QColor CColourTools::colourOf(const QVariantMap& hsv)
{
    return HsvColour::of(hsv).colour();
}

QString CColourTools::code(const QColor& colour)
{
    return uiThemeColourText(colour).toLower();
}

QVariant CColourTools::fromCode(const QString& text)
{
    QString digits = text.trimmed();
    if (digits.startsWith(QLatin1Char('#')))
        digits.remove(0, 1);
    static const QRegularExpression hex(QStringLiteral("^[0-9A-Fa-f]*$"));
    if (!hex.match(digits).hasMatch())
        return {};
    if (digits.size() == 3)
        digits = QString(digits[0]) + digits[0] + digits[1] + digits[1] + digits[2] + digits[2];
    if (digits.size() != 6 && digits.size() != 8)
        return {};
    const auto pair = [&digits](int at) { return digits.mid(at, 2).toInt(nullptr, 16); };
    return QColor(pair(0), pair(2), pair(4), digits.size() == 8 ? pair(6) : 255);
}

void CColourTools::drag(QQuickItem* source, const QColor& colour)
{
    auto* data = new QMimeData;
    data->setColorData(colour);
    data->setText(code(colour));
    const int side = qRound(30 * CScale::instance()->factor());
    QPixmap image(side, side / 2);
    image.fill(colour);
    QPainter painter(&image);
    painter.setPen(CColours::ofProgram()->fieldBorder());
    painter.drawRect(image.rect().adjusted(0, 0, -1, -1));
    painter.end();
    auto* drag = new QDrag(source);
    drag->setMimeData(data);
    drag->setPixmap(image);
    drag->exec(Qt::CopyAction);
}

} // namespace chrono_quick
