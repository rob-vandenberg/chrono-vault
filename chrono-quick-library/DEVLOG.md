# Development log of Chrono Quick Library

One entry per version, newest first. An entry is never changed later.

## 0.0.29 (1 January 2027)

In German the buttons Import and Export below the list of sections were cut on a page with two buttons of its own. The empty item that pushes OK, Apply and Cancel to the right had the spacing of 18 on both of its sides, so 36 stayed free, and the layout took it from the
buttons below the list. Now 18 stays free, the list and the window are 20 wider, and the second row, which only came with larger text, comes whenever one row has no room. OK and Apply give a pixel or more of the room around their words where that keeps one row.
On the page General "Check Now" ran past the edge with the largest text in German and seven other languages; it stands below the dropdown there. So did "Import Theme..." in Dutch; it stands below "Custom".

## 0.0.28 (1 January 2027)

A menu whose widest entry stands below narrower ones could make Qt warn about a binding loop in its width when it opened. Each entry gets its height while the menu opens, so the list was laid out in the middle of setting the width; its scroll bar
came for a moment, and the room made for it changed that same width. The room now depends on whether the entries fit in the window. Comparing with the menu's own height took the warning away too, but the room still came and went while it opened.

## 0.0.27 (31 December 2026)

The slider of the scroll bar stands inside the bar and no longer touches its edges: 10 wide in the bar of 14, and at least 32 long. In a very short bar it leaves some room to move, or it could not be dragged to the end. On the page
Keyboard Shortcuts names broke inside words with larger text in German; the keys stand below the names now where there is no room beside them. A list with a share of the room, `listShare`, is never narrower than the buttons below it, which were cut off.

## 0.0.26 (31 December 2026)

Two things that ran out of their room, before the new spacing as well. On Regional Formats the list of date letters stands below the fields when the frame has no room for it beside them: with larger text, or with the longer words of a language. There a long
example goes on at the next line, and a format field is narrower where it must be. In the sample windows of the UI Theme Editor the panel puts a value below its name when it is too narrow for both, and its links go on at the next line.

## 0.0.25 (31 December 2026)

One standard for all gaps (points 16 and 17 of REQUIREMENTS.md): 6, 12, 18 or 24 at 100%, measured from the edge of what is drawn. Radio buttons, tick boxes and switches had room of their own around them, so
no layout could give them the right gap; they have none now, and a mask keeps the clicks just beside them. The scroll bar got its new shape. It lay over the rows in long dropdown lists, long menus, the places of the file window,
fields of several lines and the page of the UI Theme Editor; it stands beside them now. On a page with commands that the user makes, the button for a new one lay over the rows; it stands below them.
What it taught: `rotation` turns an item with an odd width round a point half a pixel beside its middle, so the arrows of the scroll bar turn with a `Rotation` of their own; and a group box doesn't put its items under one another.

## 0.0.24 (30 December 2026)

Reading websites closed. An answer in chunks that breaks off over plain `http` can, rarely, still count as whole with Qt's own network: it has no
announced size, and Qt connects again without telling that to the answer, so no signal gives it away. That, and a compressed answer with nothing in
it that comes in tiny pieces, are named in `docs/web-reader.md`, as the changelist of this version decided for what Qt can't tell; the test leaves out the first for Qt's own network over `http` only. The tests with a
limit of 20 seconds no longer let Qt write its cache of compiled QML: it waited for the disk with every file, seconds each when the disk was busy. test_font_scaling needed
15 of its 20 seconds and is three tests now; test_web_reader needed 15 on Windows with both methods, and each method has a run of its own now. What it taught: a test close to its limit on a quiet computer is one that fails on a busy one.

## 0.0.23 (30 December 2026)

`CWebReader` refuses every answer that is shorter than the website announced, with `BrokenOff`; the old file stays. With the method QtNetwork, Qt itself called two kinds of broken-off answers whole. First, every compressed one: Qt removes the announced size of the compressed bytes, and then takes the end of the connection for the end of the answer.
Second, now and then one over plain http: when the first part was there before Qt began to wait for it, Qt wants to send the request again when the connection closes, and at the same moment ends the reply without an error. The reader now compares the sizes itself. The method Browser already noticed every such break.

## 0.0.22 (30 December 2026)

