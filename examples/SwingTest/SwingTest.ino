/*

    Swing test: the robot rocks left and right on the spot,
    at different speeds, from the fastest to the slowest.

    Open the Serial Monitor at 9600 baud to read the current speed.

*/

#include <PenguinBotLib.h>

Penguin robot;

// duration of one swing, in milliseconds
const int SPEEDS[] = { 500, 1000, 1500 };
const int N_SPEEDS = sizeof(SPEEDS) / sizeof(SPEEDS[0]);

const int SWINGS = 6;   // swings for each speed

void setup()
{
  Serial.begin(9600);

  robot.servoInit();
  robot.servoAttach();
  robot.homes(200);
  delay(2000);
}

void loop()
{
  for (int i = 0; i < N_SPEEDS; i++) {
    Serial.print(F("Swing, milliseconds: "));
    Serial.println(SPEEDS[i]);

    robot.swing(SWINGS, SPEEDS[i]);
    robot.home();

    // stand still, to see where the next speed starts
    delay(2000);
  }
}
