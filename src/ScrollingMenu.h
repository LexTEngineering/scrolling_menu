#ifndef ScrollingMenu_h
#define ScrollingMenu_h

#include <Arduino.h>
#include <Adafruit_GFX.h>

enum MenuSettings {
    HORIZONTAL              = 0, // horizontal scrolling menu
    VERTICAL                = 1, // vertical scrolling menu
    
    HIGHLIGHT_STYLE_LINE    = 30, // flags to choose the highlight sytle
    HIGHLIGHT_STYLE_ARROW   = 31,
    HIGHLIGHT_STYLE_BOX     = 32, 
    HIGHLIGHT_STYLE_NONE    = 33, 
    
    MAX_LABEL_CHARS         = 64, // number of characters allowed within the name of each menu item
    MAX_ERROR_CHARS         = 180 // number of characters allowed within the error strings used in the class
};


class ScrollingMenu {
  
  public:
    
    ScrollingMenu();
    ScrollingMenu(uint16_t w, uint16_t h);
    ScrollingMenu(uint16_t w, uint16_t h, MenuSettings axis);
    virtual ~ScrollingMenu();
    
    virtual bool init() = 0;
    virtual void updateMenu() = 0; 
    virtual void jumpToIndex(uint8_t ind) = 0; 
    virtual void lockIndex(uint8_t ind) = 0; 
    virtual void unlockIndex() = 0;
    virtual void disableHighlight() = 0;
    virtual bool destroy() = 0;
    
    uint16_t getItemStopPosition(uint8_t itemId) const;
    uint16_t getMenuSize() const;
    void slideToIndex(uint8_t ind);
    void nextIndex();
    void prevIndex();
    bool setLabels(char (*labels)[MenuSettings::MAX_LABEL_CHARS], uint16_t labelTotal);
    void setColors(uint16_t clr_back, uint16_t clr_text);
    void setColors(uint16_t clr_back, uint16_t clr_text, uint16_t clr_hl);
    void setColors(uint16_t clr_back, uint16_t clr_text, uint16_t clr_hl, uint16_t clr_lock);
    void setMenuSize(uint16_t w, uint16_t h);
    void setAxis(MenuSettings axis);
    void setMenuItemGap(uint16_t gap);
    void setMenuItemLRMargin(uint16_t marg);
    void setCustomFont(const GFXfont *f);
    void setHighlightCheats(int16_t x, int16_t y, int16_t w, int16_t h);
    void setHighlightStyle(MenuSettings style);
    void setScrollSpeed(uint8_t s);
    int32_t getSelectedIndex() const;
    int32_t getLockedIndex() const;
    const char * getVersion() const;
    
    char errorString[MenuSettings::MAX_ERROR_CHARS] = "";
    
  protected:  

    uint16_t _w = 0;
    uint16_t _h = 0;

    uint16_t _clr_back            = 0x0000;
    uint16_t _clr_text            = 0xFFFF;
    uint16_t _clr_hl              = 0xFFFF;
    uint16_t _clr_lock            = 0xFFFF;
    

    uint8_t  _axis                = 0;
    uint8_t  _labelTotal          = 0;
    uint16_t _menuItemLRMargin    = 16; // used for the left marget in VERTICAL mode
    uint16_t _menuItemGap         = 16; // space between menu items
    uint16_t _menuSize            = 0;
    uint16_t _menuPosStops[256]   = {};
    uint16_t _menuItemSize[255]   = {};
    uint16_t _menuItemBaseLine    = 0;
    uint16_t _menuHLWidthCheat    = 3;

    int32_t _menuIndex            = -1;
    int32_t _lockedIndex          = -1;
    
    bool    _isAnimating          = false;
    int16_t _mainPosTarget        = 0;
    int16_t _mainPosCurrent       = 0;
    int16_t _linePosTarget        = 0;
    int16_t _linePosCurrent       = 0;
    int16_t _lineSizeTarget       = 0;
    int16_t _lineSizeCurrent      = 0;
    
    uint16_t _txtHeight           = 0;
    
    // valuse set when calling setHighlightCheats();
    int16_t _hl_cheat_x           = 0;
    int16_t _hl_cheat_y           = 0;
    int16_t _hl_cheat_w           = 0;
    int16_t _hl_cheat_h           = 0;
    uint8_t _hl_style             = MenuSettings::HIGHLIGHT_STYLE_LINE;
    
    // FAST EASING see setScrollSpeed(uint8_t s) for more values
    int16_t _collisionMargin      = 5;
    float   _easePos              = 0.33;
    float   _easeHL               = 0.50;
    
    const GFXfont *_gfxFont = nullptr; // pointer to custom font
    
    char (*_labels)[MenuSettings::MAX_LABEL_CHARS] = nullptr; // owned copy of menu labels
    
    uint16_t findLabelWorH(const char *txt, Adafruit_GFX *canv, bool getHeight) const;
    void dressCanvas(Adafruit_GFX *canv, const GFXfont *gfxFont);
    bool calcMenuDimensions(Adafruit_GFX *canv);
    bool isValidIndex(uint8_t ind) const;
    bool isValidAxis() const;
    void buildMenuItemsHorz(Adafruit_GFX *canv, Adafruit_GFX *canvMenu);
    void buildMenuItemsVert(Adafruit_GFX *canv, Adafruit_GFX *canvMenu);
    int32_t getXPosByIndex(uint8_t ind);
    bool checkTargetDestinations();
    void getHLVertBox(int16_t *x, int16_t *y, int16_t *w, int16_t *h);
    void getHLHorzBox(int16_t *x, int16_t *y, int16_t *w, int16_t *h);
    void getHLVertArrow(int16_t *x1, int16_t *y1, int16_t *x2, int16_t *y2, int16_t *x3, int16_t *y3);
    void getHLHorzArrow(int16_t *x1, int16_t *y1, int16_t *x2, int16_t *y2, int16_t *x3, int16_t *y3);
    void getHLVertLine(int16_t *x, int16_t *y, int16_t *w, int16_t *h, int16_t widthCheat);
    void getHLHorzLine(int16_t *x, int16_t *y, int16_t *w, int16_t *h, int16_t heightCheat);
    void drawHighlightGraphicVertical(Adafruit_GFX *canv, int16_t nudgeValue);
    void drawHighlightGraphicHorizontal(Adafruit_GFX *canv, int16_t nudgeValue);
    void drawLockGraphicVertical(Adafruit_GFX *canv, int16_t nudgeValue);
    void drawLockGraphicHorizontal(Adafruit_GFX *canv, int16_t nudgeValue);
    
    char ERR_0[MenuSettings::MAX_ERROR_CHARS] = "ScrollingMenu : ERROR in init() : Height or width passed to constructor is <= 0.";
    char ERR_1[MenuSettings::MAX_ERROR_CHARS] = "ScrollingMenu : ERROR in init() : The menu labels array is empty, ensure you called setMenuLabels(...) before calling init().";
    char ERR_2[MenuSettings::MAX_ERROR_CHARS] = "ScrollingMenu : ERROR in init() : The menu labels array is NULL, ensure you called setMenuLabels(...) before calling init().";
    char ERR_3[MenuSettings::MAX_ERROR_CHARS] = "ScrollingMenu : ERROR in setLabels() : The labels array is NULL or the label count is invalid.";
    char ERR_4[MenuSettings::MAX_ERROR_CHARS] = "ScrollingMenu : ERROR : Invalid axis. Use MenuSettings::HORIZONTAL or MenuSettings::VERTICAL.";
    char ERR_5[MenuSettings::MAX_ERROR_CHARS] = "ScrollingMenu : ERROR in setLabels() : Each label must be null-terminated within MAX_LABEL_CHARS.";
      
  private:
  
};


class ScrollingMenu16 : public ScrollingMenu {
  
  public:
    
    ScrollingMenu16();
    ScrollingMenu16(uint16_t w, uint16_t h);
    ScrollingMenu16(uint16_t w, uint16_t h, MenuSettings axis);
    ~ScrollingMenu16();
    bool init();
    void updateMenu();
    void jumpToIndex(uint8_t ind);
    void lockIndex(uint8_t ind); 
    void unlockIndex(); 
    void disableHighlight();
    bool destroy();
    
    GFXcanvas16 *canvas[3] = { nullptr, nullptr, nullptr }; // background, menu, and clean menu canvases
    
  protected:
    
  
  private:

};

class ScrollingMenu1 : public ScrollingMenu {

  public:
    
    ScrollingMenu1();
    ScrollingMenu1(uint8_t w, uint8_t h);
    ScrollingMenu1(uint16_t w, uint16_t h, MenuSettings axis);
    ~ScrollingMenu1();
    bool init();
    void updateMenu();
    void jumpToIndex(uint8_t ind);
    void lockIndex(uint8_t ind); 
    void unlockIndex(); 
    void disableHighlight();
    bool destroy();

    GFXcanvas1 *canvas[3] = { nullptr, nullptr, nullptr }; // background, menu, and clean menu canvases
    
  protected:
  
  private:

};
 

#endif
