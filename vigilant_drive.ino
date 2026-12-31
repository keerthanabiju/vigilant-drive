#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pin Definitions
const int trigPin = 5;
const int echoPin = 6;
const int sensorPin = A0;
const int greenLED = 2;
const int redLED = 3;
const int buzzer = 4;

int threshold = 600;

void setup() {
  // Initialize Pins
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(buzzer, OUTPUT);

  Serial.begin(9600);
  lcd.init();       // Note: added in case it was just above line 27
  lcd.backlight();  // Note: added to ensure LCD backlight turns on
  lcd.setCursor(0, 0);
  lcd.print(" SYSTEM ONLINE ");
  delay(2000);
  lcd.clear();
}

void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 25000);
  int distance = (duration / 2) / 29.1;

  int eyeVal = analogRead(sensorPin);

  Serial.print("Dist: ");
  Serial.print(distance);
  Serial.print(" cm | EyeVal: ");
  Serial.println(eyeVal);

  if (eyeVal < threshold) {
    digitalWrite(greenLED, LOW);
    digitalWrite(redLED, HIGH);
    tone(buzzer, 500);
    lcd.setCursor(0, 0);
    lcd.print("!! DROWSY !!    ");
    lcd.setCursor(0, 1);
    lcd.print("WAKE UP DRIVER! ");
  }
  else if (distance > 0 && distance < 30) {
    digitalWrite(greenLED, LOW);
    digitalWrite(redLED, HIGH);

    if (distance < 7) {
      tone(buzzer, 2000);
      lcd.setCursor(0, 0);
      lcd.print("!! OBSTACLE!!   ");
      lcd.setCursor(0, 1);
      lcd.print("   STOPPPP!!!   ");
    } else {
      tone(buzzer, 1000);
      lcd.setCursor(0, 0);
      lcd.print("!! OBSTACLE !!  ");
      lcd.setCursor(0, 1);
      lcd.print("Dist: "); lcd.print(distance); lcd.print(" cm     ");
    }
    delay(100);
    noTone(buzzer);
  }
  else {
    digitalWrite(redLED, LOW);
    digitalWrite(greenLED, HIGH);
    noTone(buzzer);
    lcd.setCursor(0, 0);
    lcd.print(" SYSTEM ACTIVE  ");
    lcd.setCursor(0, 1);
    lcd.print("D:"); lcd.print(distance);
    lcd.print("cm STATUS:OK  ");
  }

  delay(100);
}

