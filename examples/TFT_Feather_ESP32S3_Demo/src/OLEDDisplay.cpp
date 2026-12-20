#include "OLEDDisplay.h"
#include <Wire.h>

#define OLED_WIDTH  128
#define OLED_HEIGHT 64

OLEDDisplay::OLEDDisplay() : _oled(OLED_WIDTH, OLED_HEIGHT, &Wire, -1) {

}
// _oled = Adafruit_SH1106G(OLED_WIDTH, OLED_HEIGHT, &Wire, -1);
void OLEDDisplay::begin() {
  _oled.begin(0x3C, true);
  delay(20);
  _oled.setRotation(0);
  _oled.clearDisplay();
  _oled.setTextWrap(false);
  // _oled.setContrast(200); // dim display
  _oled.clearDisplay();
  // _oled.fillCircle(OLED_WIDTH/2, OLED_HEIGHT/2, 6, 1);
  _oled.display();

  Serial.println(F("OLED initialized."));
}

Adafruit_SH110X& OLEDDisplay::oled() {
  return _oled;
}

void OLEDDisplay::clear() {
  _oled.fillScreen(0);
}
