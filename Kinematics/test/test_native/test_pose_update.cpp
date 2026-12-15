#include "unity.h"
#include "kinematics.h"

void setUp(void) 
{  
  // set stuff up here
}


void tearDown(void) 
{
  // clean stuff up here
}

void test_idle(void) 
{
  Pose pose;
  Twist twist;

  pose = UpdatePoseFromOdometry(pose, twist, 0.02);
  
  TEST_ASSERT_EQUAL_FLOAT(0, pose.pos.x);
  TEST_ASSERT_EQUAL_FLOAT(0, pose.pos.y);
  TEST_ASSERT_EQUAL_FLOAT(0, pose.theta.z);
}

void test_east(void) 
{
  Pose pose;
  Twist twist;
  twist.vel.x = 1;

  pose = UpdatePoseFromOdometry(pose, twist, 0.02);
  
  TEST_ASSERT_EQUAL_FLOAT(0.02, pose.pos.x);
  TEST_ASSERT_EQUAL_FLOAT(0, pose.pos.y);
  TEST_ASSERT_EQUAL_FLOAT(0, pose.theta.z);

  pose = UpdatePoseFromOdometry(pose, twist, 0.02);
  
  TEST_ASSERT_EQUAL_FLOAT(0.04, pose.pos.x);
  TEST_ASSERT_EQUAL_FLOAT(0, pose.pos.y);
  TEST_ASSERT_EQUAL_FLOAT(0, pose.theta.z);
}

void test_north(void) 
{
  Pose initialPose;
  initialPose.theta.z = M_PI/2;

  Twist twist;
  twist.vel.x = 1;
  
  Pose pose = UpdatePoseFromOdometry(initialPose, twist, 0.02);
  
  TEST_ASSERT_FLOAT_WITHIN(1e-8, 0, pose.pos.x);
  TEST_ASSERT_EQUAL_FLOAT(0.02, pose.pos.y);
  TEST_ASSERT_FLOAT_WITHIN(1e-8, M_PI/2, pose.theta.z);

  pose = UpdatePoseFromOdometry(pose, twist, 0.02);
  
  TEST_ASSERT_FLOAT_WITHIN(1e-8, 0, pose.pos.x);
  TEST_ASSERT_EQUAL_FLOAT(0.04, pose.pos.y);
  TEST_ASSERT_FLOAT_WITHIN(1e-8, M_PI/2, pose.theta.z);
}

void test_left(void) 
{  
  Pose pose;
  Twist twist;
  twist.vel.x = 1;
  twist.omega.z = 0.5;

  pose = UpdatePoseFromOdometry(pose, twist, 0.02);
  
  TEST_ASSERT_EQUAL_FLOAT(0.02, pose.pos.x);
  TEST_ASSERT_EQUAL_FLOAT(0, pose.pos.y);
  TEST_ASSERT_EQUAL_FLOAT(0.01, pose.theta.z);

  pose = UpdatePoseFromOdometry(pose, twist, 0.02);
  
  TEST_ASSERT_FLOAT_WITHIN(1e-6, 0.04, pose.pos.x);
  TEST_ASSERT_FLOAT_WITHIN(1e-8, 0.0002, pose.pos.y);
  TEST_ASSERT_EQUAL_FLOAT(0.02, pose.theta.z);
}

int runUnityTests(void) 
{
  UNITY_BEGIN();

  RUN_TEST(test_idle);
  RUN_TEST(test_east);
  RUN_TEST(test_north);
  RUN_TEST(test_left);

  return UNITY_END();
}

int main(void)
{
  runUnityTests();
}
