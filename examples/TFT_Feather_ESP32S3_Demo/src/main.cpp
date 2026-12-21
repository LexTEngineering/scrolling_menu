#include <Arduino.h>
#include "FeatherDisplay.h"
#include "OLEDDisplay.h"
#include "MenuDemo.h"
#include "OLEDMenuDemo.h"
#include "RotaryEncoder.h"

// This is compiled to the Adafruit ESP32-S3 Reverse TFT Feather. 
FeatherDisplay display;
MenuDemo menuDemo(display);

// Uncomment all lines containing the following if you do not have a monochrome OLED
// attached to the i2c bus. For this demo, I have a monochrome OLED attached and am
// using the Adafruit_SH1106G driver for that display.
OLEDDisplay oled;
OLEDMenuDemo oledMenuDemo(oled);

// The i2c rotary encoder that controls the menu. 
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
