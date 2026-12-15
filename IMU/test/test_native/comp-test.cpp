#include "unity.h"
#include "IMU.h"

void setUp(void) 
{  
  // set stuff up here
}

void tearDown(void) 
{
  // clean stuff up here
}

void test_observation(void) 
{
    IMU imu(1); // initialize with kappa = 1

    Pose currPose;
    GyroDatum gyroDatum;

    AccDatum accDatum;
    accDatum.alpha.x = 100;
    accDatum.alpha.z = 900;
    accDatum.mgPerLSB = 2;

    currPose = imu.HandleIMUUpdate(currPose, accDatum, gyroDatum);

    TEST_ASSERT_EQUAL_FLOAT(-6.340177, currPose.theta.y);

    accDatum.alpha.x = -100;
    accDatum.alpha.z = 900;
    currPose = imu.HandleIMUUpdate(currPose, accDatum, gyroDatum);

    TEST_ASSERT_EQUAL_FLOAT(6.340177, currPose.theta.y);

    accDatum.alpha.x = 100;
    accDatum.alpha.z = -900;
    currPose = imu.HandleIMUUpdate(currPose, accDatum, gyroDatum);

    TEST_ASSERT_EQUAL_FLOAT(-173.6594, currPose.theta.y);

    accDatum.alpha.x = -100;
    accDatum.alpha.z = -900;
    currPose = imu.HandleIMUUpdate(currPose, accDatum, gyroDatum);

    TEST_ASSERT_EQUAL_FLOAT(173.6594, currPose.theta.y);
}

void test_prediction(void) 
{
    IMU imu(0); // initialize with kappa = 0

    Pose currPose;
    AccDatum accDatum;
    GyroDatum gyroDatum;
    gyroDatum.gamma.y = 500;
    gyroDatum.mdpsPerLSB = 50;
    gyroDatum.deltaT = 0.05;

    currPose = imu.HandleIMUUpdate(currPose, accDatum, gyroDatum);
    TEST_ASSERT_EQUAL_FLOAT(1.25, currPose.theta.y);

    currPose = imu.HandleIMUUpdate(currPose, accDatum, gyroDatum);
    TEST_ASSERT_EQUAL_FLOAT(2.5, currPose.theta.y);

    gyroDatum.gamma.y = -500;

    currPose = imu.HandleIMUUpdate(currPose, accDatum, gyroDatum);
    TEST_ASSERT_EQUAL_FLOAT(1.25, currPose.theta.y);

    gyroDatum.mdpsPerLSB = 25;
    gyroDatum.deltaT = 0.01;

    currPose = imu.HandleIMUUpdate(currPose, accDatum, gyroDatum);
    TEST_ASSERT_EQUAL_FLOAT(1.125, currPose.theta.y);
}

void test_correction(void) 
{
    IMU imu(0.75); // initialize with kappa = 0.75; epsilon = 0

    Pose currPose;

    AccDatum accDatum;
    accDatum.alpha.x = 100;
    accDatum.alpha.z = 900;
    accDatum.mgPerLSB = 2;

    GyroDatum gyroDatum;
    gyroDatum.gamma.y = -500;
    gyroDatum.mdpsPerLSB = 50;
    gyroDatum.deltaT = 0.05;

    currPose = imu.HandleIMUUpdate(currPose, accDatum, gyroDatum);
    TEST_ASSERT_EQUAL_FLOAT(-5.06764, currPose.theta.y);

    currPose = imu.HandleIMUUpdate(currPose, accDatum, gyroDatum);
    TEST_ASSERT_EQUAL_FLOAT(-6.334541, currPose.theta.y);

    gyroDatum.gamma.y = 500;

    currPose = imu.HandleIMUUpdate(currPose, accDatum, gyroDatum);
    TEST_ASSERT_EQUAL_FLOAT(-6.026268, currPose.theta.y);
}



int runUnityTests(void) 
{
  UNITY_BEGIN();

  RUN_TEST(test_observation);
  RUN_TEST(test_prediction);
  RUN_TEST(test_correction);

  return UNITY_END();
}

int main(void)
{
  runUnityTests();
}
