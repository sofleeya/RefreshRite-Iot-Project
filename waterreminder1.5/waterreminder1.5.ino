#define BLYNK_PRINT Serial
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SimpleTimer.h>

// Blynk Auth Token
char auth[] = "yDD6sGNc6kuTVnnwm7vDHu-cLwNeNh1P";

// Your WiFi credentials
char ssid[] = "Rent/sale 0196368665@unifi";
char pass[] = "myh@rmoni132";

// Ultrasonic sensor pins
const int trigPin = D5;
const int echoPin = D6;

// LED and Buzzer pins
const int yellowLedPin = D7;
const int buzzerPin = D8;

// LCD I2C address
LiquidCrystal_I2C lcd(0x27, 16, 2); // 0x27 is the I2C address, 16x2 is the size of the LCD

// Variables for water level measurement
long duration;
int distance;
int initialWaterLevel = 0;
int currentWaterLevel;
int lastWaterLevel;
int waterConsumed = 0;
unsigned long lastWaterLevelChangeTime = 0;
unsigned long currentTime;

// Timer for periodic tasks
SimpleTimer timer;

void setup() {
  // Initialize serial communication
  Serial.begin(115200);

  // Initialize Blynk
  Blynk.begin(auth, ssid, pass);

  // Initialize ultrasonic sensor pins
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Initialize LED and buzzer pins
  pinMode(yellowLedPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  // Initialize LCD
  lcd.begin();
  lcd.backlight();

  // Set up a timer to check water level every 30 seconds
  timer.setInterval(30000L, checkWaterLevel);

  // Set up a timer to reset water consumption at midnight
  timer.setInterval(24 * 60 * 60 * 1000L, resetDailyWaterConsumption);
}

void loop() {
  // Run Blynk
  Blynk.run();

  // Run timer
  timer.run();
}

void checkWaterLevel() {
  // Measure the distance to the water level
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;

  // Calculate current water level
  currentWaterLevel = 100 - distance; // Example calculation

  // Update water consumption
  if (initialWaterLevel > 0) {
    waterConsumed = initialWaterLevel - currentWaterLevel;
    Blynk.virtualWrite(V1, waterConsumed); // Send data to Blynk
  }

  // Display current water level on LCD
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Water Level:");
  lcd.setCursor(0, 1);
  lcd.print(currentWaterLevel);

  // Check if water level has changed
  if (currentWaterLevel != lastWaterLevel) {
    lastWaterLevel = currentWaterLevel;
    lastWaterLevelChangeTime = millis(); // Reset the timer when water level changes
  }

  // Check if water level remains unchanged for 1.5 hours
  currentTime = millis();
  if ((currentTime - lastWaterLevelChangeTime) >= 1.5 * 60 * 60 * 1000L) {
    // Remind user to drink water
    remindUserToDrinkWater();
  }
}

void remindUserToDrinkWater() {
  // Blink yellow LED and vibrate buzzer 3 times every 5 minutes
  for (int i = 0; i < 3; i++) {
    digitalWrite(yellowLedPin, HIGH);
    delay(500);
    digitalWrite(yellowLedPin, LOW);
    delay(500);
  }

  for (int i = 0; i < 3; i++) {
    digitalWrite(buzzerPin, HIGH);
    delay(1000);
    digitalWrite(buzzerPin, LOW);
    delay(1000);
  }

  // Send notification to Blynk app
  Blynk.notify("Time to drink water!");

  // Display message on LCD
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Drink Water!");

  // Schedule the reminder to repeat every 5 minutes until the water level changes
  timer.setTimeout(5 * 60 * 1000L, remindUserToDrinkWater);
}

void resetDailyWaterConsumption() {
  // Store initial water level at the start of the day
  initialWaterLevel = currentWaterLevel;

  // Reset water consumed for the day
  waterConsumed = 0;
}