# Development log

Append-only, one entry per completed task, newest last.

## 21 November 2026: the project was started

The folder, the git repository (branch `main`, nothing committed) and the documents were made: `AGENTS.md`,
`REQUIREMENTS.md`, `DECISIONS.md` with D-001 to D-007, `ARCHITECTURE.md`, `ROADMAP.md`, `STATUS.md`, `README.md`,
`LICENSE` (AGPL-3.0), and the private `OWNER-RULES.md`, `HANDOVER.md` and `TODO.md`. The owner rules were copied from
Chrono Viewer and adapted. No code yet.

## 21 November 2026: the owner rules approved, OR-15 added

The owner approved the rules copied from Chrono Viewer and adapted to Chrono Vault, and added OR-15, never lose data:
atomic writes, the old vault replaced only after the new one is verified, no change dropped silently by a merge,
every destructive step tested when interrupted, and protection against a lost master password as part of the design.
`AGENTS.md` carries it in section 0 and as golden rule 4.4.

## 21 November 2026: the owner's requirements written in, the roadmap in steps

D-005 replaced (four storages in order: local vault file, WebDAV, pCloud, Google Drive; the technique for each decided
when reached), and D-008 (translations from the start, Poedit, US English), D-009 (Linux and Windows first) and D-010
(the Windows twin and the four private scripts) added. `REQUIREMENTS.md`, `AGENTS.md`, `ARCHITECTURE.md`, OR-9 and
`.gitignore` brought in line; OR-16 added (questions first answered by the reference program). `ROADMAP.md` now lists
19 steps in the order of development. The machine notes were copied into the private folder. No code yet.

## 21 November 2026: the settings window, and creating a vault

D-011 added: one settings window with a sidebar of topics and a content pane, as in the owner's other programs.
D-005 gained "Creating a vault": the target is chosen when a vault is created, the vault is then synced there, the
device keeps an encrypted working copy. `REQUIREMENTS.md` 5.4 and chapter 11, `ROADMAP.md` step 7, `STATUS.md` and
`README.md` brought in line. No code yet.

## 21 November 2026: version 0.0.1, the skeleton on Linux (`ROADMAP.md` step 1)

`CMakeLists.txt` with version 0.0.1, C++20, Qt 6.8 or newer, warnings treated as errors, and a sanitizer build
(`CHRONO_VAULT_SANITIZE`, ASan and UBSan). The vault core `src/core/` (for now only the version), the windows as the
QML module `qml/` (an empty window titled "Chrono Vault" through the translation call), and `src/app/main.cpp`
(D-012). Two tests, both passing in the normal and the sanitizer build. Started once on the owner's X11 desktop.

## 21 November 2026: version 0.0.2, translations and the vault core (autonomous mode)

Translations with Poedit from the start (D-008); `push-to-development.sh`; the vault core: encryption with OpenSSL,
Argon2id and AES-256-GCM (D-013), the vault file with safe saves (D-014), the contents (D-015), the password generator
and one-time codes (RFC 6238). Eight tests, passing in the normal and the sanitizer build.

## 21 November 2026: version 0.0.3, the first working version (autonomous mode)

The windows in Qt Quick (D-016): start, unlock, the item list with search, the item editor with custom fields, the
password generator, one-time codes, copying with the clipboard cleared and marked secret, lock and auto-lock, and the
settings window with a sidebar (D-011). The controller does every slow step off the window's thread (OR-5) and saves
after every change (OR-15). The Windows build works on the Windows twin (OpenSSL from vcpkg). Ten tests, among them one
that drives the pages themselves; it found a binding loop in the delete dialog, now fixed. Five review rounds
followed; rounds 1 to 4 found faults around unsaved work (changes dropped when switching items, closing or locking;
a failed save hidden by the next message; a false "not saved" warning after Save and Lock), all fixed with tests and
recorded in D-016 points 9 to 22; round 5 found nothing real.

## 21 November 2026: version 0.0.4, the owner's first test answered, scripts and release

Fusion and the Noto fonts (D-017), the eye in password fields, the version in titles, item icons in the vault (D-018,
contents format 2), the program's icon everywhere and the system tray with three General settings (D-019), and the
scripts: `gitpush.sh` with its own scanner and guard, `build-release.sh` (container build, `.deb` and `.rpm`, four bare
systems), `build-release.bat` (Windows setup, attached to the release of the same version). Four review rounds:
closing that could quit instead of hiding, a cancelled Quit that stayed a Quit, the autostart path, the push argument,
a tick box that lied after a failure and a logout that could be held up were found and fixed; the last round found
nothing real. Twelve tests on Linux, under the sanitizers and on Windows.

## 21 November 2026: version 0.0.4 completed: one instance, windows that remember, the first push

One Chrono Vault per person (a later start brings the running one forward and ends; checked with two real starts on
Linux and Windows), every window and dialog remembering its size and place, the main window its state too (D-020),
the dialogs as movable, resizable windows. The owner's launcher kept out of git and made double-clickable. Thirteen
tests on Linux, under the sanitizers and on Windows. First push to GitHub, and the first release.

## 21 November 2026: version 0.0.5: the update

The update as in Chrono Mail (D-021): the check setting, About on F1, Download or Skip this version, the download with
its SHA-256 check, PackageKit or the silent Windows setup, and the restart. The bare Ubuntu 22.04 could not reach GitHub:
no CA certificates; the packages now need `ca-certificates`. Six review rounds found and fixed: a cancelled Quit that
left an update armed, a disk-full download taken for a stop, a refused install or broken-off download that could not
be tried again, an update lost when the quit waited for the editor, Cancel in the editor's box that left it armed, and
the installer's error reply not read. Fifteen tests on Linux, under the sanitizers and on Windows.

## 22 November 2026: version 0.0.6: the settings window's sidebar and buttons

The framed sidebar, and Restore defaults, OK and Cancel working as in Chrono Viewer (D-022); the defaults named once;
the two icons drawn for Chrono Vault. Four review rounds found and fixed: Enter did nothing; a failed start at startup
closed the window silently; Enter on a focused Cancel did OK; Enter and Esc in the open update list acted on the
window; Restore defaults changed the greyed tray setting; a reopened window kept the focus on Cancel. The two new
icons were kept out of git by `.gitignore`; now let in. Also the release to try the update from 0.0.5.

## 22 November 2026: version 0.0.7: theme and UI scaling

Chrono Viewer's light and dark palettes and Follow the system, and the UI scaling from 50% to 400% (D-023), shown at
once and kept with OK. Found while building: Qt Quick's controls do not take a changed program font by themselves, so
every window takes it from `Appearance`, and the dialogs became application windows (a plain window has no font); the
sidebar measures its names in the font in use. One review round, nothing real. Sixteen tests.

## 22 November 2026: version 0.0.8: the About box with the licences

The About box as in the owner's mockup (D-021): the licences carried inside the program and shown in a read-only,
scrollable text area, each after a line naming what it covers; Check for update at the bottom left. Every dialog got
the settings window's narrow edge and a place for its own buttons at the bottom left. The tray text changed. Found
while building: Qt's rich text made every line of a licence a paragraph of its own, so lines are broken explicitly.
One review round, nothing real.

## 22 November 2026: version 0.0.9: the update popup, the three-column main window

The update's windows as in Chrono Mail (D-024) and the main window after the reference program's layout (D-025); the
About box's top lines against the icon. Found while building: `ItemView` is a name of Qt Quick's own (renamed
`ItemDetails`); a plain item has no font. Review round 1 found and fixed: a cancelled quit after Restart or Close left
no notice, and a deleted item stayed shown. Seventeen tests.

## 22 November 2026: version 0.0.10: settings names, own colours on every desktop, scaling of everything

Autonomous mode after the owner's Proceed. The cause of the wrong blue was found on the real screen: a Qt Quick
window takes the desktop theme's colours when it is made, so a look applied at the start never reached it; every
window now takes the program's colours (`Appearance::dress`). The tray and start settings moved out of Qt's reserved
"general" group, old values carried over. UI scaling now scales everything: Chrono Vault's own style over Fusion
(`ChronoVault.Style`, version 6.0 so Fusion stays its fallback), 117 sizes in the windows times the factor, steps
of 5%. Four sources were missing from the strict warnings; added. One review round, nothing real.

## 22 November 2026: version 0.0.11: window sizes, scale slider marks

