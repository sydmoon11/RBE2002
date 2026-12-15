#include "filter.h"

float BufferedFilter::AddReading(const float& newValue)
{
    /**
     * TODO: Add a reading to your circular buffer. 
     * 
     * WARNING: Be sure to wrap around when the index goes off the end!
     */

    
    /**
     * Leave this line here -- we return the new value for no particular reason,
     * but keep it consistent.
     */
    return newValue;
}

float MovingAverageFilter::CalcFiltered(const float& newValue)
{
    /**
     * TODO: Create your moving average filter. You'll first need to add
     * the value to the buffer (using the function above), then calculate
     * the average of all of the values in the buffer.
     */

    return -99;
}

float MedianFilter::CalcFiltered(const float& newValue)
{
    /**
     * TODO: Create your median filter. You'll first need to add
     * the value to the buffer (using the function above), then calculate
     * the mdeian of all of the values in the buffer.
     * 
     * WARNING: You can't sort in place, because then you won't be
     * overriding the right value!
     */

    return -99;
}

float LowPassFilter::CalcFiltered(const float& newValue)
{
    /**
     * TODO: Calculate the low-pass filter. For consistency, the new value
     * is multiplied by beta (not the carried average)
     */

    return -99;
}
