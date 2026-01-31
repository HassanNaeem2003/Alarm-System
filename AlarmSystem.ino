/****************************************************
 * Project: Simple Embedded Alarm System
 * Description: IR sensor triggers alarm; push button resets.
 * Components:
 * - Arduino Uno
 * - IR Sensor
 * - Push Button
 * - 16x2 LCD
 ****************************************************/

#include <LiquidCrystal.h>

const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

const int irPin = 8;
const int buttonPin = 7;

int irState = 0;
int alarmState = 0; // 0 = OK, 1 = ALERT
int buttonState = 0;

void setup() {
  Serial.begin(9600);
  lcd.begin(16,2);

  pinMode(irPin, INPUT);
  pinMode(buttonPin, INPUT_PULLUP); // Use internal pull-up
  lcd.print("Alarm System");
  lcd.setCursor(0,1);
  lcd.print("Initializing...");
  delay(2000);
  lcd.clear();
}

void loop() {
  irState = digitalRead(irPin);
  buttonState = digitalRead(buttonPin);

  // Trigger alarm if IR sensor is activated
  if(irState == HIGH){
    alarmState = 1;
  }

  // Reset alarm if button pressed
  if(buttonState == LOW){
    alarmState = 0;
  }

  // Display on LCD
  lcd.setCursor(0,0);
  lcd.print("IR: ");
  lcd.print(irState);
  lcd.print(" Btn:");
  lcd.print(buttonState);
  lcd.print("   "); // Clear extra

  lcd.setCursor(0,1);
  if(alarmState == 1){
    lcd.print("ALERT! Detected!");
  } else {
    lcd.print("System OK       ");
  }

  // Serial output
  Serial.print("IR: "); Serial.print(irState);
  Serial.print("\tButton: "); Serial.print(buttonState);
  Serial.print("\tAlarm: "); Serial.println(alarmState);

  delay(200);
}
