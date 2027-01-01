/*

    All movements: the robot shows every movement of the library,
    one at a time, with a pause between them.

    Open the Serial Monitor at 9600 baud to read their names.

    WARNING: in the last part the robot stands on one foot and it could
    fall, stay close to it. The light is on during that part.

*/

#include <PenguinBotLib.h>

Penguin robot;

const int PAUSE = 2000;   // milliseconds between two movements

void setup()
{
  Serial.begin(9600);
  robot.indicatorOff();

  robot.servoInit();
  robot.servoAttach();
  robot.homes(200);
}

// stand straight, wait, then print the name of the next movement
void next(const __FlashStringHelper* name) {
  robot.home();
  delay(PAUSE);
  Serial.println(name);
}

void loop()
{
  Serial.println(F("--- walks and turns ---"));
  next(F("walk forward"));      robot.walk(2, 1);
  next(F("walk backward"));     robot.walk(2, 0);
  next(F("frontyard"));         robot.frontyard(2);
  next(F("backyard"));          robot.backyard(2);
  next(F("run"));               robot.run(8);
  next(F("turn right"));        robot.turn(1, 1);
  next(F("turn left"));         robot.turn(1, 0);

  Serial.println(F("--- dances ---"));
  next(F("swing"));             robot.swing(6);
  next(F("drunk"));             robot.drunk();
  next(F("moonWalkLeft"));      robot.moonWalkLeft(4);
  next(F("moonWalkRight"));     robot.moonWalkRight(4);
  next(F("crusaito"));          robot.crusaito(4);
  next(F("flapping"));          robot.flapping(6);
  next(F("upDown"));            robot.upDown(4);
  next(F("goingUp"));           robot.goingUp();

  Serial.println(F("--- on one foot, be careful! ---"));
  robot.indicatorOn();
  delay(3000);
  next(F("lateral_fuerte 1"));  robot.lateral_fuerte(1);
  next(F("lateral_fuerte 0"));  robot.lateral_fuerte(0);
  next(F("legRaise 1"));        robot.legRaise(1);
  next(F("legRaise 0"));        robot.legRaise(0);
  next(F("legRaise1 1"));       robot.legRaise1(1);
  next(F("legRaise1 0"));       robot.legRaise1(0);
  next(F("legRaise2 1"));       robot.legRaise2(2, 1);
  next(F("legRaise2 0"));       robot.legRaise2(2, 0);
  next(F("legRaise3 1"));       robot.legRaise3(2, 1);
  next(F("legRaise3 0"));       robot.legRaise3(2, 0);
  next(F("legRaise4 1"));       robot.legRaise4(1);
  next(F("legRaise4 0"));       robot.legRaise4(0);
  next(F("kickLeft"));          robot.kickLeft();
  next(F("kickRight"));         robot.kickRight();
  next(F("noGravity"));         robot.noGravity();
  next(F("sitdown"));           robot.sitdown();
  robot.indicatorOff();

  Serial.println(F("--- end, starting again in 10 seconds ---"));
  delay(10000);
}
