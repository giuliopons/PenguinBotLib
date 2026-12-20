/*

    Swing ramp: the robot rocks left and right on the spot,
    it starts slowly, gets faster and faster, then slows down
    again, without stopping.

*/

#include <PenguinBotLib.h>

Penguin robot;

// duration of one swing, in milliseconds
const float SLOW = 1500;
const float FAST = 500;

// every swing lasts 90% of the previous one:
// closer to 1 = more gradual, must be less than 1
const float RATIO = 0.9;

void setup()
{
  robot.servoInit();
  robot.servoAttach();
  robot.homes(200);
  delay(2000);
}

void loop()
{
  // faster and faster
  for (float T = SLOW; T > FAST; T = T * RATIO) {
    robot.swing(1, T);
  }

  // slower and slower
  for (float T = FAST; T < SLOW; T = T / RATIO) {
    robot.swing(1, T);
  }
}
