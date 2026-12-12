/*
 * ============================================================
 *  ESP32 — ML Object Detection Controller
 *  Compatible with: ml_object_detection_v7_mobile.html
 * ============================================================
 *
 *  Endpoints used by the web app:
 *    GET /led?state=on      → Turn LED on
 *    GET /led?state=off     → Turn LED off
 *    GET /led?state=blink   → Blink LED 6 times
 *    GET /ping              → Health check (returns "pong")
 *    GET /status            → Returns current LED state as JSON
 *
 *  After uploading:
 *    1. Open Serial Monitor at 9600 baud
 *    2. Note the IP address printed
 *    3. Enter that IP in the web app under "ESP32 IP Address"
 *    4. Click "Test" — LED should blink
 *
 *  Board: ESP32 Dev Module (or any ESP32)
 *  Required Library: WiFi.h, WebServer.h (built-in with ESP32 core)
 * ============================================================
 */

#include <WiFi.h>
#include <WebServer.h>

// ─── CONFIGURE THESE ──────────────────────────────────────────
const char* WIFI_SSID     = "YOUR_WIFI_SSID";       // Your WiFi name
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";    // Your WiFi password
const int   LED_PIN       = 2;                       // Built-in LED (GPIO2 on most ESP32 boards)
                                                     // Change to your pin if using external LED
// ──────────────────────────────────────────────────────────────

WebServer server(80);
bool      ledState   = false;
bool      blinking   = false;

// ─── CORS Headers (required for browser fetch) ────────────────
void setCORSHeaders() {
  server.sendHeader("Access-Control-Allow-Origin",  "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
}

// ─── /led handler ─────────────────────────────────────────────
void handleLed() {
  setCORSHeaders();

  // Handle preflight OPTIONS request (browser sends this first)
  if (server.method() == HTTP_OPTIONS) {
    server.send(204);
    return;
  }

  if (!server.hasArg("state")) {
    server.send(400, "text/plain", "Missing ?state= parameter");
    return;
  }

  String state = server.arg("state");
  state.toLowerCase();

  if (state == "on") {
    blinking = false;
    ledState = true;
    digitalWrite(LED_PIN, HIGH);
    Serial.println("[LED] ON");
    server.send(200, "text/plain", "LED ON");

  } else if (state == "off") {
    blinking = false;
    ledState = false;
    digitalWrite(LED_PIN, LOW);
    Serial.println("[LED] OFF");
    server.send(200, "text/plain", "LED OFF");

  } else if (state == "blink") {
    Serial.println("[LED] BLINK");
    server.send(200, "text/plain", "BLINK");  // respond first, then blink
    blinking = true;
    for (int i = 0; i < 6; i++) {
      digitalWrite(LED_PIN, HIGH); delay(200);
      digitalWrite(LED_PIN, LOW);  delay(200);
    }
    blinking  = false;
    ledState  = false;

  } else {
    server.send(400, "text/plain", "Unknown state: " + state);
  }
}

// ─── /ping handler ────────────────────────────────────────────
void handlePing() {
  setCORSHeaders();
  server.send(200, "text/plain", "pong");
  Serial.println("[PING] pong");
}

// ─── /status handler ──────────────────────────────────────────
void handleStatus() {
  setCORSHeaders();
  String json = "{\"led\":";
  json += (ledState ? "true" : "false");
  json += ",\"blinking\":";
  json += (blinking ? "true" : "false");
  json += ",\"ip\":\"";
  json += WiFi.localIP().toString();
  json += "\"}";
  server.send(200, "application/json", json);
}

// ─── 404 handler ──────────────────────────────────────────────
void handleNotFound() {
  setCORSHeaders();
  server.send(404, "text/plain", "Not found. Try /led?state=on | off | blink");
}

// ─── Setup ────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  delay(500);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  // ── Connect to WiFi ──
  Serial.println("\n========================================");
  Serial.print("Connecting to WiFi: ");
  Serial.println(WIFI_SSID);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    attempts++;
    if (attempts > 40) {
      Serial.println("\nFailed to connect. Restarting...");
      ESP.restart();
    }
  }

  Serial.println("\n✅ WiFi connected!");
  Serial.print("📡 IP Address: ");
  Serial.println(WiFi.localIP());
  Serial.println("========================================");
  Serial.println("Enter this IP in the web app.");
  Serial.println("Endpoints:");
  Serial.println("  /led?state=on");
  Serial.println("  /led?state=off");
  Serial.println("  /led?state=blink");
  Serial.println("  /ping");
  Serial.println("  /status");
  Serial.println("========================================\n");

  // ── Register routes ──
  server.on("/led",    handleLed);
  server.on("/ping",   handlePing);
  server.on("/status", handleStatus);
  server.onNotFound(handleNotFound);

  server.begin();
  Serial.println("🚀 HTTP Server started.\n");

  // Startup blink — confirms everything is working
  for (int i = 0; i < 3; i++) {
    digitalWrite(LED_PIN, HIGH); delay(150);
    digitalWrite(LED_PIN, LOW);  delay(150);
  }
}

// ─── Loop ─────────────────────────────────────────────────────
void loop() {
  server.handleClient();

  // Auto-reconnect WiFi if dropped
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("⚠️  WiFi lost. Reconnecting...");
    WiFi.reconnect();
    delay(5000);
  }
}
