#include "kinematics.h"
#include <math.h>

/**
 * This updates the pose from the odometry.
 */
Pose UpdatePoseFromOdometry(const Pose& currPose, const Twist& twist, const float timestep)
{
    /**
     * TODO: Update the pose using the first-order update and return the updated pose.
     * 
     * You're encouraged to use more advanced methods later, but if you do, you should create a new
     * function, not just update this one. That way, the unit test will still pass.
     */

    Pose newPose = currPose;

    newPose.pos.x = currPose.pos.x + timestep * twist.vel.x * cos(currPose.theta.z); 
    newPose.pos.y = currPose.pos.y + timestep * twist.vel.x * sin(currPose.theta.z); 
    newPose.theta.z = currPose.theta.z + timestep * twist.omega.z; 

    return newPose;
}

/**
 * TODO: You'll need to tune these.
 */
const float KP_DIST = 0.25;
const float KP_HEAD = 2.0; 

/**
 * Calculates the Twist needed to drive from the current pose to the destination.
 */
Twist CalcTwistToPoint(const Pose& currPose, const Pose& destPose)
{
    /**
     * TODO: Fill in for the inverse kinematics. You'll need to implement both a heading
     * error and a distance error. Be sure to manage the discontinuity at -180/180.
     * 
     * You should cap the commanded speed at 10 - 20 cm/sec so you don't drive too fast.
     */

    float xError = destPose.pos.x - currPose.pos.x;
    float yError = destPose.pos.y - currPose.pos.y;
    float distanceError = sqrt(xError * xError + yError * yError);
    // float headingError = atan2(yError, xError) - currPose.theta.z;
    float targetHeading = atan2(yError, xError) + M_PI; // add 180 degrees to get the heading to be backwards since camera is backwards
    float headingError = targetHeading - currPose.theta.z;
    
    // manage the discontinuity at -180/180
    if (headingError > M_PI) {
        headingError -= 2 * M_PI;
    } else if (headingError < -M_PI) {
        headingError += 2 * M_PI;
    }

#ifdef __NAV_DEBUG__
    TeleplotPrint("e_d", distanceError);
    TeleplotPrint("e_th", headingError);
#endif

    Twist targetTwist;
    targetTwist.vel.x = -KP_DIST * distanceError; // negative because we want to drive backwards 
    targetTwist.vel.y = 0;
    targetTwist.vel.z = 0; 

    targetTwist.omega.x = 0;
    targetTwist.omega.y = 0;
    targetTwist.omega.z = KP_HEAD * headingError; 

    // cap the speed at 20 cm/s
    if (targetTwist.vel.x > 20) {
    targetTwist.vel.x = 20;
    }

    // cap the turning speed at 2 rad/s
    if (headingError > M_PI) {
        headingError -= 2 * M_PI;
    } else if (headingError < -M_PI) {
        headingError += 2 * M_PI;
    }

    return targetTwist;
}

const float DEST_RADIUS = 2; // in cm. The radius of the "close enough" circle.

/**
 * Checks for the _event_ of reaching the destination.
 */
bool CheckReachedDestination(const Pose& currPose, const Pose& destPose)
{
    bool retVal = false;
    static float prevDistance = 100 * DEST_RADIUS; // start outside the start radius

    /**
     * TODO: Add code to check if you've reached destination here.
     */

    float xError = destPose.pos.x - currPose.pos.x;
    float yError = destPose.pos.y - currPose.pos.y;

    float distanceSquared = xError * xError + yError * yError;
    float radiusSquared = DEST_RADIUS * DEST_RADIUS;

    float distance = sqrt(distanceSquared);

    // Check if we are within the destination radius and we were previously outside of it
    if(distanceSquared <= radiusSquared && prevDistance > DEST_RADIUS * DEST_RADIUS) 
    {
        retVal = true; 
    }
    
    prevDistance = distanceSquared;

    return retVal;
}