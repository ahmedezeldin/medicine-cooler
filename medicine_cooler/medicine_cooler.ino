#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <OneWire.h>
#include <DallasTemperature.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

#define ONE_WIRE_BUS 4
#define RELAY_PIN 5
#define BUZZER_PIN 18

float tempCutoff = 20;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

bool coolingOn = false;

unsigned long lastBeepTime = 0;
bool buzzerState = false;
int currentOnTime = 80;
int currentOffTime = 1200;

const int buzzerPitch = 500;   // softer sound

void setup() {
  Serial.begin(115200);

  Wire.begin(21, 22);

  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    while (true);
  }

  sensors.begin();

  pinMode(RELAY_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(RELAY_PIN, LOW);   // if relay acts backwards, swap HIGH/LOW in loop
  noTone(BUZZER_PIN);
}

void loop() {
  sensors.requestTemperatures();
  float tempC = sensors.getTempCByIndex(0);

  // Simple cutoff
  if (tempC > tempCutoff) {
    coolingOn = true;
  } else {
    coolingOn = false;
  }

  // Relay control
  if (coolingOn) {
    digitalWrite(RELAY_PIN, HIGH);   // if backwards, change to LOW
  } else {
    digitalWrite(RELAY_PIN, LOW);    // if backwards, change to HIGH
  }

  // Buzzer control
  if (coolingOn) {
    float overTemp = tempC - tempCutoff;

    // hotter = slightly longer ON, much shorter OFF
    currentOnTime  = constrain(70 + (int)(overTemp * 20), 70, 180);
    currentOffTime = constrain(1400 - (int)(overTemp * 180), 250, 1400);

    unsigned long now = millis();

    if (!buzzerState && (now - lastBeepTime >= (unsigned long)currentOffTime)) {
      tone(BUZZER_PIN, buzzerPitch);
      buzzerState = true;
      lastBeepTime = now;
    }
    else if (buzzerState && (now - lastBeepTime >= (unsigned long)currentOnTime)) {
      noTone(BUZZER_PIN);
      buzzerState = false;
      lastBeepTime = now;
    }
  } else {
    noTone(BUZZER_PIN);
    buzzerState = false;
    lastBeepTime = millis();
  }

  // OLED display
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.println("Medicine Cooler");

  display.setTextSize(2);
  display.setCursor(0, 18);
  display.print(tempC, 1);
  display.println(" C");

  display.setTextSize(1);
  display.setCursor(0, 45);
  display.print("Cutoff: ");
  display.print(tempCutoff, 1);
  display.println(" C");

  display.setCursor(0, 56);
  if (coolingOn) {
    display.println("STATUS: COOLING ON");
  } else {
    display.println("STATUS: OFF / SAFE");
  }

  display.display();

  delay(100);
}
