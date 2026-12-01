
#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "ESP32-MOTOR";
const char* password = "12345678";

WebServer server(80);

#define ENA 25
#define IN1 26
#define IN2 27

int speedValue = 0;
String motorDirection = "stop";

void motorControl() {
  String action = server.arg("action");

  if (action == "forward") {
    motorDirection = "forward";
  }
  else if (action == "reverse") {
    motorDirection = "reverse";
  }
  else if (action == "stop") {
    motorDirection = "stop";
    speedValue = 0;
  }
  else if (action == "speed") {
    speedValue = constrain(server.arg("value").toInt(), 0, 100);
  }

  if (motorDirection == "forward") {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
  }
  else if (motorDirection == "reverse") {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
  }
  else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
  }

  ledcWrite(ENA, map(speedValue, 0, 100, 0, 255));

  server.send(200, "text/plain", "OK");
}

void handleRoot() {
  String page = R"rawliteral(
  <!DOCTYPE html>
  <html>
  <head>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <title>ESP32 Motor Controller</title>

    <style>
      body {
        background: #101827;
        color: white;
        text-align: center;
        font-family: Arial;
        padding: 20px;
      }

      .box {
        background: #1e293b;
        padding: 25px;
        border-radius: 15px;
        max-width: 400px;
        margin: auto;
      }

      button {
        padding: 15px 20px;
        margin: 8px;
        border: none;
        border-radius: 10px;
        font-size: 16px;
        cursor: pointer;
      }

      input {
        width: 95%;
        accent-color: #22c55e;
      }

      .stop {
        background: #ef4444;
        color: white;
        width: 90%;
      }

      .forward {
        background: #22c55e;
        color: white;
      }

      .reverse {
        background: #3b82f6;
        color: white;
      }
    </style>
  </head>

  <body>

    <h2>ESP32 MOTOR CONTROL</h2>

    <div class="box">

      <h3>Motor Speed</h3>

      <h1><span id="val">0</span>%</h1>

      <input
        type="range"
        min="0"
        max="100"
        value="0"
        oninput="setSpeed(this.value)"
      >

      <br><br>

      <button class="forward" onclick="send('forward')">
        FORWARD
      </button>

      <button class="reverse" onclick="send('reverse')">
        REVERSE
      </button>

      <br><br>

      <button class="stop" onclick="send('stop')">
        STOP
      </button>

    </div>

    <script>

      function send(action) {
        fetch('/motor?action=' + action);
      }

      let timer;

      function setSpeed(value) {
        document.getElementById('val').innerText = value;

        clearTimeout(timer);

        timer = setTimeout(() => {
          fetch('/motor?action=speed&value=' + value);
        }, 40);
      }

    </script>

  </body>
  </html>
  )rawliteral";

  server.send(200, "text/html", page);
}

void setup() {

  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  ledcAttach(ENA, 5000, 8);
  ledcWrite(ENA, 0);

  WiFi.softAP(ssid, password);

  Serial.println("WiFi Started!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/motor", motorControl);

  server.begin();

  Serial.println("Motor Controller Ready!");
}

void loop() {
  server.handleClient();
}
