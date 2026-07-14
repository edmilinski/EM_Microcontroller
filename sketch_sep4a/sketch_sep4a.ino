
#include "LiquidCrystal.h"
#include <LibPrintf.h>

// Init the LCD, connect to arduino pins ...
const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

int counter = 0;
bool running = false;

void setup()
{
  Serial.begin(115200);

  
  // Setup LCD to 16x2 characters
  lcd.begin(16, 2);
  lcd.setCursor(1, 0);
  lcd.print("setup");
  pinMode(B0, INPUT_PULLUP); 
  pinMode(LED_BUILTIN, OUTPUT);

}

void loop()
{

  delay (1000);
  byte inp = PINB & 0x1;

  if(running) counter++;

  if(inp == 0) {
    running = !running;
    lcd.setCursor(1, 0);
    lcd.print(running ? "running" : "not running");
    if(running) counter = 1;
  }
  digitalWrite(LED_BUILTIN, running);
  lcd.setCursor(1, 1);
  lcd.print(counter);
  printf("couter value is %d \n", counter);
}
