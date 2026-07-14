/* www.learningbuz.com */
/*Impport following Libraries*/
#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
//I2C pins declaration
LiquidCrystal_I2C lcd(0x27, 2, 1, 0, 4, 5, 6, 7, 3, POSITIVE); 

void setup() 
{

lcd.begin(16,4);//Defining 16 columns and 2 rows of lcd display
//lcd.backlight();//To Power ON the back light
//lcd.backlight();// To Power OFF the back light
//Write your code
lcd.setCursor(0,0); //Defining positon to write from first row,first column .
lcd.print("0123456789012345"); //You can write 16 Characters per line .

lcd.setCursor(0,1); //Defining positon to write from first row,first column .
lcd.print("0123456789012345"); //You can write 16 Characters per line .


lcd.setCursor(0,2); //Defining positon to write from first row,first column .
lcd.print("0123456789012345"); //You can write 16 Characters per line .


lcd.setCursor(0,3); //Defining positon to write from first row,first column .
lcd.print("0123456789012345"); //You can write 16 Characters per line .

}

void loop() 
{
  delay(2000);
  lcd.scrollDisplayLeft();
}

