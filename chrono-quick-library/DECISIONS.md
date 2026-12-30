# Decisions of Chrono Quick Library

One short file per decision: `decisions/D-nnn.md`. Each says on its first lines who decided it, and when. Those that were taken over from the Chrono C++ library say its number there, and hold what later
decisions changed. "(assistant)": taken in autonomous mode; the owner can change it.

1. [D-001](decisions/D-001.md) A library in Qt Quick, beside the one in Qt Widgets
2. [D-002](decisions/D-002.md) A program fetches the library, from the folder beside it first (replaced by D-078)
3. [D-003](decisions/D-003.md) The library works on Linux and on Windows
4. [D-004](decisions/D-004.md) The documents are the foundation
5. [D-005](decisions/D-005.md) One copy of the shared code
6. [D-006](decisions/D-006.md) Version numbering
7. [D-007](decisions/D-007.md) The name is Regional Formats
8. [D-008](decisions/D-008.md) Every text of the library in every language
9. [D-009](decisions/D-009.md) Rows scale exactly
10. [D-010](decisions/D-010.md) One loop draws every tick mark
11. [D-011](decisions/D-011.md) The UI theme and an editor theme are separate
12. [D-012](decisions/D-012.md) The question with Discard
13. [D-013](decisions/D-013.md) Selected rows are gray, the focused row is blue
14. [D-014](decisions/D-014.md) We draw everything ourselves
15. [D-015](decisions/D-015.md) A row is a row
16. [D-016](decisions/D-016.md) The UI theme file
17. [D-017](decisions/D-017.md) Fully defined colors
18. [D-018](decisions/D-018.md) Seven shades and three gradients
19. [D-019](decisions/D-019.md) What a color follows belongs to the theme
20. [D-020](decisions/D-020.md) A theme file keeps its look
21. [D-021](decisions/D-021.md) Separate backgrounds, and one look for every field
22. [D-022](decisions/D-022.md) The colors of a pressed and of a disabled button
23. [D-023](decisions/D-023.md) The text of fields and the text of lists have separate colors
24. [D-024](decisions/D-024.md) A list header has colors of its own
25. [D-025](decisions/D-025.md) The states of tick boxes and radio buttons
26. [D-026](decisions/D-026.md) A color for every part of a slider
27. [D-027](decisions/D-027.md) Text colors for the menu bar and for menus
28. [D-028](decisions/D-028.md) A color for the title of a group
29. [D-029](decisions/D-029.md) The base color Success
30. [D-030](decisions/D-030.md) No color of the interface in the code
31. [D-031](decisions/D-031.md) High contrast, and Custom
32. [D-032](decisions/D-032.md) Moving stripes in a busy progress bar
33. [D-033](decisions/D-033.md) The icon button
34. [D-034](decisions/D-034.md) Our own modal, and two kinds of dialogs
35. [D-035](decisions/D-035.md) The class tree says what each window is
36. [D-036](decisions/D-036.md) One refusal for every drop, and the sender is told
37. [D-037](decisions/D-037.md) The window is called Preferences
38. [D-038](decisions/D-038.md) A message above the buttons, and icons with a program's own words
39. [D-039](decisions/D-039.md) One "Follow the system" for the short and the long date
40. [D-040](decisions/D-040.md) A divider in the list of a window with sections
41. [D-041](decisions/D-041.md) Preferences and Keyboard Shortcuts have a fixed smallest size
42. [D-042](decisions/D-042.md) A window with a preview panel on one page does not grow
43. [D-043](decisions/D-043.md) The border of the license in the About box
44. [D-044](decisions/D-044.md) A dialog box for each step of the update
45. [D-045](decisions/D-045.md) Names and places of files
46. [D-046](decisions/D-046.md) One import and one export
47. [D-047](decisions/D-047.md) Preview in the import
48. [D-048](decisions/D-048.md) Activate theme after import
49. [D-049](decisions/D-049.md) Shortcut files that come with a program
50. [D-050](decisions/D-050.md) The import dialog names the program of a file
51. [D-051](decisions/D-051.md) The languages that the user defines are a part of the import and the export
52. [D-052](decisions/D-052.md) UI Theme Editor: Xwayland on Wayland
53. [D-053](decisions/D-053.md) UI Theme Editor: Undo, Redo and Reset defaults
54. [D-054](decisions/D-054.md) UI Theme Editor: One view of everything a clicked element uses
55. [D-055](decisions/D-055.md) UI Theme Editor: tick and untick everything
56. [D-056](decisions/D-056.md) UI Theme Editor: the sample boxes do not block
57. [D-057](decisions/D-057.md) UI Theme Editor: the tree of the sample main window is a fixed showcase
58. [D-058](decisions/D-058.md) The library has its own color picker
59. [D-059](decisions/D-059.md) UI Theme Editor: the title and the code names
60. [D-060](decisions/D-060.md) UI Theme Editor: one layout for every section
61. [D-061](decisions/D-061.md) UI Theme Editor: it keeps Hue, Sat and Val
62. [D-062](decisions/D-062.md) UI Theme Editor: the menu bar, and the buttons for the samples
63. [D-063](decisions/D-063.md) UI Theme Editor: the menus of the samples stay open
64. [D-064](decisions/D-064.md) Icons switch with the background they stand on
65. [D-065](decisions/D-065.md) UI Theme Editor: it opens the last dark and the last light theme
66. [D-066](decisions/D-066.md) UI Theme Editor: the samples keep their width
67. [D-067](decisions/D-067.md) UI Theme Editor: the pages of the library in the sample
68. [D-068](decisions/D-068.md) UI Theme Editor: the theme of the library and of an application
69. [D-069](decisions/D-069.md) The look is that of Chrono Vault (assistant)
70. [D-070](decisions/D-070.md) What a phone gets later (assistant)
71. [D-071](decisions/D-071.md) Pick Screen Color shows a picture of the screen (assistant)
72. [D-072](decisions/D-072.md) On Wayland a window does not grow for its preview panel (assistant)
73. [D-073](decisions/D-073.md) The main window asks for the settings windows (assistant)
74. [D-074](decisions/D-074.md) Keys in radio buttons and in the search of the settings (assistant)
75. [D-075](decisions/D-075.md) UI Theme Editor: its own settings, and no update (assistant)
76. [D-076](decisions/D-076.md) One rule for names of files (assistant)
77. [D-077](decisions/D-077.md) Reading websites, with Qt or as a browser
78. [D-078](decisions/D-078.md) Every program has its own copy of the library, fetched from GitHub
79. [D-079](decisions/D-079.md) The font scaling: all text of a program from 4 points smaller to 8 points larger
80. [D-080](decisions/D-080.md) The windows of the UI Theme Editor: no sample stays in front, and a program can add its own
81. [D-081](decisions/D-081.md) UI Theme Editor: the colors of any application
82. [D-082](decisions/D-082.md) UI Theme Editor: several colors of an application in one row
83. [D-083](decisions/D-083.md) UI Theme Editor: no colors that the application doesn't have

## Decisions of the Chrono C++ library that do not hold here

| There | Why |
|---|---|
| D-003 | The update comes from Chrono Viewer: history. The code here was taken over from the Chrono C++ library. |
| D-002, D-005, D-021 | Replaced by D-078, D-004 and D-003 of this library. |
| D-013 | The first width of the editor, replaced there already. |
| D-014 | No reviewers for the work on the editor of the other library: it held for that work. |
| D-052 | The start script of the editor. There is none here: the program file is started ([its page](docs/ui-theme-editor.md)). |
| Parts of D-020 and D-070 | Lists in which single cells are selected, and `CMessageBox`: not made here. |
