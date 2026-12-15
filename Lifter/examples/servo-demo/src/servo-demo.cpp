#include <Arduino.h>

#include <servo32u4.h>
#include <Romi32U4Buttons.h>
#include <event_timer.h>

Servo32U4Pin5 servo5;

Romi32U4ButtonA buttonA;
Romi32U4ButtonB buttonB;
Romi32U4ButtonC buttonC;

/**
 * NOTE: We'll use a software timer for the servo update, just for convenience.
 * In your robot code, you'll call update() when the 20ms motor timer
 * expires.
 */
EventTimer servoTimer;

void setup(void)
{
    Serial.begin(115200);

    servoTimer.start(20);
}

void loop(void)
{
    // simple bool to keep track of state
    static bool attached = false;

    // Button A attaches/detaches the servo
    if(buttonA.getSingleDebouncedPress()) 
    {
        if(!attached)
        {
            servo5.attach();
            attached = true;
        }
        else
        {
            servo5.detach();
            attached = false;
        }
    }
    if(buttonB.getSingleDebouncedPress()) {servo5.setTargetPos(1000);}
    if(buttonC.getSingleDebouncedPress()) {servo5.setTargetPos(2000);}

    if(servoTimer.CheckExpired(true)) // true will auto-restart the timer
    {
        servo5.update();
    }
}

