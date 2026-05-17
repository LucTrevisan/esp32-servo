/*
  ESP32 Servo Motor Web Server
  Rui Santos & Sara Santos — Random Nerd Tutorials
  https://RandomNerdTutorials.com/esp32-servo-motor-web-server-arduino-ide/
*/

#include <WiFi.h>
#include <ESP32Servo.h>

Servo myservo;
static const int servoPin = 13;

// ⚠️ Substitua com as credenciais da sua rede:
const char* ssid     = "SEU_SSID";
const char* password = "SUA_SENHA";

WiFiServer server(80);

String header;
String valueString = String(5);
int pos1 = 0, pos2 = 0;

unsigned long currentTime  = millis();
unsigned long previousTime = 0;
const long timeoutTime = 2000;

void setup() {
  Serial.begin(115200);
  myservo.attach(servoPin);

  Serial.print("Conectando em ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWi-Fi conectado!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
  server.begin();
}

void loop() {
  WiFiClient client = server.available();

  if (client) {
    currentTime  = millis();
    previousTime = currentTime;
    String currentLine = "";

    while (client.connected() &&
           currentTime - previousTime <= timeoutTime) {
      currentTime = millis();
      if (client.available()) {
        char c = client.read();
        header += c;

        if (c == '\n') {
          if (currentLine.length() == 0) {
            // Envia cabeçalho HTTP
            client.println("HTTP/1.1 200 OK");
            client.println("Content-type:text/html");
            client.println("Connection: close");
            client.println();

            // Envia a página HTML com slider
            client.println("<!DOCTYPE html><html>");
            client.println("<head><meta name=\"viewport\" content=\"width=device-width,initial-scale=1\">");
            client.println("<style>body{text-align:center;font-family:'Trebuchet MS',Arial;}");
            client.println(".slider{width:300px;}</style>");
            client.println("<script src=\"https://ajax.googleapis.com/ajax/libs/jquery/3.3.1/jquery.min.js\"></script>");
            client.println("</head><body><h1>ESP32 com Servo</h1>");
            client.println("<p>Posição: <span id=\"servoPos\"></span></p>");
            client.println("<input type=\"range\" min=\"0\" max=\"180\" class=\"slider\" id=\"servoSlider\" onchange=\"servo(this.value)\" value=\"" + valueString + "\">");
            client.println("<script>var s=document.getElementById(\"servoSlider\");");
            client.println("var p=document.getElementById(\"servoPos\");p.innerHTML=s.value;");
            client.println("s.oninput=function(){s.value=this.value;p.innerHTML=this.value;};");
            client.println("$.ajaxSetup({timeout:1000});function servo(pos){$.get(\"/?value=\"+pos+\"&\");}</script>");
            client.println("</body></html>");

            // Lê o valor do slider da requisição GET
            if (header.indexOf("GET /?value=") >= 0) {
              pos1 = header.indexOf('=');
              pos2 = header.indexOf('&');
              valueString = header.substring(pos1+1, pos2);
              myservo.write(valueString.toInt());
              Serial.println("Posição: " + valueString + "°");
            }

            client.println();
            break;
          } else {
            currentLine = "";
          }
        } else if (c != '\r') {
          currentLine += c;
        }
      }
    }
    header = "";
    client.stop();
  }
}