The About box 555 by 440 and the settings window 730 by 650 (times the scaling), never smaller; the scaling slider's
marks every 25% above it, with room around it (the owner's changelist). Found while building: Qt does not raise a
remembered size to a window's minimum, so `WindowMemory` now does, and moves a window raised past its screen's edge
back inside. Two review rounds; the first found the edge case, the second nothing real.

## 22 November 2026: version 0.0.12: --reset, sizes give way to a small screen

`--reset` skips reading the settings window's settings at the start (D-026); the two windows' sizes give way to a
screen too small for them (D-023). Related tests only.

## 22 November 2026: version 0.0.13: sizes include the title bar

The owner's 650 is the whole window: the desktop's title bar and frame are taken off the inside. Related tests only.

## 22 November 2026: version 0.0.14: categories, templates, tags, favourites, attachments (autonomous mode)

`ROADMAP.md` step 6 in part and step 7: eight built-in categories with thirteen templates, the person's own
categories and templates in Settings > Customize with a template editor, nested tags shown as a tree, favourites,
attachments inside the vault (5 MB each, 150 MB together, only saved where the person chooses); fields moved up and
down and removed in the editor; contents format 3 (D-027 to D-029). The save now puts the contents into JSON off the
window's thread. Found along the way: items a Repeater makes are not in the QObject tree, so the page test looks in
the tree of items; Microsoft's compiler refused two names that hid others. Round 1: an attachment still being read
was lost when the person saved or left the editor; now Save waits and leaving says so, with a test.

## 22 November 2026: version 0.0.15: several vaults, the keyfile (autonomous mode)

`ROADMAP.md` step 6 done: several vaults with the primary's master password unlocking the others and their passwords
saved in it, locking locking all (D-030); a keyfile beside the master password, header format 2, and changing the
master password or keyfile (D-031). Found along the way: the state before creating a vault was read after the
controller had gone busy, so the password was not saved in the primary; caught by the new test.
Three review rounds: a keyfile path with "#" or "%" misread by the password window; a primary with a keyfile refusing
its right password after a switch; a failed save of a new vault's password into the primary said on the new vault;
another vault's password changed but not the copy saved in the primary; "Make a new keyfile" able to write over a
vault's keyfile. All fixed, each with a test.
Round 3: the primary is now always the first vault, even while its drive is away; a primary changed elsewhere and a
stale saved password are said; opening the primary waits for a write to it still running. Each with a test.

## 22 November 2026: version 0.0.16: a change made elsewhere, the focus mark on New Item (autonomous mode)

`ROADMAP.md` step 9 done: every save gives the vault file a new stamp (its header and nonce); a change made elsewhere
is noticed by the system's watcher and right before every save; with nothing waiting here the vault is read again,
with a change waiting both versions are kept, the person's own in a conflict copy that joins the list of vaults; a
change kept through a lock gets the same treatment at the next unlock (P6 in part) (D-032). New Item shows a ring
when it has the keyboard focus (P12). Found along the way: the watcher's check could overwrite the conflict message;
the other version's stamp is now recorded when the copy is written.
Review rounds for 0.0.16: a conflict copy that could not be written let the next save go over the other version; a
half-synced vault locked the person out with a wrong message; the other version's stamp was recorded before it was
read. On Windows the tests showed a real fault: a file held open for reading cannot be replaced there, so a check
reading the vault could make another program's save, or a password change on another thread, fail; vault files are
now read so they can be replaced meanwhile, and every write of an open vault happens on the save thread. Each with a
test.

## 22 November 2026: version 0.0.17: an item as the reference program has it (autonomous mode)

The owner's rule for the importer: identical to the reference program, what is missing built first. The export's
format was learnt from the owner's own export only through scripts that wrote shapes, never values, to files the
owner checked first. Built: contents format 4 with sections, field types, hide marks, hidden and deleted fields,
field history and ids, an item's subtitle and note, Trash and Archive, autosubmit; the item's view as the reference
program draws it, checked in pictures; Hide sensitive fields and Show subtitles (D-033). The editor carries every new
part through an edit; it is redrawn in 0.0.18.
Two review rounds: a new item's fields had no ids until their first save (now given at once); Move to Trash on an
item already in the Trash opened the editor (now it moves straight to the Trash and is disabled there). On Windows,
`test_vaults` now and then saw a save fail with "access denied" at the last step, putting the new file in place; the
same with the file watcher off, so the cause is outside Chrono Vault ([Speculation] the virus scanner holding the
fresh file). Not new in 0.0.17; nothing is lost when it happens. Left to the owner (P16).

## 22 November 2026: version 0.0.18: the editor as the reference program's (autonomous mode)

The editor redrawn after the owner's pictures (D-034): Cancel, "Add ▾" and a blue Save; the icon with a pencil
badge; a row per field with the drag handle and a blue "…" under the mouse; Field Options with name, type, Sensitive
and Delete Field; sections as headings. On Windows, putting a saved vault in place is tried again briefly when another
program holds it (the owner's Q37, P16).
Review rounds for 0.0.18: Delete Field gave its window's settings to the next field; on a touch screen the drag handle
and "…" could not be seen (now always shown where a touch screen is present); a field added and closed without Save
left a false unsaved change; Cancel discarded unsaved edits without asking (now it asks, OR-15). Each with a test.
On Windows the save's brief retry ended the intermittent failure of P16: three runs in a row clean.

## 22 November 2026: version 0.0.19: File > Import… of the reference program's export (autonomous mode)

The importer (D-035): every item, field, section, hidden and deleted field, history, attachment, custom icon,
category and template of the person's own, read off the window's thread, added in one save; a damaged export refused
whole. Tested on a made-up export in the same format, and once on the owner's real export with only counts written
for the owner to check. Two review rounds: the import window stayed open after a lock, and its Import button could
lose its name; both fixed with a test.

## 22 November 2026: version 0.0.20: website icons (autonomous mode)

Settings > Customize > Use website icons, off by default: each website asked for its own icon, kept in memory only
and forgotten at the lock (D-036). Found along the way: the icons were not asked for again after an unlock, because
the list is refreshed just before the vault counts as unlocked; caught by the new test against a local server.
Two review rounds: each arriving icon reset the whole list, the size limit applied only after the download, icons
were re-encoded on every redraw, and the Trash's websites were asked too; all fixed, the last with a test.

## 22 November 2026: version 0.0.21: File > Import… opens its file chooser

The owner: File > Import… did nothing. Cause: the import window's file chooser had no parent window, because the
import window is still hidden when it opens, and the desktop did not show it. It now belongs to the main window; the
keyfile choosers of the master password window got their window too. The page test checks the chooser opens with a
window. The import of the owner's real export was checked by counts only, written for the owner first: every one of
45 items, 600 fields, 87 deleted, 70 sections, 75 earlier values, 25 custom icons and 2 attachments read as the export
holds them.

## 22 November 2026: version 0.0.22: export in the reference program's format (autonomous mode)

File > Export…, after the master password and a plain warning (D-037); export and import again give back what a person
sees, item for item. Found along the way: the rule greying a dialog's OK button never took hold in four windows (set
too early, before the button existed); `test_pages` grew past 20 seconds under ASan and was split (OR-11). Review round
1: the export and a new keyfile are now readable by the person alone; problems are said in the export window too.

## 22 November 2026: version 0.0.23: unlocking with a fingerprint (autonomous mode)

Windows Hello through C++/WinRT (it compiled on the twin at the first try), fprintd and the Secret Service over D-Bus
on Linux, a stand-in for the tests; the yearly master password reminder (D-038). Found along the way: the check for a
reader ran on a thread with a pointer to an object that could go away first; it now uses an object of its own.
Review round 1: on Linux the finger scan was never stopped (the reader stayed claimed after a typed password); a
locked keyring whose prompt was dismissed counted as "key gone" and turned it off; a master password change asked for
the finger unannounced and a cancel turned it off silently. Now: the scan stops at an unlock or a new scan; "keyring
not reachable" is apart from "no key"; on Linux the new key is kept without a finger, on Windows the message says
Windows Hello may ask once, and a failure says to turn it on again. A master password change restarts the reminder's
year. Each with a test.
Review round 2: removing the key on Linux could freeze the window while the keyring is slow (now off its thread); a
kept key no longer fitting after a master password change on another computer gave a misleading message each time
(now it turns the fingerprint off for that vault and says why); a disconnected reader now says "not available".
Review round 3: turning the fingerprint off with the keyring locked could leave the key there unnoticed (now the
keyring is opened first, the removal checked, and a failure said with the entry's name); the finger check spoke to
fprintd from the window's thread (now every call is sent without waiting there).
Review round 4: on Windows a Windows Hello prompt stayed open after the master password unlocked the vault (now
closed); a finger unlock overtaken by another could leave its mark for a later opening, which on a "changed elsewhere"
would have turned the fingerprint off wrongly (now the mark goes with its own attempt); on Linux a second click while
the reader was still being claimed left it claimed until the program quit (each check now has its number, a late
claim is given back); a reader's own error said nothing (now "not available"); Settings said "fingerprint reader" on
Windows (now "Windows Hello is not set up"). These five need a real reader or a race in time, so no test reaches them.

## 22 November 2026: version 0.0.24: the menus after the reference program's (autonomous mode)

File, View, Item, Tools and Help as the reference program has them, with only what Chrono Vault does, and their
shortcuts shown at the right (D-039). New: item counts, Hide Sidebar, the left column's groups by choice, the copies of
the Item menu, Show Passwords, Clear Clipboard, Support website, and a copy button for the one-time code. Found along
the way: after an unlock the keyboard stayed in the hidden password field of the page left behind (typed letters went
there); it now goes to the item list. Fusion's menu builds entries of its own, not the style's; the five menus now name
the style's entry. `tests/integration/test_menus.cpp` drives it all.
Review round 1: the menus lost their shortcut text while a text field had the keyboard (the text now comes apart from
the working shortcut); Show Passwords stayed on through Hide Sensitive switched off and on (now it ends there). Both
with tests.
Review round 2: Launch URL took a host with a port ("nas.local:5000") for a scheme; now only "scheme://", mailto: and
tel: count as one, everything else opens as https. With a test.
Review round 3: hiding a group of the left column while one of its entries was chosen left the list narrowed with
nothing showing why (now it goes back to Home); an address with spaces around it did not launch (now trimmed). Both
with tests.
Review round 4: Copy OTP stayed clickable for a one-time code whose secret makes no code (a damaged import); now
greyed. With a test.

## 22 November 2026: version 0.0.25: Change the Master Password in Settings, and Autolock when (autonomous mode)

Settings > Security has a Change the Master Password row and the reference program's Autolock when: the main window
closed, the system sleeping, Chrono Vault idle, the system inactive (D-040). `src/ui/system_activity*` asks logind and
the desktop over D-Bus on Linux, the power messages and the last input on Windows. An old "0 minutes" becomes the idle
box unticked. `tests/integration/test_autolock.cpp` drives it through a stand-in system.
Review round 1: after a fingerprint unlock the system still counted the time before it as inactive (a finger is no
input the system sees), so "System inactive for" locked again at once; the inactive time now counts from the unlock
on. With a test.

## 22 November 2026: version 0.0.26: waits after wrong master passwords (autonomous mode)

The owner's rule (D-041): three tries at once, then 10 seconds, a minute and 10 minutes, and an hour once after every
25; counted per vault in the settings, so a restart does not end a wait; a correct unlock starts again. The unlock page
greys with "Try again in m:ss". `tests/integration/test_unlock_waits.cpp` drives 26 wrong tries with the tests' clock.

## 22 November 2026: version 0.0.27: the collapsible sidebar, and the fingerprint reader held only while asked

The sidebar collapses to its icons and its groups fold with their ▾; Archive and Trash have icons; the splitters are
easier to catch; Keep running in the tray is the last of the three in General (D-042). Found on the owner's laptop:
turning the fingerprint on asked for a finger without saying so and kept the reader; a second press was reported as a
failure; the unlock page never asked at a start. Now the reader is held only while a finger is asked and given back
the moment that is settled; the settings window says "Touch the fingerprint reader…" and the outcome, with a Cancel.
`tests/integration/test_reader.cpp` drives it with a stand-in fprintd.
Review round 1: on Windows a key not kept was blamed on a "desktop keyring" Windows does not have; each system now
says its own reason.

## 22 November 2026: version 0.0.28: the fingerprint one check box for all vaults

The owner: one line, a check box, for all vaults; the touch in a popup (D-043). Each vault's key is kept at its next
master-password unlock; unticking removes them all. Found: the Autolock switches were mirrored (on while saying Off);
the collapsed sidebar's triangles were not centered as in the owner's mockup.

## 22 November 2026: version 0.0.30: --debug, and the identifier chrono-vault for the settings

The fingerprint log is written only with `--debug` (the owner), to `~/.local/share/chrono-vault/fingerprint.log`. The
settings live under the identifier `chrono-vault`, no longer under the name "Chrono Vault"; those of before are
carried over once, the old place removed only after every value reads back the same (D-044).

## 22 November 2026: version 0.0.31: the triangles centered

The collapsed sidebar's group triangles stand centered: their button spans the column (0.0.28 tried a centering that a row of one item ignores, and it was not checked in a picture).

## 22 November 2026: version 0.0.32: no filler items in the top bar and the dialogs

The menu bar, and a dialog's left button area, take the free room themselves; the empty items that only took up room are gone (the editor's one, between two buttons that must not stretch, stays).

## 22 November 2026: version 0.0.33: room around the About box's text

The licence text with 8 pixels more room above it and 2 below (the owner).

## 22 November 2026: version 0.0.34: the splitters catch the mouse over 8 pixels

The owner measured the resize cursor over only 2 of the 4 pixels; now 8 (the line shown stays 2).

## 22 November 2026: version 0.0.35: keyboard shortcuts set by the person

Settings > Keyboard shortcuts after Chrono Viewer's page (D-045); Ctrl+B collapses or expands the sidebar, Clear Clipboard moves to Shift+Ctrl+B. One review round, nothing real.

## 22 November 2026: version 0.0.36: no bounce, and the About box's text read by keys

Every scrolling page and list stops at its ends; the About box's licence text has a clear scroll bar and scrolls with the arrow, page and Home/End keys (D-046).

## 22 November 2026: version 0.0.37: the shortcuts page as Chrono Viewer's

Square × and + buttons in columns, "no key" in the keys' column; a settings topic as tall as itself (D-047).

## 22 November 2026: version 0.0.38: Esc exits the program, settings in their own file

The vaults' configuration and login tries in `chrono-vault.conf`, every other setting and stored value in
`chrono-vault.ini`, side by side in the program's folder on Linux and Windows; `--reset` deletes the `.ini` (D-026).
The carry-over from earlier versions and the pre-0.0.28 fingerprint fallback removed (no backwards compatibility).
"Use the Esc key to exit the program", off by default: Esc in the main window, not in edit mode, closes it (D-048).

## 22 November 2026: version 0.0.39: settings tidied, and the Windows setup again

Autolock's switches are tick boxes, the four in a frame; the reminder a choice of Day, Month, Quarter, Year, Never;
the clipboard setting on one line; a normal scroll bar of the style's own (ScrollBar.qml) in the settings window and
the About box, beside the page; collapsed sidebar entries as tall as expanded with 24-pixel icons; Esc closes the
About box (the main window's Esc from 0.0.38 had taken it); no local `key` hiding the member, so Microsoft's compiler
builds the Windows setup again (D-049).

## 22 November 2026: version 0.0.40: the icon picker

"Choose Icon" after the reference program's picker (IconPicker.qml); the vault's own icons in the contents (format
5); the shipped icons in `icons/` by `icons.md`, installed beside the program and copied into
`~/.local/share/chrono-vault/icons` or `%LOCALAPPDATA%\chrono-vault\icons` at each start, never written over
(icon_library); their headings through the translation; the editor's Add at the left, Save and Cancel at the right,
the icon clickable; the reminder below Change the Master Password; keyName's parameter renamed for Microsoft's
compiler (D-050).

## 23 November 2026: version 0.1.41: a clearer name in the icon code

The loop variable in `VaultController::iconSections` is `iconPath`; it no longer hides the member `path`, which
Microsoft's compiler refused. The 0.0.40 setup was built with this change before it was in git.
Also in 0.1.41 (D-051): Up, Down, Page Up, Page Down, Home and End in the item list show the item; the cards on the
theme's Base colour; the item's own Notes box in the editor, the built-in templates without a "Notes" field; the
reference program's twenty field types (six new, contents format 6); `style/Switch.qml`, the owner's switch.

## 23 November 2026: version 0.1.42: Esc as Chrono Viewer has it

The main window's Esc is no longer a shortcut but its own key handling, and the keyboard goes back to the content after
a menu, Chrono Viewer's two fixes (`786104c`, `ae07b6c`), so Esc closes the About box on one of the owner's laptops (D-052).

## 23 November 2026: version 0.1.43: Esc in every dialog's own keys

Every dialog also takes Esc in its own key handling, as Chrono Viewer's QDialog does, next to its Cancel shortcut (D-052).

## 23 November 2026: version 0.1.44: the key box as Chrono Viewer's

Settings > Keyboard shortcuts: the key box and the question about a key in use are windows of their own, as Chrono
Viewer's; while they are open no shortcut answers, so every key is the new key (D-053, P29).

## 23 November 2026: version 0.2.45: merging

`ROADMAP.md` step 10. A change here and one elsewhere are merged against the base, no longer kept as a conflict copy;
the newest change stands, the other is kept in the field's history and in a note on the item; items deleted for good
are remembered, contents format 7 (D-054). Tests: `tests/unit/test_vault_merge.cpp`, `test_elsewhere`, the item page.

## 23 November 2026: version 0.2.46: shortcuts only in the main window, and the layout

The main window's shortcuts answer only while it has the keyboard (P33, D-053). The owner's layout changes: the
sidebar on the cards' colour (Base), the top bar 5 pixels more above and below, the item list 5 pixels in at each
side, the labels of an item ending 50 pixels further left.

## 23 November 2026: version 0.2.47: item counts, long names and the sidebar snap

Counts above 0 only; long sidebar names end in "…" before their count; the sidebar at least 180 wide, snapping shut or
open when its splitter is dragged past 120 (the owner; D-039, D-042).

## 23 November 2026: version 0.2.48: a larger dead zone for the sidebar snap

The sidebar snaps after 100 pixels of travel each way: shut past 80, open past 164 (the owner, D-042).

## 23 November 2026: version 0.2.49: narrower Security fields, the sidebar snap at 80

Settings > Security: the reminder box as wide as its longest word (open: the word with 5 pixels either side), the two
minutes fields 40 pixels narrower; the sidebar snaps after 80 pixels of travel each way (the owner, D-042).

## 23 November 2026: version 0.2.50: keys that cannot be typed are commands while typing

Only keys a text field uses stand aside while one has the keyboard; F1 opens About on the unlock page (the owner, D-039).

## 23 November 2026: version 0.2.51: file dialogs as Chrono Viewer's

Every file dialog is Qt's widget dialog with the desktop's own places, a path to type, its size and folder kept, and
closed by a lock (D-055). Two review rounds; round 1 found the folder not kept and a dialog outliving a lock, both
fixed with tests; round 2 found nothing real.

## 23 November 2026: version 0.2.52: Explorer's file dialog on Windows

On Windows every file dialog is Explorer's own, with its own places, look and size; Linux unchanged (the owner,
D-055). Qt's dialog there was unreadable in dark: `QWidget::setStyle` on the dialog reaches none of its child widgets.
Settings > Security: "Ask for the master password again, once every"; Change right after its text. Settings >
Clipboard: the seconds field 40 pixels narrower. No reviewers (the owner struck them); the Windows dialog is the
owner's to test.

## 23 November 2026: version 0.2.53: Windows Hello over Chrono Vault

On Windows, ticking "Use Windows Hello to unlock vault" opens no box of our own (its Cancel could not stop Hello);
the settings window says "Waiting for Windows Hello fingerprint..." in red at its bottom left, the tick box follows
Hello's answer. Hello gets the window with the keyboard as owner (`RequestCreateForWindowAsync`,
`RequestSignForWindowAsync`, `GetWindowIdFromWindow` loaded at run time), so it opens over Chrono Vault where Windows
has those calls (D-038 point 10). Linux unchanged. No reviewers (the owner tests it). Compiled on the twin; the twin's
full build stops in `tests/unit/test_vault_merge.cpp` line 72 (C4715, from 0.2.45), not touched.

