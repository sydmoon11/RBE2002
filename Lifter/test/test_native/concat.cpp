#include "unity.h"
#include "LoadCell.h"

void setUp(void) 
{  
  // set stuff up here
}

void tearDown(void) 
{
  // clean stuff up here
}

void test_concatenation(void) 
{
  TEST_ASSERT_EQUAL_INT32(0, Concatenate(0, 0, 0));
  TEST_ASSERT_EQUAL_INT32(657930, Concatenate(10, 10, 10));
  TEST_ASSERT_EQUAL_INT32(-8388608, Concatenate(0x80, 0, 0));
  TEST_ASSERT_EQUAL_INT32(-1, Concatenate(0xFF, 0xFF, 0xFF));
  TEST_ASSERT_EQUAL_INT32(0xFFFFFFFF, Concatenate(0xFF, 0xFF, 0xFF));
  TEST_ASSERT_EQUAL_INT32(-8380384, Concatenate(0x80, 0x20, 0x20));
  TEST_ASSERT_EQUAL_INT32(-188, Concatenate(0xFF, 0xFF, 0x44));
}

int runUnityTests(void) 
{
  UNITY_BEGIN();

  RUN_TEST(test_concatenation);

  return UNITY_END();
}

int main(void)
{
  runUnityTests();
}
