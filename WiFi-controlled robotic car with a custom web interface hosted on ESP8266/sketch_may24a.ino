#include <ESP8266WiFi.h>

const char* ssid = "carsuiodfn";
const char* password = "00007777";

WiFiServer server(80);

// Motor driver pins
int IN1 = D1;
int IN2 = D2;
int IN3 = D6;
int IN4 = D7;

// LEDs and buzzer
int backLedPin  = D5;
int frontLedPin = D3;
int buzzerPin   = D4;

void setup() {
  Serial.begin(57600);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(backLedPin, OUTPUT);
  pinMode(frontLedPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  stopCar();
  digitalWrite(backLedPin, LOW);
  digitalWrite(frontLedPin, LOW);
  digitalWrite(buzzerPin, LOW);

  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);

  server.begin();

  Serial.println();
  Serial.println("Robot Car Ready");
  Serial.print("AP IP: ");
  Serial.println(WiFi.softAPIP());
}

void loop() {
  WiFiClient client = server.available();
  if (!client) return;

  String request = client.readStringUntil('\r');
  client.flush();

  if (request.indexOf("/FORWARD") != -1) forward();
  else if (request.indexOf("/BACK") != -1) back();
  else if (request.indexOf("/LEFT") != -1) left();
  else if (request.indexOf("/RIGHT") != -1) right();
  else if (request.indexOf("/STOP") != -1) stopCar();

  else if (request.indexOf("/BACKLEDON") != -1) digitalWrite(backLedPin, HIGH);
  else if (request.indexOf("/BACKLEDOFF") != -1) digitalWrite(backLedPin, LOW);

  else if (request.indexOf("/FRONTLEDON") != -1) digitalWrite(frontLedPin, HIGH);
  else if (request.indexOf("/FRONTLEDOFF") != -1) digitalWrite(frontLedPin, LOW);

  else if (request.indexOf("/ALLLEDON") != -1) {
    digitalWrite(backLedPin, HIGH);
    digitalWrite(frontLedPin, HIGH);
  }
  else if (request.indexOf("/ALLLEDOFF") != -1) {
    digitalWrite(backLedPin, LOW);
    digitalWrite(frontLedPin, LOW);
  }

  else if (request.indexOf("/BUZZON") != -1) digitalWrite(buzzerPin, HIGH);
  else if (request.indexOf("/BUZZOFF") != -1) digitalWrite(buzzerPin, LOW);
  else if (request.indexOf("/BUZZ") != -1) {
    digitalWrite(buzzerPin, HIGH);
    delay(300);
    digitalWrite(buzzerPin, LOW);
  }

  client.println("HTTP/1.1 200 OK");
  client.println("Content-Type: text/html");
  client.println();

  client.println("<html><head><meta name='viewport' content='width=device-width, initial-scale=1'></head><body>");
  client.println("<h1>Robot Car Control</h1>");

  client.println("<a href=\"/FORWARD\"><button style='width:120px;height:50px;'>Forward</button></a><br><br>");
  client.println("<a href=\"/LEFT\"><button style='width:120px;height:50px;'>Left</button></a> ");
  client.println("<a href=\"/STOP\"><button style='width:120px;height:50px;'>Stop</button></a> ");
  client.println("<a href=\"/RIGHT\"><button style='width:120px;height:50px;'>Right</button></a><br><br>");
  client.println("<a href=\"/BACK\"><button style='width:120px;height:50px;'>Back</button></a><br><br>");

  client.println("<h2>Back LED</h2>");
  client.println("<a href=\"/BACKLEDON\"><button style='width:120px;height:50px;'>Back LED ON</button></a> ");
  client.println("<a href=\"/BACKLEDOFF\"><button style='width:120px;height:50px;'>Back LED OFF</button></a><br><br>");

  client.println("<h2>Front LED</h2>");
  client.println("<a href=\"/FRONTLEDON\"><button style='width:120px;height:50px;'>Front LED ON</button></a> ");
  client.println("<a href=\"/FRONTLEDOFF\"><button style='width:120px;height:50px;'>Front LED OFF</button></a><br><br>");

  client.println("<a href=\"/ALLLEDON\"><button style='width:120px;height:50px;'>All LEDs ON</button></a> ");
  client.println("<a href=\"/ALLLEDOFF\"><button style='width:120px;height:50px;'>All LEDs OFF</button></a><br><br>");

  client.println("<h2>Buzzer</h2>");
  client.println("<a href=\"/BUZZ\"><button style='width:120px;height:50px;'>Buzz</button></a> ");
  client.println("<a href=\"/BUZZON\"><button style='width:120px;height:50px;'>Buzzer ON</button></a> ");
  client.println("<a href=\"/BUZZOFF\"><button style='width:120px;height:50px;'>Buzzer OFF</button></a>");

  client.println("</body></html>");
}

void forward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void back() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void left() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void right() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopCar() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}