#include <Arduino.h>
#include <HX711.h>

/**
 * See the class definition for how to set the pins. We use a template class essentially
 * for speed, since the FastGPIO library is also templatized.
 */
HX711<6, 12> loadCellAmp;

void setup() 
{
  Serial.begin(250000);

  Serial.println("setup()");
  loadCellAmp.Init();
}

void loop() 
{
  int32_t reading = 0;
  if(loadCellAmp.GetReading(reading)) 
  {
    Serial.print(millis());
    Serial.print('\t');
    Serial.println(reading);
  }
}
