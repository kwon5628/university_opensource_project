// 등대 신호 맞추기
let port = new p5.WebSerial();
let boat = [180, 340, 500];
let target = 1;
let lightX = 100;
let message = "화면을 클릭해 포트를 선택하세요.";
let connected = false;
let data = "";
let pot = -1;

function setup() {
  createCanvas(600, 360);
  textSize(16);
  port.on("portavailable", openPort);
  port.on("data", serialEvent);
  port.on("close", serialClose);
}

function draw() {
  background(205, 230, 250);
  noStroke();
  fill(75, 155, 210);
  rect(0, 220, 600, 55);
  fill(255);
  rect(0, 275, 600, 85);

  // 등대와 가변저항으로 움직이는 빛
  fill(220, 80, 65);
  rect(30, 110, 40, 110);
  fill(255);
  rect(30, 145, 40, 35);
  stroke(255, 195, 30);
  strokeWeight(4);
  line(50, 100, lightX, 235);
  noStroke();
  fill(255, 220, 60);
  ellipse(50, 100, 36, 36);
  ellipse(lightX, 235, 60, 24);

  fill(0);
  for (let i = 0; i < boat.length; i++) {
    text(i + 1, boat[i] - 5, 260);
  }
  drawBoat(boat[target], 205);

  fill(0);
  text("등대 신호 맞추기", 20, 32);
  text("숫자 키 1, 2, 3으로 배 위치 선택", 20, 305);
  text(message, 20, 335);
}

// 유형 2 - 입력한 위치에 배 그리기
function drawBoat(x, y) {
  fill(255);
  rect(x - 15, y - 20, 30, 20);
  fill(35, 65, 110);
  arc(x, y, 80, 50, 0, PI);
}

// 유형 4 - 배와 빛의 가로 거리 반환
function getDistance(x1, x2) {
  return dist(x1, 0, x2, 0);
}

// 마우스 이벤트 - 포트 선택
function mousePressed() {
  if (!connected) {
    port.requestPort();
  }
}

// 키보드 이벤트 - 배 위치 변경
function keyPressed() {
  switch (key) {
    case "1":
      target = 0;
      break;
    case "2":
      target = 1;
      break;
    case "3":
      target = 2;
      break;
  }
}

function openPort() {
  port.open();
}

function serialClose() {
  connected = false;
  message = "화면을 클릭해 포트를 선택하세요.";
}

// 질문 12.9 - A로 시작하고 센서값 두 개를 받을 때마다 한 번 답한다.
function serialEvent() {
  while (port.available() > 0) {
    let c = port.readChar();
    if (c == ",") {
      pot = int(data);
      data = "";
    } else if (c == "\n") {
      if (data == "A") {
        port.write("0 0\n");
      } else if (pot >= 0 && pot <= 1023 && (data == "0" || data == "1")) {
        connected = true;
        lightX = int(map(pot, 0, 1023, 100, 560));
        sendSignal(int(data));
      }
      data = "";
      pot = -1;
    } else if (c != "\r") {
      data += c;
    }
  }
}

// 거리와 버튼 상태에 따라 모터 출력과 LED 밝기를 보낸다.
function sendSignal(button) {
  let motor = 0;
  let led = 0;
  if (getDistance(lightX, boat[target]) > 30) {
    message = "가변저항을 돌려 빛을 배 아래에 맞추세요.";
  } else if (button == 1) {
    led = 120;
    message = "버튼을 누르세요.";
  } else {
    motor = 180;
    led = 255;
    message = "신호 전달 성공!";
  }
  port.write(motor + " " + led + "\n");
}
