#define BUZZER_PIN 3
 
int FrequencyArr[5] = {150, 350, 550, 750, 950};
int Idx = 0;
 
void setup() {
  pinMode(2, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  tone(BUZZER_PIN, 2000, 500);
}
 
void loop() {
  if(digitalRead(2) == LOW) {
    tone(BUZZER_PIN, 2000, 500);
    delay(500);
  }
}

void  beep(int freq) {
    tone(BUZZER_PIN, freq);
    delay(200);
    noTone(BUZZER_PIN);
}

void altern(int f1, int f2) {
    tone(BUZZER_PIN, f1);
    delay(50);
    tone(BUZZER_PIN, f2);
    delay(50);
    tone(BUZZER_PIN, f1);
    delay(50);
    tone(BUZZER_PIN, f2);
    delay(50);
    noTone(BUZZER_PIN);    
}