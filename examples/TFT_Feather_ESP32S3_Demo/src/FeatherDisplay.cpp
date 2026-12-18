#include "FeatherDisplay.h"

#define TFT_WIDTH  240
#define TFT_HEIGHT 135

FeatherDisplay::FeatherDisplay()
  : _tft(TFT_CS, TFT_DC, TFT_RST) {
}

void FeatherDisplay::begin() {
  pinMode(TFT_BACKLITE, OUTPUT);
  digitalWrite(TFT_BACKLITE, HIGH);

  pinMode(TFT_I2C_POWER, OUTPUT);
  digitalWrite(TFT_I2C_POWER, HIGH);

  delay(10);
  _tft.init(TFT_HEIGHT, TFT_WIDTH);
  _tft.setRotation(3);
  _tft.fillScreen(ST77XX_BLACK);

  Serial.println(F("TFT initialized."));
}

Adafruit_ST7789& FeatherDisplay::tft() {
  return _tft;
}

void FeatherDisplay::clear() {
  _tft.fillScreen(ST77XX_BLACK);
}
