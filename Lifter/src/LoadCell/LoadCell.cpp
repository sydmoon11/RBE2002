#include <LoadCell.h>

/**
 * Concatenate takes three bytes (unsigned char) and creates a _signed_, 24 bit integer, 
 * stored as a signed, 32-bit integer.
 */
int32_t Concatenate(uint8_t highByte, uint8_t medByte, uint8_t lowByte)
{
    //int32_t value = 0;

    /**
     * TODO: Concatenate to get the correct value.
     */
    // Combine the bytes into a 24-bit integer
    int32_t value = ((int32_t)highByte << 16) |
                    ((int32_t)medByte << 8)  |
                    (int32_t)lowByte;
    // Check if the value is negative
    if (value & 0x800000) {
        value |= 0xFF000000;
    }

    return value;
}
