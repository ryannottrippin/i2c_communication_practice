#ifndef ESP32_SEVSEG_H
#define ESP32_SEVSEG_H

#include <SevSeg.h>

extern SevSeg sevseg;  // declare sevseg as external

void sevenSegBegin();
void displayBus(int busNumber);
void sevenSegRefresh();

#endif