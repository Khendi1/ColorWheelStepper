// Define the pins for the stepper driver
const int dirPin = 33;
const int stepPin = 25;
const int enPin = 26;

// Define button pins
const int fwdButtonPin = 32;
volatile bool fwdButtonPressed = false;
const int revButtonPin = 17;
volatile bool revButtonPressed = false;
const int dirButtonPin = 15;
volatile bool dirButtonPressed = false;
int dir = HIGH;

// The range and step for the delay variable.
const int minValue = 660;
const int maxValue = 3960;
const int stepSize = 330;
int len = (maxValue-minValue)/stepSize;

// initialize step delay to median value
int delayValue = len/2*stepSize;

// Debounce timer for the interrupt.
volatile unsigned long lastButtonPressTime = 0;
const unsigned long debounceDelay = 200; // milliseconds

// callback for speed increase button
void updateFwdDelayISR() {
  // Check for debouncing.
  if (millis() - lastButtonPressTime > debounceDelay) {
    // Set the flag to true to update the value in the main loop.
    fwdButtonPressed = true;
    lastButtonPressTime = millis();
  }
}

// callback for speed reverse button
void updateRevDelayISR() {
  // Check for debouncing.
  if (millis() - lastButtonPressTime > debounceDelay) {
    // Set the flag to true to update the value in the main loop.
    revButtonPressed = true;
    lastButtonPressTime = millis();
  }
}

// callback for dir button
void updateDirISR() {
  // Check for debouncing.
  if (millis() - lastButtonPressTime > debounceDelay) {
    // Set the flag to true to update the value in the main loop.
    dirButtonPressed = true;
    lastButtonPressTime = millis();
  }
}

// runs once
void setup() {
  // Set all driver control pins as outputs
  pinMode(dirPin, OUTPUT);
  pinMode(stepPin, OUTPUT);
  pinMode(enPin, OUTPUT);
  pinMode(fwdButtonPin, INPUT_PULLUP);
  pinMode(revButtonPin, INPUT_PULLUP);

  // Set enable pin LOW to enable driver
  digitalWrite(enPin, LOW);

  // Set the direction pin HIGH for clockwise rotation
  digitalWrite(dirPin, dir);

  Serial.begin(115200);
  Serial.println("Stepper motor with DRV8825 driver initialized for 1/32 microstepping.");

  attachInterrupt(digitalPinToInterrupt(fwdButtonPin), updateFwdDelayISR, FALLING);
  attachInterrupt(digitalPinToInterrupt(revButtonPin), updateRevDelayISR, FALLING);
}

// runs continuously
void loop() {

  // If the button flag is set, update the speed and print to serial.
  if (fwdButtonPressed) {

    // Increment the value and wrap around
    delayValue += stepSize;
    if (delayValue > maxValue) {
      delayValue = minValue;
    }
    // Serial.printf("%d\n", delayValue);

    // Reset the button flag.
    fwdButtonPressed = false;    

  } else if (revButtonPressed) {

    // Increment the value and wrap around
    delayValue -= stepSize;
    if (delayValue < minValue) {
      delayValue = maxValue;
    }
    // Serial.printf("%d\n", delayValue);

    // Reset the button flag.
    revButtonPressed = false;  
      
  } else if (dirButtonPressed) {
    dir != dir
    digitalWrite(dirPin, dir);
    dirButtonPressed = false;
  }

  // Generate a step pulse for the motor.
  digitalWrite(stepPin, HIGH);
  delayMicroseconds(delayValue); // Use delay as the delay.
  digitalWrite(stepPin, LOW);
  delayMicroseconds(delayValue);
}
