#ifndef OLED_MENU_DEMO_H
#define OLED_MENU_DEMO_H

#include <Arduino.h>
#include <ScrollingMenu.h>
#include "OLEDDisplay.h"

class OLEDMenuDemo {

  public:
  explicit OLEDMenuDemo(OLEDDisplay& display);

  // Uncomment exactly one of these in main.cpp to choose a menu style.
  bool initMenu();   // Vertical menu, box highlight
  bool initMenu1();  // Vertical menu, line highlight
  bool initMenu2();  // Horizontal menu, arrow highlight
  bool initMenu3();  // Horizontal menu, custom font

  void update();
  void moveSelection(int8_t direction);
  void selectItem();
  uint32_t getSelectedItemIndex();

private:
  
  static constexpr uint8_t _labelCount =    10; 
  static constexpr uint8_t _capitalCount =  8;
  static constexpr uint8_t _dateCount =     14;
  static constexpr uint8_t _stateCount =    28;

  OLEDDisplay& _display;

  // Only one menu instance is needed. The selected initialization function
  // configures this instance with one of the four example styles.
  ScrollingMenu1 _menu;

  char _labels[_labelCount][MenuSettings::MAX_LABEL_CHARS] = {
    "Reset Wifi", "Set New Date", "Wifi Status", "Utc Offsets", "Info",
    "Another Item", "Ninja Kick", "Shallot", "Dapper", "Whatever"
  };
  char _capitalLabels[_capitalCount][MenuSettings::MAX_LABEL_CHARS] = {
    "RESET WIFI", "SET NEW DATE", "WIFI STATUS", "UTC OFFSETS", "INFO",
    "DIRECTION", "COMPASS", "FLUX CAPACITOR"
  };
  char _dateLabels[_dateCount][MenuSettings::MAX_LABEL_CHARS] = {
    "2025", "2024", "2023", "2022", "2021", "2020", "2019", "2018", "2017", "2016", "2015", "2014", "2013", "2012"
  };

  char _stateLabels[_stateCount][MenuSettings::MAX_LABEL_CHARS] = {"Alabama", "Alaska", "Arizona", "Arkansas", 
    "California", "Colorado", "Connecticut", "Delaware", "Florida", "Georgia", "Hawaii", "Idaho", "Illinois", 
    "Indiana", "Iowa", "Kansas", "Kentucky", "Louisiana", "Maine", "Maryland", "Massachusetts", "Michigan", 
    "Minnesota", "Mississippi", "Missouri", "Montana", "Nebraska", "Nevada" };
  
    uint8_t _menuItemCount = 0;
  int16_t _selectedIndex = 0;

  // Position used to draw the active menu canvas on the TFT.
  int16_t _menuDrawX = 0;
  int16_t _menuDrawY = 0;
  uint16_t _menuDrawWidth = 140;
  uint16_t _menuDrawHeight = 135;

  bool initializeMenu(char labels[][MenuSettings::MAX_LABEL_CHARS],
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
                      int16_t cheatX = 0,
                      int16_t cheatY = 0,
                      int16_t cheatW = 0,
                      int16_t cheatH = 0,
                      uint8_t scrollSpeed = 1);

  bool reportMenuError(const ScrollingMenu1& menu);
  void drawActiveMenu();
};

#endif
