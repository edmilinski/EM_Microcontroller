/*
  LiquidCrystal Library - Hello World

 Demonstrates the use a 16x2 LCD display.  The LiquidCrystal
 library works with all LCD displays that are compatible with the
 Hitachi HD44780 driver. There are many of them out there, and you
 can usually tell them by the 16-pin interface.

 This sketch prints "Hello World!" to the LCD
 and shows the time.

  The circuit:
 * LCD RS pin to digital pin 12
 * LCD Enable pin to digital pin 11
 * LCD D4 pin to digital pin 5
 * LCD D5 pin to digital pin 4
 * LCD D6 pin to digital pin 3
 * LCD D7 pin to digital pin 2
 * LCD R/W pin to ground
 * LCD VSS pin to ground
 * LCD VCC pin to 5V
 * 10K resistor:
 * ends to +5V and ground
 * wiper to LCD VO pin (pin 3)

 Library originally added 18 Apr 2008
 by David A. Mellis
 library modified 5 Jul 2009
 by Limor Fried (http://www.ladyada.net)
 example added 9 Jul 2009
 by Tom Igoe
 modified 22 Nov 2010
 by Tom Igoe
 modified 7 Nov 2016
 by Arturo Guadalupi

 This example code is in the public domain.

 https://docs.arduino.cc/learn/electronics/lcd-displays

*/

// include the library code:
#include <LiquidCrystal.h>

// initialize the library by associating any needed LCD interface pin
// with the arduino pin number it is connected to
const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

char arrLines[2][16] = {"            H #1", "            H #2"};

byte lastInp = 0;
int inputChangeCounts[4] = {0,0,0,0};
bool lastValueOscillated = false;

unsigned long lastPrintTime = 0;


void setup() {
  Serial.begin(57600);
  pinMode(A0, INPUT_PULLUP); 
  pinMode(A1, INPUT_PULLUP); 
  pinMode(A2, INPUT_PULLUP); 
  pinMode(A3, INPUT_PULLUP); 
  pinMode(A4, INPUT_PULLUP); 
  pinMode(A5, INPUT_PULLUP); 
  pinMode(A6, INPUT_PULLUP); 
  pinMode(A7, INPUT_PULLUP); 

  // set up the LCD's number of columns and rows:
  lcd.begin(16, 2);
  // Print a message to the LCD.
  for(int i=0; i<2; i++) {
    lcd.setCursor(0, i);
    lcd.print(arrLines[i]);
  }
}

void loop() {
  unsigned long curTime = millis();

  if(curTime - lastPrintTime > 1000){
    if((inputChangeCounts[0] !=0) || (inputChangeCounts[1] !=0))
      printValues();
    else if(lastValueOscillated) {
      printValues();
      lastValueOscillated = false;
   }
  } 
  
  checkInputs();
  delay(10);
}

void printValues() {
  for(int line=0; line<2; line++){
		for(int i=0; i<12; i++) 
			arrLines[line][i] = arrLines[line][i+1];
    char c = ((lastInp & (1 << line)) != 0) ? 'H' : 'L';
    if(inputChangeCounts[line] > 1) {
      lastValueOscillated = true;
      c = '*';
    }
      

    arrLines[line][12] = c;
    lcd.setCursor(0, line);
    lcd.print(arrLines[line]); 
    inputChangeCounts[line] = 0;
  }

  lastPrintTime = millis();
}

void checkInputs() {
  byte inp = PINC & 0xF;
	
  if(lastInp != inp) {
    // count changes of 4 inputs, if more than 1 level change during some time, we will show *
		for(int pos=0; pos<4; pos++) {
      byte posValue = 1 << pos;
      if((lastInp & posValue) != (inp & posValue)){
        inputChangeCounts[pos]++;
        Serial.print(pos); 
        Serial.print("\t"); 
        Serial.println(inputChangeCounts[pos]);
      }

    } 

		lastInp = inp;
  }
}
