// 10주차: 키보드 입력으로 LED와 DC모터 제어
// 교재 키트: LED D6, DC모터 D9/D10
// 시리얼 모니터: 9600 baud, 새 줄(Newline)
// 입력 예: led 40 / motor 120 / led 0 / motor 0

#define LED 6
#define MOTOR_FWD 9
#define MOTOR_BWD 10

void setup() {
  pinMode(LED, OUTPUT);
  pinMode(MOTOR_FWD, OUTPUT);
  pinMode(MOTOR_BWD, OUTPUT);
  analogWrite(LED, 0);
  analogWrite(MOTOR_FWD, 0);
  analogWrite(MOTOR_BWD, 0);

  Serial.begin(9600);
  Serial.println("Enter: led 0~255 / motor 0~255");
  Serial.println("Value: 0~255 (0 = off), use Newline");
}

void loop() {
  if (Serial.available()) {
    // 공백까지 읽어서 제어할 부품 이름을 가져온다.
    String command = Serial.readStringUntil(' ');

    if (command.equals("led") || command.equals("motor")) {
      // 부품 이름 뒤에 오는 정수를 읽는다.
      long value = Serial.parseInt();
      Serial.readStringUntil('\n');  // 남은 줄바꿈 처리

      if (value < 0 || value > 255) {
        Serial.println("Enter a value from 0 to 255.");
      } else {
        if (command.equals("led")) {
          analogWrite(LED, value);
        } else {
          analogWrite(MOTOR_BWD, 0);
          analogWrite(MOTOR_FWD, value);
        }

        Serial.print(command);
        Serial.print(": ");
        Serial.println(value);
      }
    } else {
      Serial.readStringUntil('\n');
      Serial.println("Use: led 0~255 / motor 0~255");
    }
  }
}
