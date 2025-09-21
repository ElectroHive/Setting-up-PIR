#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD setup (address 0x27 or 0x3F depending on module)
// If it doesn't work, change the address
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pins
const int pirPin = 11;      // PIR sensor pin
const int buzzerPin = 2;    // Buzzer pin
const int ledDetect1 = 3;   // First LED for motion detected
const int ledDetect2 = 4;   // Second LED for motion detected
const int ledIdle1 = 5;     // First LED for no motion
const int ledIdle2 = 6;     // Second LED for no motion

int val = 0; // Value read from PIR

void setup() {
  pinMode(pirPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(ledDetect1, OUTPUT);
  pinMode(ledDetect2, OUTPUT);
  pinMode(ledIdle1, OUTPUT);
  pinMode(ledIdle2, OUTPUT);

  digitalWrite(buzzerPin, LOW);
  digitalWrite(ledDetect1, LOW);
  digitalWrite(ledDetect2, LOW);
  digitalWrite(ledIdle1, LOW);
  digitalWrite(ledIdle2, LOW);

  Serial.begin(9600);

  // Initialize LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("  PIR Sensor");
  lcd.setCursor(0, 1);
  lcd.print("   Ready...");
  delay(2000);
  lcd.clear();
}

void loop() {
  val = digitalRead(pirPin);

  if (val == HIGH) {
    // Motion detected
    Serial.println("Motion detected!");
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(" Motion Detected!");
    lcd.setCursor(0, 1);
    lcd.print("  ALERT!");

    // Blink motion LEDs and buzzer
    digitalWrite(ledDetect1, HIGH);
    digitalWrite(ledDetect2, HIGH);
    digitalWrite(buzzerPin, HIGH);
    delay(200);

    digitalWrite(ledDetect1, LOW);
    digitalWrite(ledDetect2, LOW);
    digitalWrite(buzzerPin, LOW);
    delay(200);

    // Turn off idle LEDs
    digitalWrite(ledIdle1, LOW);
    digitalWrite(ledIdle2, LOW);
  } 
  else {
    // No motion
    Serial.println("No motion...");
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(" No Motion...");
    lcd.setCursor(0, 1);
    lcd.print(" Safe :)");

    // Turn off motion LEDs and buzzer
    digitalWrite(ledDetect1, LOW);
    digitalWrite(ledDetect2, LOW);
    digitalWrite(buzzerPin, LOW);

    // Turn on idle LEDs
    digitalWrite(ledIdle1, HIGH);
    digitalWrite(ledIdle2, HIGH);

    delay(500);
  }
}
