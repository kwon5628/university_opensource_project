// 11주차: p5.js에서 두 개의 값을 받아 DC모터와 LED 제어
// 교재 키트: LED D6, DC모터 D9/D10
// p5/week11.js의 sendMode와 RECEIVE_MODE를 같은 숫자로 설정

#define RECEIVE_MODE 1  // 1: 질문 10.7 바이트, 2: 질문 10.8 문자열
#define LED 6
#define MOTOR_FWD 9
#define MOTOR_BWD 10

unsigned long lastReceiveMillis = 0;

void setup() {
  pinMode(LED, OUTPUT);
  pinMode(MOTOR_FWD, OUTPUT);
  pinMode(MOTOR_BWD, OUTPUT);
  outputControl(0, 0);
  Serial.begin(9600);
}

void loop() {
  long motorSpeed = -1;
  long ledBrightness = -1;

  if (RECEIVE_MODE == 1) {
    // 질문 10.7: 시작 문자 A + 모터 출력 1바이트 + 밝기 1바이트
    if (Serial.available() >= 3 && Serial.read() == 'A') {
      motorSpeed = Serial.read();
      ledBrightness = Serial.read();
    }
  } else {
    // 질문 10.8: "120 40\n"처럼 두 정수가 들어 있는 문자열
    if (Serial.available()) {
      motorSpeed = Serial.parseInt();
      ledBrightness = Serial.parseInt();
      Serial.readStringUntil('\n');
    }
  }

  if (motorSpeed >= 0 && motorSpeed <= 255 && ledBrightness >= 0 && ledBrightness <= 255) {
    outputControl(motorSpeed, ledBrightness);
    lastReceiveMillis = millis();
  }

  // 송신이 끊기면 모터와 LED 끄기
  if (millis() - lastReceiveMillis > 500) {
    outputControl(0, 0);
  }
}

void outputControl(int speed, int brightness) {
  analogWrite(MOTOR_BWD, 0);
  analogWrite(MOTOR_FWD, speed);
  analogWrite(LED, brightness);
}
