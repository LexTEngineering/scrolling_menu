#include "ScrollingMenu.h"

// -------------------------------------------------------------------------------------------------------------------------
// -------------------------------------------------------------------------------------------------------------------------
ScrollingMenu::ScrollingMenu() = default;
ScrollingMenu::ScrollingMenu(uint16_t w, uint16_t h) : _w(w), _h(h) { }
ScrollingMenu::ScrollingMenu(uint16_t w, uint16_t h, MenuSettings axis) : _w(w), _h(h), _axis(axis) { }
ScrollingMenu::~ScrollingMenu() {
  delete[] _labels;
  _labels = nullptr;
}
// ---------------------------------------------------------------------------
bool ScrollingMenu::init() { return true; }
// ---------------------------------------------------------------------------
void ScrollingMenu::updateMenu() { 
  
  if(_isAnimating == true) {
    
    // Main animation easing:
    _mainPosCurrent += (_mainPosTarget-_mainPosCurrent)*_easeHL; // I switched the easing muliplier, shrug.
    _lineSizeCurrent += (_lineSizeTarget-_lineSizeCurrent)*_easePos;
    _linePosCurrent += (_linePosTarget-_linePosCurrent)*_easePos;
    // _mainPosCurrent += (_mainPosTarget-_mainPosCurrent)*_easeHL;
    // _lineSizeCurrent += (_lineSizeTarget-_lineSizeCurrent)*_easeHL;
    // _linePosCurrent += (_linePosTarget-_linePosCurrent)*_easeHL;
    
    
    // SAVE THIS TRACE!!! USED TO ESTABLISH _collisionMargin settings based on the easing values!
    // Serial.print("_mainPosCurrent--------------------------------- "); Serial.println(_mainPosTarget);
    // Serial.print("DISTANCE--------------------------------- "); Serial.println(abs(_mainPosTarget - _mainPosCurrent));
    
    // The _collisionMargin is set specifically in relation what the _easeHL and _easePos values are. 
    // I'm forcing the last few steps to target here... this helps prevent positioning 'jitters' when the math 
    // can't settle on the Current values ending up at the Target values.
    if(abs(_mainPosTarget - _mainPosCurrent) <= _collisionMargin) {
      if(_mainPosCurrent < _mainPosTarget) {
        _mainPosCurrent += 1;
      } else if(_mainPosCurrent > _mainPosTarget){
        _mainPosCurrent -= 1;
      } else {
        _mainPosCurrent = _mainPosTarget;
      }
    }
    if(abs(_lineSizeTarget - _lineSizeCurrent) <= _collisionMargin) {
      if(_lineSizeCurrent < _lineSizeTarget) {
        _lineSizeCurrent += 1;
      } else if(_lineSizeCurrent > _lineSizeTarget) {
        _lineSizeCurrent -= 1;
      } else {
        _lineSizeCurrent = _lineSizeTarget;
      }
    }
    if(abs(_linePosTarget - _linePosCurrent) <= _collisionMargin) {
      if(_linePosCurrent < _linePosTarget) {
        _linePosCurrent += 1;
      } else if(_linePosCurrent > _linePosTarget) {
        _linePosCurrent -= 1;
      } else {
        _linePosCurrent = _linePosTarget;
      }
    }
    
    //Serial.print("_mainPosCurrent: "); Serial.print(_mainPosCurrent); Serial.print(" | "); Serial.print(_mainPosTarget); Serial.println(" :_mainPosTarget");
  }
}
// ---------------------------------------------------------------------------
void ScrollingMenu::jumpToIndex(uint8_t ind) { 
  if(!isValidIndex(ind)) return;
  _menuIndex = ind;

  // Use the selected vertical label's measurements for highlight geometry.
  if(_axis == MenuSettings::VERTICAL) {
    _txtHeight = _menuItemSize[_menuIndex];
    _menuItemBaseLine = _txtHeight + (_gfxFont ? 3 : 0);
  }

  int32_t xpos = getXPosByIndex(_menuIndex);
  _mainPosTarget = _mainPosCurrent = -xpos;
  
  _lineSizeTarget = _lineSizeCurrent = _menuItemSize[_menuIndex]+_menuHLWidthCheat + ((_axis == MenuSettings::VERTICAL) ? _hl_cheat_h : _hl_cheat_w);
  _linePosTarget = _linePosCurrent = (_menuPosStops[_menuIndex]-xpos) + ((_axis == MenuSettings::VERTICAL) ? _hl_cheat_y : _hl_cheat_x);
}
// ---------------------------------------------------------------------------
void ScrollingMenu::lockIndex(uint8_t ind) {
  if(!isValidIndex(ind)) return;
  // There can only be one locked index at any one time... will explore multiple locked indexes later.
  _lockedIndex = ind; // drawing happens in subclass
}
// ---------------------------------------------------------------------------
void ScrollingMenu::unlockIndex() {
  // There can only be one locked index at any one time... will explore multiple locked indexes later.
  _lockedIndex = -1; // drawing happens in subclass
}
// ---------------------------------------------------------------------------
void ScrollingMenu::disableHighlight() {
  // _menuIndex = -1;
}
// ---------------------------------------------------------------------------
void ScrollingMenu::slideToIndex(uint8_t ind) { 
  if(!isValidIndex(ind)) return;
  _menuIndex = ind;

  // Keep vertical highlight dimensions synchronized with the selected label.
  if(_axis == MenuSettings::VERTICAL) {
    _txtHeight = _menuItemSize[_menuIndex];
    _menuItemBaseLine = _txtHeight + (_gfxFont ? 3 : 0);
  }

  _mainPosTarget = -getXPosByIndex(_menuIndex);
  _lineSizeTarget = _menuItemSize[_menuIndex]+_menuHLWidthCheat + ((_axis == MenuSettings::VERTICAL) ? _hl_cheat_h : _hl_cheat_w);
  _linePosTarget = (_menuPosStops[_menuIndex]+_mainPosTarget) + ((_axis == MenuSettings::VERTICAL) ? _hl_cheat_y : _hl_cheat_x);;
  
  _isAnimating = true; // This allows updateMenu to animate / draw the graphics 
}
// ---------------------------------------------------------------------------
void ScrollingMenu::nextIndex() { 
  if(_labelTotal == 0 || _menuIndex < 0 || _menuIndex >= _labelTotal) return;
  if(_menuIndex + 1 == _labelTotal) {
    _menuIndex = 0;
  } else {
    _menuIndex += 1;
  }
  slideToIndex(_menuIndex);
}
// ---------------------------------------------------------------------------
void ScrollingMenu::prevIndex() { 
  if(_labelTotal == 0 || _menuIndex < 0 || _menuIndex >= _labelTotal) return;
  if(_menuIndex - 1 < 0) {
    _menuIndex = _labelTotal-1;
  } else {
    _menuIndex -= 1;
  }
  slideToIndex(_menuIndex);
}

