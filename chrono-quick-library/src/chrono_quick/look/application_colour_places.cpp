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
#include "chrono_quick/look/application_colour_places.h"

#include "chrono_quick/look/ui_theme_file.h"

#include <QHash>
#include <QJsonArray>
#include <QJsonDocument>
#include <QStringList>

#include <algorithm>

// --- Version ------------------------------------------------------------
// application_colour_places.cpp 0.0.19

// --- Version history ----------------------------------------------------
// v0.0.19: The part with the rows of an application
// v0.0.18: Initial release, from the editor's application_theme.cpp

namespace chrono_quick {

namespace {

// Walks through the text, value by value.
class ColourPlaces
{
public:
    explicit ColourPlaces(const QByteArray& text)
        : m_text(text)
    {
        // Some editors put a mark in front of UTF-8 text.
        if (m_text.startsWith("\xEF\xBB\xBF"))
            m_at = 3;
        readValue({});
    }

    const QList<ApplicationColourPlace>& found() const { return m_found; }
    QByteArray rows() const { return m_text.sliced(m_rowsFrom, m_rowsTo - m_rowsFrom); }

private:
    char here() const { return m_at < m_text.size() ? m_text.at(m_at) : '\0'; }

    void skipSpace()
    {
        while (here() == ' ' || here() == '\t' || here() == '\n' || here() == '\r')
            ++m_at;
    }

    QString readString()
    {
        const qsizetype from = m_at++;
        while (m_at < m_text.size() && here() != '"')
            m_at += here() == '\\' ? 2 : 1;
        ++m_at;
        return QJsonDocument::fromJson('[' + m_text.sliced(from, std::min(m_at, m_text.size()) - from) + ']').array().at(0).toString();
    }

    void readValue(const QStringList& path)
    {
        skipSpace();
        const qsizetype from = m_at;
        if (here() == '"') {
            readString();
            keep(path, from);
        } else if (here() == '{' || here() == '[') {
            const bool isObject = here() == '{';
            const char end = isObject ? '}' : ']';
            ++m_at;
            for (skipSpace(); here() != end && here() != '\0'; skipSpace()) {
                if (here() == ',') {
                    ++m_at;
                    continue;
                }
                QString name;
                if (isObject) {
                    name = readString();
                    skipSpace();
                    ++m_at;  // the colon
                }
                readValue(path + QStringList{name});
            }
            ++m_at;
        } else {
            while (here() != '\0' && !QByteArrayView(",]} \t\r\n").contains(here()))
                ++m_at;
        }
        if (path.size() == 2 && path.at(0) == QLatin1String(uiThemeSection) && path.at(1) == QLatin1String(applicationRowsPart)) {
            m_rowsFrom = from;
            m_rowsTo = m_at;
        }
    }

    void keep(const QStringList& path, qsizetype from)
    {
        if (path.size() < 3 || path.at(0) != QLatin1String(uiThemeSection))
            return;
        // "group" is the name of "applications" in a file from before 7.0.84.
        if (path.size() == 4 && path.at(1) == QLatin1String("applications"))
            keep(path.at(2) + QLatin1Char('/') + path.at(3), from);
        else if (path.size() == 3 && (path.at(1) == QLatin1String("applications") || path.at(1) == QLatin1String("group")))
            keep(path.at(2), from);
    }

    void keep(const QString& key, qsizetype from)
    {
        if (const auto known = m_turns.constFind(key); known != m_turns.constEnd()) {
            m_found[*known] = {key, from, m_at};
            return;
        }
        m_turns.insert(key, m_found.size());
        m_found.append({key, from, m_at});
    }

    QByteArray m_text;
    qsizetype m_at = 0;
    qsizetype m_rowsFrom = 0;
    qsizetype m_rowsTo = 0;
    QList<ApplicationColourPlace> m_found;
    QHash<QString, qsizetype> m_turns;
};

} // namespace

QList<ApplicationColourPlace> applicationColourPlaces(const QByteArray& text)
{
    return ColourPlaces(text).found();
}

QByteArray applicationRowsText(const QByteArray& text)
{
    return ColourPlaces(text).rows();
}

} // namespace chrono_quick
