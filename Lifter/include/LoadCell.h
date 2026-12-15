#pragma once
#include <stdint.h>

class LoadCellAmp
{
private:

public:
    LoadCellAmp(void) {}
    virtual bool Init(void) = 0;
};

/**
 * Concatenate takes three bytes (unsigned char) and creates a _signed_, 24 bit integer, 
 * stored as a signed, 32-bit integer.
 */
int32_t Concatenate(uint8_t highByte, uint8_t medByte, uint8_t lowByte);
