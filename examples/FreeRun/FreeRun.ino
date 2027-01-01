/*

    FreeRun: the robot explores the room on its own.

    - it walks forward with a smooth walk, for a random number of steps
    - it looks for obstacles WHILE it walks, and turns towards the free side
    - if the way is free it sometimes makes a funny move, with a sound
    - when the battery is low it stops, blinks the light and complains

    It's the evolution of the WalkAround example.

*/

#include "MY1690_16S.h"     // lib for mp3
#include "PenguinBotLib.h"  // lib for robot

// ---- things you can change ----

const int STOP_DISTANCE = 15;      // cm, obstacle in front (ultrasounds)
const int IR_LIMIT = 200;          // obstacle on a side (infrared), check your values with SensorsCheck
const int MAX_TURNS = 4;           // after these turns without finding a free way, go back
const int FUNNY_MOVE_CHANCE = 3;   // a funny move every 3 walks, more or less
const double LOW_BATTERY = 3.70;   // volts, same limit used by the library

// ---- directions for robot.turn() ----

const int LEFT = 0;
const int RIGHT = 1;

// ---- sounds, see the mp3 folder ----

const int SOUND_HELLO = 12;
const int SOUND_OBSTACLE = 28;
const int SOUND_TRAPPED = 19;
const int SOUND_LOW_BATTERY = 29;
const int FUNNY_SOUNDS[] = { 8, 11, 24, 26, 30 };
const int N_FUNNY_SOUNDS = sizeof(FUNNY_SOUNDS) / sizeof(FUNNY_SOUNDS[0]);

// mp3 handler on pin A2 and A3
NeoSWSerial mp3Serial(A2, A3);
MY1690_16S mp3(mp3Serial);

Penguin robot;

// what the robot has seen, updated by look()
bool obstacleFront = false;
bool obstacleLeft = false;
bool obstacleRight = false;


void setup()
{
  Serial.begin(9600);
  delay(1000);

  // mp3 communication
  mp3Serial.begin(9600);
  mp3.init();
  delay(1000);

  robot.indicatorOff();

  // stand up
  robot.servoInit();
  robot.servoAttach();
  robot.homes(200);
  robot.servoDetach();

  randomSeed(makeSeed());

  mp3.playSong(SOUND_HELLO);
  delay(2000);
}


void loop()
{
  // the servos are off here, so the battery measure is more reliable
  checkBattery();

  robot.servoAttach();

  bool freeWay = walkAndLook(random(3, 10));   // from 3 to 9 steps

  if (!freeWay) {

    avoidObstacle();

  } else {

    if (random(0, FUNNY_MOVE_CHANCE) == 0) funnyMove();

    // change direction: random(0, 2) gives 0 or 1, the max value is excluded
    int dir = random(0, 2);
    int turns = random(1, 3);
    Serial.print(F("Turn "));
    Serial.print(dir == LEFT ? F("left") : F("right"));
    Serial.print(F(" for steps "));
    Serial.println(turns);
    robot.turn(turns, dir);
    robot.home();

  }

  robot.servoDetach();

  // have a rest
  int seconds = random(1, 4);
  Serial.print(F("Wait for seconds "));
  Serial.println(seconds);
  delay(seconds * 1000);
}


// ---------------- sensors ----------------

void forgetObstacles() {
  obstacleFront = false;
  obstacleLeft = false;
  obstacleRight = false;
}

bool obstacleSeen() {
  return obstacleFront || obstacleLeft || obstacleRight;
}

// Read the sensors and remember the obstacles, until forgetObstacles() is called.
void look() {
  if (robot.getDistance() <= STOP_DISTANCE) obstacleFront = true;
  if (robot.irLeft() >= IR_LIMIT) obstacleLeft = true;
  if (robot.irRight() >= IR_LIMIT) obstacleRight = true;
}

// This is the delay hook: the library calls it continuously during the movements.
// The body swings left and right while walking, so the sensors look all around.
// Not too often, because a distance measure can take up to 33 milliseconds.
void lookWhileWalking() {
  static unsigned long last = 0;
  if (millis() - last >= 200) {
    last = millis();
    look();
  }
}


// ---------------- movements ----------------

// Walk one step at a time. Returns false if it stopped because of an obstacle.
bool walkAndLook(int steps) {
  Serial.print(F("Walk for steps "));
  Serial.println(steps);

  forgetObstacles();
  look();

  robot.setDelayHook(lookWhileWalking);
  for (int i = 0; i < steps && !obstacleSeen(); i++) {
    robot.frontyard(1);
  }
  robot.setDelayHook(nullptr);

  robot.home();
  return !obstacleSeen();
}

// Turn towards the free side, until the way is free.
void avoidObstacle() {
  int dir;
  if (obstacleLeft && !obstacleRight) {
    dir = RIGHT;
  } else if (obstacleRight && !obstacleLeft) {
    dir = LEFT;
  } else {
    dir = random(0, 2);   // in front, or on both sides: choose by chance
  }

  Serial.print(F("Obstacle! Turn "));
  Serial.println(dir == LEFT ? F("left") : F("right"));
  mp3.playSong(SOUND_OBSTACLE);

  // make some room to turn
  if (obstacleFront || (obstacleLeft && obstacleRight)) {
    robot.backyard(1);
    robot.home();
  }

  // always turn on the same side, or the robot could get stuck in a corner
  for (int i = 0; i < MAX_TURNS; i++) {
    robot.turn(1, dir);
    robot.home();
    forgetObstacles();
    look();
    if (!obstacleSeen()) return;
  }

  // no way out: go back, the next loop will try again
  Serial.println(F("I'm trapped, go back"));
  mp3.playSong(SOUND_TRAPPED);
  robot.backyard(2);
  robot.home();
}

void funnyMove() {
  Serial.println(F("Funny move"));
  mp3.playSong(FUNNY_SOUNDS[random(0, N_FUNNY_SOUNDS)]);

  switch (random(0, 5)) {
    case 0: robot.swing(6); break;
    case 1: robot.flapping(6); break;
    case 2: robot.upDown(4); break;
    case 3: robot.moonWalkLeft(4); break;
    case 4: robot.moonWalkRight(4); break;
  }
  robot.home();
}


// ---------------- battery ----------------

// If the battery is low the robot stays here: recharge it and switch it on again.
// Note: with the USB cable only, the measure can be low even if the battery is ok.
void checkBattery() {
  double volts = 0;
  for (int i = 0; i < 10; i++) {
    volts += robot.getBatteryLevel();
    delay(5);
  }
  volts = volts / 10;

  Serial.print(F("Battery level is "));
  Serial.println(volts);

  if (volts >= LOW_BATTERY) return;

  Serial.println(F("Low battery, please recharge me"));
  while (true) {
    mp3.playSong(SOUND_LOW_BATTERY);
    // blink for 30 seconds, then complain again
    for (int i = 0; i < 30; i++) {
      robot.indicatorOn();
      delay(500);
      robot.indicatorOff();
      delay(500);
    }
  }
}


// ---------------- random ----------------

// Mix the noise of many readings, to have a different run every time.
// A6 and A7 are not used by the robot (they exist on the Arduino Nano).
unsigned long makeSeed() {
  unsigned long seed = 0;
  for (int i = 0; i < 32; i++) {
    seed = (seed << 1) | (seed >> 31);
    seed ^= analogRead(A6);
    seed ^= analogRead(A7);
    seed ^= analogRead(VOLTAGE_MEASURE_PIN);
    delay(1);
  }
  return seed;
}
