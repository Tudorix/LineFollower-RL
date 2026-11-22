#include "web.h"
#include "motors.h"
#include "pid.h"
#include "settings.h"
#include "rl_control.h"

#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "Turtle-Control";
const char* password = "turtle123";

WebServer server(80);

String page() {
  return R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <style>
    body {
      background: #111;
      color: white;
      font-family: Arial;
      text-align: center;
      padding-top: 40px;
    }

    button {
      width: 180px;
      padding: 18px;
      margin: 10px;
      font-size: 22px;
      border: none;
      border-radius: 12px;
    }

    .start {
      background: #2ecc71;
    }

    .stop {
      background: #e74c3c;
      color: white;
    }
  </style>
</head>

<body>

<h1>Turtle Control</h1>

<button class="start" onclick="fetch('/start')">
START
</button>

<br>

<button class="stop" onclick="fetch('/stop')">
STOP
</button>

<h3>Mode: <span id="modeLabel">PID</span></h3>

Kp:
<input id="kp" type="number" step="0.1" value="30">

<br><br>

Ki:
<input id="ki" type="number" step="0.1" value="0">

<br><br>

Kd:
<input id="kd" type="number" step="0.1" value="10">

<br><br>
Speed:
<input id="speed"
       type="number"
       min="0"
       max="255"
       oninput="updateVoltage()"
       value="160">

<span id="voltage">0.00 V</span>

<br><br>
<button onclick="applyPID()">Apply</button>

<script>
function loadPID() {
  fetch("/pid/get")
    .then(r => r.json())
    .then(data => {
      document.getElementById("kp").value = data.kp;
      document.getElementById("ki").value = data.ki;
      document.getElementById("kd").value = data.kd;
      document.getElementById("speed").value = data.speed;
      document.getElementById("cm").innerText = data.mode;
      

      updateVoltage();
    });
}

window.addEventListener("load", loadPID);
</script>

<script>
function applyPID() {

  fetch(
    "/pid/set" +
    "?kp=" + kp.value +
    "&ki=" + ki.value +
    "&kd=" + kd.value +
    "&speed=" + speed.value
  );

}
</script>

<script>
function updateVoltage() {
  let pwm = Number(document.getElementById("speed").value);
  let batteryVoltage = 8.4;

  let volts = pwm / 255.0 * batteryVoltage;

  document.getElementById("voltage").innerText =
    volts.toFixed(2) + " V";
}

updateVoltage();
</script>

</body>
</html>
)rawliteral";
}

void setupWeb() {
  WiFi.softAP(ssid, password);

  Serial.println();
  Serial.println("Turtle WiFi started");
  Serial.print("IP: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", []() {
    server.send(200, "text/html", page());
  });

  server.on("/start", []() {
    start_run();
    server.send(200, "text/plain", "Started");
  });

  server.on("/stop", []() {
    stop_run();

    server.send(200, "text/plain", "Stopped");
  });

  server.on("/pid/set",[](){
    Serial.println("Got it!");
    float kp = server.arg("kp").toFloat();
    float ki = server.arg("ki").toFloat();
    float kd = server.arg("kd").toFloat();
    int speed = server.arg("speed").toInt();
    setPID(kp,ki,kd,speed);
    setSpeed(speed);
    // Save the values
    savePID(kp,ki,kd,speed);
    server.send(200, "text/plain", "OK");
  });

  server.on("/pid/get", []() {
    String json = "{";
    json += "\"kp\":" + String(getKp());
    json += ",\"ki\":" + String(getKi());
    json += ",\"kd\":" + String(getKd());
    json += ",\"speed\":" + String(getSpeed());
    
    float run_mode = getMode();
    if (run_mode == 1) {
      json += ",\"mode\":\"Mode: PID\"";
    } 
    else if (run_mode == 0) {
      json += ",\"mode\":\"Mode: Unset\"";
    } 
    else {
      json += ",\"mode\":\"Mode: RL\"";
    }
    
    json += "}";

    server.send(200, "application/json", json);
  });

  server.begin();
}

void handleWeb() {
  server.handleClient();
}
