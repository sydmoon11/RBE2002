#include <Arduino.h>
#include "kinematics.h"
#include "TeleplotUtils.h"

/**
 * This example tests the inverse kinematics calculations. By entering a number in
 * the Serial Monitor (within Teleplot), you can command the robot to go to a point.
 * 
 * The code will then calculate the Twist needed to get to the point and pass that
 * Twist directly to the FK algorithm. In other words, it assumes that the robot moves
 * at the desired Twist.
 * 
 * IT DOES NOT ENGAGE THE MOTOR INFRASTRUCTURE! Your Romi will _not_ drive anywhere.
 * It will not run the loop. It will not SpinOnce()). 
 */

Pose currPose;
Pose destPose;

void setup(void)
{
    Serial.begin(115200);

    /**
     * The following waits for the Serial to attach. The program will not run until you
     * open the Serial connection (e.g., Teleplot).
     */
    while(!Serial) { delay(100); }
}

void loop(void)
{
    /**
     * This delay has nothing to do with the motion timing.
     * 
     * It simply makes the output more manageable.
     * 
     * However, if you set it to the same duration as the timestep that you pass to 
     * UpdatePoseFromOdometry, you can do a rough check of the speed of the Romi.
     */
    delay(20);

    Twist twist = CalcTwistToPoint(currPose, destPose);
    currPose = UpdatePoseFromOdometry(currPose, twist, 0.02);

    if(CheckReachedDestination(currPose, destPose))
    {
        Serial.println("Arrived!");
    }

    TeleplotPrintXY("Loc", currPose.pos.x, currPose.pos.y);

    /**
     * Sets a destination.
     */
    if(Serial.available())
    {
        char c = Serial.read();
        switch(c)
        {
            case '2':
                destPose = Pose(0, 10, 0);
                break;
            case '4':
                destPose = Pose(-10, 10, 0);
                break;
            case '5':
                destPose = Pose(0, 0, 0);
                break;
            case '6':
                destPose = Pose(10, 10, 0);
                break;
            case '8':
                destPose = Pose(0, -10, 0);
                break;
        }
    }
}