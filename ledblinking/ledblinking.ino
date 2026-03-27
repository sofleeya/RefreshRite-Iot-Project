const int trigPin = D8; // Trig pin of the ultrasonic sensor
const int echoPin = D7; // Echo pin of the ultrasonic sensor
const int redLedPin = D0;  // Red LED pin
const int greenLedPin = D1;  // Green LED pin

long duration;
float distance;
float threshold = 10.0; // Threshold distance in cm

void setup() {
  Serial.begin(9600); // Initialize serial communication
  pinMode(trigPin, OUTPUT); // Initialize the trigPin as an output
  pinMode(echoPin, INPUT);  // Initialize the echoPin as an input
  pinMode(redLedPin, OUTPUT);  // Initialize the redLedPin as an output
  pinMode(greenLedPin, OUTPUT);  // Initialize the greenLedPin as an output

  digitalWrite(redLedPin, LOW); // Initially turn off the red LED
  digitalWrite(greenLedPin, LOW); // Initially turn off the green LED
}

void loop() {
  // Clear the trigPin
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  // Set the trigPin on HIGH state for 10 microseconds
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Read the echoPin and calculate the distance
  duration = pulseIn(echoPin, HIGH);
  distance = (duration * 0.034) / 2; // Calculate the distance in cm

  // Print the distance to the Serial Monitor
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Check if the distance is below the threshold
  if (distance < threshold) {
    // Blink the red LED
    digitalWrite(redLedPin, HIGH);
    delay(500);  // Wait for half a second
    digitalWrite(redLedPin, LOW);
    delay(500);  // Wait for half a second
    digitalWrite(greenLedPin, LOW); // Ensure green LED is off
  } else {
    // Turn on the green LED for 5 seconds
    digitalWrite(greenLedPin, HIGH);
    delay(5000); // Keep the green LED on for 5 seconds
    digitalWrite(greenLedPin, LOW); // Turn off the green LED
    digitalWrite(redLedPin, LOW); // Ensure red LED is off
  }
}