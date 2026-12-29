# Setup

I used Windows and Arduino IDE 2.3.11. I haven't tried other operating systems.

## Connect the board

Use a USB-A to USB-C data cable. Windows detected mine immediately, while my USB-C to
USB-C cables gave no power or detection.

In Device Manager, look under **Ports (COM & LPT)** for the CH340. Mine was COM5; yours
may differ. If it isn't there, see [Troubleshooting](TROUBLESHOOTING.md).

## Install the ESP32 package

1. Open **File > Preferences**.
2. Add this to **Additional boards manager URLs**:

   ```text
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```

3. In **Tools > Board > Boards Manager**, install **esp32 by Espressif Systems** 4.0.0.
4. Select **Tools > Board > esp32 > ESP32 Dev Module**.
5. Select the CH340 port under **Tools > Port**.

Leave the other board options at their defaults. All six sketches fit, so there's no need
to change the flash size. My board reports 16 MiB, but my test log doesn't cover other
flash or partition settings.

Run the serial test first to check uploading and Serial Monitor, then board info to see
what your board reports. The later sketches can be run in any order.

## Serial test

Upload [01_serial_test](../examples/01_serial_test/01_serial_test.ino) and open Serial
Monitor at 115200 baud. This should appear once per second:

```text
ESP32 is running!
```

## Board info

Upload [02_board_info](../examples/02_board_info/02_board_info.ino). It prints once, so
press EN if you open Serial Monitor too late. My board printed:

```text
Chip: ESP32-D0WD
Revision: 100
CPU cores: 2
CPU frequency: 240 MHz
Flash: 16777216 bytes
Flash: 16.00 MiB
PSRAM: 0 bytes
```

## Display test

1. In **Tools > Manage Libraries**, install **Adafruit ST7735 and ST7789 Library**.
2. Choose **Install all** for the dependencies.
3. Upload [03_display_test](../examples/03_display_test/03_display_test.ino).

It should show white `Hello ESP32!` text on a black screen in landscape. I ran the same
code with a different greeting.

The library versions from my Windows setup weren't recorded. The
[test log](HARDWARE_TEST_LOG.md) has the versions used for the Linux compile checks.

## Wi-Fi scan

Upload [04_wifi_scan](../examples/04_wifi_scan/04_wifi_scan.ino) and keep Serial Monitor
at 115200 baud. The output looks like this, with made-up names and values:

```text
Scanning Wi-Fi...
Found 2 networks
1: ExampleNetworkA (-50 dBm)
2: ExampleNetworkB (-70 dBm)
```

An RSSI closer to zero is a stronger signal. The sketch doesn't connect to anything.
Remove real network names before sharing the output.

## BOOT button

Upload [05_boot_button](../examples/05_boot_button/05_boot_button.ino), open Serial
Monitor at 115200 baud and wait for the ready message. Then tap BOOT:

```text
Ready: tap BOOT while running
BOOT pressed
BOOT released
```

Pressing EN restarts the sketch and prints the ready message again. Don't hold BOOT while
resetting or powering on.

## BLE scan

Upload [06_ble_scan](../examples/06_ble_scan/06_ble_scan.ino). The BLE library comes with
the ESP32 package. The count and values below are made up:

```text
BLE ready
Scanning BLE for 5 seconds...
Found 2 BLE device(s)
Device 1: -55 dBm
Device 2: -80 dBm
```

It only listens for BLE advertisements. It doesn't connect or print names or addresses.
