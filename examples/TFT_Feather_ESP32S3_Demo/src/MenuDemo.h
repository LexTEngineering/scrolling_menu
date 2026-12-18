#ifndef MENU_DEMO_H
#define MENU_DEMO_H

#include <Arduino.h>
#include <ScrollingMenu.h>
#include "FeatherDisplay.h"

class MenuDemo {
public:
  explicit MenuDemo(FeatherDisplay& display);

  // Uncomment exactly one of these in main.cpp to choose a menu example.
  bool initMenu();   // Vertical menu, box highlight
  bool initMenu1();  // Vertical menu, line highlight
  bool initMenu2();  // Horizontal menu, arrow highlight
  bool initMenu3();  // Horizontal menu, custom font

  void update();
  void moveSelection(int8_t direction);
  void selectItem();
  uint32_t getSelectedItemIndex();

private:
  static constexpr uint8_t MENU_ITEM_COUNT = 10;

  FeatherDisplay& _display;
  ScrollingMenu16 _menu0;
  ScrollingMenu16 _menu1;
  ScrollingMenu16 _menu2;
  ScrollingMenu16 _menu3;

  char _labels[MENU_ITEM_COUNT][MenuSettings::MAX_LABEL_CHARS] = {
    "Reset Wifi", "Set New Date", "Wifi Status", "Utc Offsets", "Info",
    "Reset Wifi", "Set New Date", "Wifi Status", "Utc Offsets", "Info"
  };
  char _capitalLabels[MENU_ITEM_COUNT][MenuSettings::MAX_LABEL_CHARS] = {
    "RESET WIFI", "SET NEW DATE", "WIFI STATUS", "UTC OFFSETS", "INFO",
    "OPTION", "CLR OPTION", "DIRECTION", "COMPASS", "FLUX CAPACITOR"
  };
  char _dateLabels[MENU_ITEM_COUNT][MenuSettings::MAX_LABEL_CHARS] = {
    "2025", "2024", "2023", "2022", "2021", "2020", "2019", "2018", "2017", "2016"
  };

  uint8_t _activeMenu = 0;
  int16_t _selectedIndex = 0;

  bool initializeMenu(ScrollingMenu16& menu,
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
                      int16_t cheatX = 0,
                      int16_t cheatY = 0,
                      int16_t cheatW = 0,
                      int16_t cheatH = 0,
                      uint8_t scrollSpeed = 1);
  bool reportMenuError(const ScrollingMenu16& menu);
  ScrollingMenu16& activeMenu();
  void drawActiveMenu();
};

#endif
