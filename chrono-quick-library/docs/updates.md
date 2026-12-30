# Updates

The update of every Chrono program, in `src/chrono_quick/updates/`. A program hands in its name, its GitHub repository and its version (`ProgramFacts`), and `CProgram::start()` makes the updater. A program without a `repository`, without `settings`, or with `hasUpdater = false` has none: `CProgram.updater` is null then.

```qml
CWindow {
    id: window
    CUpdateSteps { window: window }
    Component.onCompleted: {
        open()
        if (CProgram.updater)
            CProgram.updater.startAutomaticChecks()
    }
}
```

and in `main()`, after `start()`:

```cpp
CUpdater* updater = CProgram::instance()->updater();
QObject::connect(updater, &CUpdater::restartRequested, [updater] {
    CProgramRestart::ask({}, updater->installedProgramFile());  // the install replaced the file this copy runs from
    QCoreApplication::quit();                                   // main() calls CProgramRestart::run() last
});
QObject::connect(updater, &CUpdater::quitRequested, [] { QCoreApplication::quit(); });
```

1. **`CUpdateCheck`** (`c_update_check.h`) reads GitHub's list of releases and chooses the offer: the newest release above the running and the skipped version that carries this copy's package (`-amd64.deb`, `-x86_64.rpm`, `-x64-setup.exe`), with GitHub's SHA-256 fingerprint. It needs neither the network nor a window. A release is found only when its tag is the version, and its files end so.
2. **`CUpdater`** (`c_updater.h`) does the work. It knows how this copy was installed: only a copy in `/opt/<package>/` with the system's package record can update itself, where `<package>` is the repository's own name, and so is the name of the program file. Another copy says that it was not installed from a package. It looks on GitHub by itself as Preferences says (Daily, Weekly, Monthly, Quarterly or
   Never; the first look ten seconds after the start, then every hour whether it is time), or when asked. It downloads into the Downloads folder, checks the fingerprint, installs through the system's software installer (PackageKit, which asks for the password) and asks for the restart. Its three records are in the settings under `update/`: how often, when GitHub last answered, and the skipped version.
3. **`CUpdateSteps`** (`CUpdateSteps.qml`) follows it, and opens a [dialog box](dialog-box.md) for each step: Update available (Skip This Update; Update, Close), Downloading update (Stop), Update downloaded (Install, Close), Installing update (Cancel) and Update complete (Restart, Later). Update available names the new version and the one that runs, with a link "What is new in version ... (on GitHub)" to the page of the release; Update downloaded has a link "Saved in ..." that opens the folder; the two in between have a progress bar. An offer that comes by itself blocks nothing and never takes the keyboard. It waits while the main window is hidden (in the tray) or minimized, and while a dialog waits for an answer; a window beside the main window, such as Preferences, doesn't hold it up. Cancel is disabled while the system's installer can't
   be stopped any more. After Later, any later check brings Update complete back. A program makes one, in its main window ([more than one main window](dialog-window.md#more-than-one-main-window)); it serves the About box and the General page too.
4. **The General page** shows Check for updates by itself: the list of how often, Check Now and its answer. Apply keeps the choice, Cancel puts it back, Restore Defaults sets Daily.
5. **A program with unsaved work** ends as at an ordinary Quit: its main window asks first. When the user stays, it calls `CProgram.stay()` ([restart](restart.md)).

The tests never reach the network or install anything: `answerForTests`, `setInstallKindForTests`, `downloadingForTests`, `downloadedForTests`, `installAnsweredForTests` and the others in `c_updater.h` stand in for GitHub, the package records, the timer and the installer.

## What the package needs

The update reaches GitHub over HTTPS. Qt does that with its TLS plugin, which loads OpenSSL when the program runs, and checks GitHub's certificate against the system's certificates. So a program's package carries the TLS plugins and requires the certificates and OpenSSL:

1. `packaging/builder/build_in_container.sh`, beside the other `copy_plugins` lines:

   ```bash
   copy_plugins tls '*.so'
   ```

2. `packaging/nfpm.yaml`, in the `depends` of the `.deb`:

   ```yaml
         - ca-certificates
         - libssl3 | libssl3t64
   ```

3. `packaging/nfpm.yaml`, in the `depends` of the `.rpm`:

   ```yaml
         - ca-certificates
         - libssl.so.3()(64bit)
   ```

   A program that carries an OpenSSL of its own needs only `ca-certificates`.

Without them the check answers that GitHub can't be reached, on every computer. A package is tried by asking it once. A program can have an option for that, in `main()` after `start()` and before the first window:

```cpp
if (QCoreApplication::arguments().contains("--check-for-update")) {
    CUpdater* updater = CProgram::instance()->updater();
    QObject::connect(updater, &CUpdater::stateChanged, &application, [updater] {
        if (updater->state() == CUpdater::State::Checking)
            return;
        std::printf("%s\n", qPrintable(updater->message()));
        QCoreApplication::exit(updater->state() == CUpdater::State::Unreachable ? 1 : 0);
    });
    updater->checkNow();
    return updater->state() == CUpdater::State::Checking ? QGuiApplication::exec() : 0;
}
```

The check has ended when the state is `Current`, `Available`, `NotInstalled` (this copy doesn't come from a package, so GitHub isn't asked) or `Unreachable` (it failed). `QT_QPA_PLATFORM=offscreen` runs it without a screen.

## Windows and phones

On Windows a copy counts as installed when `unins000.exe` stands beside the program file. Install starts the setup and gives `quitRequested()`, so that the setup can replace the program; starting the new version is the work of the setup. When the program stays open after all, the downloaded update is offered again. A real update was not tried on Windows yet. On a phone programs come from the system's own store: `hasUpdater = false` there.
