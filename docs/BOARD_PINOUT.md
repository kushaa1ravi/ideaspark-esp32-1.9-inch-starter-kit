# Pins

These are the pins used by the display and button sketches that worked on my board. This
isn't a full header pinout.

| GPIO | Use |
| --- | --- |
| 15 | LCD CS |
| 2 | LCD DC |
| 23 | LCD MOSI |
| 18 | LCD SCLK |
| 4 | LCD RESET |
| 32 | Likely backlight control; set HIGH before starting the display |
| 0 | BOOT button, active-low |

GPIO32 is the likely backlight control. The working sketch sets it HIGH, and the
[board reference](https://manuals.plus/asin/B0D6QXC813) lists it as BLK. I haven't tested
dimming or confirmed the pin separately on the hardware.

GPIO2 is often used as an LED in ESP32 examples. Here it is the display's DC signal,
and I haven't identified a user LED on the board.

## Buttons

BOOT reads LOW when pressed and HIGH when released, using the internal pull-up. Tap it
only while a sketch is running. Holding it during reset or power-on puts the ESP32 in
download mode instead of starting the sketch.

EN resets the board. BOOT and EN are the only buttons I could clearly identify. I haven't
confirmed a button on GPIO4 or GPIO21, and GPIO4 is already used for LCD reset.

## Before wiring anything

I haven't tested external GPIO or the header order. Check the labels on
your board. These general ESP32-WROOM-32 rules also apply:

- Leave the display pins above alone while using the LCD.
- Don't use GPIO 6–11; they normally connect to the flash.
- GPIO 0, 2, 5, 12 and 15 can affect booting.
- GPIO 34–39 are input-only.
- GPIO is 3.3 V. Don't connect 5 V signals directly.
