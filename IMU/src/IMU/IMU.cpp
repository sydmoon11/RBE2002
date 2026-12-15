#include "IMU.h"
#include <math.h>

Pose IMU::HandleIMUUpdate(const Pose& prevPose, const AccDatum& accDatum, const GyroDatum& gyroDatum)
{
    /**
     * Trivially assign the first reading to the initial guess for bias. 
     * It won't be too bad an it will save time having to wait for the 
     * bias to settle.
     * 
     * A more sophisticated system would average several readings, but that 
     * is really only useful for the accelerometer, since the gyroscope isn't 
     * very noisy and the complementary filter will solve for the bias.
     * 
     * NOTE: The code defaults to IMU_RUNNING, so this code has no effect
     * unless you change the default.
     */
    if(imuState == IMU_CALIBRATING)
    {
        gyroBias.y = gyroDatum.gamma.y * gyroDatum.mdpsPerLSB / 1000.;
        imuState = IMU_RUNNING;
    }

    /**
     * TODO: Here's where you implement your complementary filter.
     */
    float predictedAngle = 0;                               // deg
    float observedAngle = 0;                                // deg

    Pose newPose = prevPose;
    
#ifdef __IMU_DEBUG__
    #include "TeleplotUtils.h"

    TeleplotPrint("pred", predictedAngle);
    TeleplotPrint("obs", observedAngle);
    TeleplotPrint("fused", newPose.theta.y);
    TeleplotPrint("bias", gyroBias.y);
#endif

    return newPose;
}

/**
 * Ramp functions.
 * 
 * TODO: Complete the independent checkers.
 */
bool CheckPitchUp(const Pose& updatedPose) { return false; }
bool CheckPitchFlat(const Pose& updatedPose) { return false; }
