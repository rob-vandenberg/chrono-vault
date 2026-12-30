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

#include <QBuffer>
#include <QFile>
#include <QGuiApplication>
#include <QImage>
#include <QList>
#include <QPainter>
#include <QSvgRenderer>
#include <QtEndian>

#include <cstdio>

// --- Version ------------------------------------------------------------
// make_ico.cpp 0.0.11

// --- Version history ----------------------------------------------------
// v0.0.11: Initial release

namespace {

QByteArray png(QSvgRenderer& renderer, int size)
{
    QImage image(size, size, QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::transparent);
    QPainter painter(&image);
    painter.setRenderHint(QPainter::Antialiasing);
    renderer.render(&painter);
    painter.end();
    QByteArray bytes;
    QBuffer buffer(&bytes);
    buffer.open(QIODevice::WriteOnly);
    image.save(&buffer, "PNG");
    return bytes;
}

template <typename Number>
void add(QByteArray& bytes, Number number)
{
    const Number little = qToLittleEndian(number);
    bytes.append(reinterpret_cast<const char*>(&little), sizeof little);
}

} // namespace

// A tool of the build, never installed: "make_ico <svg> <ico>" makes the icon of a Windows program from the one picture of the program.
int main(int argc, char* argv[])
{
    QGuiApplication application(argc, argv);
    if (argc != 3)
        return 2;
    QSvgRenderer renderer(QString::fromLocal8Bit(argv[1]));
    if (!renderer.isValid()) {
        std::fprintf(stderr, "make_ico: %s can't be read\n", argv[1]);
        return 1;
    }
    // The head, an entry of 16 bytes for each size, and then the pictures.
    const QList<int> sizes{16, 24, 32, 48, 64, 128, 256};
    constexpr quint32 headLength = 6;
    constexpr quint32 entryLength = 16;
    QByteArray head;
    QByteArray pictures;
    add<quint16>(head, 0);
    add<quint16>(head, 1);
    add<quint16>(head, static_cast<quint16>(sizes.size()));
    for (const int size : sizes) {
        const QByteArray picture = png(renderer, size);
        const auto side = static_cast<quint8>(size % 256); // 0 is 256
        add<quint8>(head, side);
        add<quint8>(head, side);
        add<quint16>(head, 0);
        add<quint16>(head, 1);
        add<quint16>(head, 32);
        add<quint32>(head, static_cast<quint32>(picture.size()));
        add<quint32>(head, headLength + entryLength * static_cast<quint32>(sizes.size()) + static_cast<quint32>(pictures.size()));
        pictures.append(picture);
    }
    QFile file(QString::fromLocal8Bit(argv[2]));
    return file.open(QIODevice::WriteOnly) && file.write(head + pictures) == head.size() + pictures.size() && file.flush() ? 0 : 1;
}
