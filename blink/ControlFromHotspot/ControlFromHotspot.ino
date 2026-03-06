#include <ESP8266WiFi.h>

const char* ssid = "ESP_LED";
const char* password = "12345678";

WiFiServer server(80);

int mode = 0;
bool ledState = false;
unsigned long lastTime = 0;
int stepIndex = 0;

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH); // LED OFF

  Serial.begin(115200);

  WiFi.softAP(ssid, password);

  Serial.println("Hotspot started");
  Serial.println(WiFi.softAPIP());

  server.begin();
}

void handleClient() {
  WiFiClient client = server.available();
  if (!client) return;

  String request = client.readStringUntil('\r');
  client.flush();

  if (request.indexOf("/BLINK") != -1) mode = 1;
  if (request.indexOf("/HEART") != -1) mode = 2;
  if (request.indexOf("/STROBE") != -1) mode = 3;
  if (request.indexOf("/MUSIC") != -1) mode = 4;
  if (request.indexOf("/STOP") != -1) mode = 0;

  client.println("HTTP/1.1 200 OK");
  client.println("Content-Type: text/html");
  client.println("");

  client.println("<html>");
  client.println("<head>");
  client.println("<meta name='viewport' content='width=device-width, initial-scale=1'>");

  client.println("<style>");
  client.println("body{font-family:sans-serif;text-align:center;background:#111;color:white}");
  client.println("button{width:250px;height:70px;font-size:25px;margin:10px;border-radius:10px}");
  client.println("</style>");

  client.println("</head>");

  client.println("<body>");
  client.println("<h1>ESP8266 LED Controller</h1>");

  client.println("<a href='/BLINK'><button>Blink</button></a><br>");
  client.println("<a href='/HEART'><button>Heartbeat</button></a><br>");
  client.println("<a href='/STROBE'><button>Strobe</button></a><br>");
  client.println("<a href='/MUSIC'><button>Music Pattern</button></a><br>");
  client.println("<a href='/STOP'><button>Stop</button></a>");

  client.println("</body></html>");
}

void runPattern() {
  unsigned long now = millis();

  switch (mode) {
    case 1: { // Blink
      if (now - lastTime > 1000) {
        ledState = !ledState;
        digitalWrite(LED_BUILTIN, ledState ? LOW : HIGH);
        lastTime = now;
      }
      break;
    }

    case 2: { // Heartbeat
      if (now - lastTime > 150) {
        ledState = !ledState;
        digitalWrite(LED_BUILTIN, ledState ? LOW : HIGH);
        lastTime = now;

        if (!ledState) delay(250);
      }
      break;
    }

    case 3: { // Strobe
      if (now - lastTime > 80) {
        ledState = !ledState;
        digitalWrite(LED_BUILTIN, ledState ? LOW : HIGH);
        lastTime = now;
      }
      break;
    }

    case 4: { // Music pattern
      int pattern[] = {100, 100, 200, 100, 300, 100, 100, 400};
      int size = sizeof(pattern) / sizeof(pattern[0]);

      if (now - lastTime > pattern[stepIndex]) {
        ledState = !ledState;
        digitalWrite(LED_BUILTIN, ledState ? LOW : HIGH);

        lastTime = now;

        stepIndex++;
        if (stepIndex >= size) stepIndex = 0;
      }
      break;
    }

    default: { // Stop / unknown
      digitalWrite(LED_BUILTIN, HIGH);
      break;
    }
  }
}

void loop() {
  handleClient();
  runPattern();
}