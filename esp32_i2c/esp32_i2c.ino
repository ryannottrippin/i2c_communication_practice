#include <WiFi.h>
#include <Wire.h>
#include <HTTPClient.h>
#include "es32_sevseg.h"
#include "C:\Users\ryant\Desktop\Personal Projects\i2c communication\i2c.h"
#include "protected_data.h"

void setup() {

  Wire.begin(21, 22);//sda=21,scl=22
  Serial.begin(115200);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to WiFi");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  sevenSegBegin();

}

//function to communicate with DS3231 module
void printDateTime() {
  Wire.beginTransmission(DS3231_ADDRESS);
  Wire.write(0x00); // tell it to start at register 0x00 (seconds)
  Wire.endTransmission();

  Wire.requestFrom(DS3231_ADDRESS, 7);

  uint8_t second   = bcdToDec(Wire.read());
  uint8_t minute = bcdToDec(Wire.read()) + 5; //chip minute is off by 5
  uint8_t hour = bcdToDec(Wire.read()) + 3; //chip hour is off by 3
  Wire.read(); // Day of week (ignored)
  uint8_t day    = bcdToDec(Wire.read()) + 9; //day (date) is off by 9
  uint8_t month  = bcdToDec(Wire.read()) + 7; //month is off by 7
  uint8_t year   = bcdToDec(Wire.read()) + 25; //year initialized to 0
}

uint8_t bcdToDec(uint8_t val) {
  return ( (val / 16 * 10) + (val % 16) );
}

void read_accel_pot(int values[4]) {
  //we will be asking for data from each slave address 8,9,10
  Wire.requestFrom(8, 8); // slave addres 8, sends 8 bytes of data
  for (int i = 0; i < 4; i++) {
    uint8_t msbyte = Wire.read();
    uint8_t lsbyte = Wire.read();
    values[i] = (msbyte << 8) | lsbyte;
  }
}

unsigned long lastSampleTime = 0;
int busNumber = 0;
//to enable non blocking code these must be declared outside main loop
int values[4];

void loop() {

  sevseg.refreshDisplay(); //must be called frequently to prevent flickering

  unsigned long now = millis();
  if (now - lastSampleTime >= 1500) {
    // collect new data
    if (busNumber == 0) {
      read_accel_pot(values); 
    } else {
      printDateTime();
    }

    displayBus(busNumber);
    busNumber = 1 - busNumber; // toggle bus
    lastSampleTime = now;

    sevseg.refreshDisplay();

    //post data to fastAPI 
    if (WiFi.status() == WL_CONNECTED) {
      HTTPClient http;
      http.begin(SERVER_URL);
      http.addHeader("Content-Type", "application/json");

      sevseg.refreshDisplay();
      String json = "{";
      json += "\"x\": " + String(values[0]) + ",";
      json += "\"y\": " + String(values[1]) + ",";
      json += "\"z\": " + String(values[2]) + ",";
      json += "\"angle\": " + String(values[3]);
      json += "}";

      int httpResponseCode = http.POST(json);
      http.end();
    }
  }
}
