#include <Arduino.h>
#include "LSM6.h"
#include "TeleplotUtils.h"
#include "imu_defs.h"
#include "nav_defs.h"

LSM6 imu(0); //

void setup(void)
{
    Serial.begin(115200);

    imu.init();
    
    delay(5); // Give it a moment to relax...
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
        TeleplotPrint("a.x", accDatum.alpha.x);
        TeleplotPrint("a.y", accDatum.alpha.y);
        TeleplotPrint("a.z", accDatum.alpha.z);

        TeleplotPrint("g.x", gyroDatum.gamma.x);
        TeleplotPrint("g.y", gyroDatum.gamma.y);
        TeleplotPrint("g.z", gyroDatum.gamma.z);
    }
}