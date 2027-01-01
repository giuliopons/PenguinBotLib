#include <PenguinBotLib.h>

Penguin robot;

// ordine: piede destro, piede sinistro, gamba destra, gamba sinistra
int posa1[] = { 110, 110, 70, 90 };
int posa2[] = { 90, 90, 70, 70 };
int posa3[] = { 70, 90, 70, 70 };
int posa4[] = { 70, 70, 70, 70 };
int posa5[] = { 70, 70, 70, 110 };
int posa6[] = { 70, 70, 110, 110 };
int posa7[] = { 70, 110, 110, 110 };
int posa8[] = { 110, 110, 110, 110 };

void setup() {
  robot.servoInit();      // legge la calibrazione
  robot.servoAttach();
  robot.setTimeUnit(495);
  robot.homes(1000);      // in piedi, tutti a 90
}

void loop() {
  robot.moveNServos(297, posa1);
  robot.delays(99);
  robot.moveNServos(297, posa2);
  robot.delays(99);
  robot.moveNServos(297, posa3);
  robot.delays(99);
  robot.moveNServos(297, posa4);
  robot.delays(99);
  robot.moveNServos(297, posa5);
  robot.delays(99);
  robot.moveNServos(297, posa6);
  robot.delays(99);
  robot.moveNServos(297, posa7);
  robot.delays(99);
  robot.moveNServos(297, posa8);
  robot.delays(99);
}