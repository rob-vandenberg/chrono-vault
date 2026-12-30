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

#include <QDirIterator>
#include <QFile>
#include <QHash>
#include <QRegularExpression>
#include <QStringList>

// --- Version ------------------------------------------------------------
// colours_in_code.h 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Taken over from the library made with Qt Widgets

// Finds every colour that is written in the code of a program: a colour of the interface belongs in a UI theme file. What is no colour of the
// interface, such as paper, a mask that nobody sees or the text of a document, is named in `allowed`: the file, below its folder, with
// words of the line it is about. A name there that fits nothing any more is reported too.
inline QStringList coloursInCode(const QString& folder, const QHash<QString, QStringList>& allowed)
{
    static const QRegularExpression colour(QStringLiteral(
        R"(\bQt::(?:black|white|red|green|blue|cyan|magenta|yellow|gray|lightGray|dark(?:Red|Green|Blue|Cyan|Magenta|Yellow|Gray))\b)"
        R"(|\bQColor(?:\s+\w+)?\s*[({]\s*(?:0x|\d|"|QStringLiteral|QLatin1String))"
        R"(|\bqRgba?\s*\(\s*(?:0x|\d))"
        R"(|\bQColor::(?:from|set)\w+\s*\(\s*(?:0x|\d|"|QStringLiteral|QLatin1String))"
        R"(|\bset(?:Rgb|Hsv|Hsl|NamedColor)\w*\s*\(\s*(?:0x|\d|"))"
        R"(|QColorConstants)"
        R"(|"[^"\n]*#(?:[0-9a-fA-F]{8}|[0-9a-fA-F]{6}|[0-9a-fA-F]{3})\b)"
        R"(|\b0x[0-9a-fA-F]{6}\b)"
        // In QML a colour can have a name.
        R"(|[cC]olou?r:\s*"(?!transparent")\w+")"));
    static const QRegularExpression remark(QStringLiteral(R"((?<!:)//.*$)"));
    QHash<QString, QStringList> open = allowed;
    QStringList found;
    QDirIterator files(folder, {QStringLiteral("*.cpp"), QStringLiteral("*.h"), QStringLiteral("*.qml")}, QDir::Files, QDirIterator::Subdirectories);
    while (files.hasNext()) {
        QFile file(files.next());
        const QString name = QDir(folder).relativeFilePath(file.fileName());
        if (!file.open(QIODevice::ReadOnly)) {
            found.append(name + QStringLiteral(": cannot be read"));
            continue;
        }
        const QStringList lines = QString::fromUtf8(file.readAll()).split(QLatin1Char('\n'));
        for (qsizetype i = 0; i < lines.size(); ++i) {
            QString line = lines.at(i);
            line.remove(remark);
            if (!line.contains(colour))
                continue;
            bool isAllowed = false;
            for (const QString& words : allowed.value(name)) {
                if (!line.contains(words))
                    continue;
                isAllowed = true;
                open[name].removeOne(words);
            }
            if (!isAllowed)
                found.append(QStringLiteral("%1:%2: %3").arg(name).arg(i + 1).arg(line.trimmed()));
        }
    }
    for (auto left = open.constBegin(); left != open.constEnd(); ++left) {
        for (const QString& words : left.value())
            found.append(QStringLiteral("%1: \"%2\" is allowed, but isn't there").arg(left.key(), words));
    }
    return found;
}
