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
#include "chrono_quick/sections_window/c_command_keys.h"
#include "chrono_quick/sections_window/c_settings_file.h"
#include "chrono_quick/sections_window/c_key_catcher.h"
#include "chrono_quick/sections_window/c_keyboard_layout.h"
#include "chrono_quick/sections_window/c_shortcuts.h"
#include "chrono_quick/sections_window/c_window_keys.h"

#include <QKeyEvent>
#include <QSettings>
#include <QTemporaryDir>
#include <QTest>
#include <QWindow>

// --- Version ------------------------------------------------------------
// test_shift_and_signs.cpp 0.0.11

// --- Version history ----------------------------------------------------
// v0.0.11: What is kept stays as it is on another keyboard layout
// v0.0.9: A digit with and without Shift on a French keyboard
// v0.0.8: Initial release

using namespace chrono_quick;

namespace {

CKeyboardLayout layoutOf(const QString& plain, const QString& withShift)
{
    CKeyboardLayout layout;
    for (qsizetype place = 0; place < plain.size(); ++place) {
        layout.plain.insert(plain[place].unicode());
        layout.withShift.insert(withShift[place].unicode(), plain[place].unicode());
    }
    return layout;
}

QKeySequence key(const char* text)
{
    return QKeySequence::fromString(QString::fromLatin1(text), QKeySequence::PortableText);
}

QStringList texts(const QList<QKeySequence>& keys)
{
    QStringList list;
    for (const QKeySequence& each : keys)
        list.append(each.toString(QKeySequence::PortableText));
    return list;
}

} // namespace

// A key with Shift and a sign goes by the key without Shift, on the keyboard in use: Ctrl+Shift+8, never Ctrl+Shift+*, which Qt doesn't run.
class TestShiftAndSigns : public QObject
{
    Q_OBJECT

private slots:
    void init()
    {
        CKeyboardLayout::useForTests(&m_us);
        m_file = std::make_unique<QTemporaryDir>();
    }
    void cleanup() { CKeyboardLayout::useForTests(nullptr); }

    void aPressIsNamedByItsKey()
    {
        const auto named = [](Qt::KeyboardModifiers modifiers, Qt::Key pressed) {
            return QKeySequence(CWindowKeys::pressed(QKeyEvent(QEvent::KeyPress, pressed, modifiers))).toString(QKeySequence::PortableText);
        };
        const Qt::KeyboardModifiers both = Qt::ControlModifier | Qt::ShiftModifier;
        QCOMPARE(named(both, Qt::Key_Asterisk), QStringLiteral("Ctrl+Shift+8"));
        QCOMPARE(named(both, Qt::Key_Plus), QStringLiteral("Ctrl+Shift+="));
        QCOMPARE(named(both, Qt::Key_S), QStringLiteral("Ctrl+Shift+S"));
        QCOMPARE(named(both, Qt::Key_F5), QStringLiteral("Ctrl+Shift+F5"));
        QCOMPARE(named(Qt::ControlModifier, Qt::Key_8), QStringLiteral("Ctrl+8"));
        QCOMPARE(named(both | Qt::KeypadModifier, Qt::Key_Asterisk), QStringLiteral("Ctrl+Shift+Num+*"));
        // No key of this keyboard gives it: the form that Qt runs.
        QCOMPARE(named(both, Qt::Key_section), QStringLiteral("Ctrl+\u00a7"));
        CKeyboardLayout::useForTests(&m_german);
        QCOMPARE(named(both, Qt::Key_ParenLeft), QStringLiteral("Ctrl+Shift+8"));
        QCOMPARE(named(both, Qt::Key_Asterisk), QStringLiteral("Ctrl+Shift++"));
        QCOMPARE(named(both, Qt::Key_Question), QStringLiteral("Ctrl+Shift+\u00df"));
        QVERIFY(QKeySequence::fromString(QStringLiteral("Ctrl+Shift+\u00df"), QKeySequence::PortableText) == CWindowKeys::pressed(QKeyEvent(QEvent::KeyPress, Qt::Key_Question, both)));
    }

#ifdef Q_OS_WIN
    void windowsTellsTheLayoutInUse()
    {
        CKeyboardLayout::useForTests(nullptr);
        const CKeyboardLayout layout = CKeyboardLayout::inUse();
        QVERIFY(layout.isKnown());
        QVERIFY(!layout.withShift.isEmpty());
    }
#endif

