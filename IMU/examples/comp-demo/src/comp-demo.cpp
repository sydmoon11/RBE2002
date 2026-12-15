#include <Arduino.h>
#include "LSM6.h"
#include "TeleplotUtils.h"
#include "serial_comm.h"

LSM6 imu (1);

Pose currPose;

void setup(void)
{
    Serial.begin(115200);
    delay(10);

    imu.init();
    imu.setAccDataOutputRate(LSM6::ODR104);
    imu.setGyroDataOutputRate(LSM6::ODR104);
    imu.setFullScaleGyro(LSM6::GYRO_FS1000);
    
    delay(5);
}

void loop(void)
{
    AccDatum accDatum;
    GyroDatum gyroDatum;

    /**
     * If we get a new reading, handle that reading.
     */
    uint8_t status = imu.CheckForNewData(accDatum, gyroDatum);

    if(status & 0x02 && status & 0x01) // both gyroscope and accelerometer data
    {
        currPose = imu.HandleIMUUpdate(currPose, accDatum, gyroDatum);
        
        // Now that we have an updated Pose, we can check for tilt event
        if(CheckPitchUp(currPose)) {} //HandlePitchUp();
        if(CheckPitchFlat(currPose)) {} //HandlePitchFlat();
    }

    if(CheckSerialInput()) ParseSerialInput();
}