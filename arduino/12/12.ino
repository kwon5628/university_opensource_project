// 12주차: p5.js -> 아두이노 핸드셰이킹 (질문 12.3)
// 교재 키트: LED D6, DC모터 D9/D10
// 시작 신호 A -> 값 수신 -> 출력 적용 -> 완료 신호 B

#define LED 6
#define MOTOR_FWD 9
#define MOTOR_BWD 10

const unsigned long START_INTERVAL = 300;
const unsigned long RECEIVE_TIMEOUT = 500;
const int MAX_LINE_LENGTH = 7;  // 두 숫자와 공백: 255 255

bool waitingForFirst = true;
unsigned long lastReceiveMillis = 0;
unsigned long lastActivityMillis = 0;
String receiveLine = "";
bool skipLine = false;

void setup() {
  pinMode(LED, OUTPUT);
  pinMode(MOTOR_FWD, OUTPUT);
  pinMode(MOTOR_BWD, OUTPUT);
  outputControl(0, 0);

  Serial.begin(9600);
  Serial.write('A');
  lastActivityMillis = millis();
}

void loop() {
  unsigned long now = millis();

  // 정상 데이터가 끊기면 출력을 끄고 시작 신호로 돌아간다.
  if (!waitingForFirst && now - lastReceiveMillis >= RECEIVE_TIMEOUT) {
    outputControl(0, 0);
    waitingForFirst = true;
  }

  if (waitingForFirst && now - lastActivityMillis >= START_INTERVAL && Serial.available() == 0) {
    if (receiveLine.length() > 0) {
      skipLine = true;  // 중간에 끊긴 줄은 다음 줄바꿈까지 버린다.
    }
    Serial.write('A');
    lastActivityMillis = now;
  }
}

// 줄바꿈이 도착할 때까지 문자를 모은다.
void serialEvent() {
  lastActivityMillis = millis();
  while (Serial.available() > 0) {
    char received = Serial.read();
    if (received == '\n') {
      if (!skipLine) {
        applyLine();
      }
      receiveLine = "";
      skipLine = false;
    } else if (!skipLine && receiveLine.length() < MAX_LINE_LENGTH) {
      receiveLine += received;
    } else {
      skipLine = true;
    }
  }
}

void applyLine() {
  int space = receiveLine.indexOf(' ');
  if (space < 0) {
    return;
  }

  int motorSpeed = readValue(0, space);
  int ledBrightness = readValue(space + 1, receiveLine.length());
  if (motorSpeed < 0 || ledBrightness < 0) {
    return;
  }

  outputControl(motorSpeed, ledBrightness);
  lastReceiveMillis = millis();
  waitingForFirst = false;
  Serial.write('B');  // 두 값을 모두 적용한 뒤 다음 전송을 요청한다.
}

// 앞뒤 위치 사이에서 숫자 세 자리까지 읽고, 잘못된 값이면 -1을 돌려준다.
int readValue(int start, int end) {
  if (end <= start || end - start > 3) {
    return -1;
  }

  int value = 0;
  for (int i = start; i < end; i++) {
    char digit = receiveLine.charAt(i);
    if (digit < '0' || digit > '9') {
      return -1;
    }
    value = value * 10 + (digit - '0');
  }
  if (value > 255) {
    return -1;
  }
  return value;
}

void outputControl(int speed, int brightness) {
  analogWrite(MOTOR_BWD, 0);
  analogWrite(MOTOR_FWD, speed);
  analogWrite(LED, brightness);
}
