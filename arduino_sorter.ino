const int servoPin = 9;
const int greenLed = 13;
const int redLed = 12;
int targetAngle = 0; // Stores the angle(in degrees) we want the servo to hold

void setup() {

  // Starts USB/Serial communication at 9600 bits per seconds so the arduino speaks with the laptop
  Serial.begin(9600);
  pinMode(servoPin, OUTPUT);
  pinMode(greenLed, OUTPUT);
  pinMode(redLed, OUTPUT);
  Serial.println("System Ready! Type 1 or 0 below:");
}

// Converts human angles ( 0-180 degrees) into microseconds
void moveServo(int angle) {

  // Sends one single electrical pulse of that exact length to the servo motor
  int pulseWidth = map(angle, 0, 180, 544, 2400);
  digitalWrite(servoPin, HIGH);
  delayMicroseconds(pulseWidth);
  digitalWrite(servoPin, LOW);
  delay(20); // New pulse expected roughly every  20 milliseconds ( 50 times per second)
}

void loop() {

  // Checks if at least one byte of data (character) has arrived from the keyboard or script
  if (Serial.available() > 0) {
    char signal = Serial.read(); // Reads incoming character (1 or 0) and stores it in 'signal'

    // --- Case A: Received 1 --- (other object)
    if (signal == '1') {
      targetAngle = 90;               //Update Target angle to 90 degrees (open gate)
      digitalWrite(greenLed, HIGH);  // Turn green LED on (5v)
      digitalWrite(redLed, LOW);    // Turn red LED off (0v)
      Serial.println("Action: Gate OPEN (90 deg)");
    }

    //--- Case B: Received 0 --- (Banana or yellow object)
    else if (signal == '0') {
      targetAngle = 0;               // Update the target angle to 0
      digitalWrite(greenLed, LOW);  // Turn off Green LED (0v)
      digitalWrite(redLed, HIGH);  // Turn on red LED (5v)
      Serial.println("Action: Gate CLOSED (0 deg)");
    }
  }

  // Every single cycle of the loop, send the pulse needed to keep the servo at 'targetAngle'
  moveServo(targetAngle);
}
