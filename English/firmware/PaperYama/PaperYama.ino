// King Yama paper shredder v3g (100:1 reduction) / Arduino Uno / ultrasonic sensor + stepper motor only
//
// Controlled with your palm (no buttons, no LEDs)
//   Hold a hand within 15 cm of the eyes : runs forward
//   Pull the hand back                   : speeds up by how far it moved from the first distance (fastest at +10 cm)
//   Take the hand away                   : only if it has run forward, turns back slowly and then stops
//   Just waiting                         : motor off
//   To switch it off, unplug the power
//
// Wiring
//   HC-SR04    TRIG - D6, ECHO - D7, VCC - 5V, GND - GND
//   ULN2003    IN1~IN4 - D8~D11, separate 5V supply of 1A or more, GND tied to the Uno

const byte TRIG = 6, ECHO = 7;
const byte COIL[4] = {8, 9, 10, 11};
const byte SEQ[4] = {B0011, B0110, B1100, B1001};

// ---- Values you may change ----
const bool REVERSE = false;               // set to true if forward and backward are swapped
const unsigned int STEP_US = 2500;        // normal speed. Raise it if the motor only buzzes and does not turn
const unsigned int FAST_US = 2000;        // top speed. Smaller is faster but weaker
const unsigned int REV_US = 4000;         // when turning back (slow)
const unsigned long REV_MS = 30000;       // how long it turns back: 30 s
const int NEAR_CM = 15, MIN_CM = 4;       // starts within 15 cm. Under 4 cm is the bead curtain or mustache, so ignore it
const int FAR_CM = 10;                    // this much farther than the first distance = top speed
const int LOSE_CM = 30;                   // while running, farther than this counts as hand gone
const byte HITS = 4;                      // must be seen 4 times in a row (about 0.4 s) to start: ignores passers-by
const byte LOST = 5;                      // must be missed 5 times in a row (about 0.5 s) to count as hand gone
const bool DEBUG = true;                  // prints state, distance and speed to the Serial Monitor (115200)

enum { WAIT, FWD, REV };
byte mode = WAIT;
bool wentForward = false;                 // it has run forward. Without this it never turns back
byte phase = 0, hits = 0, miss = 0;
int firstCm = 0, avg8 = 0, lastCm = 999;  // first distance, smoothed distance (x8), latest distance
unsigned int stepUs = STEP_US;
unsigned long lastPing = 0, revAt = 0, lastPrint = 0;

void coils(byte m) { for (byte i = 0; i < 4; i++) digitalWrite(COIL[i], (m >> i) & 1); }
void rest() { mode = WAIT; wentForward = false; coils(0); }   // coils off, so the motor does not get hot

int readCm() {                            // 999 when nothing is seen
  digitalWrite(TRIG, LOW);  delayMicroseconds(3);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  unsigned long us = pulseIn(ECHO, HIGH, 6000);        // waits for about 1 m at most
  int cm = us / 58;
  return (us && cm >= MIN_CM) ? cm : 999;
}

void look() {                             // looks every 0.1 s
  if (millis() - lastPing < 100) return;
  lastPing = millis();
  int cm = lastCm = readCm();
  hits = (cm < NEAR_CM) ? min(hits + 1, 200) : 0;
  miss = (cm > LOSE_CM) ? min(miss + 1, 200) : 0;

  if (mode != FWD && hits >= HITS) {      // hand is there: go forward
    mode = FWD; wentForward = true;
    firstCm = cm; avg8 = cm * 8; stepUs = STEP_US; miss = 0;
  } else if (mode == FWD && miss >= LOST) {   // hand is gone: it has run forward, so turn back
    mode = REV; revAt = millis(); hits = 0;
  } else if (mode == FWD && cm <= LOSE_CM) {  // the farther the hand, the faster
    avg8 += (cm * 8 - avg8) / 4;              // smooth out jumps
    long far = constrain((avg8 + 4) / 8 - firstCm, 0, FAR_CM);
    stepUs = STEP_US - (long)(STEP_US - FAST_US) * far / FAR_CM;
  }
}

void turn(bool forward, unsigned int us) {    // one motor step
  phase = (phase + ((forward != REVERSE) ? 1 : 3)) & 3;
  coils(SEQ[phase]);
  delayMicroseconds(us);
}

void report() {                           // one line every 0.5 s: state, distance, speed
  if (!DEBUG || millis() - lastPrint < 500) return;
  lastPrint = millis();
  Serial.print(mode == FWD ? F("FWD ") : mode == REV ? F("REV ") : F("IDLE "));
  Serial.print(lastCm); Serial.print(F("cm "));
  Serial.println(mode == FWD ? stepUs : mode == REV ? REV_US : 0);
}

void setup() {
  pinMode(TRIG, OUTPUT); pinMode(ECHO, INPUT);
  for (byte i = 0; i < 4; i++) pinMode(COIL[i], OUTPUT);
  if (DEBUG) Serial.begin(115200);
  rest();
}

void loop() {
  look();
  report();
  if (mode == FWD) turn(true, stepUs);
  else if (mode == REV) {
    if (!wentForward || millis() - revAt >= REV_MS) rest();
    else turn(false, REV_US);
  }
}
