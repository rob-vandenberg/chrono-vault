# Regional Formats

Regional Formats is the new name of what used to be called Localization: how dates, times, numbers, currency, measurements and temperatures are written. A program's own Localization section is this group.

```qml
CText { text: { CFormats.revision; return CFormats.date(file.modified) + "  " + CFormats.time(file.modified) } }
CText { text: { CFormats.revision; return CFormats.number(file.size / 1024, 1) + " KB" } }

CPreferencesWindow { CRegionalFormatsSection { groups: [CFormats.Date, CFormats.Time, CFormats.Numbers]; hasCurrency: false } }
```

1. **`CFormats`** (`src/chrono_quick/regional_formats/c_formats.h`) is the one object of the program: `date(when)`, `longDate(when)`, `time(when)` and `number(value, decimals)`. Reading `CFormats.revision` in a binding makes it follow a change at once.
2. **In C++**: `CFormats::instance()->formats()` is a `CRegionalFormats`, with `shortDate(QDate)`, `longDate(QDate)`, `time(QTime)`, `number()`, `money(amount)`, `distance(kilometres)`, `weight(kilograms)` and `temperature(celsius)`. The signal `CFormats::changed` tells that everything must be written again, also when the computer's own settings change. QML gets an amount, a distance, a weight or a temperature
   through a function of the program's own.
3. **Each group follows the computer's settings, or holds the user's own values**: Date, Time, Numbers, FirstDay, Measurement, Temperature. No computer says what it uses for temperature: that is guessed from its measurements.
4. **The page** `CRegionalFormatsSection` shows only the `groups` the program uses, an amount of money with the numbers unless `hasCurrency: false`, and the long date with `hasLongDate: true`. A program shows what it writes, and nothing else. Every change is in use in the whole program at once; the [Preferences window](preferences-window.md) keeps it.
5. **Dates.** The short date is written in an order with a separator, or, with the order Custom, in a format of the user's own. The long date is the computer's, or has a format of the user's own. The two follow the computer together, or neither does. A format has these letters: d dd ddd dddd, m mm mmm mmmm, yy yyyy; a capital M is taken too. The page shows what each one gives. Its examples use a fixed
   date, never today's.
6. **The names of the days and months** are in the language of the program, never in that of the computer. `CProgram` tells it at every change of language.
7. `parts` and `setPart(name, value)` are for a control of the program's own that changes one value, for example the first day of the week in a calendar. The names: `dateOrder`, `dateSeparator`, `dateFormat`, `longDateFormat`, `is24Hour`, `thousands`, `decimal`, `currency`, `currencyBefore`, `currencySpace`, `firstDay`, `isMetric`, `temperature`.
8. **A program that writes its numbers itself**, such as one with more digits than a `double` holds, takes the two signs in use: `CFormats.parts.thousands` and `CFormats.parts.decimal`, in C++ `formats().values().thousands` and `.decimal`. The library writes groups of three. `QLocale()` stays that of the computer: the library never changes it, so a program that must follow the computer in something else, such as groups of three and then two, still asks it there.

## The settings

They stand in the group `regional-formats/`; the names are in the [README](../README.md#the-settings-the-library-keeps). They are the same as in the Chrono C++ library, so a program that comes from there does nothing. Before version 2.0.2 of that library the group was called `localization/`: its keys are moved to the new names once, at the start, and removed. Where the new ones have values
already, those stay. An export of an older version is read from its old names as it is.

On Windows the computer's settings are those Qt reads from the system. Nothing here depends on touch.
