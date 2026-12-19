#include "Onewire.h"
#include "GPIO.h"
gpio_config sensor = {
      .mode = gpio_output,
      .state = 0,
      .pinVal = 4
    };
/*The function is to reset the the sensor and used the detect the sensor*/
uint8_t Onewire_reset()
{
    sensor.mode = gpio_output;
    sensor.state = gpio_low;
    GPIO_init(gpiob,&sensor);
    GPIO_Write(gpiob,&sensor);
    delay_us(480);
    sensor.mode = gpio_input;
    GPIO_init(gpiob,&sensor);
    delay_us(70);
    volatile uint8_t present = GPIO_Read(gpiob,&sensor);
    delay_us(410);
    return !present;
}
/*This function reads a bit form the sensor*/
uint8_t Onewire_readbit()
{ 
    sensor.mode = gpio_output;
    GPIO_init(gpiob,&sensor);
    sensor.state = gpio_low;
    GPIO_Write(gpiob,&sensor);
    delay_us(2);
    sensor.mode = gpio_input;
    GPIO_init(gpiob,&sensor);
    delay_us(10);
    uint8_t bits = GPIO_Read(gpiob,&sensor);
    delay_us(48);
    return bits;
}
/*This function converts the bits into byte*/
uint8_t Onewire_readbyte()
{
   uint8_t bytes = 0x00;
  for(int j = 0;j<8;j++)
  {
    bytes|= (Onewire_readbit() << j);
  }

  return bytes;
}
/*This function is used to write a bit into the sensor scratch pad*/
void Onewire_writebit(uint8_t value)
{
  sensor.mode = gpio_output;
  sensor.state = gpio_low;
  GPIO_init(gpiob,&sensor);
  GPIO_Write(gpiob,&sensor);
  if(value == 1)
  {
    delay_us(6);
    sensor.mode = gpio_input;
    GPIO_init(gpiob,&sensor);
    delay_us(54);
  }
  else{
    delay_us(55);
    sensor.mode = gpio_input;
    GPIO_init(gpiob,&sensor);
    delay_us(5);
  }
}

/*This function is used to write the bytes into the scratch pad by 
making bytes into bits*/
void Onewire_writebyte(uint8_t val)
{
  for(uint8_t i = 0;i<8;i++)
  {
    uint8_t d = (val >> i) & 1;
    Onewire_writebit(d);
  }
}
