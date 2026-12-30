# Translations

The library is translated in 13 languages: US English, which is written in the code, and `da`, `de`, `en_GB`, `es`, `fr`, `it`, `nl`, `nb`, `pt_PT`, `fi`, `sv` and `ja`. It carries its own translations, as Qt carries those of its own dialogs; the program's catalog holds only the program's own texts.

## In a program

1. **What the library does.** `CProgram` loads three translators, at the start and at every change of language: the program's, the library's and Qt's. A window that is open shows its texts again at once. Nothing of this is in the program.
2. **What the program does.** It compiles its own `.po` files into `.qm` files, carries them among its resources, and names them in `ProgramFacts`: `translations = ":/i18n/chrono-example_"` for `:/i18n/chrono-example_nl.qm`. In its `CMakeLists.txt`:

   ```cmake
   find_package(Qt6 6.10 REQUIRED COMPONENTS LinguistTools)
   file(GLOB po_files CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/translations/chrono-example_*.po")
   set(qm_files "")
   foreach(po_file IN LISTS po_files)
       get_filename_component(name "${po_file}" NAME_WE)
       set(qm_file "${CMAKE_CURRENT_BINARY_DIR}/i18n/${name}.qm")
       add_custom_command(OUTPUT "${qm_file}" COMMAND Qt6::lconvert -i "${po_file}" -o "${qm_file}" -of qm DEPENDS "${po_file}" VERBATIM)
       list(APPEND qm_files "${qm_file}")
   endforeach()
   qt_add_resources(chrono-example chrono_example_translations PREFIX "/i18n" BASE "${CMAKE_CURRENT_BINARY_DIR}/i18n" FILES ${qm_files})
   ```

3. **Its texts** are written in US English: `qsTr("...")` in QML, `tr()` or `QCoreApplication::translate()` in C++. A text that is made in C++ and shown in QML is a property with a signal, or is asked again after `CProgram::textsChanged`; the library's own (`CStandardButton.words()`, the updater, and `CShortcuts` and `CFormats` in a binding that reads their `revision`) do that by themselves; one that is stored stays in the old language.
4. **Gathering them**: `lupdate` over the program's own folders only, with `-extensions cpp,h,qml`, never over the library's, and `lconvert` to a `.pot` for Poedit. The library's `cmake/translations.cmake` shows how.
5. **Another engine.** A program that shows windows with a second `QQmlEngine` calls `CProgram::follow(engine)` when that engine uses nothing of `CProgram`; one that does is followed by itself.
6. **Languages that only the program has**: the list is that of the library. A program that is translated in fewer shows its own texts in English there, so translate it in all of them, or say `hasLanguages = false` and show English only. Another language is a question to the owner.
7. The names of days and months follow the language of the program by themselves ([regional formats](regional-formats.md)).
8. **US English** is what stands in the code, and `CProgram` loads no catalog for it. A program with an English catalog for its plurals ("%n file(s)") loads that itself: a `QTranslator` that is installed while `CProgram.language` is `en_US`, and taken out at `CProgram::changed` when it is another.
9. **Qt's own texts** are read from `qtbase_<language>.qm` in the folder of Qt's translations (`QLibraryInfo::TranslationsPath`), on a user's computer `translations` below the `Prefix` of the package's `qt.conf`. Hardly any text of Qt itself is left to see, and the library has the words of the standard buttons itself, so without these files nothing important is missing. A program that carried `qtbase_*.qm` among its resources and loaded them itself takes both out.

## The library's own catalog

`translations/` holds `chrono-quick-library.pot`, the template Poedit opens, made from `chrono-quick-library.ts` (Qt's own format), and `chrono-quick-library_<language>.po`, one per language. Every text is translated in every language, with its placeholders (`%1`, `%2`, ...) kept; `tests/test_translations.cpp` checks that.

After a change of the library's texts, in the library built on its own:

```bash
cmake --build build --target update_quick_library_translations
```

gathers them again into the `.ts` and the `.pot`; each `.po` is then brought up to date from the `.pot` in Poedit and its new texts translated.

Windows and phones use the same files. The language of the program is the user's choice in Preferences. Without a choice, at the first start and after Restore Defaults, it is that of the computer when it is one of the 13, else US English; also US English in a program without `translations`.
