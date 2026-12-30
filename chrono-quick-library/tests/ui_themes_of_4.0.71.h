#pragma once

#include "chrono_quick/look/colour_table.h"
#include "chrono_quick/look/ui_theme_file.h"

#include <QString>

#include <optional>

// --- Version ------------------------------------------------------------
// ui_themes_of_4.0.71.h 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Taken over from the library made with Qt Widgets

// The built-in themes of 4.0.71, which never change. A test that names a colour, a link or an own colour takes these: the built-in themes
// of now get other values without a test to change.
inline QString pathOf4071(bool dark)
{
    return dark ? QStringLiteral(":/chrono_quick/ui-themes/ui-theme-dark-4.0.71.json") : QStringLiteral(":/chrono_quick/ui-themes/ui-theme-light-4.0.71.json");
}

inline chrono_quick::ColourTable themeOf4071(bool dark)
{
    QString problem;
    const std::optional<chrono_quick::ColourTable> theme = chrono_quick::loadUiTheme(pathOf4071(dark), &problem);
    if (!theme)
        qFatal("%s", qPrintable(problem));
    return *theme;
}
