#include "Ds18b20.h"
bool Ds18b20_begin()
{
  if(Onewire_reset())
    {
      return 1;
    }
    else
    {
      return 0;
    }
}
float getTemperature()
{
  
    Onewire_reset();
    Onewire_writebyte(0xCC);
    Onewire_writebyte(0x44);
    delay_us(20);
    Onewire_reset();
    Onewire_writebyte(0xCC);
    Onewire_writebyte(0xBE);
    
    uint8_t arr[9];
    for(uint8_t i = 0;i<9;i++)
    {
        arr[i] = Onewire_readbyte();
    }
    uint16_t temp = (arr[1] << 8) | arr[0];
    float val = temp*0.0625;
    uint8_t msb;
    msb = (temp >> 15) & 1;
    
    if(msb)
    {
      uint16_t v = ~temp;
      uint16_t d = v+1;
      float temp_neg = -(d*0.0625);
      return temp_neg;
    }
    else
    {
      return val;
    }
     uint8_t crc = 0x00;
    for(uint8_t x = 0;x<8;x++) //9 bytes 
    {
      for(uint8_t y = 0;y<8;y++) //8 bits
      {
        uint8_t d = (arr[x] >> y) & 1;
       
        uint8_t c = crc & 1;
        uint8_t mix = d^c;
        crc = crc >> 1;
        if(mix)
        {
          crc = crc^0x8C;
        }
        
      }
    }
    if(crc == arr[8])
    {
     // Serial.println("Data Recived correctly");
    }
    else
    {
     // Serial.println("Data Error");
    }
  delay_us(20);
}
