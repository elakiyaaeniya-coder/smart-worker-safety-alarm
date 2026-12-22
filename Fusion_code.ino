#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD configuration
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pin definitions
const int irSensorPin = 2;
const int buzzerPin = 3;

// Sensor configuration
const int OBJECT_DETECTED = LOW;

// Variables
bool objectDetected = false;
bool blinkState = true;

int lastSensorReading = HIGH;
int stableSensorState = HIGH;

unsigned long lastSensorChange = 0;
unsigned long lastBlinkTime = 0;

const unsigned long debounceDelay = 30;
const unsigned long blinkInterval = 300;

void setup() {
  Serial.begin(9600);

  pinMode(irSensorPin, INPUT);
  pinMode(buzzerPin, OUTPUT);

  digitalWrite(buzzerPin, LOW);

  lcd.init();
  lcd.setBacklight(HIGH);

  startupSequence();

  // Read initial sensor state
  stableSensorState = digitalRead(irSensorPin);
  lastSensorReading = stableSensorState;

  if (stableSensorState == OBJECT_DETECTED) {
    objectDetected = true;
    showWarningScreen();
  } else {
    objectDetected = false;
    showNormalScreen();
  }

  lastBlinkTime = millis();
}

void loop() {

  checkSensor();

  if (objectDetected) {
    handleAlertEffects();
  }

  delay(5);
}

// Check IR sensor with stability filtering
void checkSensor() {

  int reading = digitalRead(irSensorPin);

  if (reading != lastSensorReading) {
    lastSensorChange = millis();
    lastSensorReading = reading;
  }

  if (millis() - lastSensorChange >= debounceDelay) {

    if (stableSensorState != reading) {

      stableSensorState = reading;

      if (stableSensorState == OBJECT_DETECTED) {

        objectDetected = true;
        blinkState = true;
        lastBlinkTime = millis();

        lcd.clear();
        showWarningScreen();

        Serial.println("ALERT: Object detected!");

      } else {

        objectDetected = false;

        noTone(buzzerPin);
        digitalWrite(buzzerPin, LOW);

        lcd.setBacklight(HIGH);

        showNormalScreen();

        Serial.println("Normal: Object removed");
      }
    }
  }
}

// Handle LCD blinking and buzzer
void handleAlertEffects() {

  unsigned long currentTime = millis();

  if (currentTime - lastBlinkTime >= blinkInterval) {

    lastBlinkTime = currentTime;

    blinkState = !blinkState;

    if (blinkState) {

      lcd.setBacklight(HIGH);

      tone(buzzerPin, 1000);

    } else {

      lcd.setBacklight(LOW);

      noTone(buzzerPin);
    }
  }
}

// Startup sequence
void startupSequence() {

  lcd.clear();

  lcd.setCursor(2, 0);
  lcd.print("ALARM SYSTEM");

  lcd.setCursor(0, 1);
  lcd.print("System Starting");

  tone(buzzerPin, 1500);
  delay(200);

  noTone(buzzerPin);
  delay(300);

  tone(buzzerPin, 2000);
  delay(200);

  noTone(buzzerPin);

  delay(500);
}

// Warning screen
void showWarningScreen() {

  lcd.clear();

  lcd.setBacklight(HIGH);

  lcd.setCursor(0, 0);
  lcd.print("   ALARM!       ");

  lcd.setCursor(0, 1);
  lcd.print(" OBJECT DETECTED");
}

// Normal screen
void showNormalScreen() {

  lcd.clear();

  lcd.setBacklight(HIGH);

  lcd.setCursor(0, 0);
  lcd.print("   STATUS: OK   ");

  lcd.setCursor(0, 1);
  lcd.print("  AREA CLEAR    ");
}