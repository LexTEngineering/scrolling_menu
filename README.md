# ScrollingMenu

ScrollingMenu is an animated horizontal and vertical text menu library for displays supported by [Adafruit GFX](https://github.com/adafruit/Adafruit-GFX-Library).

It provides two menu implementations:

- `ScrollingMenu16` — a 16-bit color menu using `GFXcanvas16`.
- `ScrollingMenu1` — a 1-bit monochrome menu using `GFXcanvas1`.

The library renders into an Adafruit GFX canvas. Your application is responsible for transferring that canvas to the physical display.

## Features

- Horizontal and vertical menu layouts.
- Animated scrolling and selection movement.
- Lock and unlock a selected item.
- Line, arrow, box, and no-highlight styles.
- Optional custom Adafruit GFX fonts.
- Configurable colors, item spacing, margins, scroll speed, and highlight geometry.
- Separate 16-bit color and 1-bit monochrome implementations.

## Requirements

- Arduino framework.
- [Adafruit GFX Library](https://github.com/adafruit/Adafruit-GFX-Library).
- A display driver compatible with Adafruit GFX.

## Installation

Install **Adafruit GFX Library** using the Arduino Library Manager. Then install or clone this repository into your Arduino `libraries` directory as `ScrollingMenu`.

Include the library in your sketch:

```cpp
#include <ScrollingMenu.h>
```

## Quick start

This example shows the general setup sequence for a 16-bit menu. It assumes that `display` is an initialized Adafruit GFX-compatible display and that the display dimensions are appropriate for the menu.

```cpp
#include <Adafruit_GFX.h>
#include <ScrollingMenu.h>

constexpr uint16_t MENU_WIDTH = 140;
constexpr uint16_t MENU_HEIGHT = 100;
constexpr uint8_t ITEM_COUNT = 3;

char labels[ITEM_COUNT][MenuSettings::MAX_LABEL_CHARS] = {
  "Status",
  "Settings",
  "About"
};

ScrollingMenu16 menu(MENU_WIDTH, MENU_HEIGHT, MenuSettings::VERTICAL);

void setup() {
  // Optional configuration. Set these before init().
  menu.setColors(0x0000, 0xFFFF, 0x07E0, 0xF800);
  menu.setMenuItemGap(12);
  menu.setScrollSpeed(1);
  menu.setHighlightStyle(MenuSettings::HIGHLIGHT_STYLE_BOX);

  if (!menu.setLabels(labels, ITEM_COUNT)) {
    // Inspect menu.errorString.
    return;
  }

  if (!menu.init()) {
    // Inspect menu.errorString.
    return;
  }
}

void loop() {
  // Call regularly; updateMenu() advances the animation without blocking.
  menu.updateMenu();

  // Draw the menu canvas to your physical display.
  // For example, with a compatible 16-bit display:
  // display.drawRGBBitmap(x, y, menu.canvas[0]->getBuffer(),
  //                       MENU_WIDTH, MENU_HEIGHT);
}
```

For `ScrollingMenu1`, use the monochrome canvas and supply colors as bit values (`0` or `1`):

```cpp
uint8_t menuWidth = 150;
uint8_t menuHeight = 64;
ScrollingMenu1 menu(menuWidth, menuHeight, MenuSettings::VERTICAL);
menu.setColors(1, 0, 0, 0);  // white background, black text/highlight/lock
// ....
// When using a monochrome screen used the Adafruit GFX method drawBitmap instead of drawRGBBitmap:
oled.drawBitmap(0, 0, menu.canvas[0]->getBuffer(), menuWidth, menuHeight, 1, 0);
```

The canvas transfer method depends on the display driver. For a monochrome Adafruit GFX display, use the driver's supported bitmap or buffer-transfer method.

## Basic usage sequence

1. Construct either `ScrollingMenu16` or `ScrollingMenu1`, optionally providing width, height, and axis.
2. Configure the menu using the setters described below.
3. Call `setLabels()` with a fixed-width label array and its item count.
4. Call `init()` and check its return value.
5. Call `updateMenu()` regularly from your application loop or scheduler.
6. Transfer the menu canvas to the physical display.
7. Use navigation and selection methods in response to your input device.

`updateMenu()` is nonblocking. The application controls how often it is called; the library does not insert a delay into the application loop.

## Hardware Example
![ScrollingMenu hardware demonstration](images/display_setup.png)

## API reference

Both `ScrollingMenu16` and `ScrollingMenu1` inherit the public configuration and navigation API from `ScrollingMenu`. The derived classes provide the rendering implementation and expose their canvas arrays.

### Constructors

```cpp
ScrollingMenu16();
ScrollingMenu16(uint16_t width, uint16_t height);
ScrollingMenu16(uint16_t width, uint16_t height, MenuSettings axis);

ScrollingMenu1();
ScrollingMenu1(uint8_t width, uint8_t height);
ScrollingMenu1(uint16_t width, uint16_t height, MenuSettings axis);
```

The default constructors allow dimensions and axis to be configured with setters before `init()`.

### Initialization and lifecycle

| Method | Description |
|---|---|
| `bool setLabels(char (*labels)[MenuSettings::MAX_LABEL_CHARS], uint16_t count)` | Supplies the menu labels. The library makes its own copy. Returns `false` for invalid input; inspect `errorString`. |
| `bool init()` | Allocates and prepares the menu canvases. Returns `false` if initialization fails; inspect `errorString`. |
| `void updateMenu()` | Advances the menu animation. Call regularly; it does not block. |
| `bool destroy()` | Releases menu-owned resources and resets menu state. |
| `~ScrollingMenu16()` / `~ScrollingMenu1()` | Destructors release resources when the menu object is destroyed. |

Each label must be null-terminated within `MenuSettings::MAX_LABEL_CHARS` (64 characters including the terminator). The current implementation supports up to 255 labels.

### Configuration

| Method | Description |
|---|---|
| `setMenuSize(uint16_t width, uint16_t height)` | Sets the canvas dimensions. Not needed when dimensions are supplied to the constructor. |
| `setAxis(MenuSettings axis)` | Selects `MenuSettings::HORIZONTAL` or `MenuSettings::VERTICAL`. |
| `setColors(uint16_t background, uint16_t text)` | Sets background and text colors; highlight and lock colors retain their existing values. |
| `setColors(uint16_t background, uint16_t text, uint16_t highlight)` | Sets background, text, and highlight colors. |
| `setColors(uint16_t background, uint16_t text, uint16_t highlight, uint16_t locked)` | Sets all four colors. |
| `setCustomFont(const GFXfont *font)` | Sets an optional Adafruit GFX custom font. Pass `nullptr` to use the built-in font. |
| `setMenuItemGap(uint16_t gap)` | Sets spacing between menu items. |
| `setMenuItemLRMargin(uint16_t margin)` | Sets the left/right margin used by vertical menus. |
| `setScrollSpeed(uint8_t speed)` | Selects an animation speed preset: `0` slow, `1` medium, `2` fast (default), `3` fastest. |
| `setHighlightStyle(MenuSettings style)` | Selects line, arrow, box, or no highlight. |
| `setHighlightCheats(int16_t x, int16_t y, int16_t w, int16_t h)` | Applies positional and dimensional adjustments to the highlight graphic. For example, if you want your highlight box to move to the left a few pixels and get one pixel taller and wider setHighlightCheats(-3, 0, 1, 1), you would use this to add these values, in pixels, to the highlight  |

Set configuration before calling `init()` so the canvas is built with the intended settings. If changing configuration after initialization, reinitialize the menu as appropriate.

For `ScrollingMenu16`, color arguments use 16-bit color values compatible with the display/canvas (commonly RGB565). For `ScrollingMenu1`, color arguments are monochrome bit values: `0` or `1`.

### Navigation and selection

| Method | Description |
|---|---|
| `slideToIndex(uint8_t index)` | Animates the menu to the requested item. |
| `nextIndex()` | Advances selection to the next item. |
| `prevIndex()` | Moves selection to the previous item. |
| `jumpToIndex(uint8_t index)` | Immediately moves selection to the requested item. |
| `lockIndex(uint8_t index)` | Locks the specified item and displays the locked highlight. |
| `unlockIndex()` | Removes the locked selection. |
| `int32_t getSelectedIndex() const` | Returns the current selected index. |
| `int32_t getLockedIndex() const` | Returns the locked index, or `-1` when no item is locked. |
| `uint16_t getItemStopPosition(uint8_t itemId) const` | Returns the calculated position for an item; returns `0` for an invalid index. |
| `uint16_t getMenuSize() const` | Returns the calculated total menu length along its scrolling axis. |
| `const char *getVersion() const` | Returns the library version string. |

### MenuSettings values

| Value | Purpose |
|---|---|
| `MenuSettings::HORIZONTAL` | Horizontal scrolling layout. |
| `MenuSettings::VERTICAL` | Vertical scrolling layout. |
| `MenuSettings::HIGHLIGHT_STYLE_LINE` | Line highlight. |
| `MenuSettings::HIGHLIGHT_STYLE_ARROW` | Arrow highlight. |
| `MenuSettings::HIGHLIGHT_STYLE_BOX` | Box highlight. |
| `MenuSettings::HIGHLIGHT_STYLE_NONE` | No active highlight. |
| `MenuSettings::MAX_LABEL_CHARS` | Maximum label buffer width: 64 characters. |
| `MenuSettings::MAX_ERROR_CHARS` | Size of the public error message buffer. |

If `setLabels()` or `init()` returns `false`, the `errorString` member contains the associated diagnostic message.

### Canvas access

Each derived class exposes three canvas pointers:

```cpp
menu.canvas[0]  // background canvas
menu.canvas[1]  // menu/content canvas
menu.canvas[2]  // clean menu canvas
```

The canvases are owned by the menu object. Do not delete them or retain their pointers after the menu is destroyed or reinitialized. Transfer the appropriate canvas buffer to your display using the display driver's supported drawing method.

## Examples

Examples are provided in the `examples/` folder:

- `SimpleMenuExample/` — an Arduino sketch demonstrating a vertical and horizontal menu on an Adafruit Feather ESP32-S3 Reverse TFT.
- `TFT_Feather_ESP32S3_Demo/` — a PlatformIO demonstration for the Feather ESP32-S3 Reverse TFT. It includes TFT and monochrome OLED menu demonstrations, with a shared rotary encoder. Open this folder as the PlatformIO project and follow its README for selecting configurations.

## Version

Current library version: **0.997**.

## Notes

This project is evolving. The API and behavior may change as testing and documentation continue.
