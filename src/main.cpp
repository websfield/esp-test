#include <Arduino.h>
#include "TFT_eSPI.h"

EPaper epaper;

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("1/5 Starting the screen...");
  epaper.begin();
  epaper.setRotation(1);
  int w = epaper.width(), h = epaper.height(), band = h / 4;

  Serial.println("2/5 Drawing stripes...");
  epaper.fillScreen(TFT_WHITE);
  epaper.fillRect(0, 0, w, band, TFT_BLACK);
  epaper.fillRect(0, 2 * band, w, band, TFT_RED);
  epaper.fillRect(0, 3 * band, w, h - 3 * band, TFT_YELLOW);
  epaper.drawRect(0, 0, w, h, TFT_BLACK);

  Serial.println("3/5 Adding text...");
  epaper.setTextSize(2);
  epaper.setTextColor(TFT_WHITE, TFT_BLACK);
  epaper.drawString("Hello Fred", 8, 7);
  epaper.setTextColor(TFT_BLACK, TFT_WHITE);
  epaper.drawString("4 colours OK", 8, band + 7);

  Serial.println("4/5 Sending to screen, wait 15-25 s...");
  unsigned long t0 = millis();
  epaper.update();
  Serial.printf("Refresh took %.1f s\n", (millis() - t0) / 1000.0);

  Serial.println("5/5 Done. Look at the screen.");
  epaper.sleep();
}

void loop() {}