A click on a row name that two applications have finds the row of the application that opened the UI Theme Editor, as for the names of colors. And the tests with a real window manager can run at the same moment: `tests/under_kwin.sh` looked for a free screen number and only then started its X server, so two tests could choose the same one. One of the servers was refused, its
test used the other's server without knowing it, and lost its screen when the other test ended. Now the server claims the number.

## 0.0.21 (30 December 2026)

The page of an application that opens the UI Theme Editor leaves out colors that the application doesn't have, such as those of an older version (D-083). They stay in the theme and are only not shown, so saving, Undo and Reset defaults needed no change.

## 0.0.20 (30 December 2026)

On the page of an application, the tick boxes and colors of the rows start in one line with those of the plain list. They stood 3 pixels to the right, the room for the frame of a clicked color; that room now stands outside the row.

## 0.0.19 (30 December 2026)

Several colors of an application in one row of the UI Theme Editor (D-082). What it taught: a part of a theme file that the library doesn't know is lost when the theme is saved over it, because the section is made anew, so the rows are put back as the text they were. The names in the code stand after the name of the row, as in all other rows: after each heading
they pushed the third color to the next line.

## 0.0.18 (30 December 2026)

The colors of any application in the UI Theme Editor (D-081). What it taught: Qt's JSON objects sort their names, at reading and at writing, so an order that counts is read from the text itself and written into it; and the light file of an application follows the order of its dark one, which a test found. An application's HSV numbers count only when they
fit its color, because that color is also written by hand, and alone by Load application theme.

## 0.0.17 (29 December 2026)

The two sliders on the page General are equally long, so 100% and 0 points stand below each other. Each kept room for its own widest value, and "+8 points" is wider than "200%"; now both keep the room of the wider one.

## 0.0.16 (29 December 2026)

Two files of a trial, `p` and `p.cpp`, removed: they came into 0.0.15 by mistake, and nothing used them. What it taught: read the list of files before every commit.

## 0.0.15 (29 December 2026)

The windows of the UI Theme Editor: the samples Preferences and About no longer stay in front, and a program can add windows of its own (D-080). What it taught: a dialog without a window it belongs to is tied to the whole program, and `transientParent: null` doesn't prevent that, only the flags of a normal window do; and a test of the order of windows first waits until the window
manager knows them all. A folder that a program adds by itself must not look for its files with `PROJECT_SOURCE_DIR`, which is then the folder of the program. The button Import Theme... on the page General is "Laden" in German and "Charger" in French, so it is whole with the largest text too.

## 0.0.14 (29 December 2026)

The font scaling: all text of a program from 4 points smaller to 8 points larger while it runs, with an optional slider on the page General (D-079). What it taught: only an `ApplicationWindow` gives a changed font to everything in it, a plain
`Window` and `Application.font` do not; such a window gives its contents a size before it is shown, which a plain one doesn't, and a preview panel that divided that size began too wide, so the contents wait for the window as before; larger text must not push a window larger through its smallest size, so an open window leaves out what its contents need more for the text; and a slider in steps
of 1 can give a number a hair below the whole one, which becomes one less in a property that holds whole numbers.

## 0.0.13 (29 December 2026)

Every program has its own copy of the library, in the folder `chrono-quick-library` inside its project, fetched from GitHub and committed with the program (D-078, in place of D-002). README.md, the requirements and the pages
say so; what an existing program changes stands in README.md, "Moving to version ...". No code of the library changed. What it taught: the folder in which the library is developed can hold a version that isn't finished, so a
program that took that folder first could be built with it unnoticed.

## 0.0.12 (29 December 2026)

`CWebReader` reads websites, with Qt's network or as a browser with curl-impersonate (D-077). What it taught: curl-impersonate shows about 1,700 names, and beside the libraries of a Linux system more than 200 of its
own calls went to the wrong library until it was loaded with its own names first; it opens a compressed answer only when it is asked to, though it says to the site that it can; Qt gives a header `Authorization` to every site
it is sent on to, so the class follows redirects itself; and Qt waits for a name server that doesn't answer when a program closes, nine seconds in the trial, so the class asks for the name first.

## 0.0.11 (29 December 2026)

