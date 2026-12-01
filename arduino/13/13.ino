// 13주차: 아두이노 ↔ p5.js 핸드셰이킹 (질문 12.9 응용)
// 아두이노 입력: 가변저항 A1, 버튼 D2 / 출력: DC모터 D9·D10, LED D6

#define POT A1
#define BUTTON 2
#define LED 6
#define MOTOR_FWD 9
#define MOTOR_BWD 10

const unsigned long START_INTERVAL = 300;
const unsigned long RECEIVE_TIMEOUT = 500;

boolean started = false;
unsigned long lastReceiveMillis = 0;
unsigned long lastActivityMillis = 0;

int values[2] = { 0, 0 };  // 모터 출력, LED 밝기
int field = 0;
int digits = 0;
boolean valid = true;

// 입출력 핀을 설정하고 시작 신호 A를 보낸다.
void setup() {
  pinMode(POT, INPUT);
  pinMode(BUTTON, INPUT);
  pinMode(LED, OUTPUT);
  pinMode(MOTOR_FWD, OUTPUT);
  pinMode(MOTOR_BWD, OUTPUT);
  setOutputs(0, 0);

  Serial.begin(9600);
  Serial.println('A');
  lastActivityMillis = millis();
}

// 정상 수신이 끊기면 출력을 끄고 A부터 다시 시작한다.
void loop() {
  unsigned long now = millis();
  if (started && now - lastReceiveMillis >= RECEIVE_TIMEOUT) {
    setOutputs(0, 0);
    started = false;
  }

  if (!started && now - lastActivityMillis >= START_INTERVAL && Serial.available() == 0) {
    if (field == 1 || digits > 0) {
      valid = false;  // 중간에 끊긴 줄은 줄바꿈까지 무시한다.
    }
    Serial.println('A');
    lastActivityMillis = now;
  }
}

// "120 40\n"에서 공백 앞뒤의 숫자를 따로 모은다.
void serialEvent() {
  char c = Serial.read();
  lastActivityMillis = millis();

  if (c == '\n') {
    if (valid && field == 1 && digits > 0) {
      setOutputs(values[0], values[1]);
      lastReceiveMillis = millis();
      started = true;
      // 가변저항 값과 버튼 상태가 다음 전송을 요청하는 응답이다.
      Serial.print(analogRead(POT));
      Serial.print(',');
      Serial.println(digitalRead(BUTTON));
    }

    // 다음 줄을 받을 준비
    values[0] = 0;
    values[1] = 0;
    field = 0;
    digits = 0;
    valid = true;
  } else if (c == ' ' && field == 0 && digits > 0) {
    field = 1;
    digits = 0;
  } else if (c >= '0' && c <= '9' && digits < 3) {
    values[field] = values[field] * 10 + (c - '0');
    digits++;
    if (values[field] > 255) {
      valid = false;
    }
  } else {
    valid = false;
  }
}

// DC모터의 정방향 출력과 LED 밝기를 설정한다.
void setOutputs(int motor, int brightness) {
  analogWrite(MOTOR_BWD, 0);
  analogWrite(MOTOR_FWD, motor);
  analogWrite(LED, brightness);
}
