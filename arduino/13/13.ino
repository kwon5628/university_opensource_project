// 13주차: 아두이노 ↔ p5.js 핸드셰이킹 (질문 12.9 응용)
// 아두이노 입력: 가변저항 A1, 버튼 D2 / 출력: DC모터 D9·D10, LED D6

#define POT A1
#define BUTTON 2
#define LED 6
#define MOTOR_FWD 9
#define MOTOR_BWD 10

const unsigned long START_INTERVAL = 300;
const unsigned long RECEIVE_TIMEOUT = 500;
const int MAX_LINE_LENGTH = 7;  // "255 255"까지 받는다.

String command = "";
bool discardLine = false;
bool started = false;
unsigned long lastActivity = 0;
unsigned long lastCommand = 0;

// 입출력 핀을 설정하고 통신 시작 신호 A를 보낸다.
void setup() {
  pinMode(POT, INPUT);
  pinMode(BUTTON, INPUT);
  pinMode(LED, OUTPUT);
  pinMode(MOTOR_FWD, OUTPUT);
  pinMode(MOTOR_BWD, OUTPUT);
  setOutputs(0, 0);

  Serial.begin(9600);
  Serial.println('A');
  lastActivity = millis();
}

// 응답을 확인해 통신이 끊기면 출력을 끄고 A를 다시 보낸다.
void loop() {
  unsigned long now = millis();

  if (started && now - lastCommand >= RECEIVE_TIMEOUT) {
    setOutputs(0, 0);
    started = false;
  }

  // 응답이 없으면 A를 다시 보낸다.
  if (!started && now - lastActivity >= START_INTERVAL && Serial.available() == 0) {
    if (command.length() > 0) {
      discardLine = true;
    }
    Serial.println('A');
    lastActivity = now;
  }
}

// 들어온 문자를 줄바꿈까지 모아 제어값 한 줄을 처리한다.
void serialEvent() {
  while (Serial.available() > 0) {
    char received = Serial.read();
    lastActivity = millis();

    if (received == '\n') {
      if (!discardLine) {
        applyCommand();
      }
      command = "";
      discardLine = false;
    } else if (!discardLine && command.length() < MAX_LINE_LENGTH) {
      command += received;
    } else {
      discardLine = true;
    }
  }
}

// 모터와 LED에 제어값을 적용한 뒤 가변저항 값과 버튼 상태를 돌려보낸다.
void applyCommand() {
  int space = command.indexOf(' ');
  if (space < 0) {
    return;
  }

  int motor = readPwm(0, space);
  int brightness = readPwm(space + 1, command.length());
  if (motor < 0 || brightness < 0) {
    return;
  }

  setOutputs(motor, brightness);
  lastCommand = millis();
  started = true;

  // 출력을 적용한 뒤 센서값 두 개를 응답으로 보낸다.
  int potValue = analogRead(POT);
  int buttonValue = digitalRead(BUTTON);
  Serial.print(potValue);
  Serial.print(',');
  Serial.println(buttonValue);
}

// 문자열의 지정 구간을 0~255 정수로 읽고, 범위나 형식이 틀리면 -1을 반환한다.
int readPwm(int start, int end) {
  if (end <= start || end - start > 3) {
    return -1;
  }

  int value = 0;
  for (int i = start; i < end; i++) {
    char digit = command.charAt(i);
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

// DC모터의 정방향 출력과 LED 밝기를 설정한다.
void setOutputs(int motor, int brightness) {
  analogWrite(MOTOR_BWD, 0);
  analogWrite(MOTOR_FWD, motor);
  analogWrite(LED, brightness);
}