// ---------------------------------------------------------------------------
bool ScrollingMenu::setLabels(char (*labels)[MenuSettings::MAX_LABEL_CHARS], uint16_t labelTotal) {

  if(labels == nullptr || labelTotal == 0 || labelTotal > 255) {
    memcpy(errorString, ERR_3, sizeof(ERR_3));
    return false;
  }

  // Every label must contain a terminator within its fixed-size buffer.
  for(uint16_t i = 0; i < labelTotal; ++i) {
    if(memchr(labels[i], '\0', MenuSettings::MAX_LABEL_CHARS) == nullptr) {
      memcpy(errorString, ERR_5, sizeof(ERR_5));
      return false;
    }
  }

  // Reset any existing canvases and owned labels before replacing the data.
  destroy();

  _labels = new char[labelTotal][MenuSettings::MAX_LABEL_CHARS];
  if(_labels == nullptr) {
    _labelTotal = 0;
    memcpy(errorString, ERR_3, sizeof(ERR_3));
    return false;
  }

  _labelTotal = static_cast<uint8_t>(labelTotal);
  memcpy(_labels, labels, (static_cast<size_t>(labelTotal) * MenuSettings::MAX_LABEL_CHARS));
  errorString[0] = '\0';
  return true;
}
// ---------------------------------------------------------------------------
void ScrollingMenu::setColors(uint16_t clr_back, uint16_t clr_text) {
  _clr_back = clr_back;
  _clr_text = _clr_hl = clr_text;
}
void ScrollingMenu::setColors(uint16_t clr_back, uint16_t clr_text, uint16_t clr_hl) {
  _clr_back = clr_back;
  _clr_text = clr_text;
  _clr_hl = _clr_lock = clr_hl;
}
void ScrollingMenu::setColors(uint16_t clr_back, uint16_t clr_text, uint16_t clr_hl, uint16_t clr_lock) {
  _clr_back = clr_back;
  _clr_text = clr_text;
  _clr_hl = clr_hl;
  _clr_lock = clr_lock;
}
// ---------------------------------------------------------------------------
void ScrollingMenu::setMenuSize(uint16_t w, uint16_t h) {
  _w = w;
  _h = h;
}
// ---------------------------------------------------------------------------
void ScrollingMenu::setAxis(MenuSettings axis) {
  if(axis != MenuSettings::HORIZONTAL && axis != MenuSettings::VERTICAL) {
    memcpy(errorString, ERR_4, sizeof(ERR_4));
    return;
  }
  _axis = axis;
} 
// ---------------------------------------------------------------------------
void ScrollingMenu::setMenuItemGap(uint16_t gap) {
  _menuItemGap = gap;
}
// ---------------------------------------------------------------------------
void ScrollingMenu::setMenuItemLRMargin(uint16_t marg) {
  _menuItemLRMargin = marg;
}
// ---------------------------------------------------------------------------
void ScrollingMenu::setCustomFont(const GFXfont *f) {
  _gfxFont = (GFXfont *)f;
}
// ---------------------------------------------------------------------------
void ScrollingMenu::setHighlightCheats(int16_t x, int16_t y, int16_t w, int16_t h) {
  _hl_cheat_x = x;
  _hl_cheat_y = y;
  _hl_cheat_w = w;
  _hl_cheat_h = h;
}
// ---------------------------------------------------------------------------
void ScrollingMenu::setHighlightStyle(MenuSettings style) {
  // Check that the style passed actually exists, default to line.
  if(style == MenuSettings::HIGHLIGHT_STYLE_ARROW) {
    _hl_style = MenuSettings::HIGHLIGHT_STYLE_ARROW;
  } else if(style == MenuSettings::HIGHLIGHT_STYLE_BOX) {
    _hl_style = MenuSettings::HIGHLIGHT_STYLE_BOX;
  } else if(style == MenuSettings::HIGHLIGHT_STYLE_NONE) {
    _hl_style = MenuSettings::HIGHLIGHT_STYLE_NONE;
  } else {
    _hl_style = MenuSettings::HIGHLIGHT_STYLE_LINE;
  }
}
// ---------------------------------------------------------------------------
// PASS: 0, 1, 2, 3 for SLOW, MEDIUM, FAST, FASTEST
void ScrollingMenu::setScrollSpeed(uint8_t s) {
  
  // The _collisionMargin is set specifically in relation what the _easeHL and _easePos values are. 
  // This helps prevent positioning 'jitters' when the math can't settle the Current values at what the Target values are.
  
  switch(s) {
    case 0  : _collisionMargin = 6; _easePos = 0.15;  _easeHL = 0.25; break;     // SLOW
    case 1  : _collisionMargin = 5; _easePos = 0.20;  _easeHL = 0.40; break;     // MEDIUM
    case 3  : _collisionMargin = 6; _easePos = 0.50;  _easeHL = 0.66; break;     // FASTEST  
    default : _collisionMargin = 5; _easePos = 0.33;  _easeHL = 0.50; break;     // DEFAULT IS FAST
  }
  
}

// ---------------------------------------------------------------------------
int32_t ScrollingMenu::getSelectedIndex() { 
  return _menuIndex;
}

