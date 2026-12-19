#define F_CPU 16000000UL
#include "GPIO.h"
/*This Function is used to create delays*/
#include <util/delay.h>
void delays(void)
{
  for(volatile long int i = 0;i<177777;i++)
  {
  }
}

/*This function initailizies the gpio configurations*/

void GPIO_init(gpio_reg *gpioport,gpio_config *gpioconfig)
{
  //Turn on the given bit and sets as output or input

  if(gpioconfig->mode == 1)
  {
    gpioport->gpio_ddr |= (1 << (gpioconfig->pinVal));
  }
  else{
    gpioport->gpio_ddr &= ~(1 << (gpioconfig->pinVal));
  }
}

/*This function is used to set or reset the pin value*/

void GPIO_Write(gpio_reg *gpioport,gpio_config *gpioconfig)
{
  //Turn on the given bit and sets as high or low 

  if(gpioconfig->state == 1)
  {
    gpioport->gpio_port |= (1 << (gpioconfig->pinVal));
  }
  else{
    gpioport->gpio_port &= ~(1 << (gpioconfig->pinVal));
  }
}

/*This function is used to reset the pin value*/

void reset_pin(gpio_reg *gpioport,gpio_config *gpioconfig)
{
  /*This reset the bit on the pin*/

  gpioport->gpio_port &= ~(1 << (gpioconfig->pinVal));
}

/*This function reads the pin value*/

uint8_t GPIO_Read(gpio_reg *gpioport,gpio_config *gpioconfig)
{
  return (gpioport->gpio_pin & (1 << gpioconfig->pinVal)) ? 1 : 0;
}

/*This function is used to Toggle the pin value*/

void GPIO_Toggle(gpio_reg *gpioport,gpio_config *gpioconfig)
{
  for(;;)
  {
  gpioport->gpio_port |= (1 << (gpioconfig->pinVal));
  delays();
  gpioport->gpio_port &= ~(1 << (gpioconfig->pinVal));
  delays();
  }
}
void delay_us(int ms)
{
    _delay_us(ms);
}