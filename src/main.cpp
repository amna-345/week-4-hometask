#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDR 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Replace these with your actual name and ID
const char* MY_NAME = "Malaika Batool";
const char* MY_ID   = "23-NTU-CS-1044";

void setup() {
  Wire.begin(21, 22); // SDA=21, SCL=22 for ESP32

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    for (;;); // Stop if display not found
  }

  display.clearDisplay();
  display.setTextWrap(false);
}

void loop() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  const int padding = 4;
  const int lineSpacing = 4;

  int16_t x1, y1;
  uint16_t w, h;

  // --- Name text ---
  int16_t nameX = 0;
  int16_t nameY = 18;
  display.getTextBounds(MY_NAME, nameX, nameY, &x1, &y1, &w, &h);
  nameX = (SCREEN_WIDTH - (int)w) / 2;

  // Box for name
  int16_t nameBoxX = nameX - padding;
  int16_t nameBoxY = nameY - padding;
  uint16_t nameBoxW = w + padding * 2;
  uint16_t nameBoxH = h + padding * 2;

  // --- ID text ---
  int16_t idX = 0;
  int16_t idY = nameY + nameBoxH + lineSpacing;
  display.getTextBounds(MY_ID, idX, idY, &x1, &y1, &w, &h);
  idX = (SCREEN_WIDTH - (int)w) / 2;

  // Box for ID
  int16_t idBoxX = idX - padding;
  int16_t idBoxY = idY - padding;
  uint16_t idBoxW = w + padding * 2;
  uint16_t idBoxH = h + padding * 2;

  // Outer box covering both
  int16_t boxLeft = min(nameBoxX, idBoxX) - 2;
  int16_t boxTop = min(nameBoxY, idBoxY) - 2;
  int16_t boxRight = max(nameBoxX + (int16_t)nameBoxW, idBoxX + (int16_t)idBoxW) + 2;
  int16_t boxBottom = max(nameBoxY + (int16_t)nameBoxH, idBoxY + (int16_t)idBoxH) + 2;
  uint16_t boxW = boxRight - boxLeft;
  uint16_t boxH = boxBottom - boxTop;

  // Draw outer box
  display.drawRect(boxLeft, boxTop, boxW, boxH, SSD1306_WHITE);

  // Draw name text
  display.setCursor(nameX, nameY);
  display.print(MY_NAME);

  // Draw ID text
  display.setCursor(idX, idY);
  display.print(MY_ID);

  // Show everything
  display.display();
  delay(1000);
}