// ---------------------------------------------------------------------------
int32_t ScrollingMenu::getLockedIndex() { 
  return _lockedIndex;
}
// ---------------------------------------------------------------------------
char* ScrollingMenu::getVersion() {
  // Don't change the versions!
  // return "v0.90"; // 2025.05.23
  // return "v0.91"; // 2025.05.23 forcing highlight to center
  // return "v0.93"; // 2025.05.25 adding public 'cheat' function to customize the highlight position and size
  // return "v0.94"; // 2025.05.26 added third highlight-color to the setColor method. 
  // return "v0.94"; // 2025.05.26 added third highlight-color to the setColor method. 
  // return "v0.95"; // 2025.05.26 arrow style implemented with cheat values available. Started box style, AND began removing jumpToIndex Code, found a shortcut :)
  // return "v0.96"; // 2015.05.26 Box style implemented with cheat values available (and necessary).
  // return "v0.97"; // 2015.05.27 Destructors effort and memory testing
  // return "v0.98"; // 2015.05.29 Code clean-up, especially within updateMenu() - added error checking to setLabels().
  // return "v0.982"; // 2015.05.30 Have lock working - needs code cleanup
  // return "v0.983"; // 2015.05.30 Fixed horizontal menu problem with narrow aperture
  // return "v0.984"; // 2015.05.30 v0.984 HL and lock drawings moved to functions
  // return "v0.991"; // 2015.05.30 Cleaned up code, tested NEED TO WORK ON DESTRUCTORS, reverted arrows
  // char version[10] = "v0.993" // 2025.05.31 Refactor to allow client to 'reset' menu to any other settings and then calling setLabels(); and init(); again
  // 2025.07.02 0.994 
  // Added HIGHLIGHT_STYLE_NONE option. 
  // Added getItemStopPosition(uint8_t itemId) to overdraw the canvases wihtin the client :) A hack to make scrolling pages.
  // Added getMenuSize().
  // char version[10] = "v0.994"; // 2025.07.13 Working version with first use in Countdown Clock
  // char version[10] = "v0.995"; // Adding disableHighlight(); to remove the highlight....
  char version[10] = "v0.996"; // Addressing destruction methods, nullptrs and memory cleanup
  return version; 
}
// ---------------------------------------------------------------------------
bool ScrollingMenu::destroy() {
  delete[] _labels;
  _labels = nullptr;
  _labelTotal = 0;

  _isAnimating = false;
  _menuIndex = -1;
  _lockedIndex = -1;
  _menuSize = 0;
  _mainPosTarget = _mainPosCurrent = 0;
  _linePosTarget = _linePosCurrent = 0;
  _lineSizeTarget = _lineSizeCurrent = 0;

  return true;
}
// ---------------------------------------------------------------------------
uint16_t ScrollingMenu::getItemStopPosition(uint8_t itemId) {
  if(itemId >= _labelTotal || _labels == nullptr) return 0;
  return _menuPosStops[itemId];
}

// ---------------------------------------------------------------------------
uint16_t ScrollingMenu::getMenuSize() {
  return _menuSize;
}

// ---------------------------------------------------------------------------
uint16_t ScrollingMenu::findLabelWorH(char *txt, Adafruit_GFX *canv, bool getHeight) {
  int16_t x1, y1;
  uint16_t w, h;
  canv->getTextBounds(txt, 0, 0, &x1, &y1, &w, &h);
  if(getHeight == true) {
    return h;
  } else {
    return w;
  }
}
// ---------------------------------------------------------------------------
void ScrollingMenu::dressCanvas(Adafruit_GFX *canv, GFXfont *gfxFont) {
  canv->fillScreen(_clr_back);
  canv->setFont(gfxFont);
  canv->setTextColor(_clr_text);
  canv->setTextWrap(false);
}
// ---------------------------------------------------------------------------
bool ScrollingMenu::calcMenuDimensions(Adafruit_GFX *canv) {
  if(canv == nullptr || _labels == nullptr || _labelTotal == 0) return false;

  uint32_t totalSize = _menuItemGap; // add gap to beginning...

  // Calculate each item's position and size without allowing uint16_t overflow.
  for(uint16_t i = 0; i < _labelTotal; ++i) {
    if(totalSize > UINT16_MAX) return false;
    _menuPosStops[i] = static_cast<uint16_t>(totalSize);

    if(_axis == MenuSettings::VERTICAL) {
      _menuItemSize[i] = findLabelWorH(_labels[i], canv, true);
    } else {
      _menuItemSize[i] = findLabelWorH(_labels[i], canv, false);
    }

    totalSize += static_cast<uint32_t>(_menuItemSize[i]) + _menuItemGap;
    if(totalSize > UINT16_MAX) return false;
  }

  _menuPosStops[_labelTotal] = static_cast<uint16_t>(totalSize);
  _menuSize = static_cast<uint16_t>(totalSize);
  return true;
}

bool ScrollingMenu::isValidIndex(uint8_t ind) const {
  return _labels != nullptr && _labelTotal > 0 && ind < _labelTotal;
}

