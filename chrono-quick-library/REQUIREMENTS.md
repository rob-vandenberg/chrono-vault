# Requirements of Chrono Quick Library

1. The library holds the code that every Chrono program shares, once, made with Qt Quick: the controls, the Preferences window and its pages, the keyboard shortcuts, the dialog boxes and dialog windows, the blocking of the windows behind them, the windows for files and colors, the answer to a drop, the About box, the look, the UI scaling and the font scaling, the placing of menus and dropdown lists, the
   regional formats, the import and the export, the restart, the update and the preview panel.
2. It works on computers and on phones, with a mouse, a keyboard and touch. So nothing of Qt Widgets is in it. Linux and Windows come first.
3. It stands beside the Chrono C++ library, which has the same windows made with Qt Widgets. New work is done here. Programs that use the other library are switched to this one in time.
4. Its parts follow the C... classes of the Chrono C++ library. Parts that Qt Quick lacks, or that do not do what is wanted, are made here and fit in that model.
5. The windows and controls of Chrono Vault are the starting point of its look.
6. It is generic: nothing in it names a program that uses it, stands in that program's namespace, or includes that program's headers.
7. Every program has its own copy of it, in the folder `chrono-quick-library` inside its project, committed with the program and never changed by hand. The copy is a finished version, fetched from GitHub by its tag. No program reads, uses or changes the folder where the library is developed. Every finished version is pushed to GitHub with its tag.
8. README.md is the complete guide with which any program is switched to it, without a question left; `docs/` has a page per group.
9. Its texts are translated into the same 13 languages as the Chrono programs.
10. Every group has its own tests, which run without a screen.
11. The UI color table: every color on screen comes from a named role of the UI theme; nothing on screen is a color that Qt calculates. Dark, light, high-contrast dark and high-contrast light are built-in UI themes, kept as files. A color that only one application has stands in UI theme files of that application, never in the code.
12. The UI Theme Editor shows a sample main window, a sample Preferences window and a sample About box, with every role on screen, and edits, loads and saves UI themes. No sample window stays in front of the others, and a program that opens the editor can add its own windows, each with a button and an entry in the menu View. The colors that only one application has, in any theme file, are edited as all others, in the order of the file; an application that opens the editor hands over its own, and a click in its windows finds them. Its page shows only colors that it has; others in the theme stay there unchanged. Its theme file can put several of them side by side in one row, each with a heading and a tick box. Its files work here and in the Chrono C++ library; the editor of that library stays, and each opens the files of the other.
13. No dropdown or menu ever takes the keyboard of the desktop.
14. It reads websites with `CWebReader`:
    1. It reads a page or a file, from C++ and from QML, in the background: no window waits for it.
    2. The program chooses the method per request: Qt's own network, or as a browser with curl-impersonate. Both are asked and answer in the same way.
    3. As a browser it is that browser in full, with its own headers. The class adds or changes nothing; only what the program gives goes over it.
    4. It lists every browser it can be, with a name to pass and a name to show. Without a choice it is the newest Chrome for Windows.
    5. It sends data and headers, keeps cookies per reader or forgets them, follows redirects up to a limit, opens compressed answers, tells the progress, can be stopped, and has limits for time and memory. The answer comes as text, as bytes or in a file, and a file never gets its name before it is whole.
    6. When it fails, the program gets the reason, and a sentence for the user in every language of the library. An answer such as 403 is an answer, not a failure.
    7. Certificates are always checked, against those of the system. Nothing turns that off.
    8. Several requests run at once. A reader that goes away stops its requests, and closing a program never waits for them.
    9. Reading as a browser is optional, with one line in CMake. Without it nothing is fetched, no package gets larger, and that method answers that it isn't in this build.
15. All text of a program can be 4 points smaller to 8 points larger than its 10 points, in whole points, while it runs (`CProgram.fontScaling`):
    1. Everything that is open follows at once. Icons, tick boxes and margins keep their size.
    2. UI scaling enlarges everything, like the enlarge button of a photocopier. Font scaling changes only the sizes of the fonts: the window does not grow, but the elements that hold text do (tables, lists, buttons, fields and so on), and the UI around them adapts to fit the text, just as it is fitted to 10 points.
    3. A window that can be resized never grows with the font size, not through its smallest size either: the user makes it larger. A dialog box, which can't be resized, changes its size to fit its text, also while it is open.
    4. At 10 points every window looks as it does without the font scaling.
    5. The page General has a slider for it, which a program can leave out.
16. Every gap is 6, 12, 18 or 24 pixels at 100%, measured from the edge of the text or control as it is drawn, and grows with the UI scaling. The space inside a control is its own and is not a gap.
    1. 12 between the edge of a window and its content, on all four sides, and 18 in the About box.
    2. 24 above the row of buttons at the bottom of a window, and 6 between two buttons.
    3. 18 between the list of sections and the page.
    4. 6 from a heading to its frame, 12 from the frame to what stands in it on all four sides, and 18 from the frame to the next heading.
    5. 6 between controls under one another and beside each other, and 12 from a slider to its value.
    6. 18 from the icon of a message box to its text.
17. A scroll bar is painted 14 pixels wide at 100%, with an empty margin of 2 on either side of it, so it takes 18 in all; there is no margin at its ends. These sizes grow with the UI scaling.
    1. It has no border, and its end corners are rounded by 4.
    2. It has an arrow at each end, in the middle of its width, which keeps scrolling while it is held.
    3. Its slider runs between the arrows and has round ends. It is 10 wide in the middle of the bar of 14, so 2 of the bar shows on either side, whatever width a program gives the bar; a press beside it, within the bar, catches it too.
    4. Nothing stands under it or is cut off by it.
    5. The slider is never shorter than 32. In a bar too short for that it is shorter, so it always fits between the arrows and the end of the content can always be reached.
