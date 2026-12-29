# Hardware test log

## My board tests on Windows

I ran all six repository sketches on one ESP3219LCDSP board on December 29, 2026 (IST),
and all six worked. I first tested the LCD with a different greeting, then downloaded the
`Hello ESP32!` sketch from GitHub and ran that too. Only its opening comment has changed
since.

| Item | Used |
| --- | --- |
| Arduino IDE | 2.3.11 |
| ESP32 by Espressif Systems | 4.0.0 |
| Board | ESP32 Dev Module |
| Port | CH340 on COM5 |
| Serial Monitor | 115200 baud |
| Display library | Adafruit ST7735 and ST7789 Library with all dependencies; versions not recorded |

| Test | Result |
| --- | --- |
| USB-C to USB-C cables | No power or USB detection; exact cause not proven |
| USB-A to USB-C cable | Worked immediately |
| Standard Blink | Didn't compile: `LED_BUILTIN` undefined |
| Serial | Uploaded; printed `ESP32 is running!` once per second |
| LCD, first test | Uploaded; a personalized greeting appeared on the LCD |
| LCD, `03_display_test` from GitHub | Uploaded; `Hello ESP32!` appeared on the LCD |
| Wi-Fi scan | Uploaded; found 2.4 GHz networks and printed RSSI values without connecting |

I left the network names out of this log.

### Button, BLE and board-info tests

I ran these the same day on the same board from Windows, again with ESP32 Dev Module, COM5, ESP32
package 4.0.0 and Serial Monitor at 115200 baud.

| Test | Result |
| --- | --- |
| BOOT button | Printed `BOOT pressed` and `BOOT released` repeatedly while running; GPIO0 is an active-low input |
| EN button | Restarted the sketch; the startup message appeared again |
| BLE passive scan | Repeatedly found three devices with changing RSSI values; no names or addresses printed |
| Board info | Printed the values below |

| Board info | Reported value |
| --- | --- |
| Chip | ESP32-D0WD |
| Revision | 100 (raw value) |
| CPU cores | 2 |
| CPU frequency | 240 MHz |
| Flash | 16777216 bytes, 16.00 MiB |
| PSRAM | 0 bytes |

The flash size is what the device reports. I didn't test the whole flash memory. The
module shield is marked ESP-WROOM-32.

## Compile-only checks on Linux

These are separate from my Windows tests. The sketches in this repository were compiled
on December 29, 2026, but no board was connected and nothing was uploaded.

| Item | Used |
| --- | --- |
| Arduino CLI | 1.6.1 |
| ESP32 package | `esp32:esp32` 4.0.0 |
| Board FQBN | `esp32:esp32:esp32` (ESP32 Dev Module, default options) |
| Adafruit ST7735 and ST7789 Library | 1.12.0 |
| Adafruit GFX Library | 2.0.1 |
| Adafruit BusIO | 1.17.4 |
| Adafruit seesaw Library | 1.8.0 |
| SD | 1.3.0 |

Commands, run from the project folder:

```bash
arduino-cli compile --clean --fqbn esp32:esp32:esp32 examples/01_serial_test
arduino-cli compile --clean --fqbn esp32:esp32:esp32 examples/02_board_info
arduino-cli compile --clean --fqbn esp32:esp32:esp32 examples/03_display_test
arduino-cli compile --clean --fqbn esp32:esp32:esp32 examples/04_wifi_scan
arduino-cli compile --clean --fqbn esp32:esp32:esp32 examples/05_boot_button
arduino-cli compile --clean --fqbn esp32:esp32:esp32 examples/06_ble_scan
```

| Sketch | Exit code | Program storage | Global variables |
| --- | --- | --- | --- |
| 01_serial_test | 0 | 288305 bytes (21%) | 23208 bytes (7%) |
| 02_board_info | 0 | 289125 bytes (22%) | 23208 bytes (7%) |
| 03_display_test | 0 | 316293 bytes (24%) | 24840 bytes (7%) |
| 04_wifi_scan | 0 | 945673 bytes (72%) | 48656 bytes (14%) |
| 05_boot_button | 0 | 291237 bytes (22%) | 23208 bytes (7%) |
| 06_ble_scan | 0 | 1088693 bytes (83%) | 42296 bytes (12%) |

The display sketch was recompiled after its opening comment changed, with the same
result.

These checks only show that the sketches build for the generic ESP32 Dev Module with its
default options, which assume 4 MB of flash. The percentages are of those build limits.
These checks don't confirm the board's physical flash size.

## Not tested

- Connecting to a Wi-Fi network
- BLE pairing, connections and advertising
- Classic Bluetooth
- External GPIO
- GPIO32 on its own, including backlight dimming
- Any button other than BOOT and EN
- The full flash memory
