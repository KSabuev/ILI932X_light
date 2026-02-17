#include <ILI932X_light.h>

ILI932X_light tft;

const char* test_strings[] = {
  "Hello World!",
  "ILI932X Display",
  "Text Test",
  "ABCDEFGHIJKLM",
  "NOPQRSTUVWXYZ",
  "abcdefghijklm",
  "nopqrstuvwxyz",
  "0123456789",
  "!@#$%^&*()_+",
  "Arduino UNO"
};

uint16_t colors[] = {RED, GREEN, BLUE, YELLOW, CYAN, MAGENTA, WHITE};

void setup() {
  Serial.begin(9600);
  Serial.println("ILI932X Text Functions Test Starting...");
  
  tft.begin();
  tft.fillScreen(BLACK);
  delay(1000);
  
  testBasicText();
  delay(2000);
  
  testTextSize();
  delay(2000);
  
  testTextColor();
  delay(2000);
  
  testTextCursor();
  delay(2000);
  
  testTextWrap();
  delay(2000);
  
  testPrintFunctions();
  delay(2000);
  
  testCombinedText();
  delay(3000);
  
  testTextScrolling();
  delay(2000);
  
  Serial.println("All text tests completed!");}

void loop() {
}

void testBasicText() {
  Serial.println("Testing basic text output...");
  tft.fillScreen(BLACK);
  
  tft.setCursor(10, 10);
  tft.setTextColor(WHITE);
  tft.setTextSize(1);
  tft.print("Basic Text Test");
  
  tft.setCursor(10, 30);
  tft.setTextColor(RED);
  tft.print("Red text");
  
  tft.setCursor(10, 50);
  tft.setTextColor(GREEN);
  tft.print("Green text");
  
  tft.setCursor(10, 70);
  tft.setTextColor(BLUE);
  tft.print("Blue text");
  
  tft.setCursor(10, 90);
  tft.setTextColor(YELLOW);
  tft.print("Yellow text");
  
  tft.setCursor(10, 110);
  tft.setTextColor(CYAN);
  tft.print("Cyan text");
  
  tft.setCursor(10, 130);
  tft.setTextColor(MAGENTA);
  tft.print("Magenta text");
  
  Serial.println("Basic text OK");
}

void testTextSize() {
  Serial.println("Testing text sizes...");
  tft.fillScreen(BLACK);
  
  int y = 10;
  
  for (int size = 1; size <= 4; size++) {
    tft.setCursor(10, y);
    tft.setTextSize(size);
    tft.setTextColor(WHITE);
    tft.print("Size ");
    tft.print(size);
    
    y += 10 * size + 5;
  }
  
  // Демонстрация всех размеров
  delay(2000);
  
  tft.fillScreen(BLACK);
  tft.setTextSize(1);
  tft.setCursor(10, 10);
  tft.print("Size 1: Small text");
  
  tft.setTextSize(2);
  tft.setCursor(10, 30);
  tft.print("Size 2: Medium");
  
  tft.setTextSize(3);
  tft.setCursor(10, 60);
  tft.print("Size 3: Large");
  
  tft.setTextSize(4);
  tft.setCursor(10, 110);
  tft.print("Size 4: Huge");
  
  Serial.println("Text size OK");
}

void testTextColor() {
  Serial.println("Testing text colors and background...");
  tft.fillScreen(BLACK);
  
  tft.setTextSize(2);
  
  // Текст с разными цветами
  tft.setCursor(10, 10);
  tft.setTextColor(RED);
  tft.print("RED");
  
  tft.setCursor(10, 35);
  tft.setTextColor(GREEN);
  tft.print("GREEN");
  
  tft.setCursor(10, 60);
  tft.setTextColor(BLUE);
  tft.print("BLUE");
  
  tft.setCursor(10, 85);
  tft.setTextColor(YELLOW);
  tft.print("YELLOW");
  
  tft.setCursor(10, 110);
  tft.setTextColor(CYAN);
  tft.print("CYAN");
  
  tft.setCursor(10, 135);
  tft.setTextColor(MAGENTA);
  tft.print("MAGENTA");
  
  delay(2000);
  
  // Текст с фоном
  tft.fillScreen(BLACK);
  tft.setCursor(10, 10);
  tft.setTextColor(RED, WHITE);
  tft.print("RED on WHITE");
  
  tft.setCursor(10, 35);
  tft.setTextColor(WHITE, BLUE);
  tft.print("WHITE on BLUE");
  
  tft.setCursor(10, 60);
  tft.setTextColor(YELLOW, RED);
  tft.print("YELLOW on RED");
  
  tft.setCursor(10, 85);
  tft.setTextColor(BLACK, GREEN);
  tft.print("BLACK on GREEN");
  
  tft.setCursor(10, 110);
  tft.setTextColor(CYAN, MAGENTA);
  tft.print("CYAN on MAGENTA");
  
  Serial.println("Text color OK");
}

