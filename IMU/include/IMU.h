#pragma once

#include "imu_defs.h"
#include "nav_defs.h"

class IMU
{
protected:

    /**
     * We'll store the bias here. There are many ways to estimate it:
     * 
     * - store an average at the start
     * - as part of a filter
     * 
     * Bias is stored as deg/sec, since this base class is device independent.
     */

    TVector<float> gyroBias;
    TVector<float> accBias;

    float kappa = 1;
    float epsilon = 0;

    enum IMU_STATE {IMU_CALIBRATING, IMU_RUNNING};
    IMU_STATE imuState = IMU_RUNNING; // default to running; no calibration

public:
    IMU(void) { }
    IMU(float k, float eps = 0) { kappa = k; epsilon = eps; }

    Pose HandleIMUUpdate(const Pose& currPose, const AccDatum& accDatum, const GyroDatum& gyroDatum);
    
    /**
     * I'm not a fan of setters, but making these public will allow you to
     * easily adjust the parameters with the serial monitor (like when tuning the speed
     * controller).
     * 
     * In the end, you should use the (k,e) version of the constructor.
     */
    void SetKappa(float k) { kappa = k; }
    void SetEpsilon(float e) { epsilon = e; }
};
