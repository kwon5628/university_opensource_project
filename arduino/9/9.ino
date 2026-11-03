// 9주차: 비트 세트, 리셋, 검사, 반전
// 버튼 D2, 가변저항 A1, LED D6/D7/D8/D12
// 버튼: 원본 -> 1번 비트 세트 -> 리셋 -> 반전
// 비트 번호는 0부터 시작하므로 1번 비트는 D7 LED에 해당

#define BUTTON 2
#define POT A1
#define BRIGHTNESS 1  // 0~5, 숫자가 클수록 밝아짐

int leds[] = { 6, 7, 8, 12 };
int mode = 0;
int prevButton = HIGH;
int buttonState = HIGH;
unsigned long lastButtonMillis = 0;
unsigned long lastPrintMillis = 0;

void setup() {
  pinMode(BUTTON, INPUT);
  pinMode(POT, INPUT);
  for (int i = 0; i < 4; i++) {
    pinMode(leds[i], OUTPUT);
    digitalWrite(leds[i], LOW);
  }
  Serial.begin(9600);
  Serial.println("0: original, 1: set, 2: reset, 3: invert");
}

void loop() {
  unsigned long now = millis();
  int reading = digitalRead(BUTTON);

  if (reading != prevButton) {
    lastButtonMillis = now;
  }
  if (now - lastButtonMillis >= 30 && reading != buttonState) {
    buttonState = reading;
    if (buttonState == LOW) {
      mode++;
      if (mode > 3) {
        mode = 0;
      }
    }
  }
  prevButton = reading;

  // 0~1023의 상위 4비트를 가져와 0~15로 만든다.
  int original = analogRead(POT) >> 6;
  int result = original;

  switch (mode) {
    case 0:
      break;
    case 1:
      result |= 0x02;   // 세트: 1번 비트를 1로
      break;
    case 2:
      result &= ~0x02;  // 리셋: 1번 비트를 0으로
      break;
    case 3:
      result ^= 0x02;   // 반전: 1번 비트의 0과 1을 뒤집기
      break;
  }

  // 5ms 중 BRIGHTNESS ms만 켜서 LED 밝기를 낮춘다.
  for (int i = 0; i < 4; i++) {
    int mask = 1 << i;
    if ((result & mask) && (now % 5 < BRIGHTNESS)) {
      digitalWrite(leds[i], HIGH);
    } else {
      digitalWrite(leds[i], LOW);
    }
  }

  // 시리얼 모니터에서 원본과 결과를 2진수로 비교
  if (now - lastPrintMillis >= 200) {
    lastPrintMillis = now;
    Serial.print("mode: ");
    Serial.print(mode);
    Serial.print("  original: ");
    Serial.print(original, BIN);
    Serial.print("  result: ");
    Serial.println(result, BIN);
  }
}
