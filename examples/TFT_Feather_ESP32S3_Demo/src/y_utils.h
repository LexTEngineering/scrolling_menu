float runTimeStamp(bool begin) {
  // USE: To begin the time stamp: 
  //      runTimeStamp(true);
  //      To end the time stamp: 
  //      float timeInSec = runTimeStamp(false);
  
  static uint64_t timeInMicroSec = 0;
  static float timeInSec = 0;

  if(begin == true) {
    timeInSec = 0.0;
    timeInMicroSec = esp_timer_get_time();
  } else {
    timeInMicroSec = esp_timer_get_time()-timeInMicroSec;
    float timeInSec = timeInMicroSec / 1000000.0;
    Serial.print(F("Took ")); Serial.print(timeInSec, 4); Serial.println(F(" seconds."));
  }
  return timeInSec;
}

/*
// ------------------------------------------------------------------------------------
void timeStampStart() {
  // BEGIN: 
  _ts = esp_timer_get_time();
}
// ------------------------------------------------------------------------------------
void timeStampStop() {
  // END: 
  _ts = esp_timer_get_time()-_ts;
  float timeInSeconds = _ts / 1000000.0;
  Serial.print(F("Took ")); Serial.print(timeInSeconds, 4); Serial.println(F(" seconds."));
}
*/

// ------------------------------------------------------------------------------------
void drawGradient() {
  static uint64_t tick_every = 1000000;
  static uint64_t tick = tick_every;

  if ((long)(_MSEC - tick) >= 0) {
    tick = _MSEC + tick_every;
    
    // interpolateColors(0x0000, 0xFFFF, 10);
    
    int totalClrs = 100;
    for (int step = 0; step < totalClrs; step++) {
      uint16_t c = gradientThreeColors(0x0fa0, 0x9090, 0x0000, step, totalClrs);
      Serial.print(F("0x")); Serial.println(c, HEX);	
      tft.fillRect(step*(TFT_WIDTH/totalClrs),0,TFT_WIDTH/totalClrs,TFT_HEIGHT,c);
    }
    
    
    // int totalClrs = 20;
    // int step;
    // for (step = 0; step < totalClrs; step++) {
    //   uint16_t c = gradientTwoColors(0x0fa0, 0x9090, step, totalClrs);
    //   Serial.print(F("0x")); Serial.println(c, HEX);	
    //   tft.fillRect(step*((TFT_WIDTH*0.5)/totalClrs),0,(TFT_WIDTH*0.5)/totalClrs,TFT_HEIGHT,c);
    // }

    // for (step = 0; step < totalClrs; step++) {
    //   uint16_t c = gradientTwoColors(0x9090, 0x0000, step, totalClrs);
    //   Serial.print(F("0x")); Serial.println(c, HEX);	
    //   tft.fillRect((TFT_WIDTH*0.5)+(step*((TFT_WIDTH*0.5)/totalClrs)),0,(TFT_WIDTH*0.5)/totalClrs,TFT_HEIGHT,c);
    // }
  }
}
// ------------------------------------------------------------------------------------
uint16_t gradientThreeColors(uint16_t color1, uint16_t color2, uint16_t color3, int step, int totalSteps) {
  if (step < 0 || step > totalSteps) {
    return color1; // Handle invalid steps
  }

  if (totalSteps == 0) {
    return color1;
  }

  float halfSteps = totalSteps / 2.0; // Use floating-point division for accurate split
  uint16_t interpolatedColor;

  if (step <= halfSteps) {
    // Interpolate from color1 to color2
    interpolatedColor = gradientTwoColors(color1, color2, step, (int)halfSteps);
  } else {
    // Interpolate from color2 to color3
    interpolatedColor = gradientTwoColors(color2, color3, step - (int)halfSteps, totalSteps - (int)halfSteps);
  }
  return interpolatedColor;
}

