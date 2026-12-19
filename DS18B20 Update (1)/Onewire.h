#ifndef ONE_WIRE_H
#define ONE_WIRE_H

#include "GPIO.h"

uint8_t Onewire_reset();
uint8_t Onewire_readbit();
uint8_t Onewire_readbyte();
void Onewire_writebit(uint8_t value);
void Onewire_writebyte(uint8_t val);

#endif