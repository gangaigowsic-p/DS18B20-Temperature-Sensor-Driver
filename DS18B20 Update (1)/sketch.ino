#include "GPIO.h"
#include "Onewire.h"
#include "Ds18b20.h"
void setup() {
  // put your setup code here, to run once:
Serial.begin(9600);
  if(Ds18b20_begin())
  {
    Serial.println("Sensor Found");
  }
  else
  {
    Serial.println("Sensor Not Found");
  }
}

void loop() {
  // put your main code here, to run repeatedly:
    float data = getTemperature();
    Serial.println(data);
     
}
