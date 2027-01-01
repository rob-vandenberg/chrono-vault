# Status

## Now

**Version 2.1.159**: in Settings and Keyboard Shortcuts the list at the left is 20 pixels wider, and so are both windows (780), and
no button below it is cut in any language: in German Import and Export were. With large text "Check Now" and "Import Theme..." on
the page General go below what stands beside them where they have no room. On the Chrono Quick Library 0.0.29, with which a menu has
the right width from the moment it opens. The vault file, the sync, the storages and the settings files are as they were.

**Version 2.1.158**: the main window has a smallest size that grows with the UI scaling (D-094): at 130% the item editor no longer
runs past the right edge of a small window. Splitters stay where the user put them, also at another UI scaling, as far as there is
room; on a screen that is too small the part at the right scrolls sideways. On the Chrono Quick Library 0.0.27: the slider of a
scroll bar stands inside its bar. The vault file, the sync, the storages and the settings files are as they were.

**Version 2.1.157**: every gap in every window is 6, 12, 18 or 24 pixels at 100%, as it is drawn (D-093): 12 around a window, 24
above its buttons, 6 between controls that belong together, 18 between groups. The scroll bars have a new shape and stand beside
what they scroll. On the Chrono Quick Library 0.0.26. Only the look changed: the vault file, the sync, the storages and the
settings files are as they were.

**Version 2.0.156**: larger or smaller text, with the slider Font scaling in Settings, General: it works at once and is kept,
also in an export of the settings. Every text follows, and rows, cards, buttons and fields grow with it; at 0 everything looks
as before. On the Chrono Quick Library 0.0.24, which now comes with the program in its own folder. The vault file, the sync,
the storages and the settings files are unchanged; a vault of version 1.2.150 is opened, changed and read back by a test.
On Linux, asking for a fingerprint reader or the keyring no longer can damage the memory of the program, which could stop it at
its start.

**Version 2.0.155**: on the Chrono Quick Library 0.0.11: Restore Defaults and the first start take the language of the
computer, the heads of the file window can be read in every language, and a kept shortcut never changes because of
another keyboard. Two messages say clearer what to do or what is wrong.

**Version 2.0.154**: Chrono Vault speaks 13 languages, chosen in Settings, General; the first start follows the computer
(D-091). An edit that is not saved survives a logout on Wayland while the window is in the tray (D-092).

**Version 2.0.153**: all windows are on the Chrono Quick Library, with UI themes (high contrast and one's own from a
file), export and import of the settings, and a factory reset that leaves the vaults and their list alone. The
settings of version 1 are taken over at the first start. The vault file, the sync and the storages are unchanged
(D-090). Checked on Linux without a real desktop; not yet built on Windows.

**Version 1.2.150**: a field's label too long for its column in an item's view wraps onto two lines; one that needs
more ends with "…" on the second (the owner, D-033).

**Version 1.2.149**: the copy button of a field stands directly left of the three dots; on a one-time code's row the
ring stays between them (the owner, D-039).

**Version 1.2.148**: "Empty Trash…" in the right-click menu of Trash in the sidebar; "Delete Permanently…" on any
selected item with Shift+Delete, always after its question (D-089); a copy button on every field while the mouse is
over it (D-039); Settings > Vaults shows a vault's full file name, "rob.chronovault" (D-084).

**Version 1.2.147**: the answer beside Check for update in the About box starts 16 from the button (section 6 of the
application requirements).

**Version 1.2.146**: the answer beside Check for update in the About box is at most 360 wide, so "You have the newest
version" and the version stay on one line (the owner).

**Version 1.2.145**: every text of the About box is 11 points at 100% (the name 1.4 times that); the rest of the
program keeps its 10 points (the owner, D-021).

**Version 1.2.144**: the About box is built as section 6 of the application requirements says: its sizes (689 by 496
at the least, an 80-pixel icon, a 629 by 302 licence field with an 18-pixel scroll bar, buttons 150 and 100 wide and
36 high) and its colours in both themes (the owner, D-021).

**Version 1.2.143**: the About box shows only the text of our licence file, wrapped to the width of the field; the
other licences ship beside the program. `LICENSE` has one line per paragraph (the owner, D-021).

**Version 1.1.142**: a vault on a server is in the list once per account and address. Opening it again says "That
vault is already in your list."; the doubles earlier versions made are removed at start, each only when everything in
it is on the server. The same file reached another way (a synced drive and WebDAV) stays allowed (D-088).

