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
#include "chrono_quick/regional_formats/c_formats.h"

#include "chrono_quick/program/c_program.h"
#include "chrono_quick/program/program_settings.h"
#include "chrono_quick/sections_window/c_settings_file.h"

#include <QEvent>
#include <QGuiApplication>
#include <QQmlEngine>
#include <QSettings>

// --- Version ------------------------------------------------------------
// c_formats.cpp 0.0.10

// --- Version history ----------------------------------------------------
// v0.0.10: A text of C++ shown in QML follows a change of language at once
// v0.0.2: Initial release

namespace chrono_quick {

namespace {

// The examples: a Saturday, the afternoon, and amounts that show every separator.
const QDate exampleDate(2026, 4, 25);
constexpr double exampleNumber = 1000000.0;

} // namespace

CFormats::CFormats(bool isPassing) : m_isPassing(isPassing)
{
    if (QSettings* settings = m_isPassing ? nullptr : programSettings())
        m_inUse.read(*settings);
    m_saved = m_inUse;
    qGuiApp->installEventFilter(this);
    // The names of the days and the months.
    connect(CProgram::instance(), &CProgram::textsChanged, this, [this] {
        ++m_revision;
        emit changed();
    });
}

CFormats* CFormats::instance()
{
    static CFormats* const formats = new CFormats(false);
    return formats;
}

CFormats* CFormats::create(QQmlEngine* engine, QJSEngine* script)
{
    Q_UNUSED(engine);
    Q_UNUSED(script);
    QQmlEngine::setObjectOwnership(instance(), QQmlEngine::CppOwnership);
    return instance();
}

bool CFormats::eventFilter(QObject* watched, QEvent* event)
{
    if (event->type() == QEvent::LocaleChange && watched == qGuiApp) {
        // The computer's own settings have changed: nothing the user has to save.
        m_saved.takeSystem();
        CRegionalFormats formats = m_inUse;
        formats.takeSystem();
        put(formats);
    }
    return false;
}

void CFormats::put(const CRegionalFormats& formats)
{
    m_inUse = formats;
    ++m_revision;
    emit changed();
}

QVariantMap CFormats::parts() const
{
    const CRegionalFormats::Values& values = m_inUse.values();
    return {{QStringLiteral("dateOrder"), static_cast<int>(values.dateOrder)},
            {QStringLiteral("dateSeparator"), values.dateSeparator},
            {QStringLiteral("dateFormat"), values.dateFormat},
            {QStringLiteral("longDateFormat"), values.longDateFormat},
            {QStringLiteral("is24Hour"), values.is24Hour},
            {QStringLiteral("thousands"), values.thousands},
            {QStringLiteral("decimal"), values.decimal},
            {QStringLiteral("currency"), values.currency},
            {QStringLiteral("currencyBefore"), values.currencyBefore},
            {QStringLiteral("currencySpace"), values.currencySpace},
            {QStringLiteral("firstDay"), static_cast<int>(values.firstDay)},
            {QStringLiteral("isMetric"), values.isMetric},
            {QStringLiteral("temperature"), static_cast<int>(values.temperature)}};
}

bool CFormats::isSupplied(Group group)
{
    return CRegionalFormats::isSupplied(static_cast<CRegionalFormats::Group>(group));
}

bool CFormats::followsSystem(Group group) const
{
    return m_inUse.followsSystem(static_cast<CRegionalFormats::Group>(group));
}

void CFormats::setFollowsSystem(Group group, bool follows)
{
    CRegionalFormats formats = m_inUse;
    formats.setFollowsSystem(static_cast<CRegionalFormats::Group>(group), follows);
    put(formats);
}

void CFormats::setPart(const QString& name, const QVariant& value)
{
    CRegionalFormats::Values values = m_inUse.values();
    if (name == QLatin1String("dateOrder")) {
        const auto order = static_cast<CRegionalFormats::DateOrder>(value.toInt());
        // Custom starts from the order and the separator on the screen, so the date stays as it was.
        if (order == CRegionalFormats::DateOrder::Custom && values.dateOrder != order)
            values.dateFormat = CRegionalFormats::orderFormat(values.dateOrder, values.dateSeparator);
        values.dateOrder = order;
    } else if (name == QLatin1String("dateSeparator")) {
        values.dateSeparator = value.toString();
    } else if (name == QLatin1String("dateFormat")) {
        values.dateFormat = value.toString();
    } else if (name == QLatin1String("longDateFormat")) {
        values.longDateFormat = value.toString();
    } else if (name == QLatin1String("is24Hour")) {
        values.is24Hour = value.toBool();
    } else if (name == QLatin1String("thousands")) {
        values.thousands = value.toString();
    } else if (name == QLatin1String("decimal")) {
        values.decimal = value.toString();
    } else if (name == QLatin1String("currency")) {
        values.currency = value.toString();
    } else if (name == QLatin1String("currencyBefore")) {
        values.currencyBefore = value.toBool();
    } else if (name == QLatin1String("currencySpace")) {
        values.currencySpace = value.toBool();
    } else if (name == QLatin1String("firstDay")) {
        values.firstDay = static_cast<Qt::DayOfWeek>(value.toInt());
    } else if (name == QLatin1String("isMetric")) {
        values.isMetric = value.toBool();
    } else if (name == QLatin1String("temperature")) {
        values.temperature = static_cast<CRegionalFormats::TemperatureUnit>(value.toInt());
    }
    CRegionalFormats formats = m_inUse;
    formats.setValues(values);
    put(formats);
}

QString CFormats::example(Group group, bool money) const
{
    switch (group) {
    case Date: return m_inUse.shortDate(exampleDate);
    case LongDate: return m_inUse.longDate(exampleDate);
    case Time: return m_inUse.time(QTime(14, 30));
    case Numbers: {
        const QString number = m_inUse.number(exampleNumber, 2);
        return money ? number + QStringLiteral("   ") + m_inUse.money(exampleNumber) : number;
    }
    case Measurement: return m_inUse.distance(10.0) + QStringLiteral(", ") + m_inUse.weight(5.0);
    case Temperature: return m_inUse.temperature(21.0);
    case FirstDay: break;
    }
    return {};
}

QStringList CFormats::letterNames()
{
    const QLocale names = CRegionalFormats::programLanguage();
    return {names.dayName(Qt::Monday, QLocale::ShortFormat), names.dayName(Qt::Monday, QLocale::LongFormat),
            names.monthName(1, QLocale::ShortFormat), names.monthName(1, QLocale::LongFormat)};
}

void CFormats::save()
{
    if (QSettings* settings = m_isPassing ? nullptr : programSettings())
        m_inUse.write(*settings);
    m_saved = m_inUse;
    emit changed();
}

void CFormats::revert()
{
    put(m_saved);
}

void CFormats::restoreDefaults(const QVariantList& shown)
{
    CRegionalFormats defaults;
    CRegionalFormats::Values values = m_inUse.values();
    if (shown.contains(static_cast<int>(Temperature)))
        values.temperature = defaults.values().temperature;
    for (const Group group : {Date, Time, Numbers, FirstDay, Measurement, Temperature}) {
        if (!shown.contains(static_cast<int>(group)) && !followsSystem(group))
            defaults.setFollowsSystem(static_cast<CRegionalFormats::Group>(group), false);
    }
    defaults.setValues(values);
    put(defaults);
}

QVariantMap CFormats::values() const
{
    CPassingSettings passing;
    m_inUse.write(passing.settings());
    return CSettingsFile::allOf(passing.settings());
}

void CFormats::use(const QVariantMap& values)
{
    CPassingSettings passing;
    CSettingsFile::putAll(values, passing.settings());
    CRegionalFormats formats;
    formats.read(std::as_const(passing).settings());
    put(formats);
}

} // namespace chrono_quick
