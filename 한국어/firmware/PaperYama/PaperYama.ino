// 염라대왕 파쇄기 v3g (감속 100:1) / Arduino Uno / 초음파 센서 + 스텝모터만 쓴다
//
// 손바닥으로 조종한다 (버튼, LED 없음)
//   눈앞 15cm 안에 손을 대면 : 앞으로 돈다
//   손을 뒤로 빼면           : 처음 댄 거리보다 멀어진 만큼 빨라진다 (10cm 더 멀면 가장 빠름)
//   손을 치우면              : 앞으로 돈 적이 있을 때만, 천천히 거꾸로 돌고 멈춘다
//   그냥 기다릴 때           : 모터 꺼짐
//   끄려면 전원을 뽑는다
//
// 배선
//   HC-SR04    TRIG - D6, ECHO - D7, VCC - 5V, GND - GND
//   ULN2003    IN1~IN4 - D8~D11, 전원은 따로 5V 1A 이상, GND 는 Uno 와 연결

const byte TRIG = 6, ECHO = 7;
const byte COIL[4] = {8, 9, 10, 11};
const byte SEQ[4] = {B0011, B0110, B1100, B1001};

// ---- 바꿔도 되는 값 ----
const bool REVERSE = false;               // 앞뒤가 반대로 돌면 true
const unsigned int STEP_US = 2500;        // 기본 속도. 모터가 떨기만 하고 안 돌면 값을 키우기
const unsigned int FAST_US = 2000;        // 가장 빠를 때. 작을수록 빠르지만 힘이 빠진다
const unsigned int REV_US = 4000;         // 거꾸로 돌 때 (천천히)
const unsigned long REV_MS = 30000;       // 거꾸로 도는 시간 30초
const int NEAR_CM = 15, MIN_CM = 4;       // 15cm 안이면 시작. 4cm 미만은 구슬발, 콧수염으로 보고 무시
const int FAR_CM = 10;                    // 처음 거리보다 이만큼 멀어지면 가장 빠름
const int LOSE_CM = 30;                   // 도는 동안 이보다 멀면 손을 치운 것으로 본다
const byte HITS = 4;                      // 연속 4번(약 0.4초) 보여야 시작: 지나가는 것은 무시
const byte LOST = 5;                      // 연속 5번(약 0.5초) 안 보여야 손을 치운 것으로 본다
const bool DEBUG = true;                  // 시리얼 모니터(115200)에 상태, 거리, 속도를 찍는다

enum { WAIT, FWD, REV };
byte mode = WAIT;
bool wentForward = false;                 // 앞으로 돈 기록. 이것이 있어야 거꾸로 돈다
byte phase = 0, hits = 0, miss = 0;
int firstCm = 0, avg8 = 0, lastCm = 999;  // 처음 댄 거리, 고른 거리(8배), 방금 잰 거리
unsigned int stepUs = STEP_US;
unsigned long lastPing = 0, revAt = 0, lastPrint = 0;

void coils(byte m) { for (byte i = 0; i < 4; i++) digitalWrite(COIL[i], (m >> i) & 1); }
void rest() { mode = WAIT; wentForward = false; coils(0); }   // 코일을 끄므로 모터가 뜨거워지지 않는다

int readCm() {                            // 안 보이면 999
  digitalWrite(TRIG, LOW);  delayMicroseconds(3);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  unsigned long us = pulseIn(ECHO, HIGH, 6000);        // 약 1m 까지만 기다림
  int cm = us / 58;
  return (us && cm >= MIN_CM) ? cm : 999;
}

void look() {                             // 0.1초마다 눈으로 본다
  if (millis() - lastPing < 100) return;
  lastPing = millis();
  int cm = lastCm = readCm();
  hits = (cm < NEAR_CM) ? min(hits + 1, 200) : 0;
  miss = (cm > LOSE_CM) ? min(miss + 1, 200) : 0;

  if (mode != FWD && hits >= HITS) {      // 손을 댔다: 앞으로
    mode = FWD; wentForward = true;
    firstCm = cm; avg8 = cm * 8; stepUs = STEP_US; miss = 0;
  } else if (mode == FWD && miss >= LOST) {   // 손을 치웠다: 앞으로 돈 기록이 있으니 거꾸로
    mode = REV; revAt = millis(); hits = 0;
  } else if (mode == FWD && cm <= LOSE_CM) {  // 손이 멀어진 만큼 빠르게
    avg8 += (cm * 8 - avg8) / 4;              // 값이 튀지 않게 고른다
    long far = constrain((avg8 + 4) / 8 - firstCm, 0, FAR_CM);
    stepUs = STEP_US - (long)(STEP_US - FAST_US) * far / FAR_CM;
  }
}

void turn(bool forward, unsigned int us) {    // 모터 한 스텝
  phase = (phase + ((forward != REVERSE) ? 1 : 3)) & 3;
  coils(SEQ[phase]);
  delayMicroseconds(us);
}

void report() {                           // 0.5초마다 한 줄: 상태 거리 속도
  if (!DEBUG || millis() - lastPrint < 500) return;
  lastPrint = millis();
  Serial.print(mode == FWD ? F("앞 ") : mode == REV ? F("뒤 ") : F("쉼 "));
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