bool ScrollingMenu::isValidAxis() const {
  return _axis == MenuSettings::HORIZONTAL || _axis == MenuSettings::VERTICAL;
}
// ---------------------------------------------------------------------------
void ScrollingMenu::buildMenuItemsHorz(Adafruit_GFX *canv, Adafruit_GFX *canvMenu) {
  // draw menu item labels 
  for(uint8_t p=0; p<_labelTotal; p++) {
    // Serial.print("_menuPosStops[p]+_menuItemGap ----> "); Serial.println(_menuPosStops[p]+_menuItemGap);
    uint16_t xp = _menuPosStops[p];
    uint16_t th = _txtHeight = findLabelWorH(_labels[p], canv, true);
    int32_t yp = (_h-th)*0.5;  // center text vertically in menu area....
    // Serial.print("xp -- "); Serial.println(xp);
    // Serial.print("yp -- "); Serial.println(yp);
    if(!_gfxFont || _gfxFont == NULL) {
      // if using a default (NULL) font, the character registration is top-left 
      canvMenu->setCursor(xp, yp);
      _menuItemBaseLine = yp+th;
      _menuHLWidthCheat = 0;
    } else {
      // if using a custom font, the character registration is bottom-left
      canvMenu->setCursor(xp, th + yp);   
      _menuItemBaseLine = yp+th+2;
      _menuHLWidthCheat = 3;
    }
    canvMenu->println(_labels[p]);
  }
}
// ---------------------------------------------------------------------------
void ScrollingMenu::buildMenuItemsVert(Adafruit_GFX *canv, Adafruit_GFX *canvMenu) {
  // draw menu item labels 
  for(uint8_t p=0; p<_labelTotal; p++) {
    // Serial.print("_menuPosStops[p]+_menuItemGap ----> "); Serial.println(_menuPosStops[p]+_menuItemGap);
    uint16_t xp = _menuItemLRMargin;
    uint16_t yp = _menuPosStops[p];
    uint16_t th = findLabelWorH(_labels[p], canv, true);
    _menuHLWidthCheat = 0;
    // Serial.print("xp -- "); Serial.println(xp);
    // Serial.print("yp -- "); Serial.println(yp);
    if(_gfxFont == nullptr) {
      // The built-in font uses a top-left cursor origin. Preserve that behavior.
      canvMenu->setCursor(xp, yp);
    } else {
      // Custom GFX fonts use a baseline cursor. Align the actual glyph bounds
      // with this item's allocated top position, including descenders.
      int16_t x1, y1;
      uint16_t w, h;
      canv->getTextBounds(_labels[p], 0, 0, &x1, &y1, &w, &h);
      canvMenu->setCursor(xp, static_cast<int16_t>(yp - y1));
    }
    canvMenu->println(_labels[p]);
  }
}
// ---------------------------------------------------------------------------
int32_t ScrollingMenu::getXPosByIndex(uint8_t ind) {
  if(!isValidIndex(ind)) return 0;
  
  // find axisation
  uint16_t aperatureSize;
  if(_axis == MenuSettings::VERTICAL) {
    aperatureSize = _h;
  } else {
    aperatureSize = _w;
  }
  
  //int32_t newPosition = ( _menuPosStops[_menuIndex] - (_menuItemGap-(_menuItemGap*0.5) ) );
  int32_t newPosition = ( _menuPosStops[_menuIndex] - (_menuItemGap*0.5) );
  
  // Serial.print("XXX  FIRST newPosition =  "); Serial.println(newPosition);
  // Serial.print("XXX  _labels[_menuIndex] =  "); Serial.println(_labels[_menuIndex]);
  // Serial.print("XXX  first check =  "); Serial.println(((aperatureSize*0.5)-(_menuItemSize[0]+_menuItemGap)));
  int32_t boundCheck = (aperatureSize*0.5)-(_menuItemSize[0]+_menuItemGap);
  
  if(newPosition > boundCheck) {
    // if the menu aperture is smaller than a menu item, we need to adjust the position here:
    if(boundCheck < 0 ) {
      boundCheck = 0;
    }
    
    newPosition -= boundCheck;// ADD HALF THE APERATURE WINDOW to keep the highlight in the center... 
    // Serial.print("XXX A newPosition = "); Serial.println(newPosition);
    // 5/30/25 Fixing issue with the menu floating off screen to the left... 
    
    // sketch uses 449986 bits
  } else if(newPosition <= boundCheck) {
    newPosition = ( _menuPosStops[0] - (_menuItemGap-(_menuItemGap*0.5) ) ); // always keep the position at the first menu item's X-stop.
    // Serial.print("XXX B newPosition = "); Serial.println(newPosition);
  }
  
  
  // Keep the the last menu items bound to the right/bottom wall versus sliding them to the left/top wall.
  if(_menuPosStops[_labelTotal]-newPosition < aperatureSize) {
    newPosition = _menuPosStops[_labelTotal] - (aperatureSize+(_menuItemGap*0.5)); 
    // Serial.print("XXX C newPosition = "); Serial.println(newPosition);
  }
  
  // If the total menu item size doesn't extend beyond the _w/_h of the menu, keep the menu top/left-justified.
  if(_menuSize <= aperatureSize) {
    newPosition = ( _menuPosStops[0] - (_menuItemGap-(_menuItemGap*0.5) ) ); // always keep the position at the first menu item's X-stop.
    // Serial.print("XXX D newPosition = "); Serial.println(newPosition);
  }
  
    
  return newPosition;
}

