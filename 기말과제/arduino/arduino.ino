// 등대 신호 맞추기 - 질문 12.9 양방향 핸드셰이킹
#define POT A1
#define BUTTON 2
#define LED 6
#define MOTOR_FWD 9
#define MOTOR_BWD 10

unsigned long lastTime = 0;

void setup() {
  pinMode(POT, INPUT);
  pinMode(BUTTON, INPUT);
  pinMode(LED, OUTPUT);
  pinMode(MOTOR_FWD, OUTPUT);
  pinMode(MOTOR_BWD, OUTPUT);
  digitalWrite(MOTOR_BWD, LOW);
  Serial.begin(9600);
  Serial.println('A');
}

// 통신이 끊기면 출력을 끄고 시작 신호를 다시 보낸다.
void loop() {
  if (millis() - lastTime >= 500) {
    analogWrite(MOTOR_FWD, 0);
    analogWrite(LED, 0);
    Serial.println('A');
    lastTime = millis();
  }
}

// 모터와 LED 값을 적용한 뒤 가변저항과 버튼 값을 보낸다.
void serialEvent() {
  int motor = Serial.parseInt();
  int led = Serial.parseInt();
  if (Serial.read() == '\n') {
    analogWrite(MOTOR_FWD, motor);
    analogWrite(LED, led);
    Serial.print(analogRead(POT));
    Serial.print(',');
    Serial.println(digitalRead(BUTTON));
    lastTime = millis();
  }
}
