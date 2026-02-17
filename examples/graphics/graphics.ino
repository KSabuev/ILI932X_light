#include <ILI932X_light.h>

ILI932X_light tft;

uint16_t colors[] = {RED, GREEN, BLUE, YELLOW, CYAN, MAGENTA, WHITE, BLACK};
const char* color_names[] = {"RED", "GREEN", "BLUE", "YELLOW", "CYAN", "MAGENTA", "WHITE", "BLACK"};

uint16_t makeColor(uint8_t r, uint8_t g, uint8_t b) {
  return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
}

void setup() {
  Serial.begin(9600);
  Serial.println("ILI932X Display Test Starting...");
  
  tft.begin();
  Serial.println("Display initialized");
  
  tft.fillScreen(BLACK);
  delay(1000);
  
  testDrawPixel();
  testDrawLines();
  testFillRect();
  testFillScreen();
  testSetRotation();
  testSetAddrWindow();
  testPushColors();
  testReadGRAM();
  testVertScroll();
  testInvertDisplay();
  
  Serial.println("All tests completed!");
}

void loop() {
}

void testDrawPixel() {
  Serial.println("Testing drawPixel...");
  tft.fillScreen(BLACK);
  
  for (int x = 0; x < tft.width(); x += 10) {
    for (int y = 0; y < tft.height(); y += 10) {
      tft.drawPixel(x, y, colors[(x/10 + y/10) % 8]);
    }
  }
  delay(2000);
  
  tft.fillScreen(BLACK);
  for (int x = 0; x < tft.width(); x++) {
    tft.drawPixel(x, 0, RED);
    tft.drawPixel(x, tft.height()-1, RED);
  }
  for (int y = 0; y < tft.height(); y++) {
    tft.drawPixel(0, y, BLUE);
    tft.drawPixel(tft.width()-1, y, BLUE);
  }
  delay(2000);
  Serial.println("drawPixel OK");
}

void testDrawLines() {
  Serial.println("Testing fast lines...");
  tft.fillScreen(BLACK);
  
  for (int y = 0; y < tft.height(); y += 20) {
    tft.drawFastHLine(0, y, tft.width(), colors[(y/20) % 8]);
  }
  delay(1000);
  
  for (int x = 0; x < tft.width(); x += 20) {
    tft.drawFastVLine(x, 0, tft.height(), colors[(x/20) % 8]);
  }
  delay(1000);
  
  tft.fillScreen(BLACK);
  for (int i = 0; i < tft.width(); i += 2) {
    if (i < tft.height())
      tft.drawPixel(i, i, WHITE);
  }
  delay(1000);
  Serial.println("Lines OK");
}

void testFillRect() {
  Serial.println("Testing fillRect...");
  tft.fillScreen(BLACK);
  
  int rectSize = 40;
  for (int x = 0; x < tft.width(); x += rectSize) {
    for (int y = 0; y < tft.height(); y += rectSize) {
      tft.fillRect(x, y, rectSize-2, rectSize-2, 
                   colors[((x/rectSize) + (y/rectSize)) % 8]);
    }
  }
  delay(2000);
  
  tft.fillScreen(BLACK);
  for (int i = 0; i < 10; i++) {
    tft.fillRect(30 + i*20, 30 + i*15, 100, 80, colors[i % 8]);
    delay(200);
  }
  delay(2000);
  Serial.println("fillRect OK");
}

void testFillScreen() {
  Serial.println("Testing fillScreen...");
  
  for (int i = 0; i < 8; i++) {
    tft.fillScreen(colors[i]);
    Serial.print("Filled screen with "); 
    Serial.println(color_names[i]);
    delay(500);
  }
  delay(1000);
  Serial.println("fillScreen OK");
}

void testSetRotation() {
  Serial.println("Testing rotation...");
  
  for (int rot = 0; rot < 4; rot++) {
    tft.setRotation(rot);
    tft.fillScreen(BLACK);
    
    tft.fillRect(10, 10, 50, 50, RED);
    tft.fillRect(tft.width()-60, 10, 50, 50, GREEN);
    tft.fillRect(10, tft.height()-60, 50, 50, BLUE);
    tft.fillRect(tft.width()-60, tft.height()-60, 50, 50, YELLOW);
    
    tft.drawFastHLine(0, 0, tft.width(), WHITE);
    tft.drawFastHLine(0, tft.height()-1, tft.width(), WHITE);
    tft.drawFastVLine(0, 0, tft.height(), WHITE);
    tft.drawFastVLine(tft.width()-1, 0, tft.height(), WHITE);
    
    Serial.print("Rotation ");
    Serial.print(rot);
    Serial.print(": width=");
    Serial.print(tft.width());
    Serial.print(", height=");
    Serial.println(tft.height());
    delay(2000);
  }
  
  tft.setRotation(0);
  Serial.println("Rotation OK");
}