**Version 1.1.141**: a vault card in Settings > Vaults can be dragged from anywhere but its three dots ⋮; the grip
"⠿" stays as the sign that it can (the owner, D-087).

**Version 1.1.140**: Settings opened again on the Vaults page looks for the vaults again, so a vault back in its
place (a drive come back) is no longer shown "Not found" (the owner).

**Version 1.1.139**: the Linux packages are named with hyphens (`chrono-vault-1.1.139-amd64.deb`,
`chrono-vault-1.1.139-x86_64.rpm`), and the update check looks for those names (D-021). An install of 1.1.138 or
older no longer finds an update and is updated by hand once (the owner).

**Version 1.1.138**: the owner's decisions on the coder's own choices of 1.1.135 to 1.1.137. Lock, Close and Quit show
"Syncing changes..." and lock only once the sync is done; a vault whose code is not known is found by its password;
the open vault gone from its server asks at once (Find vault…, Retry, Close); Retry asks the server first; the texts
"Enter the password of the vault", "Checking the vault..." and "Find a vault" (D-085, D-086).

**Version 1.1.137**: the vaults can be put in any order by dragging the grip ⠿ at the left of a row in Settings >
Vaults; Esc or letting go outside the list puts it back; the order is kept on this computer, and the primary never
changes by it (D-087). This finishes Move, Rename and Find vault… (D-085 to D-087).

**Version 1.1.136**: a vault Not found shows an amber broken chain; opening it asks Forget, Find vault…, Retry or
Cancel; Find vault… takes the vault where it is now when it carries the same code. A vault gone from its server is no
longer uploaded again under its old name. Move… and Rename… only on a locked vault, synced first; Rename… renames the
file, here or on the server, with its working copy; Move keeps the vault's own name; every working copy has a folder of
its own, so "rob 2" becomes "rob" (D-086). Next: 1.1.137, the vaults' order by drag (D-087).

**Version 1.1.135**: every vault has a code of its own inside it (contents format 12): a new vault from the start, an
older one the first time it is opened, a vault on a server only when the server is reached; a working copy never makes
one. Lock and Close first try to sync a vault on a server when something here is not there yet; they lock or close at
once all the same (D-085). Next: 1.1.136, the state Not found, Find vault…, Move and Rename (D-086); then 1.1.137, the
vaults' order by drag (D-087).

**Version 1.0.134**: a vault is shown by its own file's name, a WebDAV or Google Drive vault by its name on the server
(no longer "rob 2" after its working copy); Rename… in a vault's menu in Settings > Vaults gives it a name on this
computer only (D-084).

**Version 1.0.133**: every field's name can be changed in Field Options, a template's field (One-time code, User name,
Password, …) too; it keeps its role, and emptied it shows its template's name again. Contents format 11: a version
before 1.0.133 refuses a vault saved by 1.0.133 as made by a newer version (D-015). Android (ROADMAP 17) is on hold
(the owner, 5 December); its plan and changelist wait in `HANDOVER.md`.

**Version 0.8.132**: fingerprint unlock on Linux always finds the key in the keyring: the keyring's search attributes
(a map of text to text) are registered for D-Bus by the fingerprint code itself. Before, Qt could not send the search
when nothing else in the program had registered that type first, as after a start at login on the laptop.
The keyboard block on the laptop after login was in the remote desktop client (KRDC): its first connection passes no
keys until the focus moves away from it and back; not Chrono Vault (the owner, 30 November).

**Version 0.8.131**: Forget, Disconnect and Delete require a locked vault; on an open or closed vault Forget and
Disconnect are refused as Delete. A locked vault: the warning with Continue next to Cancel, then the standard password
dialog with Forget, Disconnect or Delete in red at the far left; Cancel the default, Enter cancels (the owner, D-060,
D-083).

**Version 0.8.130**: Forget, Disconnect and Delete on a closed or locked vault: first the warning, then the standard
password dialog; only a right password there acts (the owner, D-060, D-083).

**Version 0.8.129**: Forget, Disconnect and Delete on a closed or locked vault are two dialogs: first the standard
password dialog, then the warning with its question (the owner, D-060, D-083).

**Version 0.8.128**: the password dialog says what the password is for: each action its own title, heading and button
(D-073). The fingerprint is the administrator's: only the primary vault's key lies behind it, it is turned on with the
primary open or with the master password (no open vault needed), and Make primary turns it off (D-043). Forget and
Disconnect ask the password of a closed or locked vault in their own dialog (D-060); Set PIN on the open vault asks no
password (D-076).