## 23 November 2026: version 0.2.54: one font size of our own

The font was Noto Sans at the system's size: 11 points on the owner's Linux, 9 on Windows, so at Windows' 125% the
text stayed Linux's size while everything else was 125%. Now 11 points on every system (`programFontPoints`); the
scalings enlarge it with the rest (the owner, D-017, with his rule: one design, identical on Linux and Windows). Test:
`test_appearance` checks 11 points from a 9-point system; its double-scale check now compares the size set, not the
drawn size (rounded to whole pixels). Pictures on Linux match the owner's. No reviewers (the owner tests it).

## 23 November 2026: version 0.2.55: 10 points

11 points made Chrono Vault about 20% larger than the other programs on Windows (normal there: 9 points). Now 10
points on every system, the middle road (the owner, D-017). No reviewers (the owner tests it).

## 23 November 2026: version 0.2.56: editing categories, and the owner's icons

The owner's icons ship in `icons/categories` and `icons/symbols/uppercase`, `lowercase`, `digits`; `icons.md` may
name a folder inside a folder; a line starting with "-" is a folder taken out; a shipped folder the person's
`icons.md` does not name is added at its end at start; an icon's name is its file name, translated (D-050). Every
category is edited in one dialog (name, icon, shown), from Customize and a right-click in the left column; Reset for
a built-in one; the changes to built-in categories kept in the vault, contents format 8, merged (D-056). The Edit
dialog is made when first opened: kept hidden inside the settings window, its icon picker's OK button was found by
`test_menus` in place of the settings' own. `fieldOf` in `test_vault_merge.cpp` returns on every path (P42). One
review round (2 reviewers), nothing real.

## 23 November 2026: version 0.2.57: searching the icons

Choose Icon has a Search field: by the shown name, any case, anywhere in the name; groups without a match and the
vault's own icons (no names) are left out; empty at each opening (the owner, D-050 point 9). The Edit category
dialog: the icon at the left with a pen badge, the whole icon a button, "Name:" beside it (D-056 point 8). One
review round (2 reviewers), nothing real; remarked, not faults: no "no results" line, the search field not focused
at opening.

## 23 November 2026: version 0.2.58: the category dialog's tick box

"Show in sidebar", its square under "Name:" (its own padding taken off), 4 pixels higher (the owner, D-056 point 8).
No reviewers (the owner).

## 23 November 2026: version 0.2.59: the editor's labels 50 to the left

`qml/ItemEditor.qml` `labelWidth` 220 → 170, as the view in 0.2.46 (the owner). No reviewers (one value).

## 23 November 2026: version 0.3.60: WebDAV storage

`ROADMAP.md` step 11 (D-057), the owner's changelist items 1-27; version 0.3.60 at the owner's word. Built:
`src/ui/webdav_client.*` (Qt Network), `src/ui/webdav_sync.*` (download, merge, upload, read back, lock, move),
`src/ui/secret_store*` (keyring, Credential Manager), `src/ui/vault_controller_webdav.cpp`, `qml/WebDavWindow.qml`,
the choice in `qml/WelcomePage.qml`, Settings > Vaults, Tools > Sync Now, the line in the left column;
`openVaultDataWithKey` and `saveVaultData` in `src/core/vault_file.*`. Tests: `test_webdav_client`,
`test_webdav_sync`, `test_webdav_interruptions` (a sync stopped at each of its seven steps loses nothing),
`test_webdav_windows`, with a WebDAV server of our own (`tests/webdav_test_server.*`), and `test_menus`. Four review
rounds: round 1 an open edit kept when another device changed the master password, 403 no longer a wrong password,
redirects, the keyring's question waited for; round 2 names Windows cannot keep, servers without tags; round 3 a
master password changed here sent up, not taken for another device's; round 4 clean. Not testable here: a real
server, the desktop keyring's question, Windows Credential Manager (the owner tests).

## 23 November 2026: version 0.3.61: the first upload to pCloud

