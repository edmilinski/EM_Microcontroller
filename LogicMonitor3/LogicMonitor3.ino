#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
//I2C pins declaration
LiquidCrystal_I2C lcd(0x27, 2, 1, 0, 4, 5, 6, 7, 3, POSITIVE); 


// print these strings on multi line LCD, channel number at end #1 to #4
char arrLines[][17] = {"              #1", "              #2" , "              #3" , "              #4"};

// if inputs dont change  we will not  process it
byte lastInp = 0;
char lastCharsPrinted[4] = {' ',' ',' ',' '};
int inputChangeCounts[4] = {0,0,0,0};  // used to print * if more than one level change within a period

unsigned long lastPrintTime = 0;  // we will print new values periodically, but only if some input change 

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
  lcd.begin(16, 4);

  // Print a message to the LCD.
  for(int i=0; i<4; i++) {
    lcd.setCursor(0, i);
    lcd.print(arrLines[i]);
  }
}

void loop() {
  if(millis() - lastPrintTime > 300){
      printValues();
  } 
  
  checkInputs();

//  delay(1);
}

void printValues() {
  bool printRequired = false;
  char nextCharsPrinted[4] = {' ',' ',' ',' '};

  for(int line=0; line<4; line++){
    char c = ((lastInp & (1 << line)) != 0) ? 'H' : 'L';
    if(inputChangeCounts[line] > 1) {
      c = '*';
    }
    nextCharsPrinted[line] = c;
    inputChangeCounts[line] = 0;
    if(nextCharsPrinted[line] != lastCharsPrinted[line]) 
      printRequired = true;
  }
  
  if(!printRequired) return;

  for(int line=0; line<4; line++){
    // shift left previous text
		for(int i=0; i<12; i++) 
			arrLines[line][i] = arrLines[line][i+1];

    // print latest values
    arrLines[line][12] = nextCharsPrinted[line];
    lastCharsPrinted[line] = nextCharsPrinted[line];
    lcd.setCursor(0, line);
    lcd.print(arrLines[line]); 
  }

  lastPrintTime = millis();
}

void checkInputs() {
  // read 4 digital input lines as 1 variable
  byte inp = PINC & 0xF;
	
  if(lastInp != inp) {
    
		for(int input=0; input<4; input++) {
      byte inputVal = 1 << input;
      if((lastInp & inputVal) != (inp & inputVal)){
        // count changes of 4 inputs, if more than 1 level change during some time, we will show *
        inputChangeCounts[input]++;
        /*
        Serial.print(input); 
        Serial.print("\t"); 
        Serial.println(inputChangeCounts[input]);
        */
      }
    } 
		lastInp = inp;
  }
}
