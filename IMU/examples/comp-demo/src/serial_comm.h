/*
 * For tuning kappa and epsilon
 * 
 * Be sure to set your Serial Monitor to append a NEWLINE character to each line.
 * (See the dropdown near the bottom of the Serial Monitor.)
 * 
 * Format is a single letter, followed by a number, followed by a newline.
 * 
 * Examples:
 * 
 * Sending  K0.5    will set kappa to 0.5
 * Sending  E0.01   will set the epsilon to 0.01
 * Sending  R1      will set the ODR to whatever '1' corresponds to.
 * Etc.
 * 
 * THIS CODE DOES NO ERROR CHECKING! 
 * You won't break anything if the format is wrong, but neither will it work.
 * 
 * Also, I didn't break it up into .h and .cpp files, but this is the only place
 * you'll use the file, so we won't sweat the poor practice.
 */

#ifndef __SERIAL_COMM_H
#define __SERIAL_COMM_H

#include <Arduino.h>
#include "LSM6.h"

extern LSM6 imu;

String serialInput;

bool CheckSerialInput(void)
{
  if(Serial.available())
  {
    char c = Serial.read();
    serialInput += c;
    if(c == '\n') return true;
  }

  return false;
}

void ParseSerialInput(void)
{
  float value;
  int iValue;
  switch(serialInput[0])
  {
    case 'K':
      value = serialInput.substring(1).toFloat();
      Serial.print("Setting kappa to: ");
      Serial.println(value, 4);
      imu.SetKappa(value);
      break;
    case 'E':
    value = serialInput.substring(1).toFloat();
      Serial.print("Setting epsilon to: ");
      Serial.println(value, 6);
      imu.SetEpsilon(value);
      break;
    case 'R':
      iValue = serialInput.substring(1).toInt();
      Serial.print("Setting ODR to: ");
      Serial.println(iValue);
      /**
       * NOTE: We pass rates as an integers, even though they are declared as enums. 
       * In C++, enums are formally stored as ints, so even though the compiler will
       * complain, it will work.
       * 
       * Look at the enum statements in LSM6.h to see what each value corresponds to.
       */
      imu.setAccDataOutputRate(iValue);  
      imu.setGyroDataOutputRate(iValue); // NOTE: We pass an int. See above.
      break;
    case 'A':
      iValue = serialInput.substring(1).toInt();
      Serial.print("Setting FS to: ");
      Serial.println(iValue);
      imu.setFullScaleAcc(iValue);  // NOTE: We pass an int. See above.
      break;
    case 'G':
      iValue = serialInput.substring(1).toInt();
      Serial.print("Setting FS to: ");
      Serial.println(iValue);
      imu.setFullScaleGyro(iValue); // NOTE: We pass an int. See above.
      break;
  }

  serialInput = "";
}

#endif
