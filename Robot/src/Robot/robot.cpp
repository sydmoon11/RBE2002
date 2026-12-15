#include "robot.h"
#include "IRdecoder.h"
#include "TeleplotUtils.h"

void Robot::InitializeRobot(void)
{
    InitializeDecoder();

    /**
     * Initialize the chassis, which includes motors, timer loops, etc.
     */
    chassis.InititalizeChassis();
}

/**
 * The main loop for your robot. Process both synchronous events (motor control),
 * and asynchronous events (IR presses, distance readings, etc.).
*/
void Robot::RobotLoop(void) 
{
    /**
     * Handle any IR remote keypresses.
     */
    int16_t keyCode = decoder.getKeyCode();
    if(keyCode != -1) HandleKeyCode(keyCode);

    /**
     * SpinOnce() performs some low-level chassis computations. It returns true
     * when the motor loop timer is executed, which allows you to synchronize tasks 
     * with the motor updates.
     */
    if(chassis.SpinOnce())
    {
        /**
         * Put any motor-synchronous actions here.
         */
        if(robotState == ROBOT_LINING)
        {
            /**
             * TODO: Line control in Lab 3
             */
        }

        /**
         * TODO: For a later lab on odometry, update pose and check for events.
         */
    }
    
    /**
     * TODO: In Lab 2, set up messages and events for distance. See the Rangefinder
     * examples for how to structure your code.
     * 
     * if we have a new distance reading:
     *      filter (if applicable)
     *      if approach event:
     *          handle event
     *      if departure event:
     *          handle event
     * 
     *      (later) if aligining:
     *          calculate new motor speeds
     */

    /**
     * TODO: In Lab 3, check the line sensor for an intersection
     */

    /**
     * TODO: In Lab 4, we'll set up the IMU and related functionality
     */
}

void Robot::EnterIdleState(void)
{
    chassis.FullStop();
    robotState = ROBOT_IDLE;
}

/**
 * Enter line following.
 */
void Robot::EnterLineFollowingState(float lineSpeed) 
{
    /**
     * TODO: In Lab 3, set baseSpeed and state
     */
}

void Robot::HandleIntersection(void)
{
    // Useful for debugging:
    Serial.println("X");

    /**
     * TODO: In Lab 3, build in navigation logic.
     */
}

void Robot::HandleObjectInRangeEvent(void)
{
    /**
     * TODO: In Lab 2, handle event
     */
}