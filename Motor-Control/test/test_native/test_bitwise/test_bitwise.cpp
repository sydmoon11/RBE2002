#include "unity.h"

unsigned char SetBit(unsigned char byte, unsigned char bit)
{
    // TODO: modify byte and return the new byte
    byte |= (1 << bit);
    return byte;
}

unsigned char ClearBit(unsigned char byte, unsigned char bit)
{
    // TODO: modify byte and return the new byte
    byte &= ~(1 << bit);
    return byte;
}

unsigned int Concatenate(unsigned char highbyte, unsigned char lowbyte)
{
    // TODO: put the two bytes into one 16-bit unsigned integer
    return ((unsigned int)highbyte << 8) | lowbyte;
}

void setUp(void) 
{  
  // set stuff up here
}

void tearDown(void) 
{
  // clean stuff up here
}

void test_bitset(void) 
{
  TEST_ASSERT_EQUAL(0xC4, SetBit(0x44, 7));
  TEST_ASSERT_EQUAL(0xE7, SetBit(0xA7, 6));
}

void test_bitclear(void) 
{
  TEST_ASSERT_EQUAL(0x04, ClearBit(0x44, 6));
  TEST_ASSERT_EQUAL(0xF1, ClearBit(0xF3, 1));
}

void test_concatenate(void)
{
  TEST_ASSERT_EQUAL(0x3357, Concatenate(0x33, 0x57));
  TEST_ASSERT_EQUAL(0xA514, Concatenate(0xA5, 0x14));
}

int runUnityTests(void) 
{
  UNITY_BEGIN();

  RUN_TEST(test_bitset);
  RUN_TEST(test_bitclear);
  RUN_TEST(test_concatenate);

  return UNITY_END();
}

int main(void)
{
  runUnityTests();
}
