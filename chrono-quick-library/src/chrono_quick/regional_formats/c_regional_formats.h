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

#pragma once

#include <QList>
#include <QLocale>
#include <QSet>
#include <QString>

class QDate;
class QSettings;
class QTime;

// --- Version ------------------------------------------------------------
// c_regional_formats.h 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Taken over from the library made with Qt Widgets


namespace chrono_quick {

// How dates, times, numbers, amounts of money, measurements and temperatures are written (cpp-application-requirements.md,
// section 13). Each group of values follows the computer's own settings, or is the user's.
class CRegionalFormats
{
public:
    // In the order of the Regional Formats page. LongDate is a part of Date, which a program shows when it asks for it
    // (CRegionalFormatsSection::Shown::hasLongDate). The two dates follow the computer together, or neither does (D-081).
    enum class Group { Date, Time, Numbers, FirstDay, Measurement, Temperature, LongDate };
    // Custom: the short date in the format of the user's own (Values::dateFormat).
    enum class DateOrder { DayMonthYear, MonthDayYear, YearMonthDay, Custom };
    enum class TemperatureUnit { Celsius, Fahrenheit, Kelvin };

    struct Values {
        DateOrder dateOrder = DateOrder::DayMonthYear;
        QString dateSeparator = QStringLiteral("-");
        // Date formats in the letters the user writes (toQtFormat): d dd ddd dddd, m mm mmm mmmm, yy yyyy.
        QString dateFormat = QStringLiteral("dd-mm-yyyy");          // the short date with Custom
        QString longDateFormat = QStringLiteral("dddd d mmmm yyyy");  // the long date
        bool is24Hour = true;
        QString thousands = QStringLiteral(",");
        QString decimal = QStringLiteral(".");
        QString currency = QStringLiteral("$");
        bool currencyBefore = true;
        bool currencySpace = false;
        Qt::DayOfWeek firstDay = Qt::Monday;  // Saturday, Sunday or Monday
        bool isMetric = true;
        TemperatureUnit temperature = TemperatureUnit::Celsius;
        bool operator==(const Values &) const = default;
    };

    // Every group as right after the installation: following the computer, where it supplies the values.
    explicit CRegionalFormats(const QLocale &computer = QLocale::system());

    // The values a computer's settings give. It has none for temperature: that is guessed from its measurements.
    static Values valuesOf(const QLocale &computer);
    // Whether a computer supplies the values of the group.
    static bool isSupplied(Group group);

    const Values &values() const { return m_values; }
    bool followsSystem(Group group) const;
    // Following, the group takes the computer's values; no longer following, it keeps the values it has. Date and LongDate
    // go together, whichever of the two is given.
    void setFollowsSystem(Group group, bool follows, const QLocale &computer = QLocale::system());
    // The user's own values, for the groups that do not follow the computer; the others keep the computer's.
    void setValues(const Values &values);
    // The computer's settings have changed: the groups that follow it take the new values.
    void takeSystem(const QLocale &computer = QLocale::system());

    // The group "regional-formats" of the settings: which groups follow the computer, and the user's own values.
    // With the program's own settings it first takes over what an older version kept under "localization", the old
    // name of the group (takeOverOldKeys).
    void read(QSettings &settings);
    // Without taking anything over: a settings file of an older version, which has only the old keys, is read from
    // those (an Import of an old export).
    void read(const QSettings &settings);
    void write(QSettings &settings) const;
    // Moves the values an older version kept under "localization" to "regional-formats", once, and removes the old
    // keys. Where "regional-formats" has values already, those stay and the old keys are only removed.
    static void takeOverOldKeys(QSettings &settings);
    // For an Import of a file of an older version, which has only the old keys: how many of its "localization" keys
    // are in use now under "regional-formats" with the same value. Those were taken over, not skipped.
    static int oldKeysTakenOver(const QSettings &given, const QSettings &taken);

    // The short date: in the order with the separator, or with Custom in the format of the user's own.
    QString date(const QDate &date) const;
    QString shortDate(const QDate &date) const { return this->date(date); }
    QString longDate(const QDate &date) const;
    // A date format in the user's letters as Qt reads it: the month is written m (a capital M is taken too), and Qt's
    // own M is the month; what stands between single quotes is left as it is. Qt writes the names in the language of
    // the program (setProgramLanguage).
    static QString toQtFormat(const QString &format);
    // The language the program shows, as its code (en_US): the days and months of a date are written in it, never in
    // the computer's language. A program sets it at the start and at every change of language, before its texts are
    // translated again. Until it is set, the names follow QLocale().
    static void setProgramLanguage(const QString &code);
    static QLocale programLanguage();
    // An order with its separator as a format of the user's own: where Custom starts.
    static QString orderFormat(DateOrder order, const QString &separator);
    QString time(const QTime &time) const;
    QString number(double number, int decimals) const;
    QString money(double amount) const;
    QString distance(double kilometres) const;
    QString weight(double kilograms) const;
    QString temperature(double celsius) const;

    bool operator==(const CRegionalFormats &) const = default;

private:
    // The group itself, and for one of the two dates the other one too.
    static QList<Group> together(Group group);
    static void copy(Group group, const Values &from, Values &to);
    static QString written(const QDate &date, const QString &format);
    QString measure(double amount) const;

    Values m_values;
    QSet<int> m_following;
};

} // namespace chrono_quick
