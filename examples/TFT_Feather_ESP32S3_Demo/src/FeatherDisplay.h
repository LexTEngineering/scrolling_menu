#ifndef FEATHER_DISPLAY_H
#define FEATHER_DISPLAY_H

#include <Adafruit_ST7789.h>

class FeatherDisplay {

  public:
    FeatherDisplay();
    void begin();
    Adafruit_ST7789& tft();
    void clear();

  private:
    Adafruit_ST7789 _tft;
};

#endif
