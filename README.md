# IdeaSpark ESP32 1.9-inch Starter Kit

These are the notes and six test sketches I used to get my IdeaSpark ESP3219LCDSP
board working on Windows. I connected the board, sorted out a USB cable problem,
installed the tools, and tested serial output, the LCD, Wi-Fi and BLE scanning, and the
BOOT button.

## The board

| Detail | Source |
| --- | --- |
| Model ESP3219LCDSP, ESP32 | Packaging |
| 16 MB flash | Packaging; my board also reports 16,777,216 bytes (16 MiB) |
| 1.9-inch ST7789 display, 170×320 | Packaging |
| Wi-Fi and Bluetooth | Packaging ("WiFi + BL Module"); I've only tested Wi-Fi and BLE scanning |
| CH340, USB-C, soldered pins | Packaging |
| ESP-WROOM-32 module | Printed on the module shield, not the packaging |
| ESP32-D0WD, revision value 100, 2 cores, 240 MHz, no PSRAM reported | Board-info sketch |

Similar boards can use different pins, so check the model before using the display
sketch.

## Getting started

1. Use a USB-A to USB-C data cable. My USB-C to USB-C cables gave no power or USB
   detection. I don't know the exact reason.
2. In Arduino IDE, add this Additional Boards Manager URL:

   ```text
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```

3. Install **esp32 by Espressif Systems** 4.0.0.
4. Select **ESP32 Dev Module** and the CH340 port. Mine was COM5; yours may differ.
5. Upload the serial test and open Serial Monitor at 115200 baud.
6. Upload the board-info test and check what your board reports.

The [setup guide](docs/SETUP.md) has the full steps. Skip the standard Blink sketch: it
didn't compile for me because `LED_BUILTIN` was undefined. Don't swap in GPIO2, which is
the display's DC pin.

## Sketches

Start with the serial and board-info tests. After that, the others can be run in any
order; none of them depends on another sketch.

| Sketch | What it does | What I saw on the board |
| --- | --- | --- |
| [01_serial_test](examples/01_serial_test/01_serial_test.ino) | Prints `ESP32 is running!` every second | Worked |
| [02_board_info](examples/02_board_info/02_board_info.ino) | Prints chip, CPU, flash and PSRAM details | Worked; values are in the table above |
| [03_display_test](examples/03_display_test/03_display_test.ino) | Shows `Hello ESP32!` on the LCD | In my original test, a personalized greeting appeared on the LCD. This version has only been compiled |
| [04_wifi_scan](examples/04_wifi_scan/04_wifi_scan.ino) | Lists 2.4 GHz networks and RSSI, no password needed | Worked |
| [05_boot_button](examples/05_boot_button/05_boot_button.ino) | Prints BOOT presses and releases | Worked repeatedly |
| [06_ble_scan](examples/06_ble_scan/06_ble_scan.ino) | Counts nearby BLE devices and prints RSSI only | Found three devices on repeated scans |

The display sketch needs the Adafruit ST7735 and ST7789 Library with its dependencies.
The Wi-Fi sketch prints nearby network names, so remove them before sharing the output.
For the button sketch, tap BOOT only while it is running. Don't hold it while resetting
or powering on.

I haven't tested connecting to Wi-Fi, BLE beyond scanning, Classic Bluetooth, external
GPIO or backlight dimming. The flash size is what the chip reports, not a full memory
test. The [test log](docs/HARDWARE_TEST_LOG.md) lists my board tests separately from the
compile-only checks.

## More notes

- [Pins](docs/BOARD_PINOUT.md)
- [Troubleshooting](docs/TROUBLESHOOTING.md)

References:

- [Board reference on manuals.plus](https://manuals.plus/asin/B0D6QXC813)
- [Archived board demo](https://github.com/GJKJ/ESP3219LCD), for reference only; no code was
  copied from it
- [Adafruit ST7735 and ST7789 Library](https://github.com/adafruit/Adafruit-ST7735-Library)
- [Espressif BLE scan example](https://github.com/espressif/arduino-esp32/blob/4.0.0/libraries/BLE/examples/Scan/Scan.ino);
  the BLE sketch here is a minimal original example using the same API

The original code and notes use the [MIT License](LICENSE). Third-party libraries aren't
included and keep their own licenses.
