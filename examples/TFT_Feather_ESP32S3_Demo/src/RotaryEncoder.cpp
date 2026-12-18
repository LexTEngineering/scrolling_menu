#include "RotaryEncoder.h"

bool RotaryEncoder::begin() {
  Serial.println(F("Initializing rotary encoder..."));

  if (!_seesaw.begin(ENCODER_I2C_ADDRESS)) {
    Serial.println(F("Couldn't find seesaw on the expected address."));
    return false;
  }

  uint32_t version = (_seesaw.getVersion() >> 16) & 0xFFFF;
  if (version != 4991) {
    Serial.print(F("Unexpected seesaw firmware version: "));
    Serial.println(version);
    return false;
  }

  _seesaw.pinMode(SWITCH_PIN, INPUT_PULLUP);
  
  delay(10);

  _seesaw.setGPIOInterrupts((uint32_t)1 << SWITCH_PIN, 1);
  _seesaw.enableEncoderInterrupt();
  _encoderPosition = _seesaw.getEncoderPosition();

  Serial.println(F("Rotary encoder ready."));
  return true;
}

bool RotaryEncoder::poll(int8_t& direction, bool& buttonPressed) {
  
  direction = 0;
  buttonPressed = false;

  // The seesaw does not need to be polled on every pass through loop().
  if (millis() - _lastPoll < 5) return false;
  _lastPoll = millis();

  bool switchIsDown = !_seesaw.digitalRead(SWITCH_PIN);
  if (switchIsDown && !_buttonDown) {
    buttonPressed = true;
  }
  _buttonDown = switchIsDown;

  int32_t newPosition = _seesaw.getEncoderPosition();
  if (newPosition == _encoderPosition) return buttonPressed;

  _encoderPosition = newPosition;
  _previousEncoderValue = _encoderValue;
  _encoderValue = 255 - (_encoderPosition & 0xFF);

  if (_firstInteraction) {
    _firstInteraction = false;
    _previousEncoderValue = (_encoderValue == 254) ? 255 : 0;
  }

  if (_previousEncoderValue < _encoderValue) {
    direction = -1;
  } else {
    direction = 1;
  }

  return true;
}
