#include "es32_sevseg.h"

// Define ESP32 GPIO pins connected to segments and digits
// Update these with your wiring
byte digitPins[] = {15, 18, 19, 5};               // D1-D4 mapped to GPIO15,18,19,5
byte segmentPins[] = {12, 13, 14, 25, 26, 27, 32, 33};  // A-G, DP

// Create the SevSeg instance
SevSeg sevseg;

void sevenSegBegin() {
  bool resistorsOnSegments = true;    // Set false if no resistors on segments
  byte hardwareConfig = COMMON_CATHODE;

  sevseg.begin(hardwareConfig, 4, digitPins, segmentPins, resistorsOnSegments);
  sevseg.setBrightness(10);
}

void displayBus(int busNumber) {
  char buf[5];
  buf[0] = '8';
  buf[1] = 'U';
  buf[2] = 'S';
  buf[3] = (busNumber == 0) ? '0' : '1';  // ensure only '0' or '1'
  buf[4] = '\0';
  Serial.println(buf);
  sevseg.setChars(buf);
  //sevseg.refreshDisplay();  // keep display refreshed
}