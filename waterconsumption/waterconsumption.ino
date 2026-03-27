#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

#define OLED_RESET 0
Adafruit_SSD1306 display(OLED_RESET);

#define FLOW_SENSOR_PIN D5
volatile uint32_t pulseCount = 0;
float flowRate = 0;
float totalLitres = 0;

// Blynk Auth Token
char auth[] = "yDD6sGNc6kuTVnnwm7vDHu-cLwNeNh1P"; // Replace with your Blynk Auth Token
char ssid[] = "Rent/sale 0196368665@unifi"; // Replace with your WiFi SSID
char pass[] = "myh@rmoni132"; // Replace with your WiFi Password

BlynkTimer timer;

void IRAM_ATTR pulseCounter() {
  pulseCount++;
}

void setup() {
  Serial.begin(9600);
  Blynk.begin(auth, ssid, pass);

  pinMode(FLOW_SENSOR_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(FLOW_SENSOR_PIN), pulseCounter, FALLING);

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.display();
  delay(2000);
  display.clearDisplay();

  timer.setInterval(1000L, sendSensor);
}

void sendSensor() {
  float flowFrequency = pulseCount;
  flowRate = (flowFrequency / 7.5); // Adjust based on your sensor's specs
  totalLitres += (flowRate / 60);
  pulseCount = 0;

  Blynk.virtualWrite(V1, totalLitres); // Send totalLitres to Blynk app

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0,0);
  display.println("Water Flow Rate:");
  display.print(flowRate);
  display.println(" L/min");
  display.println("Total Consumption:");
  display.print(totalLitres);
  display.println(" L");
  display.display();
}

void loop() {
  Blynk.run();
  timer.run();
}