void testSetAddrWindow() {
  Serial.println("Testing setAddrWindow...");
  tft.fillScreen(BLACK);
  
  for (int w = 50; w <= 200; w += 50) {
    tft.fillScreen(BLACK);
    int x = (tft.width() - w) / 2;
    int y = (tft.height() - w) / 2;
    
    tft.setAddrWindow(x, y, x + w - 1, y + w - 1);
    
    for (int i = 0; i < w; i++) {
      for (int j = 0; j < w; j++) {
        uint16_t color;
        if (i < w/3) color = RED;
        else if (i < 2*w/3) color = GREEN;
        else color = BLUE;
        tft.drawPixel(x + i, y + j, color);
      }
    }
    delay(1000);
  }
  Serial.println("setAddrWindow OK");
}

void testPushColors() {
  Serial.println("Testing pushColors...");
  
  #define BLOCK_SIZE 32
  uint16_t pattern[BLOCK_SIZE * BLOCK_SIZE];
  
  for (int i = 0; i < BLOCK_SIZE; i++) {
    for (int j = 0; j < BLOCK_SIZE; j++) {
      if ((i/8 + j/8) % 2 == 0)
        pattern[i * BLOCK_SIZE + j] = RED;
      else
        pattern[i * BLOCK_SIZE + j] = WHITE;
    }
  }
  
  tft.fillScreen(BLACK);
  tft.setAddrWindow(10, 10, 10 + BLOCK_SIZE - 1, 10 + BLOCK_SIZE - 1);
  tft.pushColors((uint8_t*)pattern, BLOCK_SIZE * BLOCK_SIZE * 2, true);
  delay(1000);
  
  tft.fillScreen(BLACK);
  tft.setAddrWindow(tft.width() - BLOCK_SIZE - 10, 10, 
                    tft.width() - 10 - 1, 10 + BLOCK_SIZE - 1);
  tft.pushColors((uint8_t*)pattern, BLOCK_SIZE * BLOCK_SIZE * 2, true);
  delay(1000);
  
  Serial.println("pushColors OK");
}

void testReadGRAM() {
  Serial.println("Testing readGRAM...");
  tft.fillScreen(BLACK);
  
  for (int i = 0; i < 10; i++) {
    tft.fillRect(50 + i*15, 50 + i*10, 10, 10, colors[i % 8]);
  }
  
  delay(1000);
  
  uint16_t buffer[100];
  int16_t result = tft.readGRAM(50, 50, buffer, 10, 10);
  
  Serial.print("readGRAM returned: ");
  Serial.println(result);
  
  Serial.println("First 10 pixels read:");
  for (int i = 0; i < 10; i++) {
    Serial.print("0x");
    Serial.print(buffer[i], HEX);
    Serial.print(" ");
  }
  Serial.println();
  
  Serial.println("readGRAM OK");
}

void testVertScroll() {
  Serial.println("Testing vertical scroll...");
  tft.fillScreen(BLACK);
  
  for (int y = 0; y < tft.height(); y += 20) {
    tft.fillRect(0, y, tft.width(), 10, colors[(y/20) % 8]);
  }
  
  delay(1000);
  
  for (int offset = 0; offset < tft.height(); offset += 10) {
    tft.vertScroll(offset);
    delay(50);
  }
  
  for (int offset = tft.height(); offset > 0; offset -= 10) {
    tft.vertScroll(offset);
    delay(50);
  }
  
  tft.vertScroll(0);
  delay(1000);
  Serial.println("vertScroll OK");
}

void testInvertDisplay() {
  Serial.println("Testing invertDisplay...");
  tft.fillScreen(BLACK);
  
  tft.fillRect(50, 50, 100, 100, WHITE);
  tft.fillRect(150, 150, 50, 50, RED);
  
  for (int i = 0; i < 5; i++) {
    tft.invertDisplay(true);
    delay(500);
    tft.invertDisplay(false);
    delay(500);
  }
  
  Serial.println("invertDisplay OK");
}