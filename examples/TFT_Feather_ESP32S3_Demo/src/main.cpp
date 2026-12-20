#include <Arduino.h>
#include "FeatherDisplay.h"
#include "OLEDDisplay.h"
#include "MenuDemo.h"
#include "OLEDMenuDemo.h"
#include "RotaryEncoder.h"



FeatherDisplay display;
MenuDemo menuDemo(display);

OLEDDisplay oled;
OLEDMenuDemo oledMenuDemo(oled);

RotaryEncoder rotary;


// ------------------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  delay(20);

  display.begin();

  oled.begin();

  // Choose ONE menu configuration. Comment out the others.
  // if (!menuDemo.initMenu()) while (true) delay(1000); // Vertical menu with box highlight
  // if (!menuDemo.initMenu1()) while (true) delay(1000);  // Vertical menu with line highlight
  // if (!menuDemo.initMenu2()) while (true) delay(1000);  // Horizontal menu with arrow highlight
  if (!menuDemo.initMenu3()) while (true) delay(1000);  // Horizontal menu with custom font

  // Choose ONE menu configuration for the i2c OLED. Comment out the others.
  // if (!oledMenuDemo.initMenu()) while (true) delay(1000); // Vertical menu with box highlight
  // if (!oledMenuDemo.initMenu1()) while (true) delay(1000);  // Vertical menu with line highlight
  // if (!oledMenuDemo.initMenu2()) while (true) delay(1000);  // Horizontal menu with arrow highlight
  if (!oledMenuDemo.initMenu3()) while (true) delay(1000);  // Horizontal menu with custom font


  if (!rotary.begin()) {
    while (true) delay(1000);
  }
}

// ------------------------------------------------------------------------------------
void loop() {
  static uint64_t runEveryMicro = 10000; // ~10ms 
  static uint64_t lastFrameMs = 0;
  uint64_t now = esp_timer_get_time();

  // only update ever 10 MS or so
  if (now - lastFrameMs < runEveryMicro) return; 
  lastFrameMs = now;
  
  int8_t direction = 0;
  bool buttonPressed = false;

  if (rotary.poll(direction, buttonPressed)) {
    if (direction != 0) {
      menuDemo.moveSelection(direction);
      oledMenuDemo.moveSelection(direction);
    }
    if (buttonPressed) {
      menuDemo.selectItem();
      oledMenuDemo.selectItem();
    }
  }

  menuDemo.update();
  oledMenuDemo.update();
}
