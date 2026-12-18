#include <Arduino.h>
#include "FeatherDisplay.h"
#include "MenuDemo.h"
#include "RotaryEncoder.h"

FeatherDisplay display;
MenuDemo menuDemo(display);
RotaryEncoder rotary;

// ------------------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  delay(20);

  display.begin();

  // Choose ONE menu configuration. Comment out the others.
  // if (!menuDemo.initMenu()) while (true) delay(1000); // Vertical menu with box highlight
  // if (!menuDemo.initMenu1()) while (true) delay(1000);  // Vertical menu with line highlight
  // if (!menuDemo.initMenu2()) while (true) delay(1000);  // Horizontal menu with arrow highlight
  if (!menuDemo.initMenu3()) while (true) delay(1000);  // Horizontal menu with custom font

  if (!rotary.begin()) {
    while (true) delay(1000);
  }
}

// ------------------------------------------------------------------------------------
void loop() {
  int8_t direction = 0;
  bool buttonPressed = false;

  if (rotary.poll(direction, buttonPressed)) {
    if (direction != 0) {
      menuDemo.moveSelection(direction);
    }
    if (buttonPressed) {
      menuDemo.selectItem();
    }
  }

  menuDemo.update();
  delay(10);
}