uint16_t gradientTwoColors(uint16_t color1, uint16_t color2, int step, int totalSteps) {
    if (step < 0 || step > totalSteps) {
        return color1;
    }
     if (step == totalSteps-1) {
        return color2; //return the end color if it's the last step
    }

    // Extract RGB components from the 16-bit colors
    uint8_t r1 = (color1 >> 11) & 0x1F;
    uint8_t g1 = (color1 >> 5) & 0x3F;
    uint8_t b1 = color1 & 0x1F;

    uint8_t r2 = (color2 >> 11) & 0x1F;
    uint8_t g2 = (color2 >> 5) & 0x3F;
    uint8_t b2 = color2 & 0x1F;

    // Interpolate each component
    uint8_t r = map(step, 0, totalSteps, r1, r2);
    uint8_t g = map(step, 0, totalSteps, g1, g2);
    uint8_t b = map(step, 0, totalSteps, b1, b2);

    // Reassemble the 16-bit color
    return ((r & 0x1F) << 11) | ((g & 0x3F) << 5) | (b & 0x1F);
}
/*
uint16_t gradientThreeColors(uint16_t color1, uint16_t color2, uint16_t color3, int step, int totalSteps) {
    if (step < 0 || step >= totalSteps) {
    	return color1; // Handle invalid steps as you see fit
    }
    if (totalSteps == 0) {
    	return color1;
    }

    int halfSteps = totalSteps / 2; // Split the steps in half
    uint16_t interpolatedColor;

    if (step <= halfSteps) {
        // Interpolate from color1 to color2
        interpolatedColor = gradientTwoColors(color1, color2, step, halfSteps);
    } else {
         // Interpolate from color2 to color3
        interpolatedColor = gradientTwoColors(color2, color3, step - halfSteps, totalSteps - halfSteps);
    }
    return interpolatedColor;
}
// Helper function from previous example (modified for clarity)
uint16_t gradientTwoColors(uint16_t color1, uint16_t color2, int step, int totalSteps) {
    if (step < 0 || step >= totalSteps) {
    	return color1; // Handle invalid steps as you see fit
    }
    if (totalSteps == 0) {
    	return color1;
    }
    
		if (step == totalSteps-1) {
    	return color2; //return the end color if it's the last step
    }

    // Extract RGB components from the 16-bit colors
    uint8_t r1 = (color1 >> 11) & 0x1F;
    uint8_t g1 = (color1 >> 5) & 0x3F;
    uint8_t b1 = color1 & 0x1F;

    uint8_t r2 = (color2 >> 11) & 0x1F;
    uint8_t g2 = (color2 >> 5) & 0x3F;
    uint8_t b2 = color2 & 0x1F;

    // Interpolate each component
    uint8_t r = map(step, 0, totalSteps, r1, r2);
    uint8_t g = map(step, 0, totalSteps, g1, g2);
    uint8_t b = map(step, 0, totalSteps, b1, b2);

    // Reassemble the 16-bit color
    return ((r & 0x1F) << 11) | ((g & 0x3F) << 5) | (b & 0x1F);
}
*/

uint16_t getGradientColors(uint16_t color1, uint16_t color2, int step, int totalSteps) {
  if (step < 0 || step > totalSteps) {
    return color1;
  }
    
    if (step == totalSteps-1) {
        return color2; //return the end color if it's the last step
    }

  // Extract RGB components from the 16-bit colors
  uint8_t r1 = (color1 >> 11) & 0x1F;
  uint8_t g1 = (color1 >> 5)  & 0x3F;
  uint8_t b1 = color1        & 0x1F;

  uint8_t r2 = (color2 >> 11) & 0x1F;
  uint8_t g2 = (color2 >> 5)  & 0x3F;
  uint8_t b2 = color2        & 0x1F;

  // Interpolate each component
  uint8_t r = map(step, 0, totalSteps, r1, r2);
  uint8_t g = map(step, 0, totalSteps, g1, g2);
  uint8_t b = map(step, 0, totalSteps, b1, b2);

  // Reassemble the 16-bit color
  return ((r & 0x1F) << 11) | ((g & 0x3F) << 5) | (b & 0x1F);
}

