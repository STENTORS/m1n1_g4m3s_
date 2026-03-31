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

games list:
done: p0ng 
to do: Aster0ids | tetr1s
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


//pong vars
int ballX = 64;
int ballY = 31;

int p1X = 10;
int p1Y = 27;
int p2X = 118;
int p2Y = 27;

int speedX = 3;
int speedY = 1;

int score = 0;

int game = 0;
bool gameState = true;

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

  digitalWrite(yayLed, LOW);
  digitalWrite(awLed, LOW);
  u.begin(/*Select=*/ 2, /*Right/Next=*/ 5, /*Left/Prev=*/ 3, /*Up=*/ 6, /*Down=*/ 4); 

  splashPage();
}

void loop() {
  if (game == 0){
    game = gamesPage();
  } 
  if (game == 1) {
    playPong();
  }
  if (game == 2) {
    playPong();
  }
  if (game == 3) {
    playPong();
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
  u.setFont(u8g2_font_unifont_t_symbols);
  u.drawUTF8(42, 38, "☃"); 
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


int gamesPage() {
  u.setFont(u8g2_font_6x10_tf);
  u.setFontRefHeightAll();
  uint8_t selection = u.userInterfaceSelectionList("m1n1_g4m3s_", 1, "P0ng\nAster0ids\nTetr1s");
  return selection;
}


void aw() {
  u.clearBuffer();
  u.setFont(u8g2_font_6x10_tf);
  u.drawStr(10, 10, "Womp Womp...");
  u.drawStr(10, 30, "Score: ");
  char scoreStr[10];
  sprintf(scoreStr, "%d", score);
  u.drawStr(50, 30, scoreStr);


  u.drawStr(10, 50, "Home btn: reset");
  digitalWrite(yayLed, LOW);
  digitalWrite(awLed, HIGH);
  
  u.sendBuffer();
}

void yay() {
  u.clearBuffer();
  u.setFont(u8g2_font_6x10_tf);
  u.drawStr(10, 10, "Yipppyy!!");
  u.drawStr(10, 30, "Score: ");
  u.drawStr(10, 50, score);

  u.drawStr(10, 50, "Home btn: reset");
  digitalWrite(yayLed, HIGH);
  digitalWrite(awLed, LOW);
  
  u.sendBuffer();
}



// G4ME 1 - P0NG playPong to start it

void playPong() {
  if (gameState) {
    pongLogic();
  } else {
    aw();
    if (millis() > buttonDebounce) {
      buttonDebounce = millis() + buttonSensitivity;
      if (digitalRead(mainPin) == LOW) {
        gameState = true;
        game = 0;
        resetVars();
      }
    }
  }
}

void pongLogic() {
  ballX = ballX + speedX;
  ballY = ballY + speedY;
  //if the ball goes out of the screen
  if (ballX > 128 or ballX < 0) {
    gameState = false;
  }

  if (ballY > 64 or ballY < 0) {
    speedY = speedY * -1;
  }

  //x paddle bounce
  if (ballX >= p2X && ballY >= p2Y && ballY <= p2Y + 10) {
    score = score + 1;
    speedX = speedX * -1;
    speedY = rand() % 3;
    speedY = speedY * -1;
    digitalWrite(yayLed, HIGH);
    digitalWrite(awLed, LOW);
  }

  if (ballX <= p1X && ballY >= p1Y && ballY <= p1Y + 10) {
    score = score + 1;
    speedX = speedX * -1;
    speedY = rand() % 3;
    speedY = speedY * -1;
    digitalWrite(yayLed, LOW);
    digitalWrite(awLed, HIGH);
  }

  if (millis() > buttonDebounce) {
    buttonDebounce = millis() + buttonSensitivity;

    //paddle movement
    if (digitalRead(downPin) == LOW) {
      p1Y = p1Y + 5;
    }
    if (digitalRead(leftPin) == LOW) {
      p1Y = p1Y - 5;
    }

    if (digitalRead(rightPin) == LOW) {
      p2Y = p2Y + 5;
    }
    if (digitalRead(upPin) == LOW) {
      p2Y = p2Y - 5;
    }

    //paddle out of bounds reset
    if (p1Y > 64) {
      p1Y = 0;
    }
    if (p2Y > 63) {
      p2Y = 0;
    }
    if (p1Y < 0) {
      p1Y = 62;
    }
    if (p2Y < 0) {
      p2Y = 62;
    }
  }
  drawPong();
}
//u8g2_font_unifont_t_78_79_9996 
void resetVars() {
  ballX = 64;
  ballY = 31;
  p1X = 10;
  p1Y = 27;

  p2X = 118;
  p2Y = 27;
  speedX = 3;
  speedY = 1;

  score = 0;
}

void drawPong() {
  u.clearBuffer();
  u.setFont(u8g2_font_6x10_tf);
  u.drawLine(p1X, p1Y, p1X, p1Y + 10);
  u.drawLine(p2X, p2Y, p2X, p2Y + 10);
  u.drawCircle(ballX, ballY, 1, U8G2_DRAW_ALL);
  u.sendBuffer();
}
