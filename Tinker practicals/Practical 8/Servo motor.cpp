#include <Servo.h>

Servo myServo;

const int servoPin = 9;
 const int buttonPin = 7;

int buttonState = HIGH;
int lastButtonState = HIGH;

int servoPosition = 0;

void setup() {
  myServo.attach(servoPin);

  pinMode(buttonPin, INPUT_PULLUP);

  myServo.write(servoPosition);
}

void loop() {
  buttonState = digitalRead(buttonPin);

  // Detect button press
  if (buttonState == LOW && lastButtonState == HIGH) {

    if (servoPosition == 0) {
      servoPosition = 90;
    } 
    else {
      servoPosition = 0;
    }

    myServo.write(servoPosition);

    delay(200); // Button debounce
  }

  lastButtonState = buttonState;
}