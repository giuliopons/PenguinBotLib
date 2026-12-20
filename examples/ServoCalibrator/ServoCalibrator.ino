/*
 * PenguinBot servo calibration
 *
 * Open the Serial Monitor at 9600 baud and type:
 *   0, 1, 2, 3  -> choose the servo to calibrate
 *   +  or  -    -> adjust the chosen servo by 1 degree
 *                  (you can also type "+++++" and press Enter)
 *   p           -> print all trim values
 *   h           -> move all servos back to 90 degrees
 *   r           -> reset all trim values to 0
 *
 * Trim values are saved in EEPROM, so they are kept
 * even when the robot is switched off.
 */

#include "PenguinBotLib.h"  // lib for robot

Penguin bob;

// Same order used by getTrims(): RR, RL, YR, YL
const char* const servoNames[N_SERVOS] = {
  "Foot right",
  "Foot left",
  "Leg right",
  "Leg left"
};

// Keys the library uses to increase / decrease each servo
const char keyAdd[N_SERVOS] = {BTN_RR_ADD, BTN_RL_ADD, BTN_YR_ADD, BTN_YL_ADD};
const char keySub[N_SERVOS] = {BTN_RR_SUB, BTN_RL_SUB, BTN_YR_SUB, BTN_YL_SUB};

int trims[N_SERVOS];
int selectedServo = -1;

// Declared here because the default value must be known before setup()
void goToHome(int T = 200);

void setup()
{
  Serial.begin(9600);

  bob.servoInit();      // read the trim values saved in EEPROM
  bob.getTrims(trims);
  
  delay(1000);
  goToHome(1000);           // move all servos to 90 degrees, then switch them off
  printTrims();
}

void loop()
{
  // read every character received from the Serial Monitor
  while (Serial.available() > 0) {
    char key = Serial.read();
    if (key == '\n' || key == '\r' || key == ' ') continue;  // ignore line endings
    handleCalibration(key);
  }
}

void printTrims()
{
  Serial.println();
  Serial.println(F("Current trims:"));
  for (int i = 0; i < N_SERVOS; i++) {
    Serial.print(F("  "));
    Serial.print(i);
    Serial.print(F(" "));
    Serial.print(servoNames[i]);
    Serial.print(F(" = "));
    Serial.println(trims[i]);
  }
}

void goToHome(int T)
{
  bob.servoAttach();
  bob.homes(T);
  bob.servoDetach();
}

void handleCalibration(char key)
{
  // servo selection
  if (key >= '0' && key < '0' + N_SERVOS) {
    selectedServo = key - '0';
    Serial.println();
    Serial.print(F("Motor selected: "));
    Serial.print(selectedServo);
    Serial.print(F(" ("));
    Serial.print(servoNames[selectedServo]);
    Serial.println(F(")"));
    Serial.print(F("Current trim: "));
    Serial.println(trims[selectedServo]);
    Serial.println(F("Use + and - until it is straight."));
    return;
  }

  // 1 degree adjustment
  if (key == '+' || key == '-') {
    if (selectedServo < 0) {
      Serial.println(F("First choose a motor (0 foot R, 1 foot L, 2 leg R, 3 leg L)."));
      return;
    }
    // trimServo saves to EEPROM, moves the robot, then switches the servos off
    bob.trimServo(key == '+' ? keyAdd[selectedServo] : keySub[selectedServo]);
    bob.getTrims(trims);

    Serial.print(selectedServo);
    Serial.print(F(" "));
    Serial.print(servoNames[selectedServo]);
    Serial.print(F(": trim = "));
    Serial.println(trims[selectedServo]);

    delay(50);   // keep the robot from moving too fast
    goToHome(50);  // move the servos back to 90 degrees, then switch them off

    return;
  }

  switch (key) {
    case 'p': case 'P':
      printTrims();
      break;

    case 'h': case 'H':
      goToHome();
      Serial.println(F("Servos at home (90°)."));
      break;

    case 'r': case 'R':
      bob.resetTrim();   // clear the values in EEPROM
      bob.servoInit();   // reload them (now all 0)
      bob.getTrims(trims);
      Serial.println(F("Trim reset."));
      printTrims();
      delay(50);
      goToHome();
      break;

    default:
      Serial.print(F("Key '"));
      Serial.print(key);
      Serial.println(F("' not valid. p 0-1-2-3 + - h"));
      break;
  }
}
