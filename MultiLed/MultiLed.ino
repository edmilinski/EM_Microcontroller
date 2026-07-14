// *Interfacing RGB LED with Arduino 
// * Author: Osama Ahmed 
#include <LibPrintf.h>

//Defining  variable and the GPIO pin on Arduino
int redPin= 5;
int greenPin = 6;
int  bluePin = 7;

void setup() {
  Serial.begin(115200);

  //Defining the pins as OUTPUT
  pinMode(redPin,  OUTPUT);              
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
}



void  loop() {
  setColor(255, 0, 0); // Red Color
  delay(3000);
  setColor(0,  255, 0); // Green Color
  delay(3000);
  setColor(0, 0, 255); // Blue Color
  delay(3000);

    for(int r=0; r< 256; r+=10) {
      printf("\n\n r=%d", r);
      for (int g=0; g< 256; g+=10) {
        printf("\n g=%d", g);
      for (int b =0; b< 256; b+=10) {
        setColor(r, g, b); // Red Color
        //printf(" b=%d", b);
        //delay(1);
      }
    }
  }
  /*
  setColor(255, 0, 0); // Red Color
  delay(1000);
  setColor(0,  255, 0); // Green Color
  delay(1000);
  setColor(0, 0, 255); // Blue Color
  delay(1000);
  setColor(255, 255, 255); // White Color
  delay(1000);
  setColor(170, 0, 255); // Purple Color
  delay(1000);
  setColor(127, 127,  127); // Light Blue
  delay(1000);
  */
}

void setColor(int redValue, int greenValue,  int blueValue) {
  analogWrite(redPin, redValue);
  analogWrite(greenPin,  greenValue);
  analogWrite(bluePin, blueValue);
}
