#pragma once

#include "nav_defs.h"
#include "imu_defs.h"

/**
 * Forward kinematics.
 */
Pose UpdatePoseFromOdometry(const Pose& currPose, const Twist& twist, float dt);

/**
 * Inverse kinematics.
 */
Twist CalcTwistToPoint(const Pose& currPose, const Pose& destPose);

/**
 * Check for reaching the destination.
 */
bool CheckReachedDestination(const Pose& currPose, const Pose& destPose);