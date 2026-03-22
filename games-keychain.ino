/*
Mini game console | 10.03.2026
pin A4 - SDA
pin A5 - SCL
pin D2 - D6 : button inputs
pin D7-8 : LED outputs
Display OLED 0.96 Inch 128x64, 1315 Chip Drive
page id:
0 - splash screen
1 - home
2 - games / menu
3 - pong
*/
#include <Wire.h>
#include <U8g2lib.h>

U8G2_SSD1306_128X64_NONAME_F_HW_I2C u(U8G2_R0, U8X8_PIN_NONE);


//in
const int mainPin = 2;
const int upPin   = 6;
const int downPin   = 4;
const int leftPin   = 3;
const int rightPin   = 5;

//out
const int yayLed  = 7;
const int awLed   = 8;

unsigned long buttonDebounce = 0;
int buttonSensitivity = 120;

int currentPage = 1;    

void setup() {
  Serial.begin(9600);
  u.begin();
  
  pinMode(mainPin, INPUT_PULLUP);
  pinMode(upPin,   INPUT_PULLUP);
  pinMode(downPin,   INPUT_PULLUP);
  pinMode(leftPin,   INPUT_PULLUP);
  pinMode(rightPin,   INPUT_PULLUP);
  pinMode(yayLed,  OUTPUT);
  pinMode(awLed,   OUTPUT);

  splashPage();
}

void loop() {

  digitalWrite(yayLed, HIGH);
  if (millis() > buttonDebounce) {
    buttonDebounce = millis() + buttonSensitivity;

    if (digitalRead(mainPin) == LOW) { 
    }
    if (digitalRead(l1Pin) == LOW) {
    }
    if (digitalRead(r1Pin) == LOW) {
    }
  }

  if (updateNeeded) {
  }
}



void splashPage() {
  for (int i = 124; i > 2; i -= 12) {
    u.clearBuffer();
    u.setFont(u8g2_font_6x10_tf);
    u.drawFrame(64 - i/2, 32 - i/4, i, i/2);
    u.sendBuffer();
    delay(70);
  }
  u.clearBuffer();
  u.setFont(u8g2_font_6x10_tf);
  u.drawStr(42, 38, "GAMES");
  u.sendBuffer();
  delay(500);
  for (int i = 2; i < 124; i += 12) {
    u.clearBuffer();
    u.setFont(u8g2_font_6x10_tf);
    u.drawFrame(64 - i/2, 32 - i/4, i, i/2);
    u.sendBuffer();
    delay(70);
  }
}

void homePage() {
  u.clearBuffer();
  u.setFont(u8g2_font_6x10_tf);
  u.drawStr(20, 14, "Home");
  u.drawStr(2, 30, "[Main] Games");
  u.drawStr(2, 42, "[L1]   Back");
  u.drawStr(2, 54, "[R1]   Pong");
  u.sendBuffer();
}

void gamesPage() {
  u.setFont(u8g2_font_6x10_tf);
  u.setFontRefHeightAll();
  uint8_t selection = u.userInterfaceSelectionList("Select a Game", 1, "Pong\nGame2\nGame3");
  if (selection == 1) {
    currentPage = 3;
    updateNeeded = true;
  }
}