**Version 0.8.127**: Make primary vault asks the master password of the current primary vault, in the standard dialog,
before the crown moves (D-074).

**Version 0.8.126**: ticking "Use fingerprint to unlock vault" first shows the standard dialog that asks the master
password (the primary vault's), whichever vault is open; once accepted, the dialog asking for the finger follows
(D-043 point 6). 0.8.125 asked the open vault's own password: wrong.

**Version 0.8.125**: ticking "Use fingerprint to unlock vault" in Settings > Security first asks the open vault's
master password, typed; only then the touch (D-043 point 6). Cancel or a wrong password keep nothing and leave it
unticked.

**Version 0.8.124**: the tray icon is there only while "Keep Chrono Vault running in the system tray" is on, and
follows the setting at once; a minimized start without it goes to the taskbar (D-019).

**Version 0.8.123**: the Delete dialog as the owner's mockup (D-083): just wide enough that its question stands on one
line; "Enter the password of the vault you are about to delete." above the field; the hint "Password" for every
vault; "This vault requires its keyfile.".

**Version 0.8.122**: Delete… in every vault's menu in Settings > Vaults (D-083). The primary while other vaults exist,
an open and a closed vault each say why they cannot be deleted, with Close only. A locked vault asks its own password
(and keyfile) under a bold warning; Delete in red at the far left, Cancel the default; Enter and Esc never delete. A
cloud vault goes from its server first (Google Drive: to Drive's trash); when the server fails nothing is deleted. Then
its files and everything of it on this computer; its password in the primary is emptied at the primary's next unlock.
The only vault deleted leaves the start page. Backups and the keyfile stay.

**Version 0.8.121**: every dialog as the owner's approved mockups (D-082): 16 pixels all round, 8 between the buttons
of a group and alike only inside it, 16 between groups; buttons and fields 28 high, buttons at least 88 wide; Discard
apart at the far left and every red button text #ff6b6b; Import fixed at 440 with its vault list under "Another vault";
the WebDAV window 580 wide with its labels at the left, wider by hand; Skip this update, Show and Delete Field at the
left; three button groups in Sync conflicts; the template editor's list of fields grows with "Add a field" under it; a
resizable window without a growing part keeps its content at the top. Once signed in to Google Drive only its file
dialog is on screen, and a failure shows in its own error line. Yes and No show their words again (a "&" set while the
button was made left them empty). Every key in the item list is a first letter, at once (D-081). In Sync conflict
Enter applies once Apply can be used and no button holds the keyboard. `test_audit_windows` fixed: it asked for a
window larger than the test screen and clicked before the size arrived. `test_sync_conflicts` passes again.

**Version 0.8.120**: one design for every dialog (D-082): a dialog of text, fields and buttons is 440 wide and exactly
as tall as its content, never resized and with no size remembered; a window with a list or editor keeps the size the
person gives it under its own name; one edge of 12 pixels all round; the buttons of a row alike; paragraphs half a line
apart; the password and PIN dialogs and the key dialogs in the same design. Once connected or signed in, WebDAV and
Google Drive open their file dialog by themselves; a choice there goes on at once and its Cancel ends it all. Open a
vault keeps its own size apart from Create a vault. Every dialog is checked by `test_dialog_design` at 100% and 200%.
Two tests fail as they did in 0.8.119: `test_sync_conflicts` (Enter does not apply when no button holds the keyboard)
and `test_audit_windows` (`not_reached_is_never_called_safe`).

**Version 0.8.119**: Disconnect deletes nothing on any storage, with the owner's new text (D-060, D-080 point 16); no
minimize button on any window that asks an answer (D-079 point 7); the main window's title is "Chrono Vault" and the
version only (D-017); the top bar's two spaces alike (D-074); Check for updates above Clear the clipboard in Settings >
General; Sort By with six orders either way, kept per vault, headings by title only, and a key bringing its heading to
the top (D-081). Auto-type, which would count as a use, does not exist yet.

**Version 0.8.118**: a double click on a vault's row in Settings > Vaults opens it, as Open in its menu (D-071).

**Version 0.8.117**: a cloud vault's row shows its account, "Google Drive: <email>" or "WebDAV: <user> on <server>",
in Settings > Vaults and Open a vault, kept in the place record on this computer (D-080 point 20); the empty line fixed.

**Version 0.8.116**: a Google account per vault without a restart (D-080 point 13): every Sign in with Google in the
Google Drive window opens the browser with Google's account chooser; each vault keeps and opens with its own sign-in.

**Version 0.8.115**: Google Drive (D-080, `ROADMAP.md` step 14): sign in with Google in the browser, the "Chrono Vault"
folder in My Drive, the permission `drive.file` only, and nothing lost when two devices write at the same moment.
Before it, 0.8.114: one cloud storage base class with a class per storage, one sync for all, WebDAV moved onto it.

**Version 0.7.112**: nothing bounces anywhere, held by a test (D-046); places pictures in the text colour in every list and dropdown, storage pictures only in the Storage tiles (D-079); before it, 0.7.111: question dialogs as tall as their text, Enter on the selected button with its blue edge, Esc on Cancel or Close, Y and N; a picture of where each vault is kept; the new crown (D-079); before it, 0.7.110: a vault that opens without a password replaces the open one with no page between, and a failure keeps the open one (D-078); before it, 0.7.109: a Closed vault picked as a file opens at once; Create a vault and Move a vault in the look of Open a vault; before it, 0.7.108: Open a vault, with your vaults; the crown in the start-up list (D-077); before it, 0.7.107: a PIN per vault, the lock as a screen lock (D-076); before it, 0.6.106: Close and Lock per vault, the start-up page begins with the primary (D-075); before it, 0.6.105: another primary vault, Remember my credentials, three padlocks (D-074); before it, 0.6.104: the eye of password fields answers clicks again; before it, 0.6.103: one standard dialog for a master password, a PIN or a finger (D-073); before it, 0.6.102: an outdated kept password is said in Settings; before it, 0.6.101: menus fit their entries and close with their window (D-072); before it, 0.6.100: padlocks and Open in Settings > Vaults, round picture buttons (D-071); before it, 0.6.99: the "?" of a key in use at the right size; before it, 0.6.98: the texts of Forget; before it, 0.6.97: long texts break in dialogs of normal width (D-061); before it, 0.6.96: one tray icon on every tray (D-064); before it, 0.6.95: the scaling up to 200%, Options in Tools, Lock vault in File; before it, 0.6.94: the main window keeps its size at another scaling, the others scale along (D-070); before it, 0.6.93: a start on a locked vault waits in its password field (D-068); before it, 0.6.92: exact UI scaling, every text and size (D-069); before it, 0.6.91: dialogs open in their text field, Choose Icon by keyboard, a right-click menu for text fields (D-068);
more room in General. Before, **0.6.90**: every pop-up menu and list on the main menu's background (D-067). Before, **0.6.89**: the settings window 720 by 625 inside (D-066). Before, **0.6.88**: Settings: General, Security, Vaults, Categories, Tags, Templates, Keyboard shortcuts (D-066). Before,
**0.6.87**: 0.6.86 with Microsoft's compiler content (its Windows setup could not be built). **0.6.86**: Audit, `ROADMAP.md` step 12 (D-065): leaked, reused, weak and old passwords and breached websites,
with a score, cards, a sidebar group and remarks; items can be excluded (contents format 10). Before, **0.5.85**: a plain vault in the system tray, seen on dark and light trays (D-064). Before, **0.5.84**: the empty vault's door opens to the left, as the program's icon. Before, **0.5.83**: the focused item apart from the selected ones, gray marks with a thin blue bar, every action in
the Item menu and the right-click menu, Change Category, the tags in Settings > Customize, an empty list's drawing, the
vault's clickable counts (D-063). Before, **0.5.82**: what a person guesses is what happens (D-062): the list, sidebar, search, editor, dialogs and
Sync conflicts by every key and mouse click; several items; Delete asked; Settings > Vaults with Create vault, Open
vault and the primary's crown; 5 pixels free in every button. Before, **0.5.81**: the Sync conflicts windows as Chrono Mail's (D-061): every field of the item, a split that keeps
both values, Retry sync, Keep here only, columns that are dragged; an item deleted here and held by an import simply
imported. Before, **0.5.80**: the threads that talk to Windows Hello close down COM when they end; left open, measurements with a test program hung Explorer's file dialog on one Windows computer (D-055; the owner's test of Chrono Vault itself is due). Before, 0.5.79: Explorer's dialog gets its owner from Qt (did not fix it). Before, **0.5.78.3**: the export's file dialog opens over the Import window, which stays open, as Browse… does, to end the invisible dialog on Windows. Before, **0.5.78.2**: Next… for an export goes straight to the file dialog, and the log names its folder, to prove why Explorer's dialog sometimes stays invisible on Windows. Before, **0.5.78.1**: Import's file dialog in the --debug log, to find why an invisible window sometimes holds the keyboard after Next… on Windows. Before, **0.5.78**: the person decides every difference (D-061): an import makes every way an item differs a
conflict (deleted fields either way, fields, tags, attachments and earlier values only the import holds, category,
Trash, Archive, Favorite, Autosubmit, icon, an item deleted here for good), and a sync every two-sided difference, this
device's value standing; the sides read "Vault" and "Import" or "This device" and "Other device", with "Use …"
buttons; the conflict window's header choices in line with the rows' (P53); clear tick boxes in the Sync conflicts
list; Choose the master password with the saved password's tick box first; dialog texts wrap with the window and no
dialog narrower than its content; the menus in a colour of their own. Contents format 9: older versions refuse such a
vault as newer. Before, 0.5.77: Import… and Export… (D-060): one Import window, from another vault (the list or Browse…, with its
master password) or from an export; an item the vault has is passed over when the same and otherwise a conflict marked
"Imported", settled in the Sync conflicts dialog after the import; Import… and Export… in every vault's menu, a vault
not open unlocked first. Before, 0.5.76: the Sync conflicts dialog after Chrono Mail's (D-060): Tools > Sync Conflicts… lists every item
with a conflict; the ticked rows settled with Use value now, Use other value or Keep both; a double click settles one
item per field; an item deleted on one side and changed on the other kept or moved to the Trash; the item itself shows
"This item has a sync conflict." with Settle… (in place of D-054's note). Before, 0.5.75: the vault menu in Settings > Vaults (D-060): a ⋮ per vault with only what can be done now: Lock,
Move… (between this computer and WebDAV, any way round; locked first, the copy checked before the original goes),
Forget… (never the primary; a WebDAV vault's working copy deleted at once), Disconnect… (two vaults, nothing deleted);
vaults not found listed so they can be forgotten. Before, 0.4.74: Windows Hello's own window brought to the front when Windows shows it; a lost key turns the setting off (D-038 point 12). Before, 0.4.73: Windows Hello always gets the window that asks, and the unlock page asks only once its window is active (D-038 point 11). Before, 0.4.72: Windows Hello opens on top on every Windows (D-038 point 11, the owner's choice B); its button as wide as its text; the translation test also checks texts in choices and lists. Before, 0.4.71: the PIN page as the owner's design: the logo, "Enter the PIN to unlock", the field and the link only (D-059 point 6). Before, 0.4.70: PIN unlock (D-059): Settings > Security in the owner's order with "Use a PIN code to quickly unlock…"; the unlock page asks the PIN after a lock while Chrono Vault runs, the master password at every start and when due; wrong PINs in the same waits. Before, 0.3.67: the review rounds skipped in 0.3.63-0.3.66, done: a change kept through a lock is asked about before another vault and given up only once another is opened; the password field cleared when the vault changes; a cancelled Browse… keeps the choice; Back right after a refused New folder; a vault made during a look at the vaults counts as found. Before, 0.3.66: one start page in two forms (D-058 points 11-13). Before, 0.3.65: the unlock page as the owner's design; only the vaults found are listed, the last used struck through when missing; no vault found shows the start page with ↻ and re-checks (D-058 points 8-10). Before, 0.3.64: the unlock page with a vault selector (each vault its own master password, the last used chosen), a lock keeps the vault used last, new local vaults in Documents/chrono-vault, the primary vault explained (D-058). Before, 0.3.63: Select Storage with Local at the top; the WebDAV window's one button (Connect, then Open, Next… or Move) and Browse… with a WebDAV file dialog of its own; the window as tall as its content (D-057 points 27-29). Before, 0.3.62: Select Storage with a tile per storage; the WebDAV server chosen from a list, the folder in a browser with New folder; a new WebDAV vault kept only after its first upload; leftover uploads removed; pCloud's new tags no longer seen as changes; the server's address on the unlock page; Save closes the editor (D-057 points 20-26, D-034). Before, 0.3.61: the first upload to pCloud no longer ends as "Busy": a lock's empty placeholder is no version (D-057 point 6); every WebDAV request and sync step in the `--debug` log. Before, 0.3.60: WebDAV storage, `ROADMAP.md` step 11 (D-057): a vault kept on a WebDAV server, with a working copy on this device, synced at every unlock, every 10 minutes and within 5 seconds of a save, merged as D-054, uploaded only under a lock and never over another device's version; New vault… and Open vault… ask where; Settings > Vaults with Move to WebDAV… and Disconnect…; Tools > Sync Now (Ctrl+J); the password in the system's store; an untrusted certificate trusted by its fingerprint; plain http with a warning. Before, 0.2.59: the item editor's labels and fields 50 pixels to the left, as the view (the owner). Before, 0.2.58: the Edit category dialog's tick box reads "Show in sidebar", under "Name:" (the owner, D-056). Before, 0.2.57: a Search field in Choose Icon, by name, any case, anywhere in the name (D-050); the Edit category dialog with the icon at the left and a pen badge (D-056). Before, 0.2.56: every category can be edited (name, icon, shown), Reset for a built-in one (D-056); the owner's icons ship, in folders inside folders, named by their file names (D-050). Before, 0.2.55: the font is 10 points on every system, between Windows' 9 and the owner's Linux 11 (the owner, D-017). Before, 0.2.54: the font is 11 points on every system, no longer the system's size, so Chrono Vault looks the same on Linux and Windows under the same scaling (the owner, D-017). Before, 0.2.53: on Windows, turning on Windows Hello opens no box of our own; a red "Waiting for Windows Hello fingerprint..." at the bottom left of the settings window, and Hello opens over Chrono Vault where Windows can (D-038 point 10). Before, 0.2.52: on Windows every file dialog is Explorer's own (D-055); Settings > Security's reminder reads "Ask for the master password again, once every", Change stands right after its text, and the clipboard field is 40 pixels narrower (the owner). Before, 0.2.51: every file dialog as Chrono Viewer's (D-055). Before, 0.2.50: keys a text field never uses are commands while typing (the owner). Before, 0.2.49: narrower Security fields; the sidebar snap at 80 (the owner). Before, 0.2.48: the sidebar snaps after 100 pixels of travel each way (the owner). Before, 0.2.47: item counts above 0 only, long names cut off, the sidebar snap (the owner). Before, 0.2.46: the main window's shortcuts only while it has the keyboard (P33); the owner's layout changes. Before, 0.2.45: merging, `ROADMAP.md` step 10 (D-054). Before, 0.1.44: Settings > Keyboard shortcuts as Chrono Viewer's: every key pressed in the key box is the new key, and a key in use is asked about (D-053). Before, 0.1.43: every dialog also takes Esc in its own keys (D-052). Before, 0.1.42: Esc as Chrono Viewer has it, so it closes the About box also with "Use the Esc key to exit the
program" ticked (D-052). Before, 0.1.41: arrow keys show the item; the cards on the theme's Base colour; the one Notes box per item; the
reference program's twenty field types; our own switch (D-051); `iconPath` for Microsoft's compiler. Before, 0.0.40: the icon picker: the vault's own icons kept in the vault, the shipped icons from `icons/` as
`icons.md` lists them, copied into the person's own folder; the editor's Add, Save and Cancel; the reminder below
Change the Master Password (D-050). Before, 0.0.39: Settings tidied: Autolock's four tick boxes in a frame, the master password reminder every Day,
Month, Quarter (default), Year or Never, "Clear the clipboard after [30] seconds"; normal scroll bars with arrows in
the settings window and the About box; collapsed sidebar entries as tall as expanded; Esc closes the About box; the
Windows setup builds again (D-049). Before, 0.0.38: two files, the vaults in `chrono-vault.conf` and everything else in `chrono-vault.ini`, both in
the program's folder (Windows too, no registry); `--reset` deletes the `.ini` (D-026); no carry-over from earlier
versions. "Use the Esc key to exit the program" in Settings > General (D-048).

## Next task

The owner tests Google Drive with his own Google account (he signs in himself). Then pCloud (`ROADMAP.md` step 15).
Also open: Chrono Mail's dialog details the owner showed (every field shown, Found, orange outlines, a table look,
line icons, a split icon that keeps both values), to be asked.

## Open questions

1. Which other password managers' exports are imported (9.3).
2. Whether a lost master password can be recovered in any way (9.4, OR-15).
3. Unlocking with a fingerprint or face (9.5).
4. Exporting a vault (9.6).
5. How a release is built for Android, macOS and iOS (9.7); macOS and iOS need a Mac with Xcode (D-009).
6. The technique for pCloud and Google Drive, decided when each step is reached (9.8, D-005); WebDAV's is D-057.
7. A push guard against naming the reference program, and the personal-data scan of `gitpush.sh`, before any first
    push (OR-7, OR-10).
8. How the settings window looks on a phone screen, decided at `ROADMAP.md` step 17 (D-011).

Before asking the owner any of these, the coder checks how the reference program does it (OR-16).