The owner's test on pCloud ended as "Not synchronized: another device is saving it". Debug version 0.3.60.1 wrote
every WebDAV request to the `--debug` log: after LOCK on the missing vault file pCloud lists an empty placeholder
with tag, date and size "404 Not Found", which the version check took for another device's vault, three rounds.
Fixed in `src/ui/webdav_sync.cpp` (checkTag reads the file: only content is a version); the test server lists
placeholders the same way; the `--debug` lines kept (the owner's changelist item 3).

## 23 November 2026: version 0.3.62: the WebDAV flow after the owner's pCloud test

The owner's changelist items 1-18: `qml/StorageWindow.qml` (tiles, our own two icons), `qml/WebDavWindow.qml`
rebuilt (server list, folder browser, New folder), the first upload before a new vault is kept
(`VaultController::finishCreating` split from `createVault`), own leftover uploads removed, the same bytes no change,
the unlock page's address, Save closes the editor. Tests: `test_webdav_create` (new), `test_webdav_client`,
`test_webdav_windows`, `test_pages`; the test server learnt subfolders and MKCOL. Three review rounds: round 1 a folder that could not be
opened left Chrono Vault pointing at it (now the folder shown changes only once listed); round 2 a second Connect
kept the first server as the browser's top; round 3 clean.

## 23 November 2026: version 0.3.63: a real file dialog for WebDAV

The owner's changelist items 1-11 and 13 (item 12, the related tests and reviewers, struck: the owner tests it):
`qml/WebDavFileDialog.qml` (new, with `art/folder.svg`), `qml/WebDavWindow.qml` (one button, Browse…, its height),
`qml/StorageWindow.qml` (Local first), the folder's entries with size and time of change. `test_webdav_windows`
updated and run; pictures checked.

## 23 November 2026: version 0.3.64: the unlock page with a vault selector

The owner's changelist items 1-13 (reviewers struck): `qml/UnlockPage.qml` as his mockup with the vault dropdown,
`VaultController::lock` keeps the vault used last (D-030 point 5 replaced), `FilePickers::vaultsFolder` and the
start in Documents/chrono-vault, the tick box explaining the primary vault (D-058). Tests: `test_vaults` and
`test_webdav_windows` updated, `test_file_pickers` (the default folder); related tests pass; picture checked in light
(the test's switch to dark does not take).

## 23 November 2026: version 0.3.65: vaults that are not found

The owner's changelist items 1-9, no reviewers (his limits; review rounds later): `VaultController::checkVaults`
(background, re-checks), `qml/UnlockPage.qml` (his design, the found vaults), `qml/WelcomePage.qml` (not found, ↻).
Tests: `test_vaults` (the check), `test_main_window`, `test_unlock_waits`, `test_webdav_windows` updated.

## 23 November 2026: version 0.3.66: one start page, two forms

The owner's changelist items 1-8, no reviewers: `qml/BigButton.qml`, `qml/WelcomePage.qml` (only open and create),
`qml/UnlockPage.qml` (Open another vault… in the list, Create a new vault… below, the place line), `qml/Main.qml`
(the unlock page's two requests). Related tests pass (D-058 points 11-13).


## 24 November 2026: version 0.3.67: the review rounds skipped in 0.3.63 to 0.3.66

The owner's Proceed, autonomous mode. The reviewers saw the range 0.3.62..HEAD by a `git reset --mixed 0.3.62` (files
untouched, commits put back afterwards). Five rounds; real faults fixed, each with a test: a change kept through a
lock was put at risk without a word when another vault was picked or opened from the unlock page (OR-15; asked again,
and given up only once another vault is really opened, `giveUpKeptChangesOnLeaving`); a password typed for one vault
stayed in the field when the vault shown changed; a cancelled Browse… left Open, Next… or Move greyed out; a refused
New folder left a bogus Back step; a look at which vaults exist, still running, dropped a vault made meanwhile (no
test: it depends on timing, OR-11). Not real: no Unlock button (the owner's design), flicker of the not-found line
(no signal while looking), `#` and `?` in folder names (checked: the address comes back the same). Round 5 found
nothing real. The 12 related tests pass.

## 24 November 2026: version 0.4.70: PIN unlock

The owner's changelist items 1-19 (Proceed; x.y = 0.4 at the owner's word): Settings > Security in the owner's order
with the PIN line, the unlock page's PIN field with "Use master password instead", the PIN only while Chrono Vault
runs, wrong PINs in the master password's waits (D-059). `src/ui/vault_controller_pin.cpp` (new), the controller,
`qml/SettingsWindow.qml`, `qml/UnlockPage.qml`, `qml/PasswordField.qml` (the eye only where allowed);
`tests/integration/test_pin_unlock.cpp` (new). Pictures of both pages checked. One review round, nothing real; two of
its remarks taken (a PIN entry that no longer fits also leaves memory; an empty PIN is no attempt). Related tests pass.

## 24 November 2026: version 0.4.71: the PIN page

The owner's changelist items 1-10: with the PIN the unlock page shows only the logo, "Enter the PIN to unlock", the field
and "Use master password instead" (`qml/UnlockPage.qml`, D-059 point 6); `test_pin_unlock` checks both forms. Pictures
of both checked.

## 24 November 2026: version 0.4.72: Windows Hello on top

The owner's changelist items 1-14. The cause, from Microsoft's documentation: the calls that give a key credential's
window an owner exist only from Windows 11 build 26100; the owner's Windows 10 (build 19045) fell back to calls without
one. Now `IUserConsentVerifierInterop::RequestVerificationForWindowAsync` with Chrono Vault's window, the vault's key under
DPAPI (`src/ui/quick_unlock_windows.cpp`, D-038 point 11); compiled on the twin, the owner tests it. "Unlock with
Windows Hello" as wide as its text (`qml/UnlockPage.qml`, checked in `test_reader`). The translation check of the owner
found every text translatable; `test_every_string_translatable` now also checks choices, continuation lines and lists.

## 24 November 2026: debug version 0.4.72.1: where Windows Hello opens

The owner: in 0.4.72 Windows Hello still opens under Chrono Vault on his Windows 10. The debug version (no tests, no
reviewers, the owner's rule) writes to the `--debug` log at every Windows Hello request the window it is given, Qt's
focus window, the window in front and whose it is, the call used, and the answer (`src/ui/quick_unlock_windows.cpp`).

## 24 November 2026: version 0.4.73: Windows Hello asked by the active window

The owner's changelist items 1-9, from 0.4.72.1's log ("owner 0x0, Qt focus window: none, in front: another program"):
Windows Hello always gets the window that asks (`src/ui/quick_unlock_windows.cpp`), and the unlock page asks only once its
window is active (`qml/UnlockPage.qml`); `test_reader` checks both the active rule and, within a pixel, the button width. Two review rounds: round 1 found that a cancelled Hello
would be asked again at once (the window active again); now asked once per showing of the page; round 2 clean.

## 24 November 2026: version 0.4.74: Windows Hello brought to the front

The owner's changelist items 1-10. 0.4.73's log: owner given, our window in front, the call with an owner, Hello still
behind. Now, as Chromium, Bitwarden and KeePassXC do but without a timer, Windows' Hello window is brought to the front
when Windows reports it shown (`src/ui/quick_unlock_windows.cpp`, the owner's exception to G-3, D-038 point 12). A lost
key turns the setting off (Q15 A; `test_quick_unlock`). Two review rounds: round 1 found that a cancelled
turn-on's late answer could stop the next request's listening (now only the request still asking stops it); round 2
clean.

## 24 November 2026: version 0.5.75: the vault menu

The owner's changelist items 1-8 and 18-22 (autonomous mode). Settings > Vaults has a ⋮ per vault with Lock, Move…,
Forget… and Disconnect…, each only where it can be done; vaults not found are listed (`qml/SettingsWindow.qml`,
`src/ui/vault_controller_vaults.cpp`, D-060). A move locks the vault, copies it, reads the copy back and compares it,
and only then deletes the original; the vault keeps its keyfile, PIN entry and count of wrong passwords, and its
password saved in the primary follows it. `tests/integration/test_vault_menu.cpp` stops a move at every step. Review
round 1 found two real faults: a move to WebDAV could replace a vault another device put there meanwhile (now
`Overwrite: F`, with a test), and the local read-back ran on the window's thread (moved to the save thread).

## 24 November 2026: version 0.5.76: the Sync conflicts dialog

The owner's changelist items 9-12 and 18-22 (autonomous mode). Tools > Sync Conflicts… (`qml/SyncConflictsWindow.qml`)
lists every item a merge left a conflict on, with What, Name, Fields, Where and Why and a legend; Check all, Invert
selection, Use value now, Use other value and Keep both settle the ticked rows; a double click or Settle… on the item
opens `qml/ConflictWindow.qml`, one row per value that differs, nothing chosen beforehand, Apply once every row is
chosen. Built on D-054's notes (`src/ui/vault_controller_conflicts.cpp`); the sides read "Value now" and "Other value",
since a conflict travels with the vault and the device a value came from cannot be told elsewhere. Tests in
`test_elsewhere` (each way of settling, an item deleted elsewhere to the Trash) and `test_item_pages` (the dialog as a
person clicks it). Review round 1 found one real fault: a click ticked a choice itself, so both sides of a row could
show ticked; the controls now show only the window's choice.

## 24 November 2026: version 0.5.77: Import… and Export…

The owner's changelist items 13-22 (autonomous mode). `qml/ImportWindow.qml` asks first where from: another vault
(`readVaultImport`, `src/ui/vault_controller_import.cpp`) or an export; an imported item the vault has is passed over
when the same, and otherwise each differing value becomes a conflict marked "Imported" (`MergeNote::imported`, the key
"source" in the vault file, which earlier versions pass over), settled in the Sync conflicts dialog that opens after
the import. Settings > Vaults' menu has Import… and Export…; a vault not open is unlocked first in a small window. The
old rule of D-035 (an export imported twice gave every item twice) is replaced; `test_items` follows it.
`test_vault_menu` imports from another vault.

## 24 November 2026: version 0.5.78: the person decides

The owner's changelist items 1-18 (autonomous mode), D-061. `src/core/item_differences.cpp` notes every way an
imported item differs, and puts a chosen side in place; `src/core/vault_merge.cpp` notes every two-sided difference of
a sync with this device's value standing (a device id in chrono-vault.conf), and the person's own categories and
templates in the vault's own notes. Contents format 9. `src/ui/vault_controller_conflicts.cpp` gives every kind of
difference a row with its two sides, "Vault"/"Import" or "This device"/"Other device". The windows: P53's alignment,
`qml/TickBox.qml` for clear tick boxes, the master password window's tick boxes swapped and wrapping, every dialog's
texts following its width and its smallest width its content's, the menus' own colour. Tests: `test_item_differences`
(new), `test_vault_merge`, `test_vault_contents`, `test_elsewhere`, `test_vault_menu`, `test_item_pages`. The test files
`scratchpad/conflict-test-1.json` and `-2.json` gained items with 12 to 14 differences, a few, one, and none: 31
conflicts in all.

## 24 November 2026: debug version 0.5.78.1: Import's file dialog in the --debug log

The owner's changelist items 1-8. On Windows, File > Import…, an export of the reference program, Next… sometimes leaves an invisible
window holding the keyboard. The --debug log (`fingerprint.log`) now records each step of Next… (clicked, the Import
window shown again, hidden, the file dialog opening with its owner, returned or cancelled) with Qt's active window and
the window Windows has in front, and a second after the dialog opened every top-level window of Chrono Vault with its
title, class, visibility, place and owner (`src/ui/file_pickers.cpp`, `qml/ImportWindow.qml`). Nothing else changes.

## 24 November 2026: debug version 0.5.78.2: Next… for an export straight to the file dialog

The owner's changelist items 1-6. 0.5.78.1's log of a stuck run showed Explorer's file dialog open, owned by the main
window, active and in front, but hidden; 14 milliseconds before it opened, Next… had shown, raised and activated the
Import window and hidden it again. Now Next… for an export goes straight to the file dialog, the Import window left
hidden as the click left it (`qml/ImportWindow.qml`), and the log names the folder the dialog opens in
(`src/ui/file_pickers.cpp`): a slow drive there would be the other possible cause.

## 24 November 2026: debug version 0.5.78.3: the export's file dialog over the open Import window

The owner's changelist items 1-5. 0.5.78.2's log still showed Explorer's dialog active but hidden, also without the
show-and-hide before it and with a local folder; in every stuck run the window Qt held as active was the hidden Import
window. Now Next… is a button of its own (`importNextButton`), so the Import window never closes on the way: it stays
open and owns the export's file dialog, exactly as Browse… does, whose dialog never stuck. Cancel leaves the window
open; OK reads Import, on the summary only (`qml/ImportWindow.qml`). `test_item_pages` checks the dialog belongs to the
open Import window.

## 24 November 2026: version 0.5.79: Explorer's file dialog no longer invisible on Windows

The owner's Proceed (fix the cause, keep the operating system's own dialogs). The logs of 0.5.78.1 to 0.5.78.3 showed
Explorer's dialog created, active and hidden every time, whatever window owned it, while Notepad's never stuck. The
one step Chrono Vault took that no other program takes: `dialog.winId()` before the dialog opened, forcing the
QFileDialog's own Qt window into being to give it an owner by hand. That step now runs only for Qt's own dialog
(Linux); Qt gives Explorer's dialog the active window as owner (`src/ui/file_pickers.cpp`, D-055). The Next… button of
0.5.78.3 stays; the --debug import lines stay too, written only with --debug.

## 24 November 2026: version 0.5.80: the Windows Hello threads close down COM

The owner's changelist items 1-5. 0.5.79's cause (the dialog's own Qt window) was wrong. A test program on the computer
that fails separated it: the check for Windows Hello made at every start, also with Windows Hello turned off, hung the
run; with its thread closing COM down, or kept alive, it did not (D-055 has the figures and what is not known).
`HelloThread` in `src/ui/quick_unlock_windows.cpp` closes COM down on all three threads; a request is let go of on every
way out.

## 24 November 2026: version 0.5.81: the Sync conflicts windows as Chrono Mail's

The owner's changelist items 1-29 (23 struck), in autonomous mode. `qml/ConflictWindow.qml` and
`qml/SyncConflictsWindow.qml` rebuilt; Retry sync in `src/ui/vault_controller_retry.cpp`; splits, placing a field and
the deletion's side in `src/core/item_differences.cpp` and `src/core/vault_merge.cpp`; six line icons in `art/`;
`tests/integration/test_sync_conflicts.cpp`. Decisions in D-061.
Three review rounds: round 1, Retry sync marked an unchanged item as modified; round 2, no answer when a WebDAV server's
password had to be asked first; both fixed; round 3 clean.

## 24 November 2026: version 0.5.82: what a person guesses is what happens

The owner's changelist items 1-32, after his test of 0.5.81 and an agent that used the program as a person would (D-062).
`qml/VaultPage.qml` (the list, several items, the sidebar's keys, the questions), `qml/DialogWindow.qml` (Esc, Enter),
`Appearance.focusWindow`, `placeItems`/`deleteItems`, `art/crown.svg`, `icons/miscellaneous/laurel3-gold.svg`;
`tests/integration/test_intuitive.cpp` drives it with mouse and keys. `test_sync_conflicts` now uses the program's style.
Three review rounds: in round 1 the coder found Enter on Discard when a change could not be saved; round 2, the mark on
an item just taken from a selection; both fixed with tests; round 3 clean.

## 24 November 2026: version 0.5.83: selected and focused, the Item menu, the empty list

The owner's changelist items 1-26, in autonomous mode (D-063). `qml/VaultPage.qml` (focus apart from selection, the
marks), `qml/Main.qml` (the Item menu), `qml/CategoryMenu.qml`, `qml/EmptyList.qml`, `qml/VaultOverview.qml`,
`qml/TagDialog.qml`, `qml/CustomizePage.qml`, `VaultController::setCategoryOf`, `art/empty-vault.svg`;
`tests/integration/test_selecting.cpp` with the fixture it shares with `test_intuitive.cpp`.
One review round of two, clean. The tests caught that a cut had removed Ctrl+F and the edit kept through a lock; restored.

## 24 November 2026: version 0.5.84: the empty vault mirrored

The owner: the hinges are at the left, as on the program's icon. `art/empty-vault.svg` alone; no reviewers.

## 25 November 2026: version 0.5.85: the tray icon

The owner's changelist items 1-12 (D-064). `src/ui/tray_icon.*` reads the tray's colour and watches it,
`src/ui/system_tray.*` shows the vault for it; `art/chrono-vault-tray.svg` (the owner's) and
`art/chrono-vault-tray-light.svg`; `tests/integration/test_tray.cpp`.
One review round of two: a stray line in `qml/CMakeLists.txt`, removed; nothing else.

## 25 November 2026: version 0.6.86: Audit

The owner's changelist items 1-11, in autonomous mode (D-065). `src/core/password_strength.*`, `src/core/audit.*`,
`src/ui/vault_controller_audit.cpp`, `src/ui/item_list_model.*`; `qml/VaultOverview.qml`, `qml/AuditSource.qml`,
`qml/EmptyList.qml`, `qml/FieldRow.qml`, `qml/VaultPage.qml`, `qml/Main.qml`, `qml/SettingsWindow.qml`; contents format 10;
`tests/unit/test_audit.cpp`, `tests/integration/test_audit_windows.cpp` (a server of our own, never the internet).
One review round of two, clean.

## 25 November 2026: version 0.6.87: the Windows build of Audit

A parameter named as a member stopped Microsoft's compiler; renamed. 0.6.86 has no Windows setup.

## 25 November 2026: version 0.6.88: the topics of Settings

The owner's changelist items 1-14 (D-066). `qml/CategoriesPage.qml`, `qml/TagsPage.qml` and `qml/TemplatesPage.qml` out of
`qml/CustomizePage.qml`; `qml/SettingsWindow.qml`. From this version on, a compile on the Windows twin before the push.
One review round of two, clean.

## 25 November 2026: version 0.6.89: the size of the settings window

The owner: 720 by 625 inside, opened and at least. `qml/SettingsWindow.qml`, `tests/integration/test_appearance.cpp`.

## 25 November 2026: version 0.6.90: the background of every pop-up

The owner's changelist items 1-9 (D-067). `style/Menu.qml`, `style/ComboBox.qml`, `style/PopupPanel.qml`, `qml/Main.qml`,
`qml/UnlockPage.qml`; `tests/integration/test_selecting.cpp` checks every pop-up in both themes, switched while running.
One review round of two, nothing real.

## 25 November 2026: version 0.6.91: the keyboard in dialogs, the text fields' menu

The owner's changelist items 1-13 (D-068). `qml/IconPicker.qml`, `style/TextMenu.qml`, `style/TextField.qml`,
`style/TextArea.qml`, `qml/SettingsWindow.qml`; `tests/integration/test_dialog_keys.cpp`. The style's texts are translated too.
Review round 1: the keys did nothing after the outlined icon was deleted; fixed with a test.
Round 2: the outline cut off in the first column, fixed and looked at; nothing else.

## 25 November 2026: version 0.6.92: exact UI scaling

The owner's changelist items 1-13 (D-069). `style/` (every control with a text), `qml/` (exact sizes, ExactRow, ExactColumn),
`src/ui/program_scale.*`, `src/ui/appearance.cpp`; `tests/integration/test_exact_scaling.cpp`. General's height is exact at
five scalings. The windows open 13 to 20% slower in a debug test.

## 25 November 2026: version 0.6.93: the unlock page at a start

The owner's word: the keyboard waits in the password field. `qml/Main.qml`; `tests/integration/test_dialog_keys.cpp`.
No reviewers, at the owner's word (no more cost than needed).

## 25 November 2026: version 0.6.94: the windows and the scaling

The owner's changelist items 1-9 (D-070). `src/ui/window_memory.*`, `src/ui/file_pickers.cpp`, the windows in `qml/`;
`tests/integration/test_exact_scaling.cpp`, `test_file_pickers.cpp`.

## 25 November 2026: version 0.6.95: the scaling to 200%, two menu entries moved

The owner's changelist items 1-10: `src/ui/program_scale.h`, `qml/Main.qml`, `qml/SettingsWindow.qml`,
`qml/MasterPasswordWindow.qml`; `test_appearance`, `test_menus`. No reviewers.

## 25 November 2026: version 0.6.96: the tray icon

The owner's own `art/chrono-vault-tray.svg` on every tray (D-064); `src/ui/tray_icon.*` and the edged icon are gone.
`test_tray`. No reviewers.

## 25 November 2026: version 0.6.97: long texts in dialogs

The owner's changelist items 1-8 (D-061). `style/ScaledText.qml`, the dialogs in `qml/`; `test_dialog_keys`. Ten dialogs opened
as wide as their text on one line; the sizes remembered from that are not used any more.

## 25 November 2026: version 0.6.98: the texts of Forget

The owner's, one for a vault on this computer and one for a remote one. `qml/SettingsWindow.qml`. No reviewers (words).

## 25 November 2026: version 0.6.99: the "?" of a key in use

Scaled once (D-069). `qml/SettingsWindow.qml`, one value; no test and no reviewers, at the owner's Proceed.

## 25 November 2026: version 0.6.100: padlocks, Open in a vault's menu, round picture buttons

The owner's changelist items 1-12 (D-071). `qml/PictureButton.qml`, `qml/SettingsWindow.qml`, `art/lock-open.svg`;
`tests/integration/test_vault_rows.cpp`. Found by the test and fixed: the window that asks a master password for Import, Export
(and now Open) waited for ever when the right password followed a wrong one.

## 25 November 2026: version 0.6.101: menus

The owner's changelist items 1-7 (D-072). `style/Menu.qml`, `MenuItem.qml`, `MenuSeparator.qml`, `ComboBox.qml`, `scaling.*`;
`tests/integration/test_vault_rows.cpp`.

## 25 November 2026: version 0.6.102: Open's message, the cogwheel's tooltip

`qml/SettingsWindow.qml`, `qml/Main.qml`; `tests/integration/test_vault_rows.cpp` (D-071).

## 25 November 2026: version 0.6.103: the standard password dialog

The owner's changelist items 1-13 (D-073). `src/ui/vault_controller_ask.cpp`, `qml/AskWindow.qml`, `qml/VaultBox.qml`,
`qml/BigPasswordField.qml`, `qml/Padlock.qml` and the windows that asked by themselves; tests in `test_quick_unlock`,
`test_pin_unlock`, `test_items`, `test_item_pages`, `test_vault_rows`, `test_dialog_keys`.

## 25 November 2026: version 0.6.104: the eye

Since 0.6.92 the typed text lay over the eye of a password field. `qml/PasswordField.qml`; `test_vault_rows`. No reviewers.

## 25 November 2026: version 0.6.105: another primary vault

The owner's changelist items 1-9 (D-074). `src/ui/vault_controller*.cpp`, `qml/Padlock.qml`, `qml/AskWindow.qml`,
`qml/SettingsWindow.qml`, `qml/WelcomePage.qml`, the owner's padlocks in `art/`; `test_vault_rows`.

## 25 November 2026: version 0.6.106: Close and Lock per vault

The owner's changelist items 1-12 (D-075). `src/ui/vault_controller*.cpp`, `src/ui/system_tray.cpp`, `qml/UnlockPage.qml`,
`qml/SettingsWindow.qml`, `qml/VaultBox.qml`, `qml/Main.qml`; `test_vaults`, `test_vault_rows`, `test_vault_menu`,
`test_webdav_windows`.

## 26 November 2026: version 0.7.107: a PIN per vault

The owner's changelist items 1-12 (D-076); the version 0.7 his. `src/ui/vault_controller_pin.cpp` anew,
`src/ui/vault_controller*.cpp`, `qml/AskWindow.qml`, `qml/UnlockPage.qml`, `qml/SettingsWindow.qml`; `test_pin_unlock`
anew, `test_quick_unlock`.

## 26 November 2026: version 0.7.108: Open a vault

The owner's changelist items 1-13 (D-077). `qml/StorageWindow.qml`, `qml/WelcomePage.qml`, `qml/Main.qml`,
`qml/VaultBox.qml`; `test_vault_rows`.

## 26 November 2026: version 0.7.109: a Closed vault picked as a file opens at once

The owner's changelist items 1-8. `VaultController::chooseVault` opened every vault picked in the file picker on the
start-up page, also one that needs no password; now it opens it at once. Create a vault and Move a vault in the look of
Open a vault (`qml/StorageWindow.qml`). Item 8 was no fault (a cropped screenshot); its check stays in `test_vault_rows`.

## 26 November 2026: version 0.7.110: opening a vault without a flash

The owner's changelist items 1, 2, 4-9 (D-078; item 3 left out). `VaultController::switchToVault` closed the open vault
first and then made the key (about a second), so the start-up page showed meanwhile. Now `startSwitch` opens the other
vault first while the open one stays, unchangeable; the swap is one step. A failure keeps the open vault and says why; a
kept password that failed is not used again while the primary holds it. `test_vaults` (new: no page between, the
failure), `test_vault_rows`; existing switch tests wait for the switch to end. No reviewers (the owner).

## 26 November 2026: version 0.7.111: question dialogs and where a vault is kept

The owner's changelist items 1-15 (D-079). `qml/DialogWindow.qml`: `fitsContent` for the 16 question dialogs; Enter only
on the selected button; Esc by `escTarget`; Y and N. The missing blue edge: a button given the keyboard through the button
row gets the reason "other", and the window's activation gives it back as "window"; Qt draws the edge only for keyboard
reasons, so a dialog's button holding the keyboard is marked selected (`markSelected`). The key-in-use window of Settings
follows the same rules. Storage pictures in Settings > Vaults and Open a vault; the owner's new `art/crown.svg`. P81: the
translation check counted the n of "\n" as a letter. Tests: `test_intuitive` (new), `test_every_string_translatable`;
`test_selecting`, `test_dialog_keys`, `test_main_window`, `test_tray`, `test_menus`, `test_vault_rows` pass.
Review round 1: the arrows in the key-in-use window threw a script error (a line starting with "("), fixed, with a
test in `test_menus`; round 2 clean.

## 26 November 2026: version 0.7.112: nothing bounces, places pictures

The owner's changelist items 1-9, item 8 (reviewers) struck by the owner. D-046 was kept per list, so a new list got Qt's
default: `qml/VaultBox.qml`'s list, and the lists Qt's style builds for `style/Menu.qml` and `style/ComboBox.qml`, now
stop at their ends; `tests/unit/test_no_bounce.cpp` (new) reads every QML file and fails on a list that bounces. The
places pictures, in the text colour (`IconImage`), in Settings > Vaults, Open a vault's list, the vault dropdown and its
field, the password dialog and Sync Conflicts; the storage pictures only in the Storage tiles (D-079). All twelve
pictures ship with their licence line. Tests: `test_no_bounce`, `test_every_string_translatable`, `test_intuitive`,
`test_vault_rows` pass.

## 26 November 2026: the privacy policy and the terms of service (documents only, 0.7.113)

For Google Drive (`ROADMAP.md` step 15): Google's sign-in screen needs a home page, a privacy policy and terms of
service before the app can be published. `PRIVACY.md` names every internet contact the code makes (the chosen storage,
GitHub's release list, Have I Been Pwned's range and breach list, each website's own icon when turned on) and the
`drive.file` permission with Google's Limited Use statement; `TERMS.md` the AGPL-3.0-only licence, no warranty, and
the person's own care of master password, keyfile and backups. Both checked against the code while written.

## 26 November 2026: one cloud storage base class, WebDAV moved onto it (0.8.114)

`ROADMAP.md` step 14 (Google Drive, now before pCloud), first part (D-080). `CloudStorage` is the base of every
storage; `WebDavStorage` is derived from it and makes its requests with the WebDAV client of D-057; the sync of D-057
became `CloudSync`, the same steps for any storage. A WebDAV vault is kept as before, nothing to convert. One list of
storages drives the Storage tiles, the vault lines and places pictures, Disconnect's title, Sync Now and the line under
the vault's name. New test `test_cloud_sync` (a storage without locks, stopped at every step); every WebDAV test passes
unchanged, with `test_vault_menu`, `test_vault_rows`, `test_intuitive`, `test_dialog_keys` and
`test_every_string_translatable`.

## 27 November 2026: Google Drive (0.8.115)

`ROADMAP.md` step 14 (D-080): `GoogleDriveStorage`, derived from the cloud storage base, with only the permission
`drive.file`; the sign-in in the browser with Qt Network Authorization; the "Chrono Vault" folder at the top of My
Drive; Drive has no write that is refused when the file changed, so after every write Drive's version history is read
and a version that came in between is put back and merged (the owner's Q2, A); the newest 10 versions kept. The
Google Drive window, the tile, Move to Google Drive, Disconnect with "Also delete the vault on Google Drive", the
renewed sign-in. Create, open and move a vault are one implementation for every storage now. The program's Google
client comes from the private folder through the build scripts; Qt Network Authorization in the Linux builder image.
Tests: `test_google_drive`, `test_google_drive_interruptions`, against a Google of our own; the WebDAV tests,
`test_cloud_sync`, `test_vault_menu`, `test_vault_rows`, `test_intuitive`, `test_dialog_keys`,
`test_every_string_translatable` and `test_no_bounce` pass.

## 27 November 2026: a Google account per vault (0.8.116)

P86 (D-080 point 13, the owner's Q4 no, Q5 and Q6 yes): `connectGoogleDrive` no longer reuses the run's first Google
sign-in; every Sign in with Google in the Google Drive window opens the browser, and `GoogleSignIn` asks Google for its
account chooser (`prompt` "consent select_account"). A vault keeps the sign-in it was made, added or moved with, so two
vaults on two Google accounts work in one run without a restart. Tests: `test_google_drive` (new: two accounts in one
run, each vault syncing with its own; the account chooser asked at every sign-in) and
`test_google_drive_interruptions` pass.

## 27 November 2026: the account on a cloud vault's row (0.8.117)

D-080 point 20. The cloud line in Settings > Vaults and Open a vault was empty: `qsTr("%1: %2").arg(a, b)` fails in
QML (arg takes one value), so the binding left no text. It now reads "<storage>: <account>". `CloudStorage::signedInAs`
asks the account; `GoogleDriveStorage` answers from Drive's "about"; `shownCloudAccount` shows the kept one, or
WebDAV's user and server. The Google Drive window reads the account at sign-in and keeps it with the places made
there; `CloudSync` asks once for a place without it and keeps it in the place record. Tests: `test_vault_row_accounts`
(new, apart from `test_vault_rows` for OR-11), `test_google_drive` (each vault its own account),
`test_google_drive_interruptions` (an older vault gets its account at its next sync, not asked again), the WebDAV
tests, `test_cloud_sync`, `test_vault_rows` and `test_every_string_translatable` pass.

## 27 November 2026: a double click opens a vault in Settings > Vaults (0.8.118)

D-071: a double click on a vault's row does what Open in its menu does, only where Open is offered, never on the
three dots. Tests: `test_vault_row_accounts` (new case) and `test_vault_rows` pass.

## 27 November 2026: Disconnect deletes nothing, no minimize button, the title, the top bar, Sort By (0.8.119)

Disconnect deletes nothing on any storage: the Google Drive tick box and its delete code are gone, `disconnectVault`
takes only the vault, the dialog has the owner's three paragraphs with the storage and the vault (D-060, D-080 point
16). No minimize button: KDE offers minimize on every dialog-type window whatever its flags (checked on X11 with the
window's allowed actions), never on a utility window; question windows are utility windows on Linux and dialogs
elsewhere, with only the title and close hints (`Appearance.questionFlags`, D-079 point 7). The main window's title is
"Chrono Vault <version>" only (D-017). The padlock's left margin makes the two top bar spaces alike as seen (D-074).
Check for updates above Clear the clipboard. Sort By (D-081): six orders, Ascending and Descending, kept per vault
with each item's use in the vaults file (`src/ui/item_order.*`), headings by title only, a first key bringing its
heading to the top with the list's end laid out first so the last row is never cut off. Tests: `test_intuitive_bars`
and `test_intuitive_sorting` (new, from `test_intuitive.cpp`), `test_pages_second` and `test_menus_second` (new
halves, OR-11), `test_google_drive`, `test_webdav_windows` and the related tests pass, each under 20 seconds.

## 27 November 2026: version 0.8.120, one design for every dialog (autonomous mode)

An inventory of every dialog (a scratch tool that opens each from a clean start at 100% and 200%, pictures and
measures it) found 13 widths, empty bands, fixed content that remembered a size, and buttons of different sizes at
different distances from the edges. `qml/DialogWindow.qml` now holds one design (D-082): a dialog that fits its
content is 440 wide, exactly as tall as its content, never resized, no size kept, scrolling only when the screen is too
small; one edge of 12 all round; the bottom row's buttons as wide as the widest, in a row of their own that leaves out a
hidden button (the box's own list kept a hidden OK's room and an old width). Resizable windows say so and keep their
size under their own name; the Google Drive file dialog apart from WebDAV's. `WindowMemory` reads a new name's size,
so Open a vault keeps its own beside Create a vault. The password and PIN dialogs, the key dialogs, Forget and
Disconnect (paragraphs half a line apart), Export (not bold) and every password field's placeholder follow it. WebDAV
and Google Drive open their file dialog by themselves once connected; a choice goes on at once and Cancel ends it all.
Tests: `test_dialog_design` and `test_dialog_design_200` (new), `test_webdav_windows` (Create, Move and Open sizes, the
direct file dialog for WebDAV and Google Drive), `test_appearance`, `test_dialog_keys`, `test_vault_rows` (its slowest
case moved into `test_vault_row_accounts`, OR-11); the related tests pass, each under 20 seconds alone.
`test_sync_conflicts` and `test_audit_windows` fail as they did in 0.8.119.

## 27 November 2026: version 0.8.121, every dialog as its mockup

`qml/DialogWindow.qml`: the edge 16, 16 between content and buttons, 8 between the buttons of a group; buttons alike
only inside a group (the right group: its own buttons and the standard ones; at the left a `ButtonGap` starts a new
one); a filler between the left and right buttons (a row of buttons cannot grow past them itself, so the right ones
stood short of the edge without a filler of the dialog's own); Discard as a red button of its own at the far left; a
resizable window without a growing part keeps its content at the top; `fitWidth` and `widthResizable` for the WebDAV
window; `enterWithoutButton` for Sync conflict. The style makes buttons, fields and choices 28 high (buttons at least
88 wide) in a window with `dialogDesign`. Each dialog spaced as its mockup (password, PIN, keyfile, Import, WebDAV,
Field Options, updates, Sync conflicts, template editor, file dialog, generator, Settings' bottom row, the key in use).
Google Drive: the sign-in window hides once signed in, the file dialog over the main window stays open while a choice
is carried out and shows a failure itself. Yes and No: a "&" given to a button while it is made draws no text at all
(found with the dialog pictures, on the offscreen and the real display alike); the words are now set without it and the
translator's letter kept for the key. Letter keys: no typed word, no one-second wait. `test_audit_windows`: the window
asked for was larger than the 800 by 800 test screen, which cut it down later; a click before that landed at the cut
edge of the sidebar; the tests now ask a size that fits and wait until the content has it. Tests: `test_dialog_design`
and `test_dialog_design_200` (rewritten to the design), `test_intuitive` split again (two cases to `test_intuitive_bars`,
OR-11), `test_webdav_windows`, `test_audit_windows`; the related tests pass, each under 20 seconds alone.

## 27 November 2026: version 0.8.122, Delete a vault

`VaultController::deleteRefusal` gives the owner's order of checks (primary with other vaults, open, closed);
`deleteVault` deletes only after the vault's own password was proven with `askFor` and `proveWithPassword`: a cloud
vault on its server first (a file already gone counts as deleted), then its files off the window's thread, then
`forgetDeletedVault` takes everything of it off this computer. Its password in the primary is emptied by
`forgetDeletedVaultPasswords` when the primary is shown unlocked; until then "vaults/deleted" keeps it out of the key
store. `qml/DeleteVaultWindow.qml` is the question; `noDeleteWindow` in `qml/SettingsWindow.qml` says why not; the
dots of a row always show, since Delete… is in every menu. `qml/DialogWindow.qml`: Enter never presses a button with
`enterNeverPresses`. Tests: `test_delete_vault` (the checks, a local vault with everything of it here, a wrong password
and a missing keyfile, the only vault, WebDAV, a server that fails, stopped at every step, Google Drive's trash) and
`test_delete_vault_windows` (the three dialogs, their order, Enter and Esc, the start page); the related tests pass,
each under 20 seconds alone.

## 27 November 2026: version 0.8.123, the Delete dialog as its mockup

`qml/DeleteVaultWindow.qml`: `fitWidth` from the question's own width (TextMetrics), never under 440, so it stands on
one line in every language; the line "Enter the password of the vault you are about to delete." in the field's group;
the hint "Password" always; "This vault requires its keyfile.". `test_delete_vault_windows` checks them;
`test_delete_vault_windows`, `test_dialog_design` and `test_every_string_translatable` pass.

## 27 November 2026: version 0.8.124, the tray icon follows its setting

`SystemTray` shows its icon only while `keepInTray` is on and follows `keepInTrayChanged`; `main.cpp` starts
minimized to the taskbar when the icon is off. `test_tray` passes; its new case is skipped on the offscreen test
platform (no tray) and passed once on the real desktop.

## 27 November 2026: version 0.8.125, the master password before the fingerprint

`VaultController::setQuickUnlock(true)` keeps a key only when the open vault's own master password was typed and
proven just now (`askFor`, `proveWithPassword`), and keeps the key proven. In Settings > Security the box opens
`fingerPasswordWindow`, an `AskWindow` with the new `typedOnly` (no finger asked or offered). `test_quick_unlock`
(new case: without, wrong and cancelled keep nothing) and `test_reader` (new window case: ticking asks the password,
wrong and Cancel keep nothing, the right one goes on to the touch, unticking asks nothing) pass, with
`test_pin_unlock`; each under 20 seconds.

## 27 November 2026: version 0.8.126, the master password, not the open vault's

The owner: the master password is always the primary vault's. `setQuickUnlock(true)` now needs the primary vault's
master password typed and proven just now, and keeps the open vault's key as before 0.8.125; the box opens the
standard dialog for the primary vault, unchanged (its own title and OK of 0.8.125 removed). `test_quick_unlock` and
`test_reader` check it with a second vault open (the open vault's own password asks no finger); both pass, with
`test_pin_unlock`, each under 20 seconds.

## 27 November 2026: version 0.8.127, Make primary asks the master password

`VaultController::makePrimary` moves the crown only with the current primary's master password typed and proven just
now; "Make primary" in the question opens `primaryPasswordWindow`, the standard `AskWindow`, for the current primary.
`test_vault_rows` checks a wrong password, the new vault's own, Cancel and a call without the password (nothing moves)
and the right one (the crown moves); it passes in 16.3 seconds, `test_vault_row_accounts` in 10.0.

## 27 November 2026: version 0.8.128, the password dialog per action, the fingerprint for the administrator

`AskWindow` takes `action` and shows that action's words; every caller passes it (`unlockFirst`'s own word became
`afterwards`). `VaultController::setQuickUnlock` keeps only the primary's key (the open primary's, or from the master
password just proven), `keepForThisVault` only for the primary, `forgetQuickKeysButPrimary` at the start, `makePrimary`
turns the finger off. `forgetVault` and `disconnectVault` need `typedProofOf` for a vault not open (`ownerOf`); the new
`VaultPasswordPart.qml` asks it inside their dialogs. `setPinFor` takes the open vault's own key. Tests:
`test_quick_unlock` (the primary's key only, no open vault, Make primary, earlier keys removed), `test_reader` (the
fingerprint dialog's words, every action's words, Forget's password part), `test_pin_unlock`, `test_vault_menu`; the
related tests pass, each under 20 seconds.
Review: a finger was asked for the open vault's PIN, and Forget left the proof in memory; both fixed, round 3 clean.

## 27 November 2026: version 0.8.129, Forget, Disconnect and Delete: the password first, then the warning

0.8.128 put the password inside the warning, one dialog; the owner had asked for two. Now `forgetAsk`,
`disconnectAsk` (Settings) and the `deleteAskWindow` inside `DeleteVaultWindow` are `AskWindow`s with the actions
forget, disconnect and delete; a right password hands its proof on (`handOn`) and opens the warning, which wipes it when
it closes. `VaultPasswordPart.qml` is removed. Tests: `test_reader` (the words, Forget and Disconnect: password first,
a wrong one stays, Cancel on the warning forgets nothing and leaves no proof), `test_delete_vault_windows` (the same for
Delete; Enter on the warning is Cancel); the related tests pass, each under 20 seconds.

## 27 November 2026: version 0.8.130, the warning first, then the password

The owner changed his mind after 0.8.129. The warnings open from the menus again; their buttons open `forgetAsk`,
`disconnectAsk` or `deleteAskWindow` for a closed or locked vault, whose `right` acts. `AskWindow` hands no proof on
any more (`handOn` removed). A failed delete says why in the password dialog and asks again. Tests: `test_reader` and
`test_delete_vault_windows` rewritten for the order; the related tests pass, each under 20 seconds.

## 28 November 2026: version 0.8.131, a locked vault only; Continue, then the red action

The owner: the warning's Delete no longer deletes, so it says Continue, the same for Forget and Disconnect; all three
require a locked vault. Settings > Vaults: Forget and Disconnect on an open or a closed vault show the refusal of
Delete ("…must be locked before it can be forgotten." / "…disconnected."). The warnings' one button is Continue, plain,
next to Cancel; the password dialog (`qml/AskWindow.qml`) shows Forget, Disconnect or Delete apart at the far left in
#ff6b6b, Cancel the default, and Enter in its field presses Cancel. The open vault's one-step Forget and Disconnect are
gone. Tests: test_delete_vault_windows (the refusals of all three, Continue beside Cancel, the red action at the left,
Enter cancels), test_reader, test_webdav_windows (Disconnect refused while open, then locked through both dialogs);
the related tests pass. No reviewers (the owner).

## 30 November 2026: 0.8.132, fingerprint unlock always finds the key

On the laptop, fingerprint unlock failed after a start at login: the journal said Qt could not send the keyring search
(`SearchItems`) because `QMap<QString, QString>` was not registered for D-Bus. The `LinuxQuickUnlock` constructor in
`src/ui/quick_unlock_linux.cpp` now registers it, which also covers storing the key and turning fingerprint unlock off.
New test `test_quick_unlock_linux`. The keyboard block at a start at login is a separate fault, still open: tests on
the laptop showed no keyboard grab by Chrono Vault, no hang, and the keys delivered by X but unused by every program.

## 5 December 2026: 1.0.133, every field's name can be changed, and the new workflow

The owner could not rename a field that came from a template (One-time code): Field Options switched its name box off
(`nameField.enabled = field.role === ""` in `qml/ItemEditor.qml`), from D-015 point 3, taken in autonomous mode. Now
every field's name can be changed; a template's field keeps its role and carries the name as its label (contents format
11, `src/core/vault_contents.cpp`); `fieldName()` gives the name shown everywhere (editor, conflicts, export, merge
notes). Emptied or given its template's name, it follows the language again. Tests: test_vault_contents (the name kept
with the role, format 11, a field with neither role nor label refused), test_item_pages (renamed and emptied through
Field Options); test_json_export, test_item_differences, test_vault_merge, test_sync_conflicts pass.

Version 1.0.133 marks the move to the new workflow (the owner): delivery by the owner's delivery level with
`commit.sh`, `push.sh`, `build.sh` and `release.sh` (D-010); the project's rules now in its private `PROJECT-RULES.md`;
`AGENTS.md` names the new scripts.

## 5 December 2026: 1.0.134, a vault's own name and Rename

The owner's pCloud vault, added through WebDAV, showed as "rob 2": a cloud vault was shown by its working copy's name,
which gets a number when that name is taken here. `VaultController::vaultNameOf` now gives the name the person gave the
vault on this computer (`vaults/names` in the vault list), else `fileNameOf`: a cloud vault's file on the server, a local
vault's file. Every window passes `vaultNamesRevision`, so it follows a rename; the messages use the same name; the open
vault's name has its own signal, so a rename does not clear the unlock page. Rename… and its dialog in Settings >
Vaults (`qml/SettingsWindow.qml`). A move carries the name, Forget, Disconnect and Delete take it away
(`carryVaultSettings`). Tests: test_vault_menu (renamed, after a restart, emptied, moved, forgotten; a WebDAV vault by
its server name), test_delete_vault_windows (Rename… in Settings); the related tests pass.

## 5 December 2026: 1.1.135, a vault's own code and a sync at Lock and Close

The first of three versions for Move, Rename and Find vault…. `VaultContents::vaultId` (contents format 12): written
into a new vault before it is shown (`createVault`, `createWebDavVault`), given to an older vault when it is opened
(`VaultController::giveVaultCode`: a local vault at the unlock, a cloud vault after a sync that reached the server);
the merge keeps the other side's code (`mergeContents`). A first try gave the code after the first sync of a new vault
too: its extra save got in the way of whatever the person did next (two WebDAV tests failed and took 30 seconds), so a
new vault has it from the start. Lock and Close: `syncBeforeLeaving` hands the running sync over to finish what is not
on the server yet, with its own copy of the key until it ends. Cutting it off at the next unlock left the vault locked
on the server for two minutes (seen in the sync log: LOCK 423 on every later sync), so it is never cut off: the
unlock's sync, Forget, Disconnect, Delete and Move wait for it (`afterLeavingSync`). A read-only vault gets no code. Tests: test_vault_contents, test_vault_merge, test_vault_controller, the new
test_webdav_code (every device ends with the server's code, a working copy never makes one; Lock and Close send the
change, and lock when the server refuses); the related tests pass.

## 5 December 2026: 1.1.136, Not found, Find vault…, Move and Rename

`vault_controller_relink.cpp`: `relinkVault` (the bookkeeping Move had, shared now), the not-found state (`isGone`,
`markGone`, `isNotFound`, `retryNotFound`), `syncFirst` with the key just proven, `prepareMove`, `renameVault` (the
file, through Move within its folder or on its server), the find calls with `checkFound` and `takeFound`, and
`moveWorkingCopiesIntoFolders` at the start. `CloudSync` ends with `Gone` when a vault synced before is missing on the
server. QML: the broken chain (`art/vault-not-found.svg`, `Padlock.qml`), "Vault not found" in `Main.qml`, Find vault…,
Move… and Rename… with the password first in `SettingsWindow.qml`, a find mode in the WebDAV and Google Drive windows.
Two slips found by the tests and fixed: the Gone branch broke the sync's if/else, so every sync said "Not
synchronized:"; Retry was never answered while a vault was open (an early return). Tests: the new test_find_vault,
test_vault_menu (renamed on disk and on the server), test_delete_vault_windows (Rename… and the not-found dialog);
test_vault_rows split in two (OR-11); the related tests pass. The reviewers found three more, fixed with tests: Find
vault… dropped a working copy that did not open with the password given (it now refuses and changes nothing); a Find
vault… on a server broken off midway is finished at the next start; a Rename that waited for a sync from a lock kept
the old name; a working copy deleted by hand is made again from the vault found.

## 5 December 2026: 1.1.137, the vaults' order by dragging

`VaultController::moveVaultInList` reorders the list and writes the primary down first when none was ever made one.
Settings > Vaults: a grip with a `DragHandler` on each row; the dragged row follows by a `Translate`, the rows it
passes move a row's height; Esc (the window's own Esc shortcut while dragging) and letting go outside the list put it
back. Tests: test_vault_menu (the order after a restart, the primary unchanged, positions out of range), and
test_delete_vault_windows (a real drag with the mouse, Esc during a drag).

## 5 December 2026: 1.1.138, the owner's decisions on the coder's own choices

The owner went over every choice of 1.1.135 to 1.1.137 he had not asked for. Lock, Close and Quit no longer lock first
and sync in the background with a copy of the key: `syncBeforeLeaving` says "Syncing changes...", syncs, and runs the
Lock, Close or Quit once the sync has no further round (`leaveAfterSync`); the window's close waits for `readyToQuit`.
The background sync and everything waiting for it (`afterLeavingSync`) are gone. Find vault… takes a vault whose code
is not known by its password and writes a code into the vault found. The open vault gone from its server asks at once
(`vaultGone`), and Retry asks the server (`tagOf`) before anything. Tests: test_webdav_code (Lock, Close, Quit),
test_find_vault (unknown code, gone and Retry), test_delete_vault_windows (the dialog of the open vault, the texts).
The reviewers found: a Lock with nothing unsent cut off a round already running (it now waits for it too); a waiting
Quit was replaced by a later Lock; a cancelled Quit never synced again. All fixed, the first with a test.

## 6 December 2026: 1.1.139, package names with hyphens

The owner: the only underscore in a package's name is the one in x86_64. build.sh 1.4.0 and release.sh 1.1.0 copied
from the masters; the Windows setup already had hyphens. The update check (`installerEnding`) looks for `-amd64.deb`
and `-x86_64.rpm`; installs of 1.1.138 and older are updated by hand once (the owner). Test: test_release_check (the
new names, and an underscore name no longer offered). The reviewers found test_updater and test_update_windows still
on the old names; moved to the new ones, both pass.

## 6 December 2026: 1.1.140, Settings opened again on Vaults looks again

On the Windows twin the vaults on P: stayed "Not found" after pCloud Drive brought P: back. The owner found that switching
to another page and back cleared it: the Vaults page looked only when it became visible inside Settings, and Settings
opened again on the page it was last on, where the page stays visible. Settings now also looks when it is opened on
the Vaults page. Test: settings_opened_again_on_vaults_looks_again in test_delete_vault_windows (18.8 s in all).

## 6 December 2026: 1.1.141, a vault card dragged from anywhere

The owner: a drag may start anywhere on a vault's card, the grip stays. The DragHandler moved from the grip to the
card; it never takes a press from the three dots (no take-over from items). Test: test_vault_card_drag, new, with the
grip's drag test moved out of test_delete_vault_windows, which went over 20 seconds with the new test.

## 6 December 2026: 1.1.142, a vault on a server in the list once

A screenshot showed the same WebDAV vault twice. pCloud held one file; opening a vault on a server never looked
whether it was in the list already, so each opening made a working copy and a card of its own (the Windows twin had
"webdavault" twice). The owner: the same account and address is refused, with "That vault is already in your list.",
and the doubles are removed; another way to the same file stays allowed (D-088). cloudPlaceIdentity compares storage,
account, folder and file; removeDoubleVaults runs at start, removing an extra card only when its working copy is
unchanged since its last sync, written down first so a broken-off start finishes it. Test: test_double_vaults, new;
the two-device tests of test_webdav_sync and test_google_drive now make the second device before the first lists the
vault, so each keeps a list of its own.

## 7 December 2026: 1.2.143, only our licence in the About box

The owner: the About box's text holds only the text of the licence file, nothing else, and `LICENSE` loses its hard
wraps inside sentences, so the text wraps to the width of the field. `LICENSE` now has one line per paragraph, not a
word changed; only the title, the copyright line and the sample notice of "How to Apply" keep their own lines. The
About box shows it as plain text, without the heading line; the other licences are no longer inside the program and
ship beside it in `licences/` of every package, as before (D-021). Test: test_main_window's About box test. The owner
set the version to 1.2.

## 7 December 2026: 1.2.144, the About box as section 6 says

The owner asked whether the About box follows section 6 of the application requirements; most sizes, the link colour
and the buttons did not. Now: 18 around everything, an 80-pixel icon, 18 to the text lines and to the licence field,
a text box of 629 by 302 whose border stands still around the text in view, 12 inside it, the scroll bar 18 wide and 6
beside it, 24 to the buttons, Check for update 150 by 36, Close 100 by 36, the content 689 by 496 at the least; the
link, the handle and the buttons' gradient and outline in section 6's colours. DialogWindow lets a window set its
edge, its gaps and a face for its standard buttons; the style's scroll bar a width and a handle colour; every other
dialog keeps its look (D-021). Tests: test_about_box, new (sizes and pixel colours in both themes); test_main_window's
sizes; test_dialog_design leaves the About box to test_about_box.

## 7 December 2026: 1.2.145, the About box at 11 points

Beside Chrono Compare's About box, Chrono Vault's text was smaller: Chrono Vault uses 10 points everywhere (D-017),
Chrono Compare the desktop's size, 11 points on the owner's PC. The owner: the About box is 11 points, and section 6 of
the application requirements says so. The window's own font is the program's asked size times 11/10, so the UI
scaling enlarges it as every font; the name line 1.4 times that (D-021). Test: test_about_box checks the sizes.

## 7 December 2026: 1.2.146, the answer of Check for update 360 wide

At 11 points "You have the newest version, 1.2.145." broke before the version: the answer beside Check for update was
at most 260 wide. The owner: 360, room enough without touching Close.

## 7 December 2026: 1.2.147, the answer of Check for update 16 from the button

Section 6 now asks 16 between Check for update and the text after it, in an area 360 wide that wraps; the row of
left buttons gave 8. The answer takes 8 more on its left. Test: test_about_box.

## 28 December 2026: 1.2.148, Empty Trash, Delete Permanently, a copy button on every field

"Empty Trash…" in the right-click menu of Trash in the sidebar; "Delete Permanently…" on any selected item, always in
the Item and right-click menus, with Shift+Delete and a line in Settings > Keyboard shortcuts, always after its question
(D-089). The one-time code's copy button is on every field, shown only under the mouse; values wrap a little earlier,
so the button never covers them (D-039). Settings > Vaults shows a vault's full file name (D-084). Tests:
test_deleting, new; test_menus, test_selecting, test_intuitive, test_vault_rows, test_delete_vault_windows.

## 28 December 2026: 1.2.149, the copy button next to the three dots

The copy button stood where the one-time code has it, which left a gap for a ring no other field has. Now it stands
directly left of the three dots; the one-time code's row is unchanged. The values of all other fields have their width
from before 1.2.148 back (D-039). Tests: test_deleting, test_menus.

## 28 December 2026: 1.2.150, a long label on two lines

A field's label in an item's view was cut with "…" at the width of its column. It now wraps onto a second line, and
only a label too long for two lines is cut; the row grows with it (D-033). The editor keeps its labels on one line.
Test: test_item_pages, inside the first test, because a window more took the file past its 20 seconds.

## 30 December 2026: 2.0.156, font scaling, and the library in the project

The Chrono Quick Library 0.0.24 comes with the program, in `chrono-quick-library/`; nothing is fetched and no folder beside this one
is looked for. Settings, General has Font scaling: every text follows it, rows, cards, buttons and fields grow, and at 0 the sizes are
the old ones. With larger text in a narrow view a field's name stands above its value, the buttons of a list's rows go below them, and
the unlock page scrolls. What it taught: a row that breaks must be told so after its layout, or the layout never comes to rest; a
minimum width given up for larger text must stay at 0, or a narrow window squeezes what it showed before; and the library's window
that can be resized brings a maximize button, which a question window here never has. Tests: test_font_scaling, test_font_sizes_1 and _2, and
test_old_vault (a vault made by 1.2.150), new.

A test program ended with "unaligned tcache chunk detected". The cause was older than this version: Qt keeps the last error of a
connection to the message bus without a lock and writes it at every call that waits, and Chrono Vault asked for a fingerprint reader,
and the keyring, in threads of their own over the connection all threads share. Two answers at one moment damaged the memory, so
Chrono Vault on Linux could stop now and then, mostly at its start. Each such task has a connection of its own now
(`src/ui/own_bus_linux.h`); one that brought up a question of the desktop stays open, for some keyrings take the question away with it.

Two more lessons. "At 0 everything as before" was true at a UI scaling of 100% and 200%, but at 90% and 130% rows stood a pixel off, or
broke: sums of fractions round differently in a Flow or a GridLayout than in the library's CExactRow. So a row stands in a CExactRow as
long as the text isn't larger, and only then in one that breaks. And a window keeps the size the person gave it, so when larger text
needs more height its content scrolls between title and buttons, and it is never narrower than its buttons.

A build with Makefiles stopped at the translations, for their folder was not there; Ninja makes it by itself. CMake makes it now.

## 29 December 2026: 2.0.155, on library 0.0.11

The library chooses the first language now, also for Restore Defaults; our own code for that is gone. The Google Drive
window says where Move… is. When the vault that was found can't be written, the message says so and no longer speaks of
"its code"; it doesn't say "read-only", because a full disk or a lost connection gives the same answer.

## 29 December 2026: 2.0.154, thirteen languages

1. Every text is translated in twelve languages, each in a `.po` file; a language without a text fails a test (D-091). Qt's own words
   (Cancel, Apply, the names of the keys) are put into the same catalogs, for the packages have no translations of Qt.
2. A window that only asks was 440 wide in every case; it is wider where the buttons of a language need it. Every window was looked at in
   all languages by a program that measures each text.
3. An edit that was not saved in a window in the tray was lost at a logout on Wayland: Qt ends the program with `_exit` when the
   compositor goes, so nothing can run at that moment. A sealed copy on the disk brings it back (D-092).

## 29 December 2026: 2.0.153, shortcuts with Shift and a sign

With the Chrono Quick Library 0.0.8 a shortcut such as Ctrl+Shift+8 works; before, it was kept as Ctrl+Shift+* and never ran. Such a
kept key is corrected when it is read. On Windows Qt gets the arguments unchanged.

## 28 December 2026: 2.0.152, the library is fetched

CMake takes the Chrono Quick Library with FetchContent: the folder beside this one first, else its version on GitHub. The picture
`art/vault-not-found.svg` was used since 1.1.136 but not in git, so a clean copy could not be built; it is in git now.
It builds and passes its tests on Windows too. Every window is gone before a restart begins, the icons come from the library's own parts, a
translation is no longer looked for, the Linux packages get the UI themes, and a test sees that Qt gets `-nograb`.

## 28 December 2026: 2.0.151, on the Chrono Quick Library

All windows moved to the Chrono Quick Library (D-090); our own style, scaling, updater, window memory, file windows,
About box and update windows are gone from here. `src/core` is as it was. What it taught: a scrolling page whose
width follows the window, in a window whose least width follows its page, never comes to rest; a question must be closed
before what follows it opens a window; Esc must be named for a question with only Yes and No, or it answers No; and a
restart that was asked for must be taken back when the quit is cancelled. The first start copied the shipped icons with a
wait for the disk after each file, also in 1.2.150: many seconds on a busy disk; it no longer waits. Tests:
test_library_windows, test_closing and test_theme_colours, new; the others
use the library's windows; the tests of what is now the library's own went with it (test_about_box, test_appearance,
test_exact_scaling, test_updater, test_update_windows).

## 31 December 2026: 2.1.157, the spacing standard

Every gap is 6, 12, 18 or 24 (D-093), with the library 0.0.26. What it taught: a tick box and a radio button of the library have no
room around them any more, so the extra room some places took off or added again went away; and where a window's edge became
narrower than a scroll bar, the bar needs room of its own beside the content. Tests: test_dialog_design also measures the 24
above the buttons.
A handle of the splitters is as wide as its line now, with a wider mask to hold it: the gaps beside it are then what they look
like. On a closed screen a drag of the sidebar follows the real pointer, so a test asks who holds the mouse, not how wide it got.

## 31 December 2026: 2.1.158, the smallest size of the main window

The main window has a smallest size that grows with the UI scaling (D-094), with the library 0.0.27. The places of the splitters are
kept as sizes at 100%, so another scaling takes them along. What it taught: before its first layout a part of a split view has no
width yet, and an editor that is opened then must not be scrolled for that width. New tests: test_smallest_size,
test_smallest_size_languages and test_splitters. Changed tests: test_tray starts at a UI scaling at which its kept size is allowed;
test_menus lets the sidebar start at its narrowest on a small screen; test_font_scaling finds Generate below the password only in a
narrower window, because the list now gives way to the editor.

## 1 January 2027: 2.1.159, no cut buttons in Settings

The library 0.0.29: Settings and Keyboard Shortcuts are 780 wide and their list 20 wider, so Import and Export are whole beside the
two buttons of the page Vaults in German, which they were not. Nothing in the program itself counted on the 760. New test:
test_settings_buttons, in all languages with normal text and in the four longest ones with the largest. Changed in
test_font_scaling: the width of the two windows, 780 in place of 760.
test_smallest_size_languages gave the line above the list 5 ms for its layout, too little on a busy computer; it waits for it now.
