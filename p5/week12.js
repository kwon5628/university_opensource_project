// 12주차: p5.js -> 아두이노 핸드셰이킹 (질문 12.3)
// arduino/12/12.ino와 함께 사용한다.
const REPLY_TIMEOUT = 500;
let port = new p5.WebSerial();
let connected = false;
let lastDrawMillis = 0;
let motorSpeed = 0;
let ledBrightness = 0;
let waitingForB = false;
let lastSendMillis = 0;
let lastSignal = "대기 중";
let sendCount = 0;

function setup() {
  createCanvas(600, 330);
  frameRate(20);
  textSize(18);

  let portButton = createButton("포트 선택");
  portButton.mousePressed(choosePort);
  port.on("portavailable", openPort);
  port.on("open", serialStart);
  port.on("close", serialClose);
  port.on("data", serialEvent);
  port.getPorts();
}

function draw() {
  lastDrawMillis = millis();
  updateValues();
  background(255);
  fill(0);

  text("12주차: p5.js → 아두이노 핸드셰이킹", 20, 35);
  text("누른 채 이동: 가로 = 모터, 세로 = LED", 20, 75);
  text("손을 떼면 모터와 LED가 꺼집니다.", 20, 105);
  text("모터 출력: " + motorSpeed, 20, 145);
  text("LED 밝기: " + ledBrightness, 20, 175);

  if (connected) {
    text("포트 연결됨", 20, 295);
  } else {
    text("아래 포트 선택 버튼을 눌러 주세요.", 20, 295);
  }

  text("받은 신호: " + lastSignal + " (A: 시작, B: 처리 완료)", 20, 215);
  text("전송 횟수: " + sendCount, 20, 250);
}

function updateValues() {
  motorSpeed = 0;
  ledBrightness = 0;

  // 화면 갱신이 멈추면 이전 마우스 값 대신 0을 보낸다.
  if (millis() - lastDrawMillis < REPLY_TIMEOUT && mouseIsPressed &&
      mouseX >= 0 && mouseX < width && mouseY >= 0 && mouseY < height) {
    motorSpeed = int(map(mouseX, 0, width - 1, 0, 255));
    ledBrightness = int(map(mouseY, 0, height - 1, 0, 255));
    motorSpeed = constrain(motorSpeed, 0, 255);
    ledBrightness = constrain(ledBrightness, 0, 255);
  }
}

function serialEvent() {
  // 여러 신호가 같이 도착하면 버퍼에서 마지막 A 또는 B를 확인한다.
  let signal = "";
  while (port.available() > 0) {
    let received = port.readChar();
    if (received === "A" || received === "B") {
      signal = received;
    }
  }

  let now = millis();
  if (waitingForB && now - lastSendMillis >= REPLY_TIMEOUT) {
    waitingForB = false;  // 응답이 끊기면 새 A를 기다린다.
  }

  // 처음에는 A로 한 번, 그 뒤에는 이전 데이터에 대한 B로 한 번 보낸다.
  if ((signal === "A" && !waitingForB) || (signal === "B" && waitingForB)) {
    updateValues();
    waitingForB = true;
    lastSendMillis = now;
    lastSignal = signal;
    sendCount++;
    port.write(motorSpeed + " " + ledBrightness + "\n");
  }
}

function choosePort() {
  if (!connected) {
    port.requestPort();
  }
}

function openPort() {
  if (connected) {
    return;
  }
  port.clear();
  port.open();  // 교재 라이브러리의 기본 속도는 9600 baud
}

// 포트가 실제로 열리면 통신을 시작한다.
function serialStart() {
  connected = true;
  waitingForB = false;
  lastSignal = "대기 중";
  sendCount = 0;
}

// 포트가 닫히면 연결 대기 상태로 돌아간다.
function serialClose() {
  connected = false;
}
