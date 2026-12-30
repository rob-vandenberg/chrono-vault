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

#include "application_rows.h"
#include "edited_theme.h"
#include "last_themes.h"

#include "chrono_quick/look/c_colours.h"
#include "chrono_quick/regional_formats/c_formats.h"

#include <QPointer>
#include <QStringList>
#include <QUndoStack>
#include <QVariantMap>
#include <QtQml/qqmlregistration.h>

#include <optional>

// --- Version ------------------------------------------------------------
// theme_editor.h 0.0.21

// --- Version history ----------------------------------------------------
// v0.0.21: A colour that the program that opened the editor no longer has is not shown
// v0.0.19: Several colours of an application in one row
// v0.0.18: A section for every application the theme has colours of, and the themes and the windows of a program that opens the editor
// v0.0.3: Initial release

class QJSEngine;
class QQmlEngine;
class QSettings;
class QWindow;
struct ClickedElement;
struct RoleRow;

// The UI theme that is being edited, for the windows of the editor: a dark and a light one, each with its own file and its own Undo. A
// colour is named by a key: "base/<name>" and "role/<name>", by the names of the UI theme file, and "application/<application>/<name>".
// In a binding, read `revision` too, so that it is worked out again after a change.
class ThemeEditor : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(bool isDark READ isDark WRITE setDark NOTIFY sideChanged)
    Q_PROPERTY(int revision READ revision NOTIFY changed)
    // The colours as they are now, for the sample windows.
    Q_PROPERTY(chrono_quick::CColours* colours READ colours CONSTANT)
    // The regional formats of the sample pages: a choice in them changes nothing of the desktop or the settings.
    Q_PROPERTY(chrono_quick::CFormats* sampleFormats READ sampleFormats CONSTANT)
    Q_PROPERTY(QString title READ title NOTIFY changed)
    Q_PROPERTY(QString file READ file NOTIFY changed)
    // The list at the left, as {name, isBold}; -1 shows what was clicked.
    Q_PROPERTY(QVariantList groups READ groups NOTIFY pageChanged)
    Q_PROPERTY(int group READ group WRITE setGroup NOTIFY pageChanged)
    // What the group shows, as {title, boxes: [{name, isBase, isApplication, isPlain, rows: [{name, codes, isFound, hasGap, foreground, background, border, text,
    // behind}]}]}; the colours are lists of keys. A row of an application with several colours has, in place of the colours, patches:
    // [{heading, codes, key, isFound}].
    Q_PROPERTY(QVariantMap page READ page NOTIFY pageChanged)
    Q_PROPERTY(bool canUndo READ canUndo NOTIFY changed)
    Q_PROPERTY(bool canRedo READ canRedo NOTIFY changed)
    Q_PROPERTY(bool canReset READ canReset NOTIFY changed)
    Q_PROPERTY(bool canTick READ canTick NOTIFY pageChanged)
    // While the theme files of an application itself are edited (Load application theme), only its own colours can change.
    Q_PROPERTY(bool editsApplication READ editsApplication NOTIFY pageChanged)
    Q_PROPERTY(bool canChange READ canChange NOTIFY pageChanged)
    // 0 for HSV, 1 for RGB.
    Q_PROPERTY(int colourSpace READ colourSpace WRITE setColourSpace NOTIFY colourSpaceChanged)

public:
    // Without a default: QML would make one of its own then.
    explicit ThemeEditor(QSettings* settings);
    // The one the windows use; main() makes it before the first window, and it stays there as long as they do.
    static void use(ThemeEditor* editor);
    static ThemeEditor* create(QQmlEngine* engine, QJSEngine* script);

    bool isDark() const { return m_isDark; }
    void setDark(bool dark);
    int revision() const { return m_revision; }
    // For a program that opens the editor, before its window is loaded: the program's own dark and light UI theme file, in its resources or
    // on disk. They say which colours it has, in the order of the dark one. These then stand in every theme; one that a theme lacks has the
    // value it has here. The rows for them stand in the
    // dark one. Gives "" when it went well. An answer that starts with "Warning: " says what was left out of the rows; the files are used. Any
    // other is the reason why they are refused, and nothing changes.
    [[nodiscard]] QString useApplicationThemes(const QString& darkFile, const QString& lightFile);
    // The windows of that program, for the click that finds a colour.
    Q_INVOKABLE void takeWindows(const QVariantList& windows);
    bool isOwnWindow(const QWindow* window) const;
    chrono_quick::CColours* colours() { return &m_colours; }
    chrono_quick::CFormats* sampleFormats() { return &m_sampleFormats; }
    const EditedTheme& theme() const { return side().theme; }
    QString title() const;
    QString file() const { return side().file; }
    QVariantList groups() const;
    int group() const { return m_group; }
    void setGroup(int group);
    QVariantMap page() const;
    bool canUndo() const { return side().history.canUndo(); }
    bool canRedo() const { return side().history.canRedo(); }
    bool canReset() const { return !side().history.isClean(); }
    bool canTick() const;
    bool editsApplication() const { return !m_applications.isEmpty(); }
    bool canChange() const;
    int colourSpace() const { return static_cast<int>(m_space); }
    void setColourSpace(int space);

    // Shows every colour the element uses, or, when it names colours of an application, those.
    void show(const ClickedElement& element);

    Q_INVOKABLE QColor colour(const QString& key) const;
    // As in the UI theme file.
    Q_INVOKABLE QString code(const QString& key) const;
    // {hue, saturation, value, alpha}
    Q_INVOKABLE QVariantMap hsv(const QString& key) const;
    Q_INVOKABLE QString nameOf(const QString& key) const;
    // Whether it has a colour of its own; otherwise it follows a base colour, whose key followed() gives.
    Q_INVOKABLE bool isOwn(const QString& key) const;
    Q_INVOKABLE QString followed(const QString& key) const;
    // What it can follow, as {name, top, bottom}: a gradient follows a gradient. The name of a group has no "top".
    Q_INVOKABLE static QVariantList choices(bool isGradient);

    // Shows the colour, without a step for Undo; keep() makes the step.
    Q_INVOKABLE void tryColour(const QString& key, const QVariantMap& hsv);
    Q_INVOKABLE void keep();
    // Own colours for a row, or the base colours it followed. With own colours it starts on what it shows.
    Q_INVOKABLE void tick(const QStringList& keys, bool own);
    Q_INVOKABLE void tickAll(bool own);
    // One colour, or the top and the bottom of a gradient.
    Q_INVOKABLE void follow(const QStringList& keys, const QString& top);
    Q_INVOKABLE void undo();
    Q_INVOKABLE void redo();
    Q_INVOKABLE void resetToDefaults();

    // The files. Each gives "" when it went well, else the reason in words.
    Q_INVOKABLE bool isUnsaved(bool dark) const;
    // Whether a theme of this side was opened or chosen since the start.
    Q_INVOKABLE bool isSettled(bool dark) const { return m_sides[dark ? 0 : 1].isSettled; }
    Q_INVOKABLE void setSettled(bool dark, bool settled) { m_sides[dark ? 0 : 1].isSettled = settled; }
    // The last file of this side; the reason too when there never was one, as "none".
    Q_INVOKABLE QString openLast();
    // {isTheme, isDark, problem, hasHsvTable, savedIn}: savedIn is 0, 1, or -1 when the file doesn't say it.
    Q_INVOKABLE static QVariantMap about(const QString& path);
    Q_INVOKABLE static int savedIn(const QString& path);
    Q_INVOKABLE QString open(const QString& path, int space);
    Q_INVOKABLE void openBuiltIn();
    Q_INVOKABLE QString save(const QString& path, int space);
    // The name a theme is saved under: always .json, so that an older .ini or .xml is never written over.
    Q_INVOKABLE static QString jsonPath(const QString& path);
    Q_INVOKABLE static QString fileName(const QString& path);
    Q_INVOKABLE static bool exists(const QString& path);
    // The dark and the light theme that come with an application, from its root folder.
    Q_INVOKABLE static QString applicationProblem(const QString& folder);
    Q_INVOKABLE void openApplication(const QString& folder);
    Q_INVOKABLE QString saveApplication(bool dark);