    void theQuestionForAKeyKeepsBothKeysOfAPairSo()
    {
        QWindow window;
        CKeyCatcher catcher;
        catcher.setProperty("window", QVariant::fromValue(&window));
        catcher.setProperty("isCatching", true);
        window.show();
        QTest::keyClick(&window, Qt::Key_Asterisk, Qt::ControlModifier | Qt::ShiftModifier);
        QCOMPARE(catcher.property("keys").toString(), QStringLiteral("Ctrl+Shift+8"));
        // A key without a name, such as the accents of a German keyboard, is no key for a command.
        QTest::keyClick(&window, Qt::Key_Dead_Grave, Qt::ControlModifier | Qt::ShiftModifier);
        QCOMPARE(catcher.property("keys").toString(), QStringLiteral("Ctrl+Shift+8"));
        QTest::keyClick(&window, Qt::Key_Ampersand, Qt::ControlModifier | Qt::ShiftModifier);
        QCOMPARE(catcher.property("keys").toString(), QStringLiteral("Ctrl+Shift+8, Ctrl+Shift+7"));
    }

    void itRunsAloneAndInAPair()
    {
        QWindow window;
        window.show();
        QStringList ran;
        CWindowKeys keys;
        keys.setWindow(&window);
        keys.setEntries({{key("Ctrl+Shift+8"), [&ran] { ran.append(QStringLiteral("alone")); }, {}},
                         {key("Ctrl+Shift+7, Ctrl+Shift+9"), [&ran] { ran.append(QStringLiteral("pair")); }, {}},
                         {key("Ctrl++"), [&ran] { ran.append(QStringLiteral("plus")); }, {}}});
        const Qt::KeyboardModifiers both = Qt::ControlModifier | Qt::ShiftModifier;
        QTest::keyClick(&window, Qt::Key_Asterisk, both);
        QTest::keyClick(&window, Qt::Key_Ampersand, both);
        QTest::keyClick(&window, Qt::Key_ParenLeft, both);
        QTest::keyClick(&window, Qt::Key_Plus, both);
        QCOMPARE(ran, (QStringList{QStringLiteral("alone"), QStringLiteral("pair"), QStringLiteral("plus")}));
        // The one of the two that can be pressed on a French keyboard.
        CKeyboardLayout::useForTests(&m_french);
        ran.clear();
        keys.setEntries({{key("Ctrl+Shift+1"), [&ran] { ran.append(QStringLiteral("with Shift")); }, {}},
                         {key("Ctrl+1"), [&ran] { ran.append(QStringLiteral("without")); }, {}}});
        QTest::keyClick(&window, Qt::Key_1, both);
        QCOMPARE(ran, QStringList{QStringLiteral("without")});
    }

    void keptKeysAreCorrectedWhenTheyAreRead()
    {
        QSettings settings(m_file->filePath(QStringLiteral("settings.ini")), QSettings::IniFormat);
        settings.setValue(QStringLiteral("shortcuts/one"), QStringList{QStringLiteral("Ctrl+Shift+*"), QStringLiteral("Ctrl+Shift++"), QStringLiteral("Ctrl+K, Ctrl+Shift+&")});
        settings.setValue(QStringLiteral("shortcuts/two"),
                          QStringList{QStringLiteral("Ctrl+*"), QStringLiteral("Ctrl+Shift+/"), QStringLiteral("Ctrl+Shift+S"), QStringLiteral("Ctrl+Shift+\u00a7")});
        settings.setValue(QStringLiteral("shortcuts/three"), QStringList{QStringLiteral("Ctrl+Shift+F5"), QStringLiteral("Ctrl+Shift+Num+*")});
        const CCommandKeys keys(commands, {{QStringLiteral("zoom"), {QStringLiteral("Ctrl++")}}}, &settings);
        // Ctrl+Shift+8 is the same press as the Ctrl+* of the other command, and Ctrl+Shift+= as the default Ctrl++: those worked before.
        QCOMPARE(texts(keys.keys(QStringLiteral("one"))), QStringList{QStringLiteral("Ctrl+K, Ctrl+Shift+7")});
        QCOMPARE(texts(keys.keys(QStringLiteral("two"))),
                 (QStringList{QStringLiteral("Ctrl+*"), QStringLiteral("Ctrl+Shift+/"), QStringLiteral("Ctrl+Shift+S"), QStringLiteral("Ctrl+Shift+\u00a7")}));
        QCOMPARE(texts(keys.keys(QStringLiteral("three"))), (QStringList{QStringLiteral("Ctrl+Shift+F5"), QStringLiteral("Ctrl+Shift+Num+*")}));
        QCOMPARE(texts(keys.keys(QStringLiteral("zoom"))), QStringList{QStringLiteral("Ctrl++")});
    }

