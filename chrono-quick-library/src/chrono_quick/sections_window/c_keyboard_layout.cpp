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
#include "chrono_quick/sections_window/c_keyboard_layout.h"

#include <QGuiApplication>
#include <QKeyEvent>
#include <QtGui/private/qkeymapper_p.h>

#include <optional>

#ifdef Q_OS_WIN
#include <windows.h>
#endif

// --- Version ------------------------------------------------------------
// c_keyboard_layout.cpp 0.0.8

// --- Version history ----------------------------------------------------
// v0.0.8: Initial release

namespace chrono_quick {

namespace {

std::optional<CKeyboardLayout>& layoutOfTheTest()
{
    static std::optional<CKeyboardLayout> layout;
    return layout;
}

void add(CKeyboardLayout& layout, int plain, int withShift, bool isExtra)
{
    // Every layout names the extra key beside the left Shift and those of Japan and Brazil, which most keyboards don't have: "<" on a US
    // one. They come last, and never hide a sign that another key gives with Shift.
    if (plain <= Qt::Key_Space || plain >= Qt::Key_Escape || (isExtra && layout.withShift.contains(plain)))
        return;
    layout.plain.insert(plain);
    if (withShift != plain && CKeyboardLayout::isSign(withShift) && !layout.withShift.contains(withShift))
        layout.withShift.insert(withShift, plain);
}

} // namespace

void CKeyboardLayout::useForTests(const CKeyboardLayout* layout)
{
    layoutOfTheTest() = layout != nullptr ? std::optional(*layout) : std::nullopt;
}

CKeyboardLayout CKeyboardLayout::inUse()
{
    if (layoutOfTheTest())
        return *layoutOfTheTest();
    CKeyboardLayout layout;
    if (qobject_cast<QGuiApplication*>(QCoreApplication::instance()) == nullptr)
        return layout;
#ifdef Q_OS_WIN
    // Qt knows a key only after it was pressed once, so Windows is asked.
    const HKL used = GetKeyboardLayout(0);
    const auto given = [used](UINT key, bool isShifted) {
        BYTE state[256] = {};
        state[VK_SHIFT] = isShifted ? 0x80 : 0;
        wchar_t text[8] = {};
        // 4: what the user is typing isn't disturbed. A negative number is a key that waits for a letter, such as "^".
        const int count = ToUnicodeEx(key, MapVirtualKeyExW(key, MAPVK_VK_TO_VSC, used), state, text, 8, 4, used);
        return count == 1 || count < 0 ? int(QChar(text[0]).toUpper().unicode()) : 0;
    };
    const auto look = [&](UINT from, UINT to, bool isExtra = false) {
        for (UINT key = from; key <= to; ++key)
            add(layout, given(key, false), given(key, true), isExtra);
    };
    look('0', '9');
    look('A', 'Z');
    look(VK_OEM_1, VK_OEM_3);
    look(VK_OEM_4, VK_OEM_8);
    look(VK_OEM_102, VK_OEM_102, true);
#elif defined(Q_OS_LINUX) && !defined(Q_OS_ANDROID)
    // The places of the keys that type, on X11 and Wayland alike; not the number pad, whose signs are keys of their own.
    const auto look = [&layout](quint32 from, quint32 to, bool isExtra = false) {
        for (quint32 place = from; place <= to; ++place) {
            const QKeyEvent press(QEvent::KeyPress, Qt::Key_unknown, Qt::ShiftModifier, place, 0, 0);
            const QList<QKeyCombination> names = QKeyMapper::possibleKeys(&press);
            int plain = 0;
            int withShift = 0;
            for (const QKeyCombination each : names) {
                if (each.keyboardModifiers().testFlag(Qt::ShiftModifier))
                    plain = plain == 0 ? int(each.key()) : plain;
                else
                    withShift = withShift == 0 ? int(each.key()) : withShift;
            }
            add(layout, plain, withShift == 0 ? plain : withShift, isExtra);
        }
    };
    look(10, 21);
    look(24, 35);
    look(38, 49);
    look(51, 61);
    look(94, 94, true);
    look(97, 97, true);
    look(132, 132, true);
#endif
    return layout;
}

bool CKeyboardLayout::isSign(int key)
{
    return key > Qt::Key_Space && key < Qt::Key_Escape && !QChar::isLetter(static_cast<char32_t>(key));
}

QKeyCombination CKeyboardLayout::keyOf(QKeyCombination key) const
{
    if (!isSign(key.key()) || key.keyboardModifiers().testFlag(Qt::KeypadModifier) || plain.contains(key.key()) || !withShift.contains(key.key()))
        return key;
    return QKeyCombination(key.keyboardModifiers() | Qt::ShiftModifier, static_cast<Qt::Key>(withShift.value(key.key())));
}

QKeyCombination CKeyboardLayout::keyOf(const QKeyEvent& press, QKeyCombination key)
{
    if (!isSign(key.key()) || !key.keyboardModifiers().testFlag(Qt::ShiftModifier) || key.keyboardModifiers().testFlag(Qt::KeypadModifier))
        return key;
    const QKeyCombination alone(key.keyboardModifiers() & ~Qt::ShiftModifier, key.key());
    if (press.nativeScanCode() != 0 || press.nativeVirtualKey() != 0) {
        // What Qt itself compares with the shortcuts, the key without Shift first.
        const QList<QKeyCombination> names = QKeyMapper::possibleKeys(&press);
        for (const QKeyCombination each : names) {
            // A key that waits for a letter, such as "^" on a German keyboard, has no name that can be kept.
            if (each.keyboardModifiers().testFlag(Qt::ShiftModifier) && each.key() < Qt::Key_Escape)
                return each;
        }
        return alone;
    }
    // A press that a program made itself.
    const CKeyboardLayout layout = inUse();
    return layout.plain.contains(key.key()) ? key : layout.withShift.contains(key.key()) ? layout.keyOf(key) : alone;
}

} // namespace chrono_quick