signals:
    void changed();
    void sideChanged();
    void pageChanged();
    void colourSpaceChanged();

private:
    struct Side
    {
        EditedTheme theme;
        EditedTheme kept;     // up to the last step of Undo
        EditedTheme defaults; // as opened or saved last
        QString file;
        QJsonObject rows; // those that the file gives its applications
        QUndoStack history;
        bool isSettled = false;

        explicit Side(bool dark);
    };

    Side& side() { return m_sides[m_isDark ? 0 : 1]; }
    const Side& side() const { return m_sides[m_isDark ? 0 : 1]; }
    Side& sideOf(bool dark) { return m_sides[dark ? 0 : 1]; }
    std::optional<EditedTheme> themeIn(const QString& path, ColourSpace space, QString* problem) const;
    void start(const EditedTheme& theme, const QString& file);
    void begin(const EditedTheme& theme, const QString& file, const QJsonObject& rows);
    void leaveApplication(bool newIsDark);
    // With the colours of the program that opened the editor.
    void complete(EditedTheme& theme) const;
    // The applications with a section in the list at the left, and the one that is open; empty when it is another group.
    QStringList sections() const;
    QString openSection() const;
    // After another theme or side: the same section, where the theme has it.
    void keepSection(const QString& application);
    void showSide(bool dark, const QString& application);
    QStringList keysNamed(const QStringList& names) const;
    void put(bool dark, const EditedTheme& theme);
    void tellChanged();
    QVariantMap rowOf(const RoleRow& row) const;
    QVariantMap baseRow(chrono_quick::BaseColour base) const;
    // Its colours on the page, in the order of the theme. Of the program that opened the editor only those in its own files: a theme can still
    // hold colours of an older version, which stay in it but do nothing in the program.
    QStringList shownColoursOf(const QString& application) const;
    // The rows of an application with several colours, as far as the theme has them.
    QList<ApplicationRow> rowsOf(const QString& application) const;
    // All rows of the application and its colours that are in no row; or only what was clicked.
    QVariantMap applicationBox(const QString& application, bool isClicked = false) const;
    QStringList shownKeys() const;

    std::array<Side, 2> m_sides;
    bool m_isDark = true;
    chrono_quick::CColours m_colours;
    int m_revision = 0;
    int m_group = 0;
    // Those whose own files are edited.
    QStringList m_applications;
    // The dark and the light theme of the program that opened the editor, for the names and the first values of its colours.
    std::array<std::optional<chrono_quick::ColourTable>, 2> m_starting;
    // The rows for them, from the dark one.
    QJsonObject m_startingRows;
    QList<QPointer<QObject>> m_windows;
    ColourSpace m_space = ColourSpace::Hsv;
    std::optional<LastThemes> m_last;
    // What was clicked in a sample window.
    QString m_clickedName;
    QList<chrono_quick::ColourRole> m_clicked;
    QList<chrono_quick::ColourRole> m_framed;
    std::optional<chrono_quick::BaseColour> m_clickedBase;
    // Those of applications, by "application/name": all that were clicked, the framed ones, and the row when it was clicked by its name.
    QStringList m_clickedOfApplications;
    QStringList m_framedOfApplications;
    QString m_clickedRow;
    bool m_isRowFramed = false;
    chrono_quick::CFormats m_sampleFormats{true};
};
