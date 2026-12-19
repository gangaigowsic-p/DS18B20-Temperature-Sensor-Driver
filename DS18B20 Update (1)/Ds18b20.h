#ifndef DS18B20_H
#define DS18B20_H
#include "Onewire.h"
#include "GPIO.h"
bool Ds18b20_begin();
float getTemperature();
uint8_t CRC_validation();
#endif