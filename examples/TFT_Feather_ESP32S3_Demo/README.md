# Feather ESP32-S3 TFT Demo

PlatformIO demonstration for the Adafruit Feather ESP32-S3 Reverse TFT with its rotary encoder.

Open this folder as the PlatformIO project. In `src/main.cpp`, leave one `menuDemo.initMenu...()` call uncommented to select the menu style to run. Rotate the encoder to move through the menu and press it to lock the highlighted item.

The demo uses one `ScrollingMenu16` instance. The four initialization functions configure that same instance in different ways; only one should be enabled in `main.cpp`.

The demo is organized into three small classes:

- `FeatherDisplay` initializes and provides access to the TFT.
- `RotaryEncoder` reads the seesaw rotary encoder and button.
- `MenuDemo` configures, updates, and draws the ScrollingMenu examples.

The ScrollingMenu library itself remains separate in the repository's top-level `src/` folder.
