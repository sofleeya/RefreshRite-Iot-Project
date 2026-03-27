// Template ID, Device Name and Auth Token are provided by the Blynk.Cloud
// See the Device Info tab, or Template settings
#define BLYNK_TEMPLATE_ID           "TMPL6vumtFewP"
#define BLYNK_TEMPLATE_NAME         "water level monitoring"
#define BLYNK_AUTH_TOKEN            "yDD6sGNc6kuTVnnwm7vDHu-cLwNeNh1P"

// Comment this out to disable prints and save space
#define BLYNK_PRINT Serial

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define trig D8   // Trig pin
#define echo D7

char auth[] = BLYNK_AUTH_TOKEN;

// Your WiFi credentials.
// Set password to "" for open networks.
char ssid[] = "Rent/sale 0196368665@unifi";
char pass[] = "myh@rmoni132";

int depth = 20;
BlynkTimer timer;

// Initialize the LCD display
LiquidCrystal_I2C lcd(0x27, 16, 2);

void waterlevel() {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  long t = pulseIn(echo, HIGH);
  long cm = t / 29 / 2;
  Serial.println(cm);
  long level = depth - cm;
  if (level < 0) level = 0;
  level = map(level, 0, depth - 3, 0, 100);
  Blynk.virtualWrite(V0, level);

  // Display water level on LCD
  lcd.setCursor(0, 0);
  lcd.print("Water Level:   ");
  lcd.setCursor(0, 1);
  lcd.print(level);
  lcd.print("%            ");
}

void setup() {
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);
  Serial.begin(115200);
  
  // Initialize LCD
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Water Level");
  lcd.setCursor(0, 1);
  lcd.print("Monitoring");
  delay(2000);
  lcd.clear();

  Blynk.begin(auth, ssid, pass);
  timer.setInterval(1000L, waterlevel);  // Set the interval to 1000 milliseconds (1 second)
}

void loop() {
  Blynk.run();
  timer.run();
}