// ---------------------------------------------------------------------------
bool ScrollingMenu::checkTargetDestinations() {
  if(_mainPosCurrent == _mainPosTarget && _lineSizeCurrent == _lineSizeTarget && _linePosCurrent == _linePosTarget) {
    _isAnimating = false;
    return true;
  }
  return false;
}
// ---------------------------------------------------------------------------
void ScrollingMenu::getHLVertBox(int16_t *x, int16_t *y, int16_t *w, int16_t *h) {
  *x = (_menuItemLRMargin*0.5) + _hl_cheat_x;
  *y = (_linePosCurrent-2) + _hl_cheat_y;
  *w = (_w - _menuItemLRMargin) + _hl_cheat_w;
  *h = (_txtHeight + 6 + _hl_cheat_h) + _hl_cheat_y;
}
// ---------------------------------------------------------------------------
void ScrollingMenu::getHLHorzBox(int16_t *x, int16_t *y, int16_t *w, int16_t *h) {
  *x = (_linePosCurrent-(_menuItemGap*0.5)) + 2 + _hl_cheat_x;
  *y = (_menuItemBaseLine - _txtHeight - 4) + _hl_cheat_y;
  *w = _lineSizeCurrent + (_menuItemGap - 4) + _hl_cheat_w;
  *h = (_txtHeight + 6 + _hl_cheat_h) + _hl_cheat_y;
}
// ---------------------------------------------------------------------------
void ScrollingMenu::getHLVertArrow(int16_t *x1, int16_t *y1, int16_t *x2, int16_t *y2, int16_t *x3, int16_t *y3) {
  int16_t makeHeightOdd = (_lineSizeTarget + _hl_cheat_h);
  if(makeHeightOdd % 2 == 0) makeHeightOdd+=1;

  int16_t yp1 = _linePosCurrent + ((makeHeightOdd*0.5));
  int16_t yp2 = _linePosCurrent + makeHeightOdd;

  *x1 = (_menuItemLRMargin*0.5) + _hl_cheat_x;
  *y1 = _linePosCurrent + _hl_cheat_y;
                        
  *x2 = ((_menuItemLRMargin*0.5) + _hl_cheat_x) + (3 + _hl_cheat_w);
  *y2 = yp1 + _hl_cheat_y;
                        
  *x3 = (_menuItemLRMargin*0.5) + _hl_cheat_x;
  *y3 = yp2 + _hl_cheat_y;
  
}
// ---------------------------------------------------------------------------
void ScrollingMenu::getHLHorzArrow(int16_t *x1, int16_t *y1, int16_t *x2, int16_t *y2, int16_t *x3, int16_t *y3) {
  int16_t xp1h = _linePosCurrent + (_lineSizeCurrent*0.5);
  
  *x1 = xp1h + _hl_cheat_x;
  *y1 = _menuItemBaseLine + _hl_cheat_y;
        
  *x2 = ((xp1h + 2) + (_hl_cheat_w * 0.5)) + _hl_cheat_x;
  *y2 = _menuItemBaseLine + _hl_cheat_y + 3 + _hl_cheat_h;
        
  *x3 = ((xp1h - 2) - (_hl_cheat_w * 0.5)) + _hl_cheat_x;
  *y3 = _menuItemBaseLine + _hl_cheat_y + 3 + _hl_cheat_h;
  
}
void ScrollingMenu::getHLVertLine(int16_t *x, int16_t *y, int16_t *w, int16_t *h, int16_t widthCheat) {
  *x = (_menuItemLRMargin*0.5) + _hl_cheat_x;
  *y = _linePosCurrent + _hl_cheat_y;
  *w = widthCheat + _hl_cheat_w;
  *h = _menuItemBaseLine + _hl_cheat_h;
}
void ScrollingMenu::getHLHorzLine(int16_t *x, int16_t *y, int16_t *w, int16_t *h, int16_t heightCheat) {
  *x = _linePosCurrent + _hl_cheat_x;
  *y = _menuItemBaseLine + _hl_cheat_y;
  *w = _lineSizeCurrent + _hl_cheat_w;
  *h = heightCheat + _hl_cheat_h;
}
// ---------------------------------------------------------------------------
void ScrollingMenu::drawHighlightGraphicVertical(Adafruit_GFX *canv, int16_t nudgeValue) {
  if(_hl_style == MenuSettings::HIGHLIGHT_STYLE_BOX) {
      
    int16_t vBx, vBy, vBw, vBh;
    getHLVertBox(&vBx, &vBy, &vBw, &vBh);
    canv->drawRect(vBx, vBy-1, vBw, vBh, _clr_hl);
  
  } else if(_hl_style == MenuSettings::HIGHLIGHT_STYLE_ARROW) {
    
    int16_t vA_x1, vA_y1, vA_x2, vA_y2, vA_x3, vA_y3;
    getHLVertArrow(&vA_x1, &vA_y1, &vA_x2, &vA_y2, &vA_x3, &vA_y3);
    canv->fillTriangle(vA_x1, vA_y1-nudgeValue-2, vA_x2, vA_y2-nudgeValue-2, vA_x3, vA_y3-nudgeValue-2, _clr_hl);
    
  } else if(_hl_style == MenuSettings::HIGHLIGHT_STYLE_LINE) {
    
    int16_t vLx, vLy, vLw, vLh;
    getHLVertLine(&vLx, &vLy, &vLw, &vLh, nudgeValue);
    canv->fillRect(vLx, vLy, vLw, vLh, _clr_hl);
  }
  
}
void ScrollingMenu::drawHighlightGraphicHorizontal(Adafruit_GFX *canv, int16_t nudgeValue) {
  if(_hl_style == MenuSettings::HIGHLIGHT_STYLE_BOX) {
    
    int16_t hBx, hBy, hBw, hBh;
    getHLHorzBox(&hBx, &hBy, &hBw, &hBh);
    canv->drawRect(hBx, hBy, hBw, hBh, _clr_hl);
    
  } else if(_hl_style == MenuSettings::HIGHLIGHT_STYLE_ARROW) {
  
    int16_t hA_x1, hA_y1, hA_x2, hA_y2, hA_x3, hA_y3;
    getHLHorzArrow(&hA_x1, &hA_y1, &hA_x2, &hA_y2, &hA_x3, &hA_y3);
    canv->fillTriangle(hA_x1, hA_y1, hA_x2, hA_y2, hA_x3, hA_y3, _clr_hl);
                              
  } else if(_hl_style == MenuSettings::HIGHLIGHT_STYLE_LINE) {

    int16_t hLx, hLy, hLw, hLh;
    getHLHorzLine(&hLx, &hLy, &hLw, &hLh, nudgeValue);
    canv->fillRect(hLx, hLy, hLw, hLh, _clr_hl);
    
  }
}
// ---------------------------------------------------------------------------
void ScrollingMenu::drawLockGraphicVertical(Adafruit_GFX *canv, int16_t nudgeValue) {
  
  if(_hl_style == MenuSettings::HIGHLIGHT_STYLE_BOX) {
      
    int16_t vBx, vBy, vBw, vBh;
    getHLVertBox(&vBx, &vBy, &vBw, &vBh);
    canv->drawRect(vBx, vBy-_mainPosTarget-1, vBw, vBh, _clr_lock);
    canv->drawRect(vBx-1, vBy-_mainPosTarget-2, vBw+2, vBh+2, _clr_lock);
  
  } else if(_hl_style == MenuSettings::HIGHLIGHT_STYLE_ARROW) {
    
    int16_t vA_x1, vA_y1, vA_x2, vA_y2, vA_x3, vA_y3;
    getHLVertArrow(&vA_x1, &vA_y1, &vA_x2, &vA_y2, &vA_x3, &vA_y3);
    
    canv->fillTriangle(vA_x1, vA_y1-_mainPosTarget-4-nudgeValue, vA_x2, vA_y2-_mainPosTarget-4-nudgeValue, vA_x3, vA_y3-_mainPosTarget-4-nudgeValue, _clr_lock);
    // canv->fillTriangle(vA_x1, vA_y1-_mainPosTarget+2-nudgeValue, vA_x2, vA_y2-_mainPosTarget+2-nudgeValue, vA_x3, vA_y3-_mainPosTarget+2-nudgeValue, _clr_lock);
    // canv->fillTriangle(vA_x1, vA_y1-_mainPosTarget-nudgeValue, vA_x2, vA_y2-_mainPosTarget-nudgeValue, vA_x3, vA_y3-_mainPosTarget-nudgeValue, _clr_lock);
    
  } else if(_hl_style == MenuSettings::HIGHLIGHT_STYLE_LINE) {
    
    int16_t vLx, vLy, vLw, vLh;
    getHLVertLine(&vLx, &vLy, &vLw, &vLh, nudgeValue);
    canv->fillRect(vLx-1, vLy-_mainPosTarget-1, vLw+2, vLh+2, _clr_lock);
    
  }  
}
// ---------------------------------------------------------------------------
void ScrollingMenu::drawLockGraphicHorizontal(Adafruit_GFX *canv, int16_t nudgeValue) {
  if(_hl_style == MenuSettings::HIGHLIGHT_STYLE_BOX) {
    
    int16_t hBx, hBy, hBw, hBh;
    getHLHorzBox(&hBx, &hBy, &hBw, &hBh);
    canv->drawRect(hBx-_mainPosTarget, hBy, hBw, hBh, _clr_lock);
    canv->drawRect(hBx-_mainPosTarget-1, hBy-1, hBw+2, hBh+2, _clr_lock);
    
  } else if(_hl_style == MenuSettings::HIGHLIGHT_STYLE_ARROW) {
  
    int16_t hA_x1, hA_y1, hA_x2, hA_y2, hA_x3, hA_y3;
    
    getHLHorzArrow(&hA_x1, &hA_y1, &hA_x2, &hA_y2, &hA_x3, &hA_y3);
    
    canv->fillTriangle(hA_x1-_mainPosTarget-2, hA_y1, hA_x2-_mainPosTarget-2, hA_y2, hA_x3-_mainPosTarget-2, hA_y3, _clr_lock);
    canv->fillTriangle(hA_x1-_mainPosTarget+2, hA_y1, hA_x2-_mainPosTarget+2, hA_y2, hA_x3-_mainPosTarget+2, hA_y3, _clr_lock);
    canv->fillTriangle(hA_x1-_mainPosTarget, hA_y1, hA_x2-_mainPosTarget, hA_y2, hA_x3-_mainPosTarget, hA_y3, _clr_lock);
                                    
  } else if(_hl_style == MenuSettings::HIGHLIGHT_STYLE_LINE) {
    
    int16_t hLx, hLy, hLw, hLh;
    getHLHorzLine(&hLx, &hLy, &hLw, &hLh, nudgeValue);
    canv->fillRect(hLx-_mainPosTarget-1, hLy-1, hLw+2, hLh+2, _clr_lock);
  }
}



