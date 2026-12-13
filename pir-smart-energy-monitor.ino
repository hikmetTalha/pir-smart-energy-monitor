
#include <Wire.h>
#include <DHT.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define DHT_PIN 4
#define DHT_TYPE DHT11

#define PIR_PIN 27
#define LED_PIN 26

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDRESS 0x3C

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);


DHT dht(DHT_PIN, DHT_TYPE);

const unsigned long ACTIVE_TIME = 10000;
const unsigned long BLINK_TIME = 1000;
const unsigned long DHT_INTERVAL = 2000;
const unsigned long DISPLAY_INTERVAL = 500;

bool systemActive = false;
bool oledReady = false;
bool dhtValid = false;

unsigned long lastMotionTime = 0;
unsigned long activeStartTime = 0;
unsigned long lastDhtTime = 0;
unsigned long lastDisplayTime = 0;

float temperature = 0;
float humidity = 0;



void turnScreenOn() {

  display.ssd1306_command(SSD1306_DISPLAYON);

}

void turnScreenOff() {

  display.ssd1306_command(SSD1306_DISPLAYOFF);

}


void updateScreen(unsigned long remainingTime) {

  display.clearDisplay();

  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  display.setCursor(0, 0);
  display.println("PIR SMART MONITOR");

  display.drawLine(0, 12, 127, 12, SSD1306_WHITE);

  display.setCursor(0, 20);

  if (dhtValid) {

    display.print("Temperature: ");
    display.print(temperature, 1);
    display.println(" C");

    display.print("Humidity: ");
    display.print(humidity, 0);
    display.println(" %");

  }

  else {

    display.println("DHT11 read error!");

  }

  display.setCursor(0, 48);

  display.print("Remaining: ");

  display.print(remainingTime / 1000.0, 1);

  display.println(" s");

  display.display();

}


void readDHT() {

  float newTemperature = dht.readTemperature();

  float newHumidity = dht.readHumidity();

  if (!isnan(newTemperature) && !isnan(newHumidity)) {

    temperature = newTemperature;

    humidity = newHumidity;

    dhtValid = true;

  }

  else {

    dhtValid = false;

  }

  lastDhtTime = millis();

}


void setup() {

  Serial.begin(115200);

  pinMode(PIR_PIN, INPUT);

  pinMode(LED_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);

  dht.begin();

  Wire.begin(21, 22);

  if (display.begin(
        SSD1306_SWITCHCAPVCC,
        OLED_ADDRESS
      )) {

    oledReady = true;

    turnScreenOff();

  }

  else {

    Serial.println("OLED not found!");

  }

  Serial.println("System ready!");

}


void loop() {

  unsigned long now = millis();

  

  bool pirState = digitalRead(PIR_PIN);

  

  if (pirState == HIGH) {

    lastMotionTime = now;

    

    if (!systemActive) {

      systemActive = true;

      activeStartTime = now;

      if (oledReady) {

        turnScreenOn();

      }

      

      readDHT();

      

      if (oledReady) {

        updateScreen(ACTIVE_TIME);

      }

      lastDisplayTime = now;

    }

  }

  

  if (systemActive) {

    unsigned long elapsed =
      now - lastMotionTime;

    

    if (elapsed >= ACTIVE_TIME) {

      systemActive = false;

      digitalWrite(LED_PIN, LOW);

      if (oledReady) {

        turnScreenOff();

      }

    }

    else {

      

      unsigned long blinkPhase =
        (now - activeStartTime) / BLINK_TIME;

      bool ledState =
        (blinkPhase % 2 == 0);

      digitalWrite(
        LED_PIN,
        ledState ? HIGH : LOW
      );

      

      if (now - lastDhtTime >= DHT_INTERVAL) {

        readDHT();

      }

      

      if (now - lastDisplayTime >= DISPLAY_INTERVAL) {

        unsigned long remaining =
          ACTIVE_TIME - elapsed;

        if (oledReady) {

          updateScreen(remaining);

        }

        lastDisplayTime = now;

      }

    }

  }

}