Every open fault, and four decisions that were built otherwise. The heads of a table are never narrower than their words, and the file window is wide enough for them in every language. The first
start and Restore Defaults take the language of the computer, else US English. A busy progress bar has moving stripes (D-032), the icon button shows hover as decided (D-033), Preferences and Keyboard Shortcuts are 760 wide in every
language (D-041), and Preview stands on the row of the buttons (D-047). The menu key and Shift+F10 ask for the menu of a row in a table and a tree. The UI Theme Editor has its icon in its program file on Windows and, once installed, in the menu of a Linux desktop. The standard buttons were English in Portuguese,
Norwegian and wherever Qt's own files are missing: the library has those words itself now. What it taught: KWin moves a window whose title bar would be above the screen, so a late title bar only goes wrong with a window manager that tells and
doesn't move, which a test can play on a bare X server; and a shortcut must be kept in the words it had, with a mark whether it names a key or what is typed, because another keyboard gives the same words another meaning.

## 0.0.10 (29 December 2026)

After a change of language the standard buttons (OK, Cancel, Close), the names of the keys, the names of days and months and what the updater says stayed in the old language in
every window that was there already. What it taught: Qt works a binding out again only for `qsTr` and for properties it reads, never for what a C++ function gives back; so
`CStandardButton.words` is a property that holds the function, and is still written `CStandardButton.words(button)`.

## 0.0.9 (29 December 2026)

Ctrl+1 and Ctrl+Shift+1 are two shortcuts on a French keyboard too, where a digit needs Shift; a kept key with a digit is never dropped for it.

## 0.0.8 (29 December 2026)

A shortcut typed with Shift and a sign is kept by its key, Ctrl+Shift+8, and runs; before, Ctrl+Shift+* was kept, which Qt never runs. On Windows a file name on the command line keeps all its
letters, because Qt gets the arguments unchanged there. What it taught: Qt itself knows the key under a sign, but on Wayland only once the first window has the keyboard.

## 0.0.7 (28 December 2026)

The documents, written in full: README.md as the whole instruction for switching a program of any kind, a page for every group in `docs/`, the decisions of the Chrono C++ library that hold here, the
requirements, the architecture and the guide for contributors. The library also builds on Windows, where all its tests pass. What it taught: the instruction for the next program comes before the first program, not after it; and reading the old decisions one by one shows what the code does differently.

## 0.0.6 (28 December 2026)

While a dialog waits for an answer, one shortcut can go on working, such as the one of Quit; and logging out or shutting down is
never held up by a dialog. A name with "&" is shown as it is in lists and drop-downs.

## 0.0.5 (28 December 2026)

A number field goes on following the setting it shows after a number was typed and Enter pressed. What it taught: a property set from a
script inside a control ends what it was given in QML; the control's own step function does not.

## 0.0.4 (28 December 2026)

What Chrono Vault 2.0 needed, found by converting it: buttons a program makes itself in a dialog, a restart taken back when the user
cancels the end of the program, and the places of the desktop's file manager in the file windows. What the conversion taught: without a
graphics card Qt draws a Shape past the edge of a page that scrolls, so ticks and arrows are pictures now; and a row with nothing visible
in it still takes its share of the height, so the row above the pages says that it does not fill.
The main window has its place however it is shown first, also minimized or from the tray. And a program without Qt Widgets must be tried
with KDE's own plugin loaded: that plugin can make a widget itself, such as the menu of a tray icon, and that ends the program.

## 0.0.3 (28 December 2026)

The UI Theme Editor on this library, one on one with the editor made with Qt Widgets: the same files, the sample windows with the new
controls, every color role on screen. Three rounds of review. What they taught: a window declared inside another belongs to it, closes with
it and stays in front of it, so a window that must stand on its own says `transientParent: null`; one window that refuses to close stops
the end of the whole program; and a factory reset must also keep the closing windows from writing their places back.

## 0.0.2 (28 December 2026)

The library itself: the controls, dialog boxes, the windows for files and folders, the window with sections, Preferences, Keyboard
Shortcuts, the About box, updates, import and export, the color picker, the preview panel, tabs, trees and tables, on Qt Quick alone. Eighteen
rounds of review. What the rounds taught: a page that is not shown says of everything on it that it is not shown either, so a search in it
first shows what hides it; and a list that gets new rows must keep its place and its chosen rows itself.

## 0.0.1 (28 December 2026)

The project folder prepared: rules, settings, delivery scripts, license, requirements and documents.
