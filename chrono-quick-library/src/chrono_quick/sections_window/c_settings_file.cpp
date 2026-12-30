// SPDX-License-Identifier: AGPL-3.0-only
//
// CSettingsFile, the file of Export and Import of the Preferences window of every Chrono program.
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


#include "chrono_quick/sections_window/c_settings_file.h"

#include <QJsonArray>
#include <QJsonObject>
#include <QStringList>

#include <algorithm>

// --- Version ------------------------------------------------------------
// c_settings_file.cpp 0.0.11

// --- Version history ----------------------------------------------------
// v0.0.11: A shortcut that is kept but can't be used here counts as skipped
// v0.0.2: Taken over from the library made with Qt Widgets


namespace chrono_quick {

namespace {

// The same for a number, for yes and no, and for their text.
QStringList comparable(const QVariant &value)
{
    return value.typeId() == QMetaType::QStringList || value.typeId() == QMetaType::QVariantList ? value.toStringList() : QStringList(value.toString());
}

} // namespace

CPassingSettings::CPassingSettings()
    : m_settings(m_folder.filePath(QStringLiteral("passing.ini")), QSettings::IniFormat)
{
}

QVariantMap CSettingsFile::values(const QJsonObject &part, int &skipped)
{
    QVariantMap values;
    for (auto each = part.begin(); each != part.end(); ++each) {
        const QJsonValue value = each.value();
        const auto isText = [](const QJsonValue &one) { return one.isString(); };
        const QJsonArray list = value.toArray();
        if (each.key().isEmpty() || value.isNull() || value.isObject() || (value.isArray() && !std::all_of(list.begin(), list.end(), isText)))
            ++skipped;
        else if (value.isArray())
            values.insert(each.key(), value.toVariant().toStringList());
        else
            values.insert(each.key(), value.toVariant());
    }
    return values;
}

QJsonObject CSettingsFile::part(const QSettings &settings)
{
    QJsonObject values;
    for (const QString &key : settings.allKeys())
        values.insert(key, QJsonValue::fromVariant(settings.value(key)));
    return values;
}

QVariantMap CSettingsFile::allOf(const QSettings &settings)
{
    QVariantMap values;
    for (const QString &key : settings.allKeys())
        values.insert(key, settings.value(key));
    return values;
}

void CSettingsFile::putAll(const QVariantMap &values, QSettings &settings)
{
    for (auto each = values.begin(); each != values.end(); ++each)
        settings.setValue(each.key(), each.value());
}

int CSettingsFile::countMissing(const QSettings &given, const QSettings &taken)
{
    const QStringList keys = given.allKeys();
    const QString shortcuts = QStringLiteral("shortcuts/");
    return static_cast<int>(std::count_if(keys.begin(), keys.end(), [&](const QString &key) {
        if (key.startsWith(keysBySign) || key.startsWith(unusedKeys))
            return false; // notes about the shortcuts, not shortcuts
        if (key.startsWith(shortcuts) && taken.contains(unusedKeys + key.mid(shortcuts.size())))
            return true;
        return !taken.contains(key) || comparable(given.value(key)) != comparable(taken.value(key));
    }));
}

} // namespace chrono_quick
