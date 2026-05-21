// Pin Definitions
const int micPin = A0;            // Microphone Pin
const int ldrPin = A1;            // LDR Pin
const int pirPin = 3;             // PIR Sensor Pin
const int trigPin = 12;           // Ultrasonic Trigger Pin
const int echoPin = 11;           // Ultrasonic Echo Pin

// LED Pins
const int micLed1 = 6;            // Microphone LED 1
const int micLed2 = 7;            // Microphone LED 2
const int ldrLed = 8;             // LED for LDR (Dark Environment)
const int nearUltrasonicLed = 10; // Ultrasonic LED 1 (Near Object)
const int farUltrasonicLed = 13;  // Ultrasonic LED 2 (Far Object)
const int pirLed1 = 4;            // PIR LED 1 (Motion Detected)
const int pirLed2 = 5;            // PIR LED 2 (No Motion)

// Microphone Variables
int micValue;                     // Microphone value
int amplitude;                    // Calculated amplitude
const int micBaseline = 337;      // Baseline value for microphone
const int minThreshold = 10;      // Minimum threshold for sound detection
const int maxThreshold = 150;     // Maximum threshold (dynamic range)
const int blinkDuration = 10;     // Duration in milliseconds for each blink
unsigned long lastBlinkTime = 0;  // Store the last time the LEDs were toggled
bool blinkState = false;          // Track whether LEDs are currently blinking

// Other Sensor Variables
int ldrValue;                     // LDR value
int pirState = 0;                 // PIR sensor state
long duration, distance;          // Ultrasonic sensor distance
const int darkThreshold = 300;    // Threshold for LDR to detect dark (covered)

// Setup function
void setup() {
  // Set LED pins as OUTPUT
  pinMode(micLed1, OUTPUT);
  pinMode(micLed2, OUTPUT);
  pinMode(ldrLed, OUTPUT);
  pinMode(nearUltrasonicLed, OUTPUT);
  pinMode(farUltrasonicLed, OUTPUT);
  pinMode(pirLed1, OUTPUT);
  pinMode(pirLed2, OUTPUT);

  // Set PIR and Ultrasonic sensor pins
  pinMode(pirPin, INPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Start serial communication for debugging
  Serial.begin(9600);
}

// Loop function
void loop() {
  // MICROPHONE SENSOR LOGIC
  micValue = analogRead(micPin);                   // Read the microphone value
  amplitude = abs(micValue - micBaseline);         // Calculate amplitude
  Serial.print("Microphone Amplitude: ");
  Serial.println(amplitude);                       // Print amplitude for debugging
  unsigned long currentTime = millis();            // Get current time

  if (amplitude > minThreshold && amplitude < maxThreshold) {
    Serial.println("Sound detected - blinking mic LEDs.");
    blinkMicLEDs(currentTime);
  } else {
    if (blinkState) {
      toggleMicLEDs(false);  // Turn off LEDs when no sound detected
      blinkState = false;
    }
  }

  // LDR SENSOR LOGIC
  ldrValue = analogRead(ldrPin);                   // Read the LDR value
  Serial.print("LDR Value: ");
  Serial.println(ldrValue);
  
  if (ldrValue < darkThreshold) {
    Serial.println("Dark environment detected - turning on LDR LED.");
    digitalWrite(ldrLed, HIGH); // Turn on LED when dark (covered)
  } else {
    digitalWrite(ldrLed, LOW);  // Turn off LED in bright light
  }

  // PIR SENSOR LOGIC
  pirState = digitalRead(pirPin); // Read PIR sensor
  Serial.print("PIR State: ");
  Serial.println(pirState);

  if (pirState == HIGH) {
    Serial.println("Motion detected - PIR LED on.");
    digitalWrite(pirLed1, HIGH);  // Motion detected LED on
    digitalWrite(pirLed2, LOW);   // No motion LED off
  } else {
    digitalWrite(pirLed1, LOW);   // Motion detected LED off
    digitalWrite(pirLed2, HIGH);  // No motion LED on
  }

  // ULTRASONIC SENSOR LOGIC
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;  // Calculate distance in cm

  Serial.print("Ultrasonic Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance < 10) {  // Object is close
    Serial.println("Object detected close - turning on Near Ultrasonic LED.");
    digitalWrite(nearUltrasonicLed, HIGH); // Near LED on
    digitalWrite(farUltrasonicLed, LOW);   // Far LED off
  } else {  // Object is far
    digitalWrite(nearUltrasonicLed, LOW);  // Near LED off
    digitalWrite(farUltrasonicLed, HIGH);  // Far LED on
  }

  delay(100); // Short delay for stability
}

// Microphone LED Blinking Function
void blinkMicLEDs(unsigned long currentTime) {
  if (!blinkState) {
    toggleMicLEDs(true);   // Turn on LEDs at start of blink
    blinkState = true;
    lastBlinkTime = currentTime;
  } else if (currentTime - lastBlinkTime >= blinkDuration) {
    toggleMicLEDs(false);  // Turn off LEDs after blink duration
    blinkState = false;
  }
}

// Toggle Microphone LEDs
void toggleMicLEDs(bool state) {
  digitalWrite(micLed1, state ? HIGH : LOW);
  digitalWrite(micLed2, state ? HIGH : LOW);
}