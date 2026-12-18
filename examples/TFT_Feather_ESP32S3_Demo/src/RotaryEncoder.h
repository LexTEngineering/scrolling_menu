#ifndef ROTARY_ENCODER_H
#define ROTARY_ENCODER_H

#include <Arduino.h>
#include <Adafruit_seesaw.h>

class RotaryEncoder {
public:
  bool begin();
  // Returns true when a new encoder step or button press is detected.
  bool poll(int8_t& direction, bool& buttonPressed);

private:
  static constexpr uint8_t SWITCH_PIN = 24;
  static constexpr uint8_t ENCODER_I2C_ADDRESS = 0x36;

  Adafruit_seesaw _seesaw;
  int32_t _encoderPosition = 0;
  uint8_t _previousEncoderValue = 0;
  uint8_t _encoderValue = 0;
  bool _firstInteraction = true;
  bool _buttonDown = false;
  uint32_t _lastPoll = 0;
};

#endif