    // On a French keyboard the digits need Shift. Two commands with these keys keep them.
    void aDigitWithAndWithoutShiftStaysTwoKeys()
    {
        CKeyboardLayout::useForTests(&m_french);
        QVERIFY(!CWindowKeys::isSamePress(key("Ctrl+1"), key("Ctrl+Shift+1")));
        QVERIFY(!CWindowKeys::isSamePress(key("Ctrl+K, Ctrl+1"), key("Ctrl+K, Ctrl+Shift+1")));
        QVERIFY(CWindowKeys::isSamePress(key("Ctrl+1"), key("Ctrl+Shift+&")));

        QSettings settings(m_file->filePath(QStringLiteral("settings.ini")), QSettings::IniFormat);
        settings.setValue(QStringLiteral("shortcuts/one"), QStringList{QStringLiteral("Ctrl+1")});
        settings.setValue(QStringLiteral("shortcuts/two"), QStringList{QStringLiteral("Ctrl+Shift+1"), QStringLiteral("Ctrl+Shift+2"), QStringLiteral("Ctrl+Shift+3")});
        settings.setValue(QStringLiteral("shortcuts/three"), QStringList{QStringLiteral("Ctrl+4"), QStringLiteral("Ctrl+Shift+4")});
        CCommandKeys keys(commands, {{QStringLiteral("zoom"), {QStringLiteral("Ctrl+2")}}}, &settings);
        CShortcuts::setProgram(&keys);
        const CShortcuts* const shortcuts = CShortcuts::instance();
        QCOMPARE(shortcuts->keys(QStringLiteral("one")), QStringList{QStringLiteral("Ctrl+1")});
        // The key of the 3 is free, so that one is corrected to what can be pressed.
        QCOMPARE(shortcuts->keys(QStringLiteral("two")), (QStringList{QStringLiteral("Ctrl+Shift+1"), QStringLiteral("Ctrl+Shift+2"), QStringLiteral("Ctrl+Shift+\"")}));
        QCOMPARE(shortcuts->keys(QStringLiteral("three")), (QStringList{QStringLiteral("Ctrl+4"), QStringLiteral("Ctrl+Shift+4")}));
        QCOMPARE(shortcuts->keys(QStringLiteral("zoom")), QStringList{QStringLiteral("Ctrl+2")});
        const auto kind = [shortcuts](const char* text) { return shortcuts->obstacle(QStringLiteral("zoom"), QString::fromLatin1(text)).value(QStringLiteral("kind")).toInt(); };
        QCOMPARE(kind("Ctrl+Shift+&"), int(CShortcuts::Taken)); // the key of the 1, pressed
        QCOMPARE(kind("Ctrl+Shift+4"), int(CShortcuts::Taken));
        QCOMPARE(kind("Ctrl+5"), int(CShortcuts::None));
        CShortcuts::setProgram(nullptr);
    }

    void anImportIsCorrectedAndAnExportHoldsWhatWasKept()
    {
        QSettings settings(m_file->filePath(QStringLiteral("settings.ini")), QSettings::IniFormat);
        QSettings given(m_file->filePath(QStringLiteral("import.ini")), QSettings::IniFormat);
        QSettings made(m_file->filePath(QStringLiteral("export.ini")), QSettings::IniFormat);
        given.setValue(QStringLiteral("shortcuts/one"), QStringList{QStringLiteral("Ctrl+Shift+*")});
        CCommandKeys keys(commands, {}, &settings);
        keys.load(given);
        QCOMPARE(texts(keys.keys(QStringLiteral("one"))), QStringList{QStringLiteral("Ctrl+Shift+8")});
        keys.write(made);
        QCOMPARE(made.value(QStringLiteral("shortcuts/one")).toStringList(), QStringList{QStringLiteral("Ctrl+Shift+*")});
        keys.saveKeys();
        QCOMPARE(settings.value(QStringLiteral("shortcuts/one")).toStringList(), QStringList{QStringLiteral("Ctrl+Shift+*")});
        // On another keyboard the file still means the same sign.
        CKeyboardLayout::useForTests(&m_german);
        QSettings other(m_file->filePath(QStringLiteral("other.ini")), QSettings::IniFormat);
        CCommandKeys there(commands, {}, &other);
        there.load(made);
        QCOMPARE(texts(there.keys(QStringLiteral("one"))), QStringList{QStringLiteral("Ctrl+Shift++")});
    }

