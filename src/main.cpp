#include <Arduino.h>
#include <Joystick.h>

// X, Circle, Square, Triangle, L1, L2, R1, R2, Up, Down, Left, Right, L3, R3
const uint8_t pins[] = {4, 6, 8, 9, 15, 14, 16, 10, 2, 3, 1, 0, 5, 7};
const uint8_t COUNT = sizeof(pins);

// Left X, Left Y, Right X, Right Y
const uint8_t sticks[4] = {A0, A1, A2, A3};
const bool flip[4] = {false, false, false, false};  // true = reverse that axis
const int DEADZONE = 30;
int center[4];

// 14 buttons, no hat, axes: X, Y, Z, Rz
Joystick_ pad(JOYSTICK_DEFAULT_REPORT_ID, JOYSTICK_TYPE_GAMEPAD,
              COUNT, 0,
              true, true, true, false, false, true,
              false, false, false, false, false);

int readStick(uint8_t i) {
  int v = analogRead(sticks[i]) - center[i];
  if (abs(v) < DEADZONE) return 0;
  // stretch each side so a full push reaches -512 or 512
  if (v > 0) v = map(v, DEADZONE, 1023 - center[i], 0, 512);
  else       v = map(v, -center[i], -DEADZONE, -512, 0);
  return flip[i] ? -v : v;
}

void setup() {
  for (uint8_t i = 0; i < COUNT; i++) pinMode(pins[i], INPUT_PULLUP);

  // Find the center. Don't touch the sticks while plugging in!
  for (uint8_t i = 0; i < 4; i++) {
    long sum = 0;
    for (uint8_t n = 0; n < 32; n++) sum += analogRead(sticks[i]);
    center[i] = sum / 32;
    if (center[i] < 300 || center[i] > 723) center[i] = 512;
  }

  pad.setXAxisRange(-512, 512);
  pad.setYAxisRange(-512, 512);
  pad.setZAxisRange(-512, 512);
  pad.setRzAxisRange(-512, 512);
  pad.begin(false);
}

void loop() {
  for (uint8_t i = 0; i < COUNT; i++) {
    pad.setButton(i, digitalRead(pins[i]) == LOW);  // pressed = LOW
  }
  pad.setXAxis(readStick(0));
  pad.setYAxis(readStick(1));
  pad.setZAxis(readStick(2));
  pad.setRzAxis(readStick(3));
  pad.sendState();
  delay(5);
}