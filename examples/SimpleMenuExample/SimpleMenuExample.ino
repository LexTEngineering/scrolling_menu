// I'm using an Adafruit Feather ESP32-S3 Reverse TFT for this example.
#include <Wire.h>
#include <SPI.h>
#include <Adafruit_NeoPixel.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <Fonts/FreeSans9pt7b.h>
#include <ScrollingMenu.h> // Place the ScrollingMenu.h and the ScrollingMenu.cpp into a folder of the same name here: Arduino/libraries/ScrollingMenu

#define WIRE        Wire
#define TFT_WIDTH   240
#define TFT_HEIGHT  135

uint64_t      _MSEC; // used for drawing every X millis

const uint8_t TOTAL_MENU_ITEMS = 10; // Total number of labels for your menu

char menuLabels[TOTAL_MENU_ITEMS][MenuSettings::MAX_LABEL_CHARS] = { // there is a built-in 'max' to the number of characters you can have in a label
  "Reset Wifi",
  "Set Date",
  "Wifi Status",
  "Utc Offsets",
  "Info",
  "Reset Wifi",
  "Sys Mon",
  "42",
  "Ninja",
  "Dipper"
};

// These are definted in the setup based on which menu example you want to look at
uint8_t menu_width = 0;
uint8_t menu_height = 0; 
uint8_t menu_x = 0;
uint8_t menu_y = 0; 

Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST); // TFT instance
ScrollingMenu16 menu = ScrollingMenu16(); // menu instance

// ------------------------------------------------------------------------------------
void setup() {

  Serial.begin(115200);

  delay(20);
  
  pinMode(TFT_BACKLITE, OUTPUT);  // turn on backlite
  digitalWrite(TFT_BACKLITE, HIGH);

  pinMode(TFT_I2C_POWER, OUTPUT);  // turn on I2C power
  digitalWrite(TFT_I2C_POWER, HIGH);

  delay(10); // let pins settle

  tft.init(TFT_HEIGHT, TFT_WIDTH);  // Init ST7789 240x135
  tft.setRotation(3);
  tft.fillScreen(ST77XX_BLACK);
  
  Serial.println("TFT initialized...");
  
  // HORIZONTAL EXAMPLE
  // initHorizontalMenu();

  // VERTICAL EXAMPLE
  initVerticalMenu(); 
  
}

// ------------------------------------------------------------------------------------
void loop() {

  _MSEC = esp_timer_get_time();

  drawMenu(_MSEC);

  runMenuTests(_MSEC);
  
}

// ------------------------------------------------------------------------------------
void drawMenu(uint32_t now) {
  static uint64_t runEveryMicro = 20000; // 
  static uint64_t lastFrameMs = millis();
  
  if (now - lastFrameMs < runEveryMicro) return;
  lastFrameMs = now;
  
  drawMenuToTft();
}

// ------------------------------------------------------------------------------------
void drawMenuToTft() {
  // Always update the menu at some interval. I believe 50FPS is is the max I can run this component and the adafruit libs
  menu.updateMenu(); 
  // draw the menu.canvas[0] to the tft. Note that this is where you'd control the x, y and ensure the height and width are accurate to the menu. 
  tft.drawRGBBitmap(menu_x, menu_y, menu.canvas[0]->getBuffer(), menu_width, menu_height); 
}

// ------------------------------------------------------------------------------------
void runMenuTests(uint32_t now) {
  static uint64_t runEveryMicro = 2500000; // every 2.5 seconds change test
  static uint64_t lastFrameMs = millis();
  
  if (now - lastFrameMs < runEveryMicro) return;
  lastFrameMs = now;

  static uint8_t totalItemsToShowYou = 10;
  static uint8_t currentItemShowing = 0;
  
  Serial.print("Running functionality #"); Serial.println(currentItemShowing);
  
  switch(currentItemShowing) {
    case 0 : menu.slideToIndex(9); break;
    case 1 : menu.slideToIndex(2); break;
    case 3 : Serial.print("Selected index: "); Serial.println(menu.getSelectedIndex()); break;
    case 4 : menu.slideToIndex(5); break;
    case 5 : menu.lockIndex(menu.getSelectedIndex()); break;
    case 6 : menu.slideToIndex(2); break;
    case 7 : menu.slideToIndex(4); break;
    case 8 : menu.unlockIndex(); break;
    case 9 : menu.slideToIndex(6); break;
    default : 
      break;
  }
  currentItemShowing++; // increment the test id
  if(currentItemShowing >= totalItemsToShowYou) currentItemShowing = 0;
}