    // The import counts what can't be used here; Cancel, which gives back what was written before, keeps all of it.
    void anImportTellsWhatCannotBeUsedAndCancelLosesNothing()
    {
        QSettings settings(m_file->filePath(QStringLiteral("settings.ini")), QSettings::IniFormat);
        QSettings given(m_file->filePath(QStringLiteral("import.ini")), QSettings::IniFormat);
        QSettings made(m_file->filePath(QStringLiteral("export.ini")), QSettings::IniFormat);
        given.setValue(QStringLiteral("shortcuts/one"), QStringList{QStringLiteral("Ctrl+Shift+*"), QStringLiteral("Ctrl+F6")});
        given.setValue(QStringLiteral("shortcuts/two"), QStringList{QStringLiteral("Ctrl+*")});
        CCommandKeys keys(commands, {}, &settings);
        keys.load(given);
        keys.write(made);
        QCOMPARE(texts(keys.keys(QStringLiteral("one"))), QStringList{QStringLiteral("Ctrl+F6")});
        QCOMPARE(CSettingsFile::countMissing(given, made), 1);
        keys.load(made);
        keys.saveKeys();
        QVERIFY(settings.value(QStringLiteral("shortcuts/one")).toStringList().contains(QStringLiteral("Ctrl+Shift+*")));
        // Without such a key nothing is counted.
        given.setValue(QStringLiteral("shortcuts/two"), QStringList{QStringLiteral("Ctrl+F8")});
        made.clear();
        keys.load(given);
        keys.write(made);
        QCOMPARE(CSettingsFile::countMissing(given, made), 0);
    }

    // Kept on a US keyboard, read on a German and a French one, and on the US one again: the settings never change.
    void anotherKeyboardChangesNothingThatIsKept()
    {
        const QString one = QStringLiteral("one");
        const QString two = QStringLiteral("two");
        const QString kept = QStringLiteral("shortcuts/");
        QSettings settings(m_file->filePath(QStringLiteral("settings.ini")), QSettings::IniFormat);
        const QStringList ofOne{QStringLiteral("Ctrl+Shift+/"), QStringLiteral("Ctrl+Shift+=")};
        {
            CCommandKeys keys(commands, {}, &settings);
            keys.setKeys({{one, {key("Ctrl+Shift+/"), key("Ctrl+Shift+=")}}, {two, {key("Ctrl+Shift+7")}}});
            keys.saveKeys();
        }
        for (const CKeyboardLayout* layout : {&m_german, &m_french, &m_us}) {
            CKeyboardLayout::useForTests(layout);
            CCommandKeys keys(commands, {}, &settings);
            QCOMPARE(texts(keys.keys(one)), ofOne);
            QCOMPARE(texts(keys.keys(two)), QStringList{QStringLiteral("Ctrl+Shift+7")});
            keys.setKeys({{QStringLiteral("three"), {key("Ctrl+F5")}}});
            keys.saveKeys();
            QCOMPARE(settings.value(kept + one).toStringList(), ofOne);
            QCOMPARE(settings.value(kept + two).toStringList(), QStringList{QStringLiteral("Ctrl+Shift+7")});
        }
    }

    // A key by its sign that belongs to another command on this keyboard isn't in use here, and is there again on another one.
    void aKeyThatIsTakenHereIsNotLost()
    {
        const QString one = QStringLiteral("one");
        const QString two = QStringLiteral("two");
        QSettings settings(m_file->filePath(QStringLiteral("settings.ini")), QSettings::IniFormat);
        settings.setValue(QStringLiteral("shortcuts/one"), QStringList{QStringLiteral("Ctrl+Shift+*"), QStringLiteral("Ctrl+F6")});
        settings.setValue(QStringLiteral("shortcuts/two"), QStringList{QStringLiteral("Ctrl+*")});
        {
            CCommandKeys keys(commands, {}, &settings);
            QCOMPARE(texts(keys.keys(one)), QStringList{QStringLiteral("Ctrl+F6")});
            keys.setKeys({{one, {key("Ctrl+F7")}}, {two, {key("Ctrl+F8")}}});
            keys.saveKeys();
        }
        CCommandKeys keys(commands, {}, &settings);
        QCOMPARE(texts(keys.keys(two)), QStringList{QStringLiteral("Ctrl+F8")});
        QVERIFY(texts(keys.keys(one)).contains(QStringLiteral("Ctrl+F7")));
        QVERIFY(texts(keys.keys(one)).contains(QStringLiteral("Ctrl+Shift+8")));
        // The default keys leave nothing of it behind.
        keys.setKeys({{one, keys.defaultKeys(one)}});
        keys.saveKeys();
        QVERIFY(!settings.contains(QStringLiteral("shortcuts/one")));
    }

