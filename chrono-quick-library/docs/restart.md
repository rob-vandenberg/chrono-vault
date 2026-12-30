# Restart

`CProgramRestart` (`src/chrono_quick/program_restart/c_program_restart.h`) starts the program again after it has ended, after a factory reset or an update.

```cpp
QObject::connect(CProgram::instance(), &CProgram::restartRequested, [] {
    CProgramRestart::ask();       // while the QGuiApplication lives
    QCoreApplication::quit();
});
// ... the windows and the engine are gone; then, last in main():
CProgramRestart::run();
return result;
```

1. **`ask()`** only notes it. Who asks: `CProgram::restartRequested` after a factory reset, and `CUpdater::restartRequested` after an update. A program can ask for a reason of its own.
2. **`run()`** is called when the event loop has ended and the windows are gone, so nothing writes a setting back. When nobody asked, it does nothing. It starts the program once the old process is gone, or after 30 seconds.
3. **`ask(files, program)`**: `files` are deleted before the program starts; one that can't be deleted is skipped. A factory reset doesn't need it: `CProgram` has emptied the settings already. `program` is the file to start instead of the one that ran: after an update `updater->installedProgramFile()`, because the install has replaced the file this copy runs from.
4. **When the user stays**: a program with unsaved work can ask before it ends, and the user can answer Cancel. Then the program calls `CProgram.stay()` in QML, or `CProgramRestart::takeBack()` in C++. Without it the program would start again after its next, ordinary end.
5. The program starts without the files and options it was started with.
6. A program that allows one instance only must give up its place before `run()`, or the new one finds the old one: `startAfter()` waits for the end of the process, so a lock that ends with the process is enough.
7. `setStarter()` lets a test see the start instead of a new process.

On Windows a hidden PowerShell waits for the old process; a real restart was not tried there yet. A program on a phone can't start itself: `run()` returns `false` there, and the user starts it.
