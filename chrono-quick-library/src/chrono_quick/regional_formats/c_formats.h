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

#include "chrono_quick/regional_formats/c_regional_formats.h"

#include <QDateTime>
#include <QObject>
#include <QVariantMap>
#include <QtQml/qqmlregistration.h>

// --- Version ------------------------------------------------------------
// c_formats.h 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

class QJSEngine;
class QQmlEngine;

namespace chrono_quick {

// The regional formats in use in the whole program (CRegionalFormats), for its windows and for the page Regional Formats. Every change is
// in use at once; save() keeps it. In a binding, read `revision` too, so that it is worked out again after a change.
class CFormats : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(int revision READ revision NOTIFY changed)
    Q_PROPERTY(bool hasChanges READ hasChanges NOTIFY changed)
    // The names of CRegionalFormats::Values.
    Q_PROPERTY(QVariantMap parts READ parts NOTIFY changed)

public:
    // In the order of CRegionalFormats.
    enum Group { Date, Time, Numbers, FirstDay, Measurement, Temperature, LongDate };
    Q_ENUM(Group)
    enum DateOrder { DayMonthYear, MonthDayYear, YearMonthDay, CustomOrder };
    Q_ENUM(DateOrder)

    // `isPassing`: one that reads and keeps no settings, for a page that only shows how it looks.
    explicit CFormats(bool isPassing);
    static CFormats* instance();
    static CFormats* create(QQmlEngine* engine, QJSEngine* script);

    const CRegionalFormats& formats() const { return m_inUse; }
    int revision() const { return m_revision; }
    bool hasChanges() const { return !(m_inUse == m_saved); }
    QVariantMap parts() const;

    Q_INVOKABLE static bool isSupplied(Group group);
    Q_INVOKABLE bool followsSystem(Group group) const;
    Q_INVOKABLE void setFollowsSystem(Group group, bool follows);
    // One of `parts`.
    Q_INVOKABLE void setPart(const QString& name, const QVariant& value);
    // What the page shows as an example of the group; `money` adds an amount to the numbers.
    Q_INVOKABLE QString example(Group group, bool money) const;
    // The names of the letters ddd, dddd, mmm and mmmm.
    Q_INVOKABLE static QStringList letterNames();

    Q_INVOKABLE QString date(const QDateTime& when) const { return m_inUse.shortDate(when.toLocalTime().date()); }
    Q_INVOKABLE QString longDate(const QDateTime& when) const { return m_inUse.longDate(when.toLocalTime().date()); }
    Q_INVOKABLE QString time(const QDateTime& when) const { return m_inUse.time(when.toLocalTime().time()); }
    Q_INVOKABLE QString number(double number, int decimals) const { return m_inUse.number(number, decimals); }

    Q_INVOKABLE void save();
    Q_INVOKABLE void revert();
    // `shown`: the groups the page shows; the others keep their values.
    Q_INVOKABLE void restoreDefaults(const QVariantList& shown);
    Q_INVOKABLE QVariantMap values() const;
    Q_INVOKABLE void use(const QVariantMap& values);

signals:
    void changed();

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    void put(const CRegionalFormats& formats);

    CRegionalFormats m_inUse;
    CRegionalFormats m_saved;
    int m_revision = 0;
    bool m_isPassing = false;
};

} // namespace chrono_quick