void testTextCursor() {
  Serial.println("Testing cursor positioning...");
  tft.fillScreen(BLACK);
  
  tft.setTextSize(1);
  tft.setTextColor(WHITE);
  
  tft.setCursor(0, 0);
  tft.print("Top-Left");
  
  tft.setCursor(tft.width() - 60, 0);
  tft.print("Top-Right");
  
  tft.setCursor(0, tft.height() - 10);
  tft.print("Bottom-Left");
  
  tft.setCursor(tft.width() - 70, tft.height() - 10);
  tft.print("Bottom-Right");
  
  tft.setCursor(tft.width()/2 - 30, tft.height()/2);
  tft.print("Center");
  
  delay(2000);
  
  tft.fillScreen(BLACK);
  for (int x = 0; x < tft.width() - 50; x += 5) {
    tft.fillScreen(BLACK);
    tft.setCursor(x, tft.height()/2);
    tft.print("Moving Text");
    delay(50);
  }
  
  Serial.println("Cursor OK");
}

void testTextWrap() {
  Serial.println("Testing text wrapping...");
  tft.fillScreen(BLACK);
  
  tft.setTextSize(2);
  tft.setTextColor(WHITE);
  
  tft.setCursor(10, 10);
  tft.print("Text wrapping test with long line that should wrap to next line");
  
  tft.setTextWrap(false);
  tft.setCursor(10, 60);
  tft.setTextColor(RED);
  tft.print("No wrap - this text will go off screen ->");
  
  tft.setTextWrap(true);
  tft.setCursor(10, 110);
  tft.setTextColor(GREEN);
  tft.print("Wrap enabled - long text will automatically continue on next line when it reaches the edge of the screen");
  
  Serial.println("Text wrap OK");
}

void testPrintFunctions() {
  Serial.println("Testing Print class functions...");
  tft.fillScreen(BLACK);
  
  tft.setTextSize(2);
  tft.setTextColor(WHITE);
  tft.setCursor(10, 10);
  
  tft.println("Print test:");
  tft.println(12345);
  tft.println(123.456, 2);
  tft.println(0xABCD, HEX);
  tft.println(65, DEC);
  tft.println('A');
  
  tft.setCursor(10, 130);
  tft.print("Value: ");
  tft.print(3.14159, 3);
  tft.print(" is PI");
  
  Serial.println("Print functions OK");
}

void testCombinedText() {
  Serial.println("Testing combined text with graphics...");
  tft.fillScreen(BLACK);
  
  tft.drawFastHLine(5, 5, tft.width()-10, WHITE);
  tft.drawFastHLine(5, tft.height()-5, tft.width()-10, WHITE);
  tft.drawFastVLine(5, 5, tft.height()-10, WHITE);
  tft.drawFastVLine(tft.width()-5, 5, tft.height()-10, WHITE);
  
  tft.setTextSize(2);
  tft.setTextColor(YELLOW);
  tft.setCursor(tft.width()/2 - 70, 15);
  tft.print("TEXT + GRAPHICS");
  
  int y = 50;
  for (int i = 0; i < 5; i++) {
    int x = 20 + i * 40;
    uint16_t color;
    switch(i % 5) {
      case 0: color = RED; break;
      case 1: color = GREEN; break;
      case 2: color = BLUE; break;
      case 3: color = YELLOW; break;
      case 4: color = CYAN; break;
      default: color = WHITE;
    }
    tft.fillRect(x, y, 30, 30, color);
    
    tft.setTextSize(1);
    tft.setTextColor(WHITE);
    tft.setCursor(x + 10, y + 35);
    tft.print(i + 1);
  }
  
  tft.drawFastHLine(20, 120, 200, CYAN);
  tft.setCursor(20, 125);
  tft.print("Horizontal line");
  
  tft.drawFastVLine(250, 50, 100, MAGENTA);
  tft.setCursor(260, 95);
  tft.print("Vertical");
  
  Serial.println("Combined test OK");
}

void testTextScrolling() {
  Serial.println("Testing text with scrolling...");
  tft.fillScreen(BLACK);
  
  tft.setTextSize(1);
  tft.setTextColor(WHITE);
  
  for (int i = 0; i < 20; i++) {
    tft.setCursor(10, 10 + i * 10);
    tft.print("Line ");
    tft.print(i);
    tft.print(": Scrolling text example");
  }
  
  delay(1000);
  
  for (int offset = 0; offset < 100; offset += 2) {
    tft.vertScroll(offset);
    delay(50);
  }
  
  for (int offset = 100; offset > 0; offset -= 2) {
    tft.vertScroll(offset);
    delay(50);
  }
  
  tft.vertScroll(0);
  
  Serial.println("Text scrolling OK");
}