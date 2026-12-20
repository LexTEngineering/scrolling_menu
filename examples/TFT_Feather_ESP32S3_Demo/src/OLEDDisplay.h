#ifndef OLED_DISPLAY_H
#define OLED_DISPLAY_H

#include <Adafruit_SH110X.h>


class OLEDDisplay {

  public:
    
    OLEDDisplay();
    void begin();
    Adafruit_SH110X& oled();
    void clear();

  private:

		Adafruit_SH1106G _oled;
};

#endif
