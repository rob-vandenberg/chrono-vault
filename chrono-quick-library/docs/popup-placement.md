# Pop-up placement

Every menu, submenu, dropdown list and tooltip of the library opens inside its own window. A program does nothing for it: `CMenu`, `CDropDown` and `CToolTip` do it themselves.

1. A list of a dropdown opens below it, and above it when there is no room below. It is at most as high as the window and scrolls then. A menu that would stand past the right or the bottom edge moves back until it fits; a submenu without room at the right opens at the left. A menu that is higher than the window is as high as the window, and scrolls.
2. They are drawn in the window, not in a window of their own (`popupType: Popup.Item`). So they never take the keyboard and the mouse of the desktop, on X11 and on Wayland alike.
3. They close when another window or another program gets the keyboard. A window with `property bool keepsMenusOpen: true` keeps its menus open while the user works in another window of the program; the UI Theme Editor uses it for its samples.
4. Make a window large enough for its lists: in a very low window a list has little room. `smallestSize` of a [dialog window](dialog-window.md) is the place for it.
5. A pop-up of your own does the same:

   ```qml
   T.Popup {                        // import QtQuick.Templates as T
       popupType: T.Popup.Item
       margins: 6 * CScale.factor   // never closer to the edge of the window
       padding: 1
       background: CPopupPanel {}
   }
   ```

Every program also gives Qt `-nograb` ([README](../README.md#-nograb-every-qt-program)), for what Qt opens itself.

On Windows and on a phone it works in the same way. Not tried on a phone yet.
