#include "MenuDemo.h"

#include <Fonts/FreeSans9pt7b.h>
#include <Fonts/FreeSansBold9pt7b.h>
#include <Fonts/FreeSans12pt7b.h>
#include <Fonts/FreeSansBold12pt7b.h>
#include "fonts/lexdigital_78pt7b.h"

#define TFT_WIDTH  240
#define TFT_HEIGHT 135

MenuDemo::MenuDemo(FeatherDisplay& display) : _display(display) {

}

bool MenuDemo::initializeMenu(ScrollingMenu16& menu,
                              char labels[][MenuSettings::MAX_LABEL_CHARS],
                              MenuSettings axis,
                              uint16_t width,
                              uint16_t height,
                              uint16_t background,
                              uint16_t text,
                              uint16_t highlight,
                              uint16_t locked,
                              const GFXfont* font,
                              uint16_t itemGap,
                              MenuSettings highlightStyle,
                              int16_t cheatX,
                              int16_t cheatY,
                              int16_t cheatW,
                              int16_t cheatH,
                              uint8_t scrollSpeed) {

  // these are the public setup functions for the menu component
  menu.setScrollSpeed(scrollSpeed);
  menu.setMenuSize(width, height);
  menu.setAxis(axis);
  menu.setColors(background, text, highlight, locked);
  menu.setCustomFont(font);
  menu.setMenuItemGap(itemGap);
  menu.setHighlightStyle(highlightStyle);
  menu.setHighlightCheats(cheatX, cheatY, cheatW, cheatH);

  if (!menu.setLabels(labels, MENU_ITEM_COUNT)) {
    return reportMenuError(menu);
  }
  if (!menu.init()) {
    return reportMenuError(menu);
  }

  _selectedIndex = 0;
  _display.clear();
  
  drawActiveMenu();
  
  return true;
}

bool MenuDemo::reportMenuError(const ScrollingMenu16& menu) {
  Serial.print(F("ScrollingMenu error: "));
  Serial.println(menu.errorString);
  return false;
}

bool MenuDemo::initMenu() {
  _activeMenu = 0;
  return initializeMenu(_menu0, _labels, MenuSettings::VERTICAL,
                        140, 135, 0x0fa0, 0x0927, 0x9090, 0xf800,
                        &FreeSansBold9pt7b, 16,
                        MenuSettings::HIGHLIGHT_STYLE_BOX, 0, -1, 0, 5, 0);
}

bool MenuDemo::initMenu1() {
  _activeMenu = 1;
  return initializeMenu(_menu1, _dateLabels, MenuSettings::VERTICAL,
                        80, 135, 0xb7bf, 0x7b41, 0x8c49, 0xf800,
                        &FreeSans12pt7b, 13,
                        MenuSettings::HIGHLIGHT_STYLE_LINE);
}

bool MenuDemo::initMenu2() {
  _activeMenu = 2;
  return initializeMenu(_menu2, _dateLabels, MenuSettings::HORIZONTAL,
                        TFT_WIDTH, 36, 0x95b2, 0xf7e0, 0xfae0, 0xf800,
                        &FreeSansBold12pt7b, 13,
                        MenuSettings::HIGHLIGHT_STYLE_ARROW, -3, 1, 10, 3);
}

bool MenuDemo::initMenu3() {
  _activeMenu = 3;
  return initializeMenu(_menu3, _capitalLabels, MenuSettings::HORIZONTAL,
                        TFT_WIDTH, 40, 0xfd5e, 0x0801, 0xFFFF, 0xf800,
                        &lexdigital_78pt7b, 13,
                        MenuSettings::HIGHLIGHT_STYLE_LINE, 0, 3, 1, 0);
}

// small lookup to get access to the appropriate menu
ScrollingMenu16& MenuDemo::activeMenu() {
  switch (_activeMenu) {
    case 1: return _menu1;
    case 2: return _menu2;
    case 3: return _menu3;
    default: return _menu0;
  }
}

void MenuDemo::update() {
  activeMenu().updateMenu();
  drawActiveMenu();
}

void MenuDemo::drawActiveMenu() {
  Adafruit_ST7789& tft = _display.tft();
  GFXcanvas16* canvas = activeMenu().canvas[0];
  if (canvas == nullptr) return;

  switch (_activeMenu) {
    case 1:
      tft.drawRGBBitmap(TFT_WIDTH - 160, 0, canvas->getBuffer(), 80, TFT_HEIGHT);
      break;
    case 2:
      tft.drawRGBBitmap(0, 30, canvas->getBuffer(), TFT_WIDTH, 36);
      break;
    case 3:
      tft.drawRGBBitmap(0, TFT_HEIGHT - 80, canvas->getBuffer(), TFT_WIDTH, 40);
      break;
    default:
      tft.drawRGBBitmap(0, 0, canvas->getBuffer(), 140, TFT_HEIGHT);
      break;
  }
}

void MenuDemo::moveSelection(int8_t direction) {
  if (direction == 0) return;

  int16_t nextIndex = _selectedIndex + direction;
  if (nextIndex < 0) nextIndex = 0;
  if (nextIndex >= MENU_ITEM_COUNT) nextIndex = MENU_ITEM_COUNT - 1;

  if (nextIndex != _selectedIndex) {
    _selectedIndex = nextIndex;
    activeMenu().slideToIndex(_selectedIndex);
  }
}

void MenuDemo::selectItem() {
  activeMenu().lockIndex(activeMenu().getSelectedIndex());
}

int32_t MenuDemo::getSelectedItemIndex() {
  return activeMenu().getLockedIndex();
}
