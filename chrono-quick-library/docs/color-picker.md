# The window to choose a color

`CColourPicker` (`src/chrono_quick/color_picker/CColourPicker.qml`): basic and custom colors, a field with hue and saturation, a strip with the value, the numbers, the new color beside the old one, the HTML code with its opacity, and Pick Screen Color.

```qml
CColourPicker {
    id: picker
    transientParent: window
    property color before
    function change() { before = drawing.lineColor; askFor(before) }
    onPicked: colour => drawing.lineColor = colour          // with every change, while it is open
    onRejected: drawing.lineColor = before
}

CButton { text: qsTr("Line &color..."); onClicked: picker.change() }
```

1. `askFor(colour)` opens it on a color; everything behind it waits. `picked(colour)` comes with every change, so that the user sees it at once; `accepted()` after OK, with the color in `colour`. After Cancel (`rejected()`) the program puts its old color back.
2. A program that only wants the answer leaves `picked` alone and uses `onAccepted: use(picker.colour)`.
3. **HSV**: a color as red, green and blue can't always hold the hue, saturation and value that a user typed. With `worksWithHsv: true` the numbers that were entered are what counts: `askForHsv({hue: 210, saturation: 80, value: 90, alpha: 255})` opens it, and `pickedHsv` gives them back. Hue is 0 to 359, the others 0 to 255.
4. The 16 custom colors are the user's, for the whole program; they are kept under `colour-picker/custom-colours`.
5. Pick Screen Color is there only where the system lets a program read the screen: on X11, not on Wayland.
6. `CColourTools` has the calculations for QML: `colourOf(hsv)`, `hsvOf(colour)`, `isSame(a, b)`, `withAlpha(colour, alpha)`.

A color the user chooses is a setting of the program. The colors of its own windows are never chosen this way: they come from the UI theme ([look and scaling](look-and-scaling.md)).

On Windows it is the same. On a phone it has not been tried yet.
