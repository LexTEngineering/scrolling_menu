#include "OLEDMenuDemo.h"

#include <Fonts/FreeSansBold9pt7b.h>
#include <Fonts/FreeSans12pt7b.h>
#include <Fonts/FreeSansBold12pt7b.h>
#include "fonts/lexdigital_78pt7b.h"

#define OLED_WIDTH  128
#define OLED_HEIGHT 64

OLEDMenuDemo::OLEDMenuDemo(OLEDDisplay& display) : _display(display) {

}

bool OLEDMenuDemo::initializeMenu(char labels[][MenuSettings::MAX_LABEL_CHARS],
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

bool OLEDMenuDemo::reportMenuError(const ScrollingMenu1& menu) {
  Serial.print(F("ScrollingMenu error: "));
  Serial.println(menu.errorString);
  return false;
}

bool OLEDMenuDemo::initMenu() {
  _menuDrawX = 0;
  _menuDrawY = 0;
  _menuDrawWidth = 128;
  _menuDrawHeight = 64;
  _menuItemCount = _labelCount;

  /*
  &FreeSansBold9pt7b
  &FreeSans12pt7b
  &FreeSansBold12pt7b
  &lexdigital_78pt7b
  */

  return initializeMenu(_labels, _menuItemCount, MenuSettings::VERTICAL,
                        _menuDrawWidth, _menuDrawHeight, 1, 0, 0, 0,
                        &lexdigital_78pt7b, 16,
                        MenuSettings::HIGHLIGHT_STYLE_BOX, 0, -1, 0, 5, 0);
}


bool OLEDMenuDemo::initMenu1() {
  _menuDrawX = 0;
  _menuDrawY = 0;
  _menuDrawWidth = 80;
  _menuDrawHeight = 64;
  _menuItemCount = _dateCount;

  return initializeMenu(_dateLabels, _menuItemCount, MenuSettings::VERTICAL,
                        _menuDrawWidth, _menuDrawHeight, 0, 1, 1, 1, 
                        &FreeSans12pt7b, 13,
                        MenuSettings::HIGHLIGHT_STYLE_LINE);
}
/*
  &FreeSansBold9pt7b
  &FreeSans12pt7b
  &FreeSansBold12pt7b
  &lexdigital_78pt7b
  */
bool OLEDMenuDemo::initMenu2() {
  _menuDrawX = 0;
  _menuDrawY = 0;
  _menuDrawWidth = OLED_WIDTH;
  _menuDrawHeight = 36;
  _menuItemCount = _stateCount;

  return initializeMenu(_stateLabels, _menuItemCount, MenuSettings::HORIZONTAL,
                        _menuDrawWidth, _menuDrawHeight, 1, 0, 0, 0,
                        &FreeSans12pt7b, 24,
                        MenuSettings::HIGHLIGHT_STYLE_BOX, -2, 0, 5, 4);
}

bool OLEDMenuDemo::initMenu3() {
  _menuDrawX = 0;
  _menuDrawY = 0;
  _menuDrawWidth = OLED_WIDTH;
  _menuDrawHeight = 40;
  _menuItemCount = _capitalCount;

  return initializeMenu(_capitalLabels, _menuItemCount, MenuSettings::HORIZONTAL,
                        _menuDrawWidth, _menuDrawHeight, 0, 1, 1, 1,
                        &lexdigital_78pt7b, 13,
                        MenuSettings::HIGHLIGHT_STYLE_LINE, 0, 3, 1, 0);
}


void OLEDMenuDemo::update() {
  _menu.updateMenu();
  drawActiveMenu();
}

void OLEDMenuDemo::drawActiveMenu() {
  GFXcanvas1* canvas = _menu.canvas[0];
  if (canvas == nullptr) return;

  _display.oled().drawBitmap(_menuDrawX, _menuDrawY, canvas->getBuffer(), _menuDrawWidth, _menuDrawHeight, 1, 0); // Draw menu canvas to oled

  _display.oled().display();  // Transfer framebuffer to OLED
}

void OLEDMenuDemo::moveSelection(int8_t direction) {
  if (direction == 0) return;

  int16_t nextIndex = _selectedIndex + direction;
  if (nextIndex < 0) nextIndex = 0;
  
  if (nextIndex >= _menuItemCount) nextIndex = _menuItemCount - 1;

  if (nextIndex != _selectedIndex) {
    _selectedIndex = nextIndex;
    _menu.slideToIndex(_selectedIndex);
  }
}

void OLEDMenuDemo::selectItem() {
  _menu.lockIndex(_menu.getSelectedIndex());
}

uint32_t OLEDMenuDemo::getSelectedItemIndex() {
  return _menu.getLockedIndex();
}
