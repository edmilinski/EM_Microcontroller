#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
//I2C pins declaration
LiquidCrystal_I2C lcd(0x27, 2, 1, 0, 4, 5, 6, 7, 3, POSITIVE); 

// print these strings on multi line LCD, channel number at end #1 to #4
char arrLines[][54] = {"         .         .         .         .         .   ", "         .         .         .         .         .   ", "         .         .         .         .         .   ", "         .         .         .         .         .   "};
char lastAppendedChars[5] = "1234";

// if inputs dont change  we will not  process it
volatile byte lastInp = 0;
volatile int inputChangeCounts[4] = {0,0,0,0};  // used to print * if more than one level change within a period
bool isRunning = true;
int displayHistoryPosition = 0;
bool ledVal = false;

void setup() {
  // Serial.begin(57600);

  // port B are switches and push buttons
  pinMode(8, INPUT_PULLUP);  // run-pause
  pinMode(9, INPUT_PULLUP);  // fast-slow
  pinMode(10, INPUT_PULLUP); // push button display previous
  pinMode(11, INPUT_PULLUP); // push button display next
  pinMode(LED_BUILTIN, OUTPUT); 

  
  pinMode(A0, INPUT); 
  pinMode(A1, INPUT); 
  pinMode(A2, INPUT); 
  pinMode(A3, INPUT); 

  // enable port B and C change interrupt, 
  // port C 4 bits as digital logic input
  PCICR = B00000010;  // port C
  PCMSK1 = B11111111; // port C enabled bits for logic inputs

  // initialize
  lastInp = PINC & 0xF;

  // set up the LCD's number of columns and rows:
  lcd.begin(16, 4);

  lcd.setCursor(13, 0);
  lcd.print(" #1");

  lcd.setCursor(13, 1);
  lcd.print(" #2");

  lcd.setCursor(13, 2);
  lcd.print(" #3");

  lcd.setCursor(13, 3);
  lcd.print(" #4");
}

// port C change interrupt handler A0 - A5, counts level changes on 4 digital inputs, 
ISR(PCINT1_vect) {  
//  Serial.print("ISR"); 
  if(! isRunning) return;

  // read 4 digital input lines as 1 variable
  byte inp = PINC & 0xF;
	
  if(lastInp != inp) {
    
		for(int input=0; input<4; input++) {
      byte inputVal = 1 << input;
      if((lastInp & inputVal) != (inp & inputVal)){
        // count changes of 4 inputs, if more than 1 level change during some time, we will show *
        inputChangeCounts[input]++;
      }
    } 
		lastInp = inp;
  }
}

void loop() {
  bool runSwitch = PINB & 0x1;
  bool speedSwitch = PINB & 0x2;
  bool displayPrevSwitch = ! (PINB  & 0x4);
  bool displayNextSwitch = ! (PINB & 0x8);

  // if just paused
  if(isRunning && !runSwitch) {
    isRunning = false;
    appendNextChars("    "); // append divider between runs
  }

  // if just un-paused
  if(!isRunning && runSwitch) {
    isRunning = true;
    displayHistoryPosition = 0;
  }

  if(isRunning) {
    int refreshPeriod = speedSwitch ? 300 : 1000; // ms between refresh
    delay(refreshPeriod);  // every x miliseconds if there was an input change we will save and display it
    
    ledVal = !ledVal;
    digitalWrite(LED_BUILTIN, ledVal); // blinks while recording logic levels

    char nextChars[5] = "    ";
    getNextChars(nextChars);

    // if state of any input changed, append it history
    if (strcmp(nextChars, lastAppendedChars) != 0) {
      appendNextChars(nextChars);
      displayValues();
    }
  } else { // paused, check forward back switches
    if(displayPrevSwitch && displayHistoryPosition < 40 ) 
      displayHistoryPosition += 10;    
    if(displayNextSwitch && displayHistoryPosition >= 10)
      displayHistoryPosition -= 10;
    
    displayValues();
    delay(300);
  }

}

void appendNextChars(char* nextChars) {
  for(int line=0; line<4; line++){
    int lineLength = strlen(arrLines[line]);

    // shift history left 1 char
		for(int i=0; i<lineLength; i++) 
			arrLines[line][i] = arrLines[line][i+1];

    // set last char, the current input value
    arrLines[line][lineLength-1] = nextChars[line];
  }
  memcpy( lastAppendedChars, nextChars, 4 );
}

// can display past values in pages of 13 chars, arrLines has x pages of values
void displayValues() {
  for(int line=0; line<4; line++){
    int lineLength = strlen(arrLines[line]);

    int charPos = lineLength - 13 - displayHistoryPosition;
    if (charPos <0) 
      charPos = 0;

    char* src = arrLines[line] + charPos;
    char* buff = ".............";
    memcpy( buff, src, 13 );

    // print latest values
    lcd.setCursor(0, line);
    lcd.print(buff); 
  }
}

// 4 chars for 4 inputs
void getNextChars(char* nextChars) {
  byte inp = PINC & 0xF;  // read 4 digital inputs

  for(int line=0; line<4; line++){    
    char c = ((inp & (1 << line)) != 0) ? '^' : '_';
    if(inputChangeCounts[line] > 1) {
      //c = 48 + inputChangeCounts[line];
      c = 165;
    }
    nextChars[line] = c;
    inputChangeCounts[line] = 0;
  }
  
   return nextChars;
}