// -------------------------------------------------------------------------------------------------------------------------
// -------------------------------------------------------------------------------------------------------------------------
// -------------------------------------------------------------------------------------------------------------------------
// -------------------------------------------------------------------------------------------------------------------------
// -------------------------------------------------------------------------------------------------------------------------
ScrollingMenu16::ScrollingMenu16() = default;
ScrollingMenu16::ScrollingMenu16(uint16_t w, uint16_t h) : ScrollingMenu(w, h) { }
ScrollingMenu16::ScrollingMenu16(uint16_t w, uint16_t h, MenuSettings axis) : ScrollingMenu(w, h, axis) { }
ScrollingMenu16::~ScrollingMenu16() { destroy(); }
// ---------------------------------------------------------------------------
bool ScrollingMenu16::init() {
  if(!isValidAxis()) { memcpy(errorString, ERR_4, sizeof(ERR_4)); return false; }
  if(_w == 0 || _h == 0) {
    memcpy(errorString, ERR_0, sizeof(ERR_0));
    return false;
  }
  if(_labels == nullptr || _labelTotal == 0) {
    memcpy(errorString, ERR_2, sizeof(ERR_2));
    return false;
  }
  if(_labels[0][0] == '\0') {
    memcpy(errorString, ERR_1, sizeof(ERR_1));
    return false;
  }

  // Release old canvases if init() is called again, without discarding labels.
  for(uint8_t i = 0; i < 3; ++i) {
    delete canvas[i];
    canvas[i] = nullptr;
  }

  canvas[0] = new GFXcanvas16(_w,_h); // This is the background canvas
  if(canvas[0] == nullptr) {
    memcpy(errorString, ERR_0, sizeof(ERR_0));
    return false;
  }

  // REMOVED: Set the default font reference to &FreeSansBold9pt7b if client hasn't set one via setCustomFont()
  if(!_gfxFont) {
    // _gfxFont = (GFXfont *) &FreeSansBold9pt7b;
    _gfxFont = NULL;
  }
  dressCanvas(canvas[0], _gfxFont);
  _menuSize = 0;
  if(!calcMenuDimensions(canvas[0])) {
    memcpy(errorString, ERR_0, sizeof(ERR_0));
    for(uint8_t i = 0; i < 3; ++i) {
      delete canvas[i];
      canvas[i] = nullptr;
    }
    _menuSize = 0;
    return false;
  } // Determine menu width or height based on all menu items....
  if(_axis == MenuSettings::VERTICAL) {
    canvas[1] = new GFXcanvas16(_w, _menuSize); // Create menu item canvas
    canvas[2] = new GFXcanvas16(_w, _menuSize); // Create a copy of this canvase to be used with locking a highlight on the menu. 
  } else {
    canvas[1] = new GFXcanvas16(_menuSize, _h); // Create menu item canvas
    canvas[2] = new GFXcanvas16(_menuSize, _h); // Create a copy of this canvase to be used with locking a highlight on the menu. 
  } 

  if(canvas[0] == nullptr || canvas[1] == nullptr || canvas[2] == nullptr) {
    memcpy(errorString, ERR_0, sizeof(ERR_0));
    for(uint8_t i = 0; i < 3; ++i) {
      delete canvas[i];
      canvas[i] = nullptr;
    }
    return false;
  }

  dressCanvas(canvas[1], _gfxFont);  // Dress canvas with user-selected sytles...
  
  if(_axis == MenuSettings::VERTICAL) {
    buildMenuItemsVert(canvas[0], canvas[1]); // Build all menu items, they get drawn to canvas[1]
    canvas[2]->drawRGBBitmap(0, 0, canvas[1]->getBuffer(), _w, _menuSize); // Copy canvas[1] to canvas[2] to have a clean backup.
    canvas[0]->drawRGBBitmap(0, 0, canvas[1]->getBuffer(), _w, _menuSize); 
  } else {
    buildMenuItemsHorz(canvas[0], canvas[1]); // Build all menu items, they get drawn to canvas[1]
    canvas[2]->drawRGBBitmap(0, 0, canvas[1]->getBuffer(), _menuSize, _h); // Copy canvas[1] to canvas[2] to have a clean backup.
    canvas[0]->drawRGBBitmap(0, 0, canvas[1]->getBuffer(), _menuSize, _h);
  }
  
  _menuIndex = 0; // set to the first index
  jumpToIndex(_menuIndex);
  errorString[0] = '\0';
  return true;
}
// ---------------------------------------------------------------------------
void ScrollingMenu16::updateMenu() {
  if(canvas[0] == nullptr || canvas[1] == nullptr || canvas[2] == nullptr) return;
  ScrollingMenu::updateMenu();
  if(_isAnimating == true) {
    if(_axis == MenuSettings::VERTICAL) { //---------------- MenuSettings::VERTICAL
      // This draws the containing the text layer canvas (canvas[1]) on to the main background canvas (canvas[0]) ... the text canvas also has a background fill.
      canvas[0]->drawRGBBitmap(0, _mainPosCurrent, canvas[1]->getBuffer(), _w, _menuSize); // whole menu
      drawHighlightGraphicVertical(canvas[0], 3);
      
    } else { //---------------- MenuSettings::HORIZONTAL
      // This draws the containing the text layer canvas (canvas[1]) on to the main background canvas (canvas[0]) ... the text canvas also has a background fill.
      canvas[0]->drawRGBBitmap(_mainPosCurrent, 0, canvas[1]->getBuffer(), _menuSize, _h); // whole menu
      drawHighlightGraphicHorizontal(canvas[0], 2);
      
    }
    checkTargetDestinations();
  }
}
// ---------------------------------------------------------------------------
void ScrollingMenu16::jumpToIndex(uint8_t ind) { 
  if(!isValidIndex(ind) || canvas[0] == nullptr || canvas[1] == nullptr || canvas[2] == nullptr) return;
  ScrollingMenu::jumpToIndex(ind);
  _isAnimating = true; // this allows updateMenu to animate / draw the graphics directly to their target positions.
}
// ---------------------------------------------------------------------------
void ScrollingMenu16::lockIndex(uint8_t ind) {
  if(!isValidIndex(ind) || canvas[0] == nullptr || canvas[1] == nullptr || canvas[2] == nullptr) return;
  jumpToIndex(ind); // first jump to the index in order to correctly position the HL drawing...
  // if you try to lock and already-locked indexed, it simply unlocks that index. 
  if(ind == _lockedIndex) {
    unlockIndex(); // this will reset the canvas[1] erasing an older lock 
    return;
  }
  unlockIndex(); // this will reset the canvas[1] erasing an older lock 
  ScrollingMenu::lockIndex(ind);
  
  if(_axis == MenuSettings::VERTICAL) { //---------------- MenuSettings::VERTICAL
    drawLockGraphicVertical(canvas[1], 3);
  } else { //---------------- MenuSettings::HORIZONTAL
    drawLockGraphicHorizontal(canvas[1], 2);
  } 
  // Last, begin animating to see if everythign updates on screen.... ??????
  _isAnimating = true; // this allows updateMenu to animate / draw the graphics directly to their target positions.
}
// ---------------------------------------------------------------------------
void ScrollingMenu16::unlockIndex() {
  if(canvas[1] == nullptr || canvas[2] == nullptr) { ScrollingMenu::unlockIndex(); return; }
  ScrollingMenu::unlockIndex();
  // Draw canvas[2] to canvas[1] to erase a legacy locked index....
  canvas[1]->drawRGBBitmap(0, 0, canvas[2]->getBuffer(), canvas[2]->width(), canvas[2]->height()); // Copy canvas[1] to canvas[2] to have a clean backup.
  _isAnimating = true; // this allows updateMenu to animate / draw the graphics directly to their target positions.
}
// ---------------------------------------------------------------------------
void ScrollingMenu16::disableHighlight() {
  ScrollingMenu::disableHighlight();
  // canvas[1]->drawRGBBitmap(0, 0, canvas[2]->getBuffer(), canvas[2]->width(), canvas[2]->height()); // Copy canvas[1] to canvas[2] to have a clean backup.
  // canvas[0]->drawRGBBitmap(0, 0, canvas[1]->getBuffer(), canvas[1]->width(), canvas[1]->height()); // Copy canvas[1] to canvas[2] to have a clean backup.
  // _isAnimating = true; // this allows updateMenu to animate / draw the graphics directly to their target positions.
}
// ---------------------------------------------------------------------------
bool ScrollingMenu16::destroy() {
  for(uint8_t i = 0; i < 3; ++i) {
    delete canvas[i];
    canvas[i] = nullptr;
  }
  ScrollingMenu::destroy();
  return true;
}


