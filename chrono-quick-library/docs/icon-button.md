# Icon button

`CIconButton` (`src/chrono_quick/controls/CIconButton.qml`) is a small round button with an icon or a symbol in its middle:

```qml
CIconButton { text: "\u2023"; tip: qsTr("Play"); onClicked: player.play() }                       // a symbol, of Noto Sans
CIconButton { text: checked ? "\u25CF" : "\u25CB"; tip: qsTr("Record"); checkable: true }        // one for off, one for on
CIconButton { icon.source: CIcons.source("search", CStyle.colours.isDark); tip: qsTr("Search") }  // an icon
```

`tip` is its tooltip and what a screen reader says. Always give it: the button has no words of its own. `checkable` and `checked` make it one that stays switched on. `size` is its size at 100%, 24 without it. A symbol in `text` is an icon too: it keeps its size when the text of the program is made larger or smaller.

Its nine colors are in the UI theme, an icon, a background and a border for each of three states:

| State | When | Names in the theme file |
|---|---|---|
| normal | | `icon_button_icon`, `icon_button_background`, `icon_button_border` |
| active | pressed, or switched on | `icon_button_active_icon`, `icon_button_active_background`, `icon_button_active_border` |
| hover | the mouse is on it, or it was reached with the keyboard | `icon_button_hover_icon`, `icon_button_hover_background`, `icon_button_hover_border` |

Pressed it has the colors of active alone. One that is switched on has, with the mouse on it or reached with the keyboard, the icon and the background of hover and the border of active. A disabled one has its mark in the disabled text color.

1. An icon and a plain symbol are drawn in the color of the state; `mark` gives them another. An icon that must keep the colors of its file gets `icon.color: "transparent"`; it then looks the same while the button is disabled. To show that too: `icon.color: enabled ? "transparent" : CStyle.colours.textDisabled`, which draws the whole icon in that one color.
2. **The rule for a symbol**: it comes from Noto Sans, the font in the library, so it is the same on every computer. A symbol that Noto Sans doesn't have, or one in colors such as a padlock, depends on the computer, and can be an empty box: use an icon.
3. Enter and the space bar press it. It has no letter for Alt.

On Windows it is the same. On a phone 24 is small for a finger: give it a larger `size` there.
