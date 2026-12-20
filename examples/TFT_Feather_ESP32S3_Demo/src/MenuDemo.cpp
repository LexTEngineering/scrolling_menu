#include "MenuDemo.h"

#include <Fonts/FreeSansBold9pt7b.h>
#include <Fonts/FreeSans12pt7b.h>
#include <Fonts/FreeSansBold12pt7b.h>
#include "fonts/lexdigital_78pt7b.h"

#define TFT_WIDTH  240
#define TFT_HEIGHT 135

MenuDemo::MenuDemo(FeatherDisplay& display) : _display(display) {

}

bool MenuDemo::initializeMenu(char labels[][MenuSettings::MAX_LABEL_CHARS],
                              uint8_t labelCount,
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

  // Configure the single menu instance using the selected example settings.
  _menu.setScrollSpeed(scrollSpeed);
  _menu.setMenuSize(width, height);
  _menu.setAxis(axis);
  _menu.setColors(background, text, highlight, locked);
  _menu.setCustomFont(font);
  _menu.setMenuItemGap(itemGap);
  _menu.setHighlightStyle(highlightStyle);
  _menu.setHighlightCheats(cheatX, cheatY, cheatW, cheatH);

  if (!_menu.setLabels(labels, labelCount)) {
    return reportMenuError(_menu);
  }
  if (!_menu.init()) {
    return reportMenuError(_menu);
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
  _menuDrawX = 0;
  _menuDrawY = 0;
  _menuDrawWidth = 140;
  _menuDrawHeight = 135;
  _menuItemCount = _labelCount;

  /*
  &FreeSansBold9pt7b
  &FreeSans12pt7b
  &FreeSansBold12pt7b
  &lexdigital_78pt7b
  */

  return initializeMenu(_labels, _menuItemCount, MenuSettings::VERTICAL,
                        _menuDrawWidth, _menuDrawHeight, 0x0fa0, 0x0927, 0x9090, 0xf800,
                        &lexdigital_78pt7b, 16,
                        MenuSettings::HIGHLIGHT_STYLE_BOX, 0, -1, 0, 5, 0);
}


bool MenuDemo::initMenu1() {
  _menuDrawX = TFT_WIDTH - 160;
  _menuDrawY = 0;
  _menuDrawWidth = 80;
  _menuDrawHeight = 135;
  _menuItemCount = _dateCount;

  return initializeMenu(_dateLabels, _menuItemCount, MenuSettings::VERTICAL,
                        _menuDrawWidth, _menuDrawHeight, 0xb7bf, 0x7b41, 0x8c49, 0xf800,
                        &lexdigital_78pt7b, 13,
                        MenuSettings::HIGHLIGHT_STYLE_LINE);
}
/*
  &FreeSansBold9pt7b
  &FreeSans12pt7b
  &FreeSansBold12pt7b
  &lexdigital_78pt7b
  */
bool MenuDemo::initMenu2() {
  _menuDrawX = 0;
  _menuDrawY = 30;
  _menuDrawWidth = TFT_WIDTH;
  _menuDrawHeight = 36;
  _menuItemCount = _stateCount;

  return initializeMenu(_stateLabels, _menuItemCount, MenuSettings::HORIZONTAL,
                        _menuDrawWidth, _menuDrawHeight, 0x95b2, 0xf7e0, 0xFFFF, 0xf800,
                        &FreeSans12pt7b, 24,
                        MenuSettings::HIGHLIGHT_STYLE_BOX, -2, 0, 5, 4);
}

bool MenuDemo::initMenu3() {
  _menuDrawX = 0;
  _menuDrawY = TFT_HEIGHT - 80;
  _menuDrawWidth = TFT_WIDTH;
  _menuDrawHeight = 40;
  _menuItemCount = _capitalCount;

  return initializeMenu(_capitalLabels, _menuItemCount, MenuSettings::HORIZONTAL,
                        _menuDrawWidth, _menuDrawHeight, 0xfd5e, 0x0000, 0xffc0, 0xe815,
                        &FreeSansBold9pt7b, 13,
                        MenuSettings::HIGHLIGHT_STYLE_LINE, 0, 3, 1, 0);
}


void MenuDemo::update() {
  _menu.updateMenu();
  drawActiveMenu();
}

void MenuDemo::drawActiveMenu() {
  GFXcanvas16* canvas = _menu.canvas[0];
  if (canvas == nullptr) return;

  _display.tft().drawRGBBitmap( _menuDrawX, _menuDrawY, canvas->getBuffer(), _menuDrawWidth, _menuDrawHeight );
}

void MenuDemo::moveSelection(int8_t direction) {
  if (direction == 0) return;

  int16_t nextIndex = _selectedIndex + direction;
  if (nextIndex < 0) nextIndex = 0;
  
  if (nextIndex >= _menuItemCount) nextIndex = _menuItemCount - 1;

  if (nextIndex != _selectedIndex) {
    _selectedIndex = nextIndex;
    _menu.slideToIndex(_selectedIndex);
  }
}

void MenuDemo::selectItem() {
  _menu.lockIndex(_menu.getSelectedIndex());
}

uint32_t MenuDemo::getSelectedItemIndex() {
  return _menu.getLockedIndex();
}