void interpolateColors(uint16_t color1, uint16_t color2, int totalSteps) {
  // if (step < 0 || step > totalSteps) {
  //   return color1; // Or handle error as needed
  // }

	// Subtract one from totalSteps because we include color2 
	// as the last element in the interpolation
	for (int step = 0; step < totalSteps-1; step++) {
		// Extract RGB components from the 16-bit colors
		uint8_t r1 = (color1 >> 11) & 0x1F;
		uint8_t g1 = (color1 >> 5)  & 0x3F;
		uint8_t b1 = color1        & 0x1F;

		uint8_t r2 = (color2 >> 11) & 0x1F;
		uint8_t g2 = (color2 >> 5)  & 0x3F;
		uint8_t b2 = color2        & 0x1F;

		// Interpolate each component
		uint8_t r = map(step, 0, totalSteps, r1, r2);
		uint8_t g = map(step, 0, totalSteps, g1, g2);
		uint8_t b = map(step, 0, totalSteps, b1, b2);

		// Reassemble the 16-bit color
		uint16_t clr = ((r & 0x1F) << 11) | ((g & 0x3F) << 5) | (b & 0x1F);
		Serial.print(F("0x")); Serial.println(clr, HEX);
		// the last iteration is always the second color. 
		if(step == totalSteps-2) {
			Serial.print(F("0x")); Serial.println(color2, HEX);	
		}
	}
}
/*
void interpolateColor(unsigned int color1, unsigned int color2, int totalSteps) {

	for (int step = 0; step < totalSteps; step++) {
		// Extract the red, green, and blue components from both colors
		unsigned char r1 = (color1 >> 8) & 0xFF;
		unsigned char g1 = (color1 >> 3) & 0x1F;
		unsigned char b1 = color1 & 0x1F;

		unsigned char r2 = (color2 >> 8) & 0xFF;
		unsigned char g2 = (color2 >> 3) & 0x1F;
		unsigned char b2 = color2 & 0x1F;

		// Calculate the differences between the components
		int dr = r2 - r1;
		int dg = g2 - g1;
		int db = b2 - b1;

		// Perform linear interpolation for each component
		int interpolatedR = r1 + (step * dr) / totalSteps;
		int interpolatedG = g1 + (step * dg) / totalSteps;
		int interpolatedB = b1 + (step * db) / totalSteps;

		// Ensure that the interpolated values are within the valid range (0-255 for 8-bit)
		interpolatedR = constrain(interpolatedR, 0, 255);
		interpolatedG = constrain(interpolatedG, 0, 31);  // Changed to 31 for 5 bits of green
		interpolatedB = constrain(interpolatedB, 0, 31);  // Changed to 31 for 5 bits of blue

		// Reassemble the interpolated color
		uint_t clr = (interpolatedR << 8) | (interpolatedG << 3) | interpolatedB;
		Serial.print(F("0x"));
		Serial.println(clr, HEX);
	}
}
*/
/*
unsigned int interpolateColor(unsigned int color1, unsigned int color2, int step, int totalSteps) {
  // Extract the red, green, and blue components from both colors
  unsigned char r1 = (color1 >> 8) & 0xFF;
  unsigned char g1 = (color1 >> 3) & 0x1F;
  unsigned char b1 = color1 & 0x1F;

  unsigned char r2 = (color2 >> 8) & 0xFF;
  unsigned char g2 = (color2 >> 3) & 0x1F;
  unsigned char b2 = color2 & 0x1F;

  // Calculate the differences between the components
  int dr = r2 - r1;
  int dg = g2 - g1;
  int db = b2 - b1;

  // Perform linear interpolation for each component
  int interpolatedR = r1 + (step * dr) / totalSteps;
  int interpolatedG = g1 + (step * dg) / totalSteps;
  int interpolatedB = b1 + (step * db) / totalSteps;

  // Ensure that the interpolated values are within the valid range (0-255 for 8-bit)
  interpolatedR = constrain(interpolatedR, 0, 255);
  interpolatedG = constrain(interpolatedG, 0, 31); // Changed to 31 for 5 bits of green
  interpolatedB = constrain(interpolatedB, 0, 31); // Changed to 31 for 5 bits of blue

  // Reassemble the interpolated color
  return (interpolatedR << 8) | (interpolatedG << 3) | interpolatedB;
}
*/