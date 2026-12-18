#include <SPI.h>
#include <Ethernet.h>

// -------------------- Network Settings --------------------
byte mac[] = { 0xDE, 0xAD, 0xBE, 0xEF, 0xFE, 0xED };
IPAddress ip(192, 168, 1, 177);  // Adjust to match your network
EthernetServer server(80);

// -------------------- Motor Pins --------------------
// Left Motor
int ENA = 5;   
int IN1 = 22;
int IN2 = 23;

// Right Motor
int ENB = 6;   
int IN3 = 24;
int IN4 = 25;

// Vertical Motor
int ENC = 9;   //  must be PWM
int IN5 = 26;
int IN6 = 27;

int speedVal = 255;

void setup() {
  pinMode(ENA, OUTPUT); pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT); pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(ENC, OUTPUT); pinMode(IN5, OUTPUT); pinMode(IN6, OUTPUT);

  Ethernet.begin(mac, ip);
  server.begin();

  Serial.begin(9600);
  Serial.print("Open in browser: http://");
  Serial.println(Ethernet.localIP());
}

void loop() {
  EthernetClient client = server.available();
  if (client) {
    boolean currentLineIsBlank = true;
    String request = "";

    while (client.connected()) {
      if (client.available()) {
        char c = client.read();
        request += c;

        if (c == '\n' && currentLineIsBlank) {
          // -------------------- HTML Page --------------------
        client.println("HTTP/1.1 200 OK");
client.println("Content-Type: text/html");
client.println("Connection: close");
client.println();
client.println("<!DOCTYPE HTML><html>");
client.println("<head>");
client.println("<title>SEAHAWK Control</title>");
client.println("<style>");
client.println("body { font-family: Arial, sans-serif; background: linear-gradient(135deg, #001f3f, #0074D9); color: white; text-align: center; margin: 0; padding: 0; }");
client.println("h1 { margin-top: 20px; font-size: 28px; }");
client.println("p { font-size: 16px; margin-bottom: 10px; }");
client.println("#status { margin: 20px; font-size: 20px; font-weight: bold; color: #ff3333; }"); 
client.println(".controls { display: grid; grid-template-columns: 100px 100px 100px; grid-gap: 15px; justify-content: center; margin-top: 30px; }");
client.println("button { background: #111; color: #fff; border: 2px solid #0ff; border-radius: 12px; padding: 15px; font-size: 20px; cursor: pointer; transition: 0.2s; }");
client.println("button:hover { background: #0ff; color: #111; transform: scale(1.1); }");
/* STOP button */
client.println(".stop-btn { background: #b30000; border: 2px solid #ff4d4d; font-weight: bold; font-size: 22px; }");
client.println(".stop-btn:hover { background: #ff1a1a; color: #fff; transform: scale(1.2); box-shadow: 0 0 15px #ff4d4d; }");
/* Active state (glow) */
client.println(".active { background: #0ff !important; color: #111 !important; box-shadow: 0 0 20px #0ff; }");
client.println(".stop-active { background: #ff1a1a !important; color: #fff !important; box-shadow: 0 0 20px #ff4d4d; }");
client.println("</style>");
client.println("</head>");
client.println("<body>");
client.println("<h1>SEAHAWK WASD Control Panel</h1>");
client.println("<p>Use keys or click buttons:</p>");
client.println("<p>W = Forward | S = Backward | A = Left | D = Right</p>");
client.println("<p>U = Up | J = Down | X = STOP</p>");
client.println("<div id='status'>Current Action: STOPPED</div>");

client.println("<div class='controls'>");
client.println("<div></div><button id='btnW' onclick=\"sendCommand('W')\">W</button><div></div>");
client.println("<button id='btnA' onclick=\"sendCommand('A')\">A</button>");
client.println("<button id='btnX' class='stop-btn' onclick=\"sendCommand('X')\">X</button>");
client.println("<button id='btnD' onclick=\"sendCommand('D')\">D</button>");
client.println("<div></div><button id='btnS' onclick=\"sendCommand('S')\">S</button><div></div>");
client.println("</div>");

client.println("<div style='margin-top:40px;'>");
client.println("<button id='btnU' onclick=\"sendCommand('U')\">U (Up)</button>");
client.println("<button id='btnJ' onclick=\"sendCommand('J')\">J (Down)</button>");
client.println("</div>");
client.println("<script>");
client.println("function setStatus(cmd) { ... }"); // keep your status function
client.println("function activateButton(cmd) { ... }");
client.println("function deactivateButton(cmd) { ... }");
client.println("function sendCommand(cmd) { fetch('/' + cmd); setStatus(cmd);} ");
client.println("document.addEventListener('keydown', function(e) {");
client.println("  var key = e.key.toUpperCase();");
client.println("  if(['W','A','S','D','U','J','X'].includes(key)) { activateButton(key); sendCommand(key);} ");
client.println("});");
client.println("document.addEventListener('keyup', function(e) {");
client.println("  var key = e.key.toUpperCase();");
client.println("  if(['W','A','S','D','U','J','X'].includes(key)) { deactivateButton(key); if(key !== 'X'){ sendCommand('X'); } }");
client.println("});");
client.println("</script>");
client.println("</body></html>");


client.println("</body></html>");




          // JavaScript key listener
          client.println("<script>");
          client.println("document.addEventListener('keydown', function(e) {");
          client.println("  var key = e.key.toUpperCase();");
          client.println("  if(['W','A','S','D','U','J','X'].includes(key)) {");
          client.println("    fetch('/' + key);");
          client.println("  }");
          client.println("});");
          client.println("</script>");

          client.println("</body></html>");

          // -------------------- Command Parser --------------------
          if (request.indexOf("GET /W") >= 0) forward(speedVal);
          else if (request.indexOf("GET /S") >= 0) backward(speedVal);
          else if (request.indexOf("GET /A") >= 0) turnLeft(speedVal);
          else if (request.indexOf("GET /D") >= 0) turnRight(speedVal);
          else if (request.indexOf("GET /U") >= 0) up(speedVal);
          else if (request.indexOf("GET /J") >= 0) down(speedVal);
          else if (request.indexOf("GET /X") >= 0) stopAll();

          break;
        }
        if (c == '\n') currentLineIsBlank = true;
        else if (c != '\r') currentLineIsBlank = false;
      }
    }
    delay(1);
    client.stop();
  }
}

// -------------------- Motor Functions --------------------
void forward(int speed) {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW); analogWrite(ENA, speed);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW); analogWrite(ENB, speed);
}
void backward(int speed) {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH); analogWrite(ENA, speed);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH); analogWrite(ENB, speed);
}
void up(int speed) {
  digitalWrite(IN5, HIGH); digitalWrite(IN6, LOW); analogWrite(ENC, speed);
}
void down(int speed) {
  digitalWrite(IN5, LOW); digitalWrite(IN6, HIGH); analogWrite(ENC, speed);
}
void turnRight(int speed) {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW); analogWrite(ENA, speed);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH); analogWrite(ENB, speed);
}
void turnLeft(int speed) {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH); analogWrite(ENA, speed);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW); analogWrite(ENB, speed);
}
void stopAll() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW); analogWrite(ENA, 0);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW); analogWrite(ENB, 0);
  digitalWrite(IN5, LOW); digitalWrite(IN6, LOW); analogWrite(ENC, 0);
}