// -------------------------------------------------------------------------------------------------------------------------
// -------------------------------------------------------------------------------------------------------------------------
// -------------------------------------------------------------------------------------------------------------------------
// -------------------------------------------------------------------------------------------------------------------------
// -------------------------------------------------------------------------------------------------------------------------
ScrollingMenu1::ScrollingMenu1() = default;
ScrollingMenu1::ScrollingMenu1(uint8_t w, uint8_t h) : ScrollingMenu(w, h) { }
ScrollingMenu1::ScrollingMenu1(uint16_t w, uint16_t h, MenuSettings axis) : ScrollingMenu(w, h, axis) { }
ScrollingMenu1::~ScrollingMenu1() { destroy(); }
// ---------------------------------------------------------------------------
bool ScrollingMenu1::init() {
  if(!isValidAxis()) { memcpy(errorString, ERR_4, sizeof(ERR_4)); return false; }
  if(_w == 0 || _h == 0) {
    memcpy(errorString, ERR_0, sizeof(ERR_0));
    return false;
  }
  if(_labels == nullptr || _labelTotal == 0) {
    memcpy(errorString, ERR_2, sizeof(ERR_2));
    return false;
  }
  if(_labels[0][0] == '\0') {
    memcpy(errorString, ERR_1, sizeof(ERR_1));
    return false;
  }

  for(uint8_t i = 0; i < 3; ++i) {
    delete canvas[i];
    canvas[i] = nullptr;
  }

  canvas[0] = new GFXcanvas1(_w,_h);
  if(canvas[0] == nullptr) {
    memcpy(errorString, ERR_0, sizeof(ERR_0));
    return false;
  }
  
  if(!_gfxFont) {
    _gfxFont = NULL; // use default font due to pixel size on OLEDs  
  }
  
  dressCanvas(canvas[0], _gfxFont); // Prep the background canvas with user-selected sytles...
  
  _menuSize = 0;
  if(!calcMenuDimensions(canvas[0])) {
    memcpy(errorString, ERR_0, sizeof(ERR_0));
    for(uint8_t i = 0; i < 3; ++i) {
      delete canvas[i];
      canvas[i] = nullptr;
    }
    _menuSize = 0;
    return false;
  } // Determine menu width or height based on all menu items....
  
  if(_axis == MenuSettings::VERTICAL) {
    canvas[1] = new GFXcanvas1(_w, _menuSize); // Create wide menu item canvas
    canvas[2] = new GFXcanvas1(_w, _menuSize); // Create a copy of this canvase to be used with locking a highlight on the menu. 
  } else {
    canvas[1] = new GFXcanvas1(_menuSize, _h); // Create wide menu item canvas
    canvas[2] = new GFXcanvas1(_menuSize, _h); // Create a copy of this canvase to be used with locking a highlight on the menu. 
  }
    
  if(canvas[0] == nullptr || canvas[1] == nullptr || canvas[2] == nullptr) {
    memcpy(errorString, ERR_0, sizeof(ERR_0));
    for(uint8_t i = 0; i < 3; ++i) {
      delete canvas[i];
      canvas[i] = nullptr;
    }
    return false;
  }

  dressCanvas(canvas[1], _gfxFont);  // Dress canvas with user-selected sytles...
  
  if(_axis == MenuSettings::VERTICAL) {
    buildMenuItemsVert(canvas[0], canvas[1]);  // Build all menu items, they get drawn to canvas[1]
    canvas[2]->drawBitmap(0, 0, canvas[1]->getBuffer(), _w, _menuSize, 1, 0); // draw menu canvas to the background canvas
    canvas[0]->drawBitmap(0, 0, canvas[1]->getBuffer(), _w, _menuSize, 1, 0); // draw menu canvas to the background canvas
  } else {
    buildMenuItemsHorz(canvas[0], canvas[1]);  // Build all menu items, they get drawn to canvas[1]
    canvas[2]->drawBitmap(0, 0, canvas[1]->getBuffer(), _menuSize, _h, 1, 0); // draw menu canvas to the background canvas
    canvas[0]->drawBitmap(0, 0, canvas[1]->getBuffer(), _menuSize, _h, 1, 0); // draw menu canvas to the background canvas
  }
  
  _menuIndex = 0; // set to the first index
  jumpToIndex(_menuIndex);
  errorString[0] = '\0';
  return true;
  
}
// ---------------------------------------------------------------------------
void ScrollingMenu1::updateMenu() {  
  if(canvas[0] == nullptr || canvas[1] == nullptr || canvas[2] == nullptr) return;
  ScrollingMenu::updateMenu();  
  if(_isAnimating == true) {
    if(_axis == MenuSettings::VERTICAL) { //------------------- Draw VERTICAL
      // This draws the containing the text layer canvas (canvas[1]) on to the main background canvas (canvas[0]) ... the text canvas also has a background fill.
      canvas[0]->drawBitmap(0, _mainPosCurrent, canvas[1]->getBuffer(), _w, _menuSize, 1, 0); // whole menu
      drawHighlightGraphicVertical(canvas[0], 2);
    } else { //------------------- Draw HORIZONTAL
      // This draws the containing the text layer canvas (canvas[1]) on to the main background canvas (canvas[0]) ... the text canvas also has a background fill.
      canvas[0]->drawBitmap(_mainPosCurrent, 0, canvas[1]->getBuffer(), _menuSize, _h, 1, 0); // whole menu
      drawHighlightGraphicHorizontal(canvas[0], 1);
    }
    checkTargetDestinations();
  }
} 
// ---------------------------------------------------------------------------
void ScrollingMenu1::jumpToIndex(uint8_t ind) {
  if(!isValidIndex(ind) || canvas[0] == nullptr || canvas[1] == nullptr || canvas[2] == nullptr) return;
  ScrollingMenu::jumpToIndex(ind);
  _isAnimating = true; // this allows updateMenu to animate / draw the graphics directly to their target positions.
}
// ---------------------------------------------------------------------------
void ScrollingMenu1::lockIndex(uint8_t ind) {
  if(!isValidIndex(ind) || canvas[0] == nullptr || canvas[1] == nullptr || canvas[2] == nullptr) return;
  jumpToIndex(ind); // first jump to the index in order to correctly position the HL drawing...
  // if you try to lock and already-locked indexed, it simply unlocks that index. 
  if(ind == _lockedIndex) {
    unlockIndex(); // this will reset the canvas[1] erasing an older lock 
    return;
  }
  unlockIndex(); // this will reset the canvas[1] erasing an older lock 
  ScrollingMenu::lockIndex(ind);
  
  if(_axis == MenuSettings::VERTICAL) { //---------------- MenuSettings::VERTICAL
    drawLockGraphicVertical(canvas[1], 2);
  } else { //---------------- MenuSettings::HORIZONTAL
    drawLockGraphicHorizontal(canvas[1],1);
  }
  // Last, begin animating to see if everythign updates on screen.... ??????
  _isAnimating = true; // this allows updateMenu to animate / draw the graphics directly to their target positions.
}
// ---------------------------------------------------------------------------
void ScrollingMenu1::unlockIndex() {
  if(canvas[1] == nullptr || canvas[2] == nullptr) { ScrollingMenu::unlockIndex(); return; }
  ScrollingMenu::unlockIndex();
  // Draw canvas[2] to canvas[1] to erase a legacy locked index....
  canvas[1]->drawBitmap(0, 0, canvas[2]->getBuffer(), canvas[2]->width(), canvas[2]->height(), 1, 0); // draw menu canvas to the background canvas
  _isAnimating = true; // this allows updateMenu to animate / draw the graphics directly to their target positions.
}
// ---------------------------------------------------------------------------
void ScrollingMenu1::disableHighlight() {
  ScrollingMenu::disableHighlight();
  // canvas[1]->drawBitmap(0, 0, canvas[2]->getBuffer(), canvas[2]->width(), canvas[2]->height(), 1, 0); // draw menu canvas to the background canvas
  // canvas[0]->drawBitmap(0, 0, canvas[1]->getBuffer(), canvas[1]->width(), canvas[1]->height(), 1, 0); // draw menu canvas to the background canvas
  // _isAnimating = true; // this allows updateMenu to animate / draw the graphics directly to their target positions.
}

// ---------------------------------------------------------------------------
bool ScrollingMenu1::destroy() {
  for(uint8_t i = 0; i < 3; ++i) {
    delete canvas[i];
    canvas[i] = nullptr;
  }
  ScrollingMenu::destroy();
  return true;
}
