#include <Arduino.h>
#include "kinematics.h"
#include "TeleplotUtils.h"

/**
 * This example tests basic kinematics calculations. In this case, you can 'hard code'
 * a Twist and then check the Teleplot output to ensure your Romi "thinks" it's going
 * in the right direction.
 * 
 * IT DOES NOT ENGAGE THE MOTOR INFRASTRUCTURE! Your Romi will _not_ drive anywhere.
 * It will not run the main loop. It will not SpinOnce().
 */

Pose currPose;
 
void setup(void)
{
    Serial.begin(115200);
}

void loop(void)
{
    /**
     * This delay has nothing to do with the motion timing (the third parameter in
     * UpdatePoseFromOdometry() is the timestep). It simply makes the output more manageable.
     * 
     * However, if you set it to the same duration as the timestep in UpdatePoseFromOdometry(),
     * you can do a rough check of the speed of the Romi.
     */
    delay(20);

    /**
     * Twist will default to zero speed.
     * 
     * Try setting different values of u and omega. 
     * 
     * The motion should match your calculations for R.
     */
    Twist twist;

    twist.vel.x = 1.0;     // u = 1 m/s
    twist.omega.z = 0.5;   // omega = 0.5 rad/s  
     
    currPose = UpdatePoseFromOdometry(currPose, twist, 0.02);

    TeleplotPrintXY("Loc", currPose.pos.x, currPose.pos.y);
}