// 13주차: 아두이노 ↔ p5.js 핸드셰이킹 (질문 12.9 응용)
const REPLY_TIMEOUT = 500;
const BOX_LEFT = 20;
const BOX_RIGHT = 560;
const BOX_TOP = 94;
const BOX_BOTTOM = 250;

let port = new p5.WebSerial();
let connected = false;
let lastDrawMillis = 0;
let lastSendMillis = -1;
let lastSensorMillis = -1;
let potValue = 0;
let buttonValue = 1;
let motorSpeed = 0;
let ledBrightness = 0;

// 캔버스와 포트 선택 버튼을 만들고 시리얼 이벤트를 연결한다.
function setup() {
  createCanvas(580, 320);
  textSize(16);

  let portButton = createButton("포트 선택");
  portButton.mousePressed(choosePort);
  port.on("portavailable", openPort);
  port.on("open", serialStart);
  port.on("close", serialClose);
  port.on("data", serialEvent);
}

// 센서값에 따라 원을 그리고, 받은 값과 보낸 값을 표시한다.
function draw() {
  lastDrawMillis = millis();
  background(255);
  noStroke();
  fill(0);
  text("13주차 아두이노 ↔ p5.js", 20, 28);
  text("가변저항으로 원 좌우 이동 / 버튼을 누르면 원 위로 이동", 20, 54);
  text("상자 안을 누른 채 이동하면 가로는 모터, 세로는 LED 조절", 20, 77);

  noFill();
  stroke(170);
  rect(BOX_LEFT, BOX_TOP, BOX_RIGHT - BOX_LEFT, BOX_BOTTOM - BOX_TOP);
  noStroke();

  if (connected && lastSensorMillis >= 0 && millis() - lastSensorMillis < REPLY_TIMEOUT) {
    let x = map(potValue, 0, 1023, BOX_LEFT + 20, BOX_RIGHT - 20);
    let y = BOX_BOTTOM - 20;
    let buttonText = "뗌";
    if (buttonValue === 0) {
      y = BOX_TOP + 20;
      buttonText = "눌림";
    }

    fill(70, 135, 220);
    ellipse(x, y, 26, 26);
    fill(0);
    text("받은 값  가변저항 " + potValue + " / 버튼 " + buttonText, 20, 276);
  } else {
    fill(0);
    text("센서값 수신 대기", 20, 276);
  }
  text("마지막으로 보낸 값  모터 " + motorSpeed + " / LED " + ledBrightness, 20, 301);
}

// A를 받으면 첫 제어값을 보내고, 이후에는 센서값 한 줄을 받을 때마다 답한다.
function serialEvent() {
  let line = port.readLine();
  let latest = "";
  while (line !== null) {
    latest = line;
    line = port.readLine();
  }

  let waiting = lastSendMillis >= 0 && millis() - lastSendMillis < REPLY_TIMEOUT;
  if (latest === "A") {
    if (!waiting) {
      sendControls();
    }
    return;
  }

  if (!waiting || latest === "") {
    return;
  }

  let values = split(latest, ",");
  if (values.length !== 2) {
    return;
  }

  let pot = int(values[0]);
  if (pot >= 0 && pot <= 1023 && values[0] === "" + pot && (values[1] === "0" || values[1] === "1")) {
    potValue = pot;
    buttonValue = int(values[1]);
    lastSensorMillis = millis();
    sendControls();  // 센서값 한 줄을 받았을 때 한 번만 답한다.
  }
}

// 상자 안을 누른 마우스 위치로 모터와 LED 값을 보내고, 손을 떼면 0을 보낸다.
function sendControls() {
  motorSpeed = 0;
  ledBrightness = 0;

  // 화면 갱신이 멈추면 이전 마우스 값 대신 0을 보낸다.
  if (millis() - lastDrawMillis < REPLY_TIMEOUT && mouseIsPressed &&
      mouseX >= BOX_LEFT && mouseX <= BOX_RIGHT && mouseY >= BOX_TOP && mouseY <= BOX_BOTTOM) {
    motorSpeed = int(map(mouseX, BOX_LEFT, BOX_RIGHT, 0, 255));
    ledBrightness = int(map(mouseY, BOX_TOP, BOX_BOTTOM, 0, 255));
  }

  lastSendMillis = millis();
  port.write(motorSpeed + " " + ledBrightness + "\n");
}

// 포트가 연결되지 않았을 때 포트 선택 창을 연다.
function choosePort() {
  if (!connected) {
    port.requestPort();
  }
}

// 이전 수신 데이터를 지우고 선택한 포트를 9600 baud로 연다.
function openPort() {
  if (!connected) {
    port.clear();
    port.open();
  }
}

// 포트가 실제로 열리면 통신을 시작한다.
function serialStart() {
  connected = true;
  lastSendMillis = -1;
  lastSensorMillis = -1;
  motorSpeed = 0;
  ledBrightness = 0;
}

// 포트가 닫히면 연결 대기 상태로 돌아간다.
function serialClose() {
  connected = false;
}