    void keysAreReadAgainWhenTheKeyboardIsKnown()
    {
        const CKeyboardLayout unknown;
        CKeyboardLayout::useForTests(&unknown);
        QSettings settings(m_file->filePath(QStringLiteral("settings.ini")), QSettings::IniFormat);
        settings.setValue(QStringLiteral("shortcuts/one"), QStringList{QStringLiteral("Ctrl+Shift+*")});
        CCommandKeys keys(commands, {}, &settings);
        keys.load(settings); // as a program with an isReserved() of its own does
        CShortcuts::setProgram(&keys);
        CKeyboardLayout::useForTests(&m_us);
        QWindow window;
        window.show();
        window.requestActivate();
        QTRY_COMPARE(CShortcuts::instance()->keys(QStringLiteral("one")), QStringList{QStringLiteral("Ctrl+Shift+8")});
        QVERIFY(!CShortcuts::instance()->hasChanges());
        CShortcuts::setProgram(nullptr);
    }

    void twoWaysToWriteAPressAreTheSameKey()
    {
        QVERIFY(CWindowKeys::isSamePress(key("Ctrl++"), key("Ctrl+Shift+=")));
        QVERIFY(CWindowKeys::isSamePress(key("Ctrl+K, Ctrl+*"), key("Ctrl+K, Ctrl+Shift+8")));
        QVERIFY(!CWindowKeys::isSamePress(key("Ctrl+="), key("Ctrl+Shift+=")));
        QVERIFY(!CWindowKeys::isSamePress(key("Ctrl+Num++"), key("Ctrl+Shift+=")));
        QVERIFY(CWindowKeys::isReserved(key("Shift+8")));

        QSettings settings(m_file->filePath(QStringLiteral("settings.ini")), QSettings::IniFormat);
        CCommandKeys keys(commands, {{QStringLiteral("zoom"), {QStringLiteral("Ctrl++"), QStringLiteral("Ctrl+0")}}}, &settings);
        CShortcuts::setProgram(&keys);
        CShortcuts* const shortcuts = CShortcuts::instance();
        const QString one = QStringLiteral("one");
        const QString press = QStringLiteral("Ctrl+Shift+=");
        QCOMPARE(shortcuts->obstacle(one, press).value(QStringLiteral("kind")).toInt(), int(CShortcuts::Taken));
        QCOMPARE(shortcuts->obstacle(QStringLiteral("zoom"), press).value(QStringLiteral("kind")).toInt(), int(CShortcuts::Own));
        shortcuts->give(one, press);
        QCOMPARE(shortcuts->keys(one), QStringList{press});
        QCOMPARE(shortcuts->keys(QStringLiteral("zoom")), QStringList{QStringLiteral("Ctrl+0")});
        // On a keyboard with a "+" of its own they are two keys.
        CKeyboardLayout::useForTests(&m_german);
        QVERIFY(!CWindowKeys::isSamePress(key("Ctrl++"), key("Ctrl+Shift+=")));
        QVERIFY(CWindowKeys::isSamePress(key("Ctrl+?"), key("Ctrl+Shift+\xdf")));
        CShortcuts::setProgram(nullptr);
    }

private:
    static QList<CShortcutProgram::Action> commands()
    {
        QList<CShortcutProgram::Action> all;
        for (const char* id : {"one", "two", "three", "zoom"})
            all.append({QString::fromLatin1(id), QStringLiteral("Edit"), QString::fromLatin1(id)});
        return all;
    }

    const CKeyboardLayout m_us = layoutOf(QStringLiteral("`1234567890-=[]\\;',./"), QStringLiteral("~!@#$%^&*()_+{}|:\"<>?"));
    const CKeyboardLayout m_german = layoutOf(QStringLiteral("1234567890\u00df+#,.-<"), QStringLiteral("!\"\u00a7$%&/()=?*';:_>"));
    const CKeyboardLayout m_french = layoutOf(QStringLiteral("&\u00e9\"'(-\u00e8_\u00e7\u00e0)=$\u00f9*,;:!"), QStringLiteral("1234567890\u00b0+\u00a3%\u00b5?./\u00a7"));
    std::unique_ptr<QTemporaryDir> m_file;
};

QTEST_MAIN(TestShiftAndSigns)
#include "test_shift_and_signs.moc"
