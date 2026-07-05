#include <Arduino.h>
#include <SPI.h>
#include "Adafruit_GFX.h"
#include "Adafruit_ThinkInk.h"
#include <Fonts/FreeMonoBoldOblique12pt7b.h>
#include <Fonts/FreeSerif9pt7b.h>

// ---------------------------------------------------------------------------
// Wiring: Seeed XIAO ESP32S3  ->  Adafruit ThinkInk 2.13" Mono eInk (SSD1680)
//
// XIAO hardware SPI bus:  D8 = SCK, D9 = MISO, D10 = MOSI  (used by &SPI below)
// Everything else is a free GPIO -- move these to whatever pins you wired.
// ---------------------------------------------------------------------------
#define EPD_DC    D0   // display data/command
#define EPD_CS    D1   // display chip select
#define EPD_RESET D3   // display reset (can be -1 to share MCU reset)
#define EPD_BUSY  D7   // display busy (can be -1, code will just delay instead)
#define SRAM_CS   D2
   // no external SRAM chip on the breakout board

ThinkInk_213_Mono_GDEY0213B74 display(EPD_DC, EPD_RESET, EPD_CS, SRAM_CS, EPD_BUSY, &SPI);
void testdrawtext(const char *text, uint16_t color);

void setup() {
  Serial.begin(115200);
  while (!Serial) {
    delay(10);
  }
  display.begin(THINKINK_MONO);   //DO NOT REMOVE THIS LINE OTHERWISE IT WILL GET STUCK IN THE WHILE LOOP
  
  //bootup Display 
  display.clearBuffer();
  display.setTextSize(2);
  display.setCursor((display.width() - 180) / 2, (display.height() - 24) / 2);
  display.setTextColor(EPD_BLACK);
  display.print("System booting");
  display.display();

  delay(30000);   //boot for 30s to wait for sensor to warm up
}

void loop() {

  display.clearBuffer();
  display.setTextSize(1);
  display.setTextColor(EPD_BLACK);
  display.setTextWrap(false);
  display.setFont(&FreeSerif9pt7b);
  display.setCursor(0, 14);

  display.print(
      "PM1: 27.85           20.89 :PM2.5\n"    // yes this is a terrible implementation. no i am no changing it for now
      "PM4: 11.11            45.57 :PM10\n"
      "Humidity: 89.45%\n"
      "Temp: 40 C\n"
      "Badass trigger, badass witha  gun");

  display.display();

  while(1);
  //delay(5000);


}

void testdrawtext(const char *text, uint16_t color) {
  // Custom GFX fonts position text by baseline, not top-left corner,
  // so the cursor needs to start below the font's ascent or the
  // first line's ascenders get clipped off the top of the panel.
  display.setCursor(0, 14);
  display.setTextColor(color);
  display.setTextWrap(true);
  display.print(text);
}



