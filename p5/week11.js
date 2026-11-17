// 11주차: 마우스 위치 두 개를 아두이노로 송신
// arduino/11/11.ino의 RECEIVE_MODE와 같은 숫자로 설정
let sendMode = 1;  // 1: 질문 10.7 바이트, 2: 질문 10.8 문자열
let port = new p5.WebSerial();
let connected = false;

function setup() {
  createCanvas(600, 300);
  frameRate(20);
  textSize(18);

  let portButton = createButton("포트 선택");
  portButton.mousePressed(choosePort);
  port.on("portavailable", openPort);
  port.on("open", serialStart);
  port.on("close", serialClose);
  port.getPorts();
}

function draw() {
  background(255);
  fill(0);

  let motorSpeed = 0;
  let ledBrightness = 0;

  // 화면 안을 누르고 있는 동안에만 출력한다.
  if (mouseIsPressed && mouseX >= 0 && mouseX < width && mouseY >= 0 && mouseY < height) {
    motorSpeed = int(map(mouseX, 0, width - 1, 0, 255));
    ledBrightness = int(map(mouseY, 0, height - 1, 0, 255));
    motorSpeed = constrain(motorSpeed, 0, 255);
    ledBrightness = constrain(ledBrightness, 0, 255);
  }

  text("11주차: p5.js → 아두이노", 20, 35);
  text("누른 채 이동: 가로 = 모터, 세로 = LED", 20, 75);
  text("손을 떼면 모터와 LED가 꺼집니다.", 20, 105);
  text("모터 출력: " + motorSpeed, 20, 145);
  text("LED 밝기: " + ledBrightness, 20, 175);

  if (sendMode == 1) {
    text("송신 방식: 바이트 (질문 10.7)", 20, 215);
  } else {
    text("송신 방식: 문자열 (질문 10.8)", 20, 215);
  }

  if (connected) {
    text("포트 연결됨", 20, 255);
    if (sendMode == 1) {
      port.write("A");
      port.write(motorSpeed);
      port.write(ledBrightness);
    } else {
      port.write(motorSpeed + " " + ledBrightness + "\n");
    }
  } else {
    text("아래 포트 선택 버튼을 눌러 주세요.", 20, 255);
  }
}

function choosePort() {
  if (!connected) {
    port.requestPort();
  }
}

function openPort() {
  port.open();  // 교재 라이브러리의 기본 속도는 9600 baud
}

// 포트가 실제로 열리면 통신을 시작한다.
function serialStart() {
  connected = true;
}

// 포트가 닫히면 연결 대기 상태로 돌아간다.
function serialClose() {
  connected = false;
}