// ------------------------------------------------------------------------------------
void initVerticalMenu() {
  // define a rectangular width and height for your menu 
  menu_width = 140;
  menu_height = 135; 
  
  // Set all the customizations prior to calling init()
  menu.setScrollSpeed(0);                                // OPTIONAL: Scroll speeds available: 0,1,2,3 — three is the fastest.
  menu.setMenuSize(menu_width, menu_height);                            // REQUIRED IF: if you did not pass these to the constructor.
  menu.setAxis(MenuSettings::VERTICAL);                  // REQUIRED IF: if you did not pass shis to the constructor.
  menu.setColors(0x0fa0, 0x0927, 0x9090, 0xffc0);        // OPTIONAL: Background color, text color, highlight color, locked color. 
  menu.setCustomFont(&FreeSans9pt7b);                    // OPTIONAL: I've tested with most the Adafruit_GFX fonts plus a couple custom fonts of my own.
  menu.setMenuItemGap(16);                               // OPTIONAL: Space between menu items, default is 16 pixels
  menu.setHighlightStyle(MenuSettings::HIGHLIGHT_STYLE_BOX); // Other options include: MenuSettings::HIGHLIGHT_STYLE_ARROW, MenuSettings::HIGHLIGHT_STYLE_LINE
  menu.setHighlightCheats(0,-1,0,5);                     // OPTIONAL: Cheats the box highlight x,y,w,h so that it is a bit taller.

  uint8_t totalMenuItems = sizeof(menuLabels) / sizeof(menuLabels[0]);  // Dynamically find total menuLabels array
  // REQUIRED: Pass label array and total number of items. You can check for errors on the return from setLabels() as I do here.
  if (!menu.setLabels(menuLabels, totalMenuItems)) {    
    // Stalls the program until you fix the menuLabels array error and recompile.
    while (1) { Serial.print("menu.errorString: "); Serial.println(menu.errorString); delay(2000); }
  }
  // REQUIRED: Call init() AFTER setting all the parameters you'd like first.
  if (!menu.init()) {    
    // Stalls the program until you fix the menu error and recompile.
    while (1) { Serial.print("menu.errorString: "); Serial.println(menu.errorString); delay(2000); }
  }
  Serial.println("Menu ready.");
  
  drawMenuToTft();  // Draw menu to the display

}

// ------------------------------------------------------------------------------------
void initHorizontalMenu() {
  // define a rectangular width and height for your menu
  menu_width = TFT_WIDTH;
  menu_height = 40; 
  
  menu.setScrollSpeed(1);
  menu.setMenuSize(menu_width, menu_height);
  menu.setAxis(MenuSettings::HORIZONTAL);
  menu.setColors(0xfd5e, 0x0801, 0xFFFF, 0xf800);
  menu.setCustomFont(&FreeSans9pt7b);
  menu.setMenuItemGap(13);
  menu.setHighlightStyle(MenuSettings::HIGHLIGHT_STYLE_LINE);
  menu.setHighlightCheats(0,3,1,0);

  uint8_t totalMenuItems = sizeof(menuLabels) / sizeof(menuLabels[0]);  // Dynamically find total menuLabels array
  // If setLabels returns false, your labels array doesn't equal TOTAL_MENU_ITEMS. 
  if(!menu.setLabels(menuLabels, totalMenuItems)) {
    while (1) { Serial.print("menu.errorString: "); Serial.println(menu.errorString); delay(2000); };
  }
  if (!menu.init()) {    
    while (1) { Serial.print("menu.errorString: "); Serial.println(menu.errorString); delay(2000); }
  }
  
  Serial.println("Menu ready.");
  
  drawMenuToTft();  // Draw menu to the display
  
}
