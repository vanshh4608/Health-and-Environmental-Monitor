
#include <Wire.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED SETTINGS
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(
  SCREEN_WIDTH, SCREEN_HEIGHT,
  &Wire, OLED_RESET
);

// TEMPERATURE SENSOR
#define TEMP_PIN 5

OneWire oneWire(TEMP_PIN);
DallasTemperature tempSensor(&oneWire);

// ULTRASONIC SENSOR
#define TRIG_PIN 9
#define ECHO_PIN 10

float distance;
float temperatureF;

void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  tempSensor.begin();

  Wire.begin();

  // Start OLED
  if (!display.begin(
      SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED ERROR");
    while (true);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  display.setCursor(0, 0);
  display.println("HEALTH MONITOR");
  display.println("Starting...");
  display.display();

  delay(1000);
}

void loop() {

  // READ TEMPERATURE
  tempSensor.requestTemperatures();

  float tempC =
    tempSensor.getTempCByIndex(0);

  bool tempValid =
    tempC != DEVICE_DISCONNECTED_C;

  if (tempValid) {
    temperatureF = tempC * 9.0 / 5.0 + 32.0;
  }

  // READ ULTRASONIC SENSOR
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration =
    pulseIn(ECHO_PIN, HIGH, 30000UL);

  if (duration == 0) {
    distance = -1;
  } else {
    distance = duration * 0.0343 / 2.0;
  }

  // DISPLAY ON OLED
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);

  display.println("HEALTH MONITOR");
  display.println("----------------");

  display.print("Temp: ");

  if (tempValid) {
    display.print(temperatureF, 1);
    display.println(" F");
  } else {
    display.println("Sensor Error");
  }

  display.print("Distance: ");

  if (distance >= 0) {
    display.print(distance, 1);
    display.println(" cm");
  } else {
    display.println("No echo");
  }

  display.println();

  if (distance >= 0 && distance < 10) {
    display.println("HAND DETECTED!");
  } else {
    display.println("READY");
  }

  display.display();

  // SERIAL MONITOR
  Serial.print("Temperature: ");

  if (tempValid) {
    Serial.print(temperatureF);
    Serial.print(" F");
  } else {
    Serial.print("Sensor Error");
  }

  Serial.print(" | Distance: ");

  if (distance >= 0) {
    Serial.print(distance);
    Serial.println(" cm");
  } else {
    Serial.println("No echo");
  }

  delay(500);
}
