# PenguinBotLib remake

<img width="983" height="604" alt="image" src="https://github.com/user-attachments/assets/d41a0d6f-004e-40a1-bdab-3d5cbbea474e" />

### Disclaimer
Hi. This library is for educational purposes.
I rewrited the original files of the Elegoo Penguin bot 2.0 kit because I have to teach a robotic course to young beginner students and I need a simple way to start play with the Elegoo kit: for example, I need to make the robot walk, turn, measure distance, etc. with a few commands and the original code is too complex for my students, so I made this Arduino lib.

Please, consider that this code is free and comes as it is and it's only for educational purposes, if any of the libraries reused for this repo violates some rights, please contact me to remove.

The original library for Elegoo Penguin Bot 2.0 is available at this address:
https://www.elegoo.com/blogs/arduino-projects/elegoo-samrt-robot-penguin-bot-tutorial


Some of the things I've changed:

* separated mp3 driver class to `MY1690_16S.cpp` and `MY1690_16S.h`
* removed not used code (functions, variables, defines)
* renamed functions with more correct names (ex: ir is infrared, but in Penguin v.2 there is bluetooth not ir)
* separated most of the code from main `PeguinBot.ino` file to `penguin.cpp` and `penguin.h` which now is a class
* made t (time unit) optional for class methods, to simplify usage
* also changed volume functionalities
* pack everything into an Arduino IDE library, with examples
* added methods to access sensor values (ir, distance and battery)
* added method to turn on and off the light
* the original `PeguinBot.ino` now is an example file and it has all the original functionalities of the original software
* added more examples
* added more sounds
* added `getTrims()` method to read the servo calibration values
* added `setDelayHook()` to run your own code in background while the robot moves
* added `setSteering()` to correct the direction when the robot does not walk straight

## Background tasks during movements (delay hook)

With `setDelayHook(fn)` you can register a function that the library calls continuously while the robot is moving: inside `delays()`, `moveNServos()` and `oscillate()`, so during every movement. Use it for background effects, for example blinking lights, without stopping the robot. Keep the function short and non-blocking (use `millis()`, not `delay()`).

```cpp
void lightsTask() {
  digitalWrite(2, (millis() / 200) % 2);
}

robot.setDelayHook(lightsTask);
```

## Servo calibration (trims)

Each servo has a trim: a correction in degrees (-90..90) added to every position, so that the robot stands straight at 90 degrees. Trims are stored in EEPROM, so they survive power off and are shared by every sketch that uses this library.

* `servoInit()` : loads the trims from EEPROM (call it in `setup()`)
* `trimServo(btn)` : changes one trim by 1 degree, saves it in EEPROM and moves the robot to home position. `btn` is one of `BTN_RR_ADD`, `BTN_RL_ADD`, `BTN_YR_ADD`, `BTN_YL_ADD` (+1) or `BTN_RR_SUB`, `BTN_RL_SUB`, `BTN_YR_SUB`, `BTN_YL_SUB` (-1)
* `resetTrim()` : sets all trims to 0 in EEPROM (call `servoInit()` again to apply)
* `getTrims(trims)` : fills an array of 4 ints with the current trims, in this order: RR (right foot), RL (left foot), YR (right leg), YL (left leg)

```cpp
robot.servoInit();
int trims[N_SERVOS];
robot.getTrims(trims);
Serial.println(trims[3]);   // left leg trim
```

## Direction correction (steering)

If the robot is calibrated but it still drifts to one side, use `setSteering(degrees)` in `setup()`: positive values steer to the right, negative values to the left. Start with small values, for example `0.5`; decimals are allowed. It works with `walk()` (forward only), `frontyard()` and `run()`. It is not saved in EEPROM, because every robot needs its own value.

```cpp
robot.setSteering(-0.5);   // it drifts to the right, so steer to the left
```

## Library files:

* `Penguin` (.h, .cpp) : main library to access the basic movements of the robot and the sensors
* `Oscillator` (.j, .cpp) : Juan Gonzalez-Gomez oscillator library to move servos in sync
* `MY1690_16S` (.h, .cpp) : library to use the mp3/audio functions throught software serial communication
* `NeoSWSerial` (.h, .cpp) : library to perform software serial communication via specific pins, used for audio
* `MsTimer2` (.h, .cpp) : library to handle a timer function to monitor Serial communication between BT and robot throught pins 0,1

## Examples:

* `SensorsCheck.ino` : show the values of sensors
* `Followmode.ino` : follow a near target
* `ObstacleMode.ino` : avoid an obstacle
* `ObstacleModeWithSounds.ino` : avoid an obstacle
* `Walkround.ino` : walk around if there are no obstacles
* `FreeRun.ino` : explore the room: smooth walk, obstacle avoidance, funny moves with sounds and low battery alert
* `PenguinBot.ino`: refactor of the original code with all functionalities
* `WithoutLibs.ino` : an example of accessing servos and sensors without using libs
* `ShyRobot.ino` : a shy robot that tries to avoid you
* `ServoCalibrator.ino` : calibrate the servos (trims) from the Serial Monitor
* `HookDelay.ino` : run a background function (blinking lights) while the robot moves
## Mp3 files note:

The first 7 files are the original mp3 files from Elegoo Kit. The other mp3 come around from the web from r2d2 library (https://www.101soundboards.com/) and some other sound effects from free libraries. Files 35-50 are voice samples (wav).

