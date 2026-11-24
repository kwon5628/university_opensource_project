// 12주차: p5.js -> 아두이노 핸드셰이킹 (질문 12.3)
// 교재 키트: LED D6, DC모터 D9/D10
// 시작 신호 A -> 값 수신 -> 출력 적용 -> 완료 신호 B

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
  pinMode(LED, OUTPUT);
  pinMode(MOTOR_FWD, OUTPUT);
  pinMode(MOTOR_BWD, OUTPUT);
  outputControl(0, 0);

  Serial.begin(9600);
  Serial.write('A');
  lastActivityMillis = millis();
}

// 정상 수신이 끊기면 출력을 끄고 A부터 다시 시작한다.
void loop() {
  unsigned long now = millis();
  if (started && now - lastReceiveMillis >= RECEIVE_TIMEOUT) {
    outputControl(0, 0);
    started = false;
  }

  if (!started && now - lastActivityMillis >= START_INTERVAL && Serial.available() == 0) {
    if (field == 1 || digits > 0) {
      valid = false;  // 중간에 끊긴 줄은 줄바꿈까지 무시한다.
    }
    Serial.write('A');
    lastActivityMillis = now;
  }
}

// "120 40\n"에서 공백 앞뒤의 숫자를 따로 모은다.
void serialEvent() {
  char c = Serial.read();
  lastActivityMillis = millis();

  if (c == '\n') {
    if (valid && field == 1 && digits > 0) {
      outputControl(values[0], values[1]);
      lastReceiveMillis = millis();
      started = true;
      Serial.write('B');  // 두 값을 적용한 뒤에만 다음 전송을 요청한다.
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

// DC모터의 방향과 출력, LED 밝기를 함께 설정한다.
void outputControl(int speed, int brightness) {
  analogWrite(MOTOR_BWD, 0);
  analogWrite(MOTOR_FWD, speed);
  analogWrite(LED, brightness);
}
