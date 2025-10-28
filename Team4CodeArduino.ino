#include "Arduino.h"
#include <Servo.h>

Servo myServo;

// BRONNEN //
//Arduino. (z.d.). Analog Write – PWM. Arduino Documentation. Geraadpleegd op 21 oktober 2025
//OpenAI. (2025, 27 oktober). Chat met ChatGPT over Arduino-code en trilmotor aansturing. ChatGPT.
//OpenAI. (2025, 27 oktober). Chat met ChatGPT over Arduino servo- en trilmotorcode. ChatGPT.
//https://www.youtube.com/watch?v=jYOYgU2vlSE
//https://www.youtube.com/shorts/NdCjga8Bme8


// PIN DEFINITIES //
#define LED_MODE 1
const int ledPin = 3;            // LED pin (vragen waarom dit zo werkt)
const int buttonPin = 4;         // knop voor LED + trilmotor
const int motorPin = 2;          
const int servoButton = 7;       
const int servoPin = 6;          

// INSTELLINGEN //
const boolean breathMode = true;

// LED variabelen voor de knoppen //
int ledState = LOW;
int ledFadeValue = 0;
int ledFadeStep = 5;
int ledFadeInterval = 20;
int buttonState = HIGH;
int lastButtonState = HIGH;
unsigned long lastDebounceTime = 0;
unsigned long debounceDelay = 20;
unsigned long lastLedFadeTime = 0;

// MOTOR variabelen //
bool motorActive = false;


//  SERVO variabelen //
float angle = 0;
float step = 2.0;
bool servoActive = true;      
int lastServoButtonState = HIGH;
unsigned long lastServoDebounceTime = 0;
const unsigned long servoDebounceDelay = 50; 

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(servoButton, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  pinMode(motorPin, OUTPUT);
  digitalWrite(ledPin, ledState);
  analogWrite(motorPin, 0);

  myServo.attach(servoPin);
  myServo.write(angle);
}

void loop() {
  // KNOP LED + TRILMOTOR //
  int reading = digitalRead(buttonPin);
  if (reading != lastButtonState) lastDebounceTime = millis();
  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading != buttonState) {
      buttonState = reading;

#if LED_MODE == 1
      if (buttonState == LOW) {
        ledState = !ledState;
        ledFadeValue = 0;
        ledFadeStep = 5;
        lastLedFadeTime = millis();
        motorActive = !motorActive;
      }
#else
      if (buttonState == LOW) {
        ledState = HIGH;
        ledFadeValue = 0;
        ledFadeStep = 5;
        lastLedFadeTime = millis();
        motorActive = true;
      } else {
        ledState = LOW;
        motorActive = false;
      }
#endif
    }
  }
  lastButtonState = reading;

  // LED output knop adem //
  if (breathMode && ledState == HIGH) {
    if (millis() - lastLedFadeTime > ledFadeInterval) {
      lastLedFadeTime = millis();
      analogWrite(ledPin, ledFadeValue);
      ledFadeValue += ledFadeStep;
      if (ledFadeValue >= 255) { ledFadeValue = 255; ledFadeStep = -ledFadeStep; }
      else if (ledFadeValue <= 0) { ledFadeValue = 0; ledFadeStep = -ledFadeStep; }
    }
  } else {
    digitalWrite(ledPin, ledState);
  }

  // Motor ademhalinginterval //
  if (motorActive) {
    unsigned long t = millis() % 10000; // 10s cyclus
    int motorValue;
    if (t < 2000) motorValue = map(t, 0, 2000, 0, 215);      // fade in 2s
    else motorValue = map(t, 2000, 10000, 215, 0);           // fade out 8s
    analogWrite(motorPin, motorValue);
  } else {
    analogWrite(motorPin, 0);
  }

  // SERVO knop //
  int servoReading = digitalRead(servoButton);
  if (servoReading != lastServoButtonState) {
    lastServoDebounceTime = millis();
  }
  if ((millis() - lastServoDebounceTime) > servoDebounceDelay) {
    if (servoReading == LOW && lastServoButtonState == HIGH) {
      servoActive = !servoActive;
    }
  }
  lastServoButtonState = servoReading;

  // SERVO beweging (alleen als actief) //
  if (servoActive) {
    angle += step;
    if (angle >= 180) { angle = 180; step = -step; }
    else if (angle <= 0) { angle = 0; step = -step; }
    myServo.write(angle);
    delay(20); 

  } 
}

