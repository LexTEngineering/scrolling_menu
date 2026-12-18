
// ------------------------------------------------------------------------------------
void initMenu() {
  
  
  // Serial.println("initMenu()");
  tft.fillScreen(0x0000);
  // ------------------------------- Set all the customizations prior to calling init()
  menu.setScrollSpeed(0);                      // OPTIONAL: Scroll speeds available: 0,1,2,3 — three is the fastest.
  menu.setMenuSize(140, 135);      // REQUIRED IF: if you did not pass these to the constructor.
  menu.setAxis(MenuSettings::VERTICAL);    // REQUIRED IF: if you did not pass shis to the constructor.
  uint8_t totalMenuItems = sizeof(menuLabels) / sizeof(menuLabels[0]);  // Dynamically find total menuLabels array or use TOTAL_MENU_ITEMS defined above.
  // Serial.print("initMenu() totalMenuItems = "); Serial.println(totalMenuItems);
  // menu.setColors(0x0fa0, 0x0a2e, 0x9090);      // OPTIONAL: Background color, text color, highlight color. Default is black background, white text/highlight/locked.
  menu.setColors(0x0fa0, 0x0927, 0x9090, 0xf800); // OPTIONAL: Background color, text color, highlight color, locked color. Default is black background, white text/highlight/locked.
  menu.setCustomFont(&FreeSansBold9pt7b);         // OPTIONAL: I've tested with most the Adafruit_GFX fonts plus a couple custom fonts of my own.
  menu.setMenuItemGap(16);                        // OPTIONAL: Space between menu items, default is 16 pixels
  
  menu.setHighlightStyle(MenuSettings::HIGHLIGHT_STYLE_BOX);
  menu.setHighlightCheats(0,-1,0,5);                           // OPTIONAL: Cheats the box highlight x,y,w,h so that it is a bit taller.
  // menu.setHighlightStyle(MenuSettings::HIGHLIGHT_STYLE_ARROW); // OPTIONAL 
  // menu.setHighlightCheats(-4,-5,6,8);                          // OPTIONAL: Use this to make a large arrow when using MenuSettings::HIGHLIGHT_STYLE_ARROW or Cheat the x,y,width,height of the line highlight object. The hl style will determine how these cheat values are used.
  // menu.setHighlightStyle(MenuSettings::HIGHLIGHT_STYLE_LINE);     // OPTIONAL 
  // menu.setHighlightCheats(-6,-2,5,6);                          // OPTIONAL

  // REQUIRED: Pass label array and total number of items. You can check for errors on the return from setLabels() as I do here.
  // Serial.println("calling menu.setLabels");
  if (!menu.setLabels(menuLabels, totalMenuItems)) {    
    // Stalls the program until you fix the menuLabels array error and recompile.
    while (1) { Serial.print("menu.errorString: "); Serial.println(menu.errorString); delay(2000); }
  }
  // Serial.println("init()");
  // REQUIRED: Call init() AFTER setting all the parameters you'd like first.
  if (!menu.init()) {    
    // Stalls the program until you fix the menu error and recompile.
    while (1) { Serial.print("menu.errorString: "); Serial.println(menu.errorString); delay(2000); }
  }
  // Serial.println("Menu ready.");
  // Print the SimpleMenu version.
  // Serial.print("SimpleMenu Version: ");
  // Serial.println(menu.getVersion());  

  drawMenu();  // Lastly, draw menu to the display. 
  // Serial.println("initMenu() END");
}

// ------------------------------------------------------------------------------------
void initMenu1() {
  Serial.println("initMenu1()");
  menu1.setScrollSpeed(1);
  menu1.setMenuSize(80, MENU_HEIGHT);
  menu1.setAxis(MenuSettings::VERTICAL);
  menu1.setColors(0xb7bf, 0x7b41, 0x8c49, 0xf800);
  menu1.setCustomFont(&FreeSans12pt7b);
  
  menu1.setMenuItemGap(13);
  menu1.setHighlightStyle(MenuSettings::HIGHLIGHT_STYLE_LINE);
  
  //menu1.setHighlightStyle(MenuSettings::HIGHLIGHT_STYLE_BOX);
  // menu1.setHighlightCheats(-4,-3,6,7);
  Serial.println("initMenu1() b ");
  if(!menu1.setLabels(menuLabelsDates, TOTAL_MENU_ITEMS)) {    
    while (1) { Serial.print("menu1.errorString: "); Serial.println(menu1.errorString); delay(2000); }
  }
  Serial.println("initMenu1() c ");
  if(!menu1.init()) {    
    while (1) { Serial.print("menu1.errorString: "); Serial.println(menu1.errorString); delay(2000);}; 
  }
  Serial.println("Menu1 ready.");
  drawMenu(); 
  Serial.println("initMenu1() END");
}

// ------------------------------------------------------------------------------------
void initMenu2() {
  
  menu2.setScrollSpeed(1);
  menu2.setMenuSize(TFT_WIDTH, 36);
  menu2.setAxis(MenuSettings::HORIZONTAL);
  menu2.setColors(0x95b2, 0xf7e0, 0xfae0, 0xf800);
  menu2.setCustomFont(&FreeSansBold12pt7b);
  menu2.setMenuItemGap(13);
  // menu2.setHighlightStyle(MenuSettings::HIGHLIGHT_STYLE_BOX);
  // menu2.setHighlightStyle(MenuSettings::HIGHLIGHT_STYLE_LINE);
  menu2.setHighlightStyle(MenuSettings::HIGHLIGHT_STYLE_ARROW);
  menu2.setHighlightCheats(-3,1,10,3);

  if(!menu2.setLabels(menuLabelsDates, TOTAL_MENU_ITEMS)) {
    while (1) { Serial.print("menu2.errorString: "); Serial.println(menu2.errorString); delay(2000); }
  }
  
  if(!menu2.init()) {    
    while (1) { Serial.print("menu2.errorString: "); Serial.println(menu2.errorString); delay(2000); }
  }
  Serial.println("Menu2 ready.");
  drawMenu();
  Serial.println("initMenu2() END");
}

// ------------------------------------------------------------------------------------
void initMenu3() {
  menu3.setScrollSpeed(1);
  menu3.setMenuSize(TFT_WIDTH, 40);
  menu3.setAxis(MenuSettings::HORIZONTAL);
  menu3.setColors(0xfd5e, 0x0801, 0xFFFF, 0xf800);
  menu3.setCustomFont(&lexdigital_78pt7b);
  menu3.setMenuItemGap(13);
  menu3.setHighlightStyle(MenuSettings::HIGHLIGHT_STYLE_LINE);
  menu3.setHighlightCheats(0,3,1,0);
  // menu3.setHighlightStyle(MenuSettings::HIGHLIGHT_STYLE_BOX);
  // menu3.setHighlightCheats(0,-2,0,6);

  // If setLabels returns false, your labels array doesn't equal TOTAL_MENU_ITEMS. 
  if(!menu3.setLabels(menuLabelsCap, TOTAL_MENU_ITEMS)) {
    while (1) { Serial.print("menu3.errorString: "); Serial.println(menu3.errorString); delay(2000); };
  }
  if (!menu3.init()) {    
    while (1) { Serial.print("menu3.errorString: "); Serial.println(menu3.errorString); delay(2000); }
  }
  Serial.println("menu3 ready.");

  drawMenu();
  Serial.println("initMenu() END");
}


// ------------------------------------------------------------------------------------
void initRotary() {

  Serial.println(F("SETTING UP ROTARY ENCODER..."));

  if (!ss.begin(SEESAW_ADDR)) {
    Serial.println("Couldn't find seesaw on default address");
    while (1) delay(10);
  }

  uint32_t version = ((ss.getVersion() >> 16) & 0xFFFF);
  if (version != 4991) {
    Serial.print("Wrong firmware loaded? ");
    Serial.println(version);
    while (1) delay(10);
  }
  Serial.println("Found Product 4991");

  // use a pin for the built in encoder switch
  ss.pinMode(SS_SWITCH, INPUT_PULLUP);

  delay(10);
  ss.setGPIOInterrupts((uint32_t)1 << SS_SWITCH, 1);
  ss.enableEncoderInterrupt();
}



// ------------------------------------------------------------------------------------
void initTft() {
  pinMode(TFT_BACKLITE, OUTPUT);  // turn on backlite
  digitalWrite(TFT_BACKLITE, HIGH);

  pinMode(TFT_I2C_POWER, OUTPUT);  // turn on I2C power
  digitalWrite(TFT_I2C_POWER, HIGH);

  delay(10);

  tft.init(TFT_HEIGHT, TFT_WIDTH);  // Init ST7789 240x135
  // tft.setRotation(1);
  tft.setRotation(3);
  tft.fillScreen(ST77XX_BLACK);
  Serial.println("TFT initialized...");
}

// ------------------------------------------------------------------------------------
void initOLED() {
  /*
  oled.begin(0x3C, true);

  delay(100);

  oled.setRotation(0);
  oled.clearDisplay();
  oled.setTextWrap(false);
  // oled.setContrast(200); // dim display

  oled.clearDisplay();
  oled.display();

  Serial.println("OLED initialized...");
  */
}

// ------------------------------------------------------------------------------------
void initMenus() {
  initMenu();
  initMenu1();
  initMenu2();
  initMenu3();
}
