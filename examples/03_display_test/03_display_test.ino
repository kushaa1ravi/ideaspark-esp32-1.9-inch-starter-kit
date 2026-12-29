// Only the greeting differs from the version I ran on the board.
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
// CS, DC, MOSI, SCLK, RESET
Adafruit_ST7789 tft(15, 2, 23, 18, 4);
void setup() {
  pinMode(32, OUTPUT);
  digitalWrite(32, HIGH);
  tft.init(170, 320);
  tft.setRotation(1);
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(3);
  tft.setCursor(20, 60);
  tft.println("Hello ESP32!");
}
void loop() {}
