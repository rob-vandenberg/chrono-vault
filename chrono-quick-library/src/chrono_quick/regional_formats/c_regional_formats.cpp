// SPDX-License-Identifier: AGPL-3.0-only
//
// CRegionalFormats, how every Chrono program writes dates, times, numbers and measurements.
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

#include "chrono_quick/regional_formats/c_regional_formats.h"

#include <QCoreApplication>
#include <QDate>
#include <QSettings>
#include <QTime>

#include <algorithm>
#include <utility>
#include <cmath>

// --- Version ------------------------------------------------------------
// c_regional_formats.cpp 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Taken over from the library made with Qt Widgets


namespace chrono_quick {

namespace {

constexpr int halfDay = 12;
constexpr int moneyDecimals = 2;
constexpr int digitsInAGroup = 3;
constexpr double milesInAKilometre = 0.621371;
constexpr double poundsInAKilogram = 2.204623;

const CRegionalFormats::Group allGroups[] = {CRegionalFormats::Group::Date,     CRegionalFormats::Group::Time,
                                          CRegionalFormats::Group::Numbers,  CRegionalFormats::Group::FirstDay,
                                          CRegionalFormats::Group::Measurement, CRegionalFormats::Group::Temperature,
                                          CRegionalFormats::Group::LongDate};

// The group of the settings, and its name before 2.0.2.
const QString settingsGroup = QStringLiteral("regional-formats");
const QString oldSettingsGroup = QStringLiteral("localization");

QString key(const char *name, const QString &group = settingsGroup)
{
    return group + QLatin1Char('/') + QLatin1String(name);
}

bool hasKeysIn(const QSettings &settings, const QString &group)
{
    const QStringList keys = settings.allKeys();
    return std::any_of(keys.cbegin(), keys.cend(), [&group](const QString &each) { return each.startsWith(group + QLatin1Char('/')); });
}

const char *followKey(CRegionalFormats::Group group)
{
    switch (group) {
    case CRegionalFormats::Group::Date:
        return "date-follows-system";
    case CRegionalFormats::Group::Time:
        return "time-follows-system";
    case CRegionalFormats::Group::Numbers:
        return "numbers-follow-system";
    case CRegionalFormats::Group::FirstDay:
        return "first-day-follows-system";
    case CRegionalFormats::Group::Measurement:
        return "measurement-follows-system";
    case CRegionalFormats::Group::LongDate:
        return "long-date-follows-system";
    case CRegionalFormats::Group::Temperature:
        break;
    }
    return "temperature-follows-system";
}

// A date format without the words between quotes.
QString withoutQuotes(const QString &format)
{
    QString left;
    bool quoted = false;
    for (const QChar each : format) {
        if (each == QLatin1Char('\''))
            quoted = !quoted;
        else if (!quoted)
            left += each;
    }
    return left;
}

// The language of the names: empty until the program sets it.
QString &programLanguageCode()
{
    static QString code;
    return code;
}

// Qt's date format in the user's letters: its month M is written m. Qt's date formats have no minutes (m).
QString userFormat(const QString &qtFormat)
{
    QString user;
    bool quoted = false;
    for (const QChar each : qtFormat) {
        if (each == QLatin1Char('\''))
            quoted = !quoted;
        user += !quoted && each == QLatin1Char('M') ? QChar(QLatin1Char('m')) : each;
    }
    return user;
}

} // namespace

CRegionalFormats::CRegionalFormats(const QLocale &computer)
    : m_values(valuesOf(computer))
{
    for (const Group group : allGroups) {
        if (isSupplied(group))
            m_following.insert(static_cast<int>(group));
    }
}

CRegionalFormats::Values CRegionalFormats::valuesOf(const QLocale &computer)
{
    Values values;
    const QString date = withoutQuotes(computer.dateFormat(QLocale::ShortFormat));
    const qsizetype day = date.indexOf(QLatin1Char('d'));
    const qsizetype month = date.indexOf(QLatin1Char('M'));
    const qsizetype year = date.indexOf(QLatin1Char('y'));
    if (year >= 0 && year < month && year < day)
        values.dateOrder = DateOrder::YearMonthDay;
    else if (month >= 0 && month < day)
        values.dateOrder = DateOrder::MonthDayYear;
    // What stands between the first two parts.
    const auto isPart = [](QChar each) { return each == QLatin1Char('d') || each == QLatin1Char('M') || each == QLatin1Char('y'); };
    const auto from = std::find_if_not(std::find_if(date.cbegin(), date.cend(), isPart), date.cend(), isPart);
    const auto to = std::find_if(from, date.cend(), isPart);
    if (from != to)
        values.dateSeparator = QString(from, to - from);
    // A format of the user's own starts as the order and the separator.
    values.dateFormat = orderFormat(values.dateOrder, values.dateSeparator);
    if (const QString longDate = computer.dateFormat(QLocale::LongFormat); !longDate.isEmpty())
        values.longDateFormat = userFormat(longDate);
    values.is24Hour = !withoutQuotes(computer.timeFormat(QLocale::ShortFormat)).contains(QLatin1Char('a'), Qt::CaseInsensitive);
    values.thousands = computer.groupSeparator();
    values.decimal = computer.decimalPoint();
    if (const QString symbol = computer.currencySymbol(); !symbol.isEmpty())
        values.currency = symbol;
    const QString money = computer.toCurrencyString(1.0);
    const qsizetype symbol = money.indexOf(values.currency);
    const qsizetype digit = money.indexOf(computer.toString(1));
    if (symbol >= 0 && digit >= 0) {
        values.currencyBefore = symbol < digit;
        values.currencySpace = std::any_of(money.cbegin(), money.cend(), [](QChar each) { return each.isSpace(); });
    }
    const Qt::DayOfWeek first = computer.firstDayOfWeek();
    values.firstDay = first == Qt::Saturday || first == Qt::Sunday ? first : Qt::Monday;
    values.isMetric = computer.measurementSystem() == QLocale::MetricSystem;
    values.temperature = computer.measurementSystem() == QLocale::ImperialUSSystem ? TemperatureUnit::Fahrenheit : TemperatureUnit::Celsius;
    return values;
}

bool CRegionalFormats::isSupplied(Group group)
{
    return group != Group::Temperature;
}

bool CRegionalFormats::followsSystem(Group group) const
{
    return m_following.contains(static_cast<int>(group));
}

void CRegionalFormats::setFollowsSystem(Group group, bool follows, const QLocale &computer)
{
    for (const Group each : together(group)) {
        if (!follows || !isSupplied(each)) {
            m_following.remove(static_cast<int>(each));
            continue;
        }
        m_following.insert(static_cast<int>(each));
        copy(each, valuesOf(computer), m_values);
    }
}

QList<CRegionalFormats::Group> CRegionalFormats::together(Group group)
{
    if (group == Group::Date || group == Group::LongDate)
        return {Group::Date, Group::LongDate};
    return {group};
}

void CRegionalFormats::setValues(const Values &values)
{
    for (const Group group : allGroups) {
        if (!followsSystem(group))
            copy(group, values, m_values);
    }
}

void CRegionalFormats::takeSystem(const QLocale &computer)
{
    const Values values = valuesOf(computer);
    for (const Group group : allGroups) {
        if (followsSystem(group))
            copy(group, values, m_values);
    }
}

void CRegionalFormats::takeOverOldKeys(QSettings &settings)
{
    if (!hasKeysIn(settings, oldSettingsGroup))
        return;
    if (!hasKeysIn(settings, settingsGroup)) {
        const QString old = oldSettingsGroup + QLatin1Char('/');
        for (const QString &each : settings.allKeys()) {
            if (each.startsWith(old))
                settings.setValue(settingsGroup + QLatin1Char('/') + each.mid(old.size()), settings.value(each));
        }
    }
    settings.remove(oldSettingsGroup);
}

int CRegionalFormats::oldKeysTakenOver(const QSettings &given, const QSettings &taken)
{
    // read() takes the old keys only from a file without new ones.
    if (hasKeysIn(given, settingsGroup))
        return 0;
    const QString old = oldSettingsGroup + QLatin1Char('/');
    const QStringList keys = given.allKeys();
    return static_cast<int>(std::count_if(keys.cbegin(), keys.cend(), [&](const QString &each) {
        const QString now = settingsGroup + QLatin1Char('/') + each.mid(old.size());
        return each.startsWith(old) && taken.contains(now) && taken.value(now).toString() == given.value(each).toString();
    }));
}

void CRegionalFormats::read(QSettings &settings)
{
    takeOverOldKeys(settings);
    read(std::as_const(settings));
}

void CRegionalFormats::read(const QSettings &settings)
{
    const QString group = !hasKeysIn(settings, settingsGroup) && hasKeysIn(settings, oldSettingsGroup) ? oldSettingsGroup : settingsGroup;
    const auto key = [&group](const char *name) { return chrono_quick::key(name, group); };
    const auto text = [&settings, &key](const char *name, QString &into, bool mayBeEmpty) {
        const QString kept = settings.value(key(name), into).toString();
        if (mayBeEmpty || !kept.isEmpty())
            into = kept;
    };
    const auto yesNo = [&settings, &key](const char *name, bool &into) { into = settings.value(key(name), into).toBool(); };
    for (const Group each : allGroups) {
        // Before 7.0.88 each of the two dates followed by itself: when one had a format of its own, neither follows now,
        // and the other keeps the computer's values.
        if (isSupplied(each) && !settings.value(key(followKey(each)), true).toBool())
            setFollowsSystem(each, false);
    }
    Values own = m_values;
    const QString order = settings.value(key("date-order")).toString();
    if (order == QLatin1String("DMY"))
        own.dateOrder = DateOrder::DayMonthYear;
    else if (order == QLatin1String("MDY"))
        own.dateOrder = DateOrder::MonthDayYear;
    else if (order == QLatin1String("YMD"))
        own.dateOrder = DateOrder::YearMonthDay;
    else if (order == QLatin1String("custom"))
        own.dateOrder = DateOrder::Custom;
    text("date-separator", own.dateSeparator, false);
    text("date-format", own.dateFormat, false);
    text("long-date-format", own.longDateFormat, false);
    yesNo("24-hour-clock", own.is24Hour);
    text("thousands-separator", own.thousands, true);
    text("decimal-separator", own.decimal, false);
    text("currency", own.currency, false);
    yesNo("currency-before", own.currencyBefore);
    yesNo("currency-space", own.currencySpace);
    const int day = settings.value(key("first-day"), static_cast<int>(own.firstDay)).toInt();
    if (day == Qt::Saturday || day == Qt::Sunday || day == Qt::Monday)
        own.firstDay = static_cast<Qt::DayOfWeek>(day);
    yesNo("metric", own.isMetric);
    const QString unit = settings.value(key("temperature")).toString();
    if (unit == QLatin1String("C"))
        own.temperature = TemperatureUnit::Celsius;
    else if (unit == QLatin1String("F"))
        own.temperature = TemperatureUnit::Fahrenheit;
    else if (unit == QLatin1String("K"))
        own.temperature = TemperatureUnit::Kelvin;
    setValues(own);
}

void CRegionalFormats::write(QSettings &settings) const
{
    // Nothing is kept of a group that follows the computer; nothing under the old name either.
    settings.remove(settingsGroup);
    settings.remove(oldSettingsGroup);
    for (const Group group : allGroups) {
        if (followsSystem(group))
            continue;
        if (isSupplied(group))
            settings.setValue(key(followKey(group)), false);
        switch (group) {
        case Group::Date: {
            const char *order = m_values.dateOrder == DateOrder::DayMonthYear   ? "DMY"
                                : m_values.dateOrder == DateOrder::MonthDayYear ? "MDY"
                                : m_values.dateOrder == DateOrder::Custom       ? "custom"
                                                                                : "YMD";
            settings.setValue(key("date-order"), QString::fromLatin1(order));
            settings.setValue(key("date-separator"), m_values.dateSeparator);
            if (m_values.dateOrder == DateOrder::Custom)
                settings.setValue(key("date-format"), m_values.dateFormat);
            break;
        }
        case Group::LongDate:
            settings.setValue(key("long-date-format"), m_values.longDateFormat);
            break;
        case Group::Time:
            settings.setValue(key("24-hour-clock"), m_values.is24Hour);
            break;
        case Group::Numbers:
            settings.setValue(key("thousands-separator"), m_values.thousands);
            settings.setValue(key("decimal-separator"), m_values.decimal);
            settings.setValue(key("currency"), m_values.currency);
            settings.setValue(key("currency-before"), m_values.currencyBefore);
            settings.setValue(key("currency-space"), m_values.currencySpace);
            break;
        case Group::FirstDay:
            settings.setValue(key("first-day"), static_cast<int>(m_values.firstDay));
            break;
        case Group::Measurement:
            settings.setValue(key("metric"), m_values.isMetric);
            break;
        case Group::Temperature: {
            const char *unit = m_values.temperature == TemperatureUnit::Celsius ? "C" : m_values.temperature == TemperatureUnit::Fahrenheit ? "F" : "K";
            settings.setValue(key("temperature"), QString::fromLatin1(unit));
            break;
        }
        }
    }
}

QString CRegionalFormats::date(const QDate &date) const
{
    const QString day = date.toString(QStringLiteral("dd"));
    const QString month = date.toString(QStringLiteral("MM"));
    const QString year = date.toString(QStringLiteral("yyyy"));
    switch (m_values.dateOrder) {
    case DateOrder::DayMonthYear:
        return day + m_values.dateSeparator + month + m_values.dateSeparator + year;
    case DateOrder::MonthDayYear:
        return month + m_values.dateSeparator + day + m_values.dateSeparator + year;
    case DateOrder::Custom:
        return written(date, m_values.dateFormat);
    case DateOrder::YearMonthDay:
        break;
    }
    return year + m_values.dateSeparator + month + m_values.dateSeparator + day;
}

QString CRegionalFormats::longDate(const QDate &date) const
{
    return written(date, m_values.longDateFormat);
}

QString CRegionalFormats::toQtFormat(const QString &format)
{
    QString qt;
    bool quoted = false;
    for (const QChar each : format) {
        if (each == QLatin1Char('\''))
            quoted = !quoted;
        qt += !quoted && each == QLatin1Char('m') ? QChar(QLatin1Char('M')) : each;
    }
    return qt;
}

QString CRegionalFormats::orderFormat(DateOrder order, const QString &separator)
{
    const QString day = QStringLiteral("dd"), month = QStringLiteral("mm"), year = QStringLiteral("yyyy");
    switch (order) {
    case DateOrder::MonthDayYear:
        return month + separator + day + separator + year;
    case DateOrder::YearMonthDay:
        return year + separator + month + separator + day;
    case DateOrder::DayMonthYear:
    case DateOrder::Custom:
        break;
    }
    return day + separator + month + separator + year;
}

QString CRegionalFormats::written(const QDate &date, const QString &format)
{
    return programLanguage().toString(date, toQtFormat(format));
}

void CRegionalFormats::setProgramLanguage(const QString &code)
{
    programLanguageCode() = code;
}

QLocale CRegionalFormats::programLanguage()
{
    return programLanguageCode().isEmpty() ? QLocale() : QLocale(programLanguageCode());
}

QString CRegionalFormats::time(const QTime &time) const
{
    const QString minutes = QStringLiteral("%1").arg(time.minute(), 2, 10, QLatin1Char('0'));
    if (m_values.is24Hour)
        return QStringLiteral("%1:%2").arg(time.hour(), 2, 10, QLatin1Char('0')).arg(minutes);
    const int hour = time.hour() % halfDay == 0 ? halfDay : time.hour() % halfDay;
    const QString half = time.hour() < halfDay ? QCoreApplication::translate("CRegionalFormats", "AM") : QCoreApplication::translate("CRegionalFormats", "PM");
    return QStringLiteral("%1:%2 %3").arg(hour).arg(minutes, half);
}

QString CRegionalFormats::number(double number, int decimals) const
{
    const QString plain = QString::number(std::abs(number), 'f', decimals);
    const qsizetype point = plain.indexOf(QLatin1Char('.'));
    const QString whole = point < 0 ? plain : plain.left(point);
    QString grouped;
    for (qsizetype place = 0; place < whole.size(); ++place) {
        if (place > 0 && (whole.size() - place) % digitsInAGroup == 0)
            grouped += m_values.thousands;
        grouped += whole[place];
    }
    if (point >= 0)
        grouped += m_values.decimal + plain.mid(point + 1);
    const bool isZero = std::all_of(plain.cbegin(), plain.cend(), [](QChar each) { return each == QLatin1Char('0') || each == QLatin1Char('.'); });
    return number < 0 && !isZero ? QLatin1Char('-') + grouped : grouped;
}

QString CRegionalFormats::money(double amount) const
{
    const QString space = m_values.currencySpace ? QStringLiteral(" ") : QString();
    const QString written = number(amount, moneyDecimals);
    return m_values.currencyBefore ? m_values.currency + space + written : written + space + m_values.currency;
}

QString CRegionalFormats::distance(double kilometres) const
{
    return m_values.isMetric ? measure(kilometres) + QStringLiteral(" km") : measure(kilometres * milesInAKilometre) + QStringLiteral(" mi");
}

QString CRegionalFormats::weight(double kilograms) const
{
    return m_values.isMetric ? measure(kilograms) + QStringLiteral(" kg") : measure(kilograms * poundsInAKilogram) + QStringLiteral(" lb");
}

QString CRegionalFormats::temperature(double celsius) const
{
    constexpr double zeroInKelvin = 273.15;
    switch (m_values.temperature) {
    case TemperatureUnit::Celsius:
        return number(celsius, 0) + QStringLiteral(" \u00b0C");
    case TemperatureUnit::Fahrenheit:
        return number(celsius * 9 / 5 + 32, 0) + QStringLiteral(" \u00b0F");
    case TemperatureUnit::Kelvin:
        break;
    }
    return number(celsius + zeroInKelvin, 0) + QStringLiteral(" K");
}

void CRegionalFormats::copy(Group group, const Values &from, Values &to)
{
    switch (group) {
    case Group::Date:
        to.dateOrder = from.dateOrder;
        to.dateSeparator = from.dateSeparator;
        to.dateFormat = from.dateFormat;
        break;
    case Group::LongDate:
        to.longDateFormat = from.longDateFormat;
        break;
    case Group::Time:
        to.is24Hour = from.is24Hour;
        break;
    case Group::Numbers:
        to.thousands = from.thousands;
        to.decimal = from.decimal;
        to.currency = from.currency;
        to.currencyBefore = from.currencyBefore;
        to.currencySpace = from.currencySpace;
        break;
    case Group::FirstDay:
        to.firstDay = from.firstDay;
        break;
    case Group::Measurement:
        to.isMetric = from.isMetric;
        break;
    case Group::Temperature:
        to.temperature = from.temperature;
        break;
    }
}

// One decimal, left out when it is zero: 10 km, 6.2 mi, 11 lb.
QString CRegionalFormats::measure(double amount) const
{
    const double rounded = std::round(amount * 10) / 10;
    return number(rounded, rounded == std::round(rounded) ? 0 : 1);
}

} // namespace chrono_quick
