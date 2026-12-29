# Troubleshooting

## Problems I had

**No power or USB detection.** This happened with my USB-C to USB-C cables. Switching to
USB-A to USB-C worked immediately. I haven't proven the exact cause.

**`LED_BUILTIN` was not declared.** The standard Blink sketch didn't compile. Use the
[serial test](../examples/01_serial_test/01_serial_test.ino) first. Don't replace
`LED_BUILTIN` with GPIO2, which is the display's DC pin.

## Other things to check

These are general suggestions, not problems from my test log.

**No COM port with a USB-A cable.** Try another data cable and a USB port without a hub.
If Device Manager shows an unknown device, you may need the CH340 driver from WCH.

**Upload stays on "Connecting...".** Check the port and close anything else using it. On
many ESP32 boards, holding BOOT while the IDE connects helps. I've tested BOOT as
a button on this one, but not for fixing uploads.

**Serial Monitor is blank or garbled.** Set it to 115200 baud. The display sketch doesn't
print anything there.

**Adafruit header not found.** Install Adafruit ST7735 and ST7789 Library and choose
**Install all**.

**Blank LCD.** Run the serial test first, check that the board is an ESP3219LCDSP, and
compare the sketch with the [pin table](BOARD_PINOUT.md), including GPIO32.

**Button sketch doesn't start.** Release BOOT and press EN. Holding BOOT during reset stops
the sketch from starting.

**No BLE devices found.** Check that a nearby device is advertising over BLE. The sketch
doesn't look for Classic Bluetooth devices.

**Wi-Fi network missing.** This ESP32 family only supports 2.4 GHz Wi-Fi. Check that your
router has it enabled.
