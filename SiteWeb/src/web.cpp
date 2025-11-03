#include "web.h"
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>

static WebServer server(80);
static float* pAir = nullptr;
static float* pEau = nullptr;
static float* pTurb = nullptr;

static String buildHtml() {
  String html = "<!DOCTYPE html><html><head>";
  html += "<meta charset='UTF-8'>";
  html += "<title>Hydralink Sensor Data</title>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
  html += "<style>";
  html += "* { box-sizing: border-box; margin: 0; padding: 0; }";
  html += "body { font-family: system-ui, -apple-system, sans-serif; margin: 0; background: #f8fafc; color: #0f172a; }";
  html += "header { background: linear-gradient(135deg, #0ea5e9, #0369a1); color: #fff; padding: 16px 20px; box-shadow: 0 1px 3px rgba(0,0,0,.1); }";
  html += ".container { max-width: 1000px; margin: 0 auto; padding: 20px; }";
  html += "h1 { font-size: 24px; font-weight: 600; }";
  html += ".grid { display: grid; grid-template-columns: repeat(auto-fit, minmax(280px, 1fr)); gap: 20px; margin-top: 20px; }";
  html += ".card { background: #fff; padding: 20px; border-radius: 12px; box-shadow: 0 1px 3px rgba(0,0,0,.1); transition: all 0.3s ease; }";
  html += ".card:hover { transform: translateY(-2px); box-shadow: 0 4px 6px rgba(0,0,0,.1); }";
  html += ".card h2 { font-size: 16px; color: #64748b; font-weight: 500; }";
  html += ".value { font-size: 32px; font-weight: 600; margin-top: 12px; }";
  html += ".unit { font-size: 16px; color: #94a3b8; margin-left: 4px; }";
  html += "</style>";
  html += "</head><body>";
  html += "<header><h1>Hydralink Sensor Data</h1></header>";
  html += "<div class='container'>";
  html += "<div class='grid'>";

  float air = (pAir) ? *pAir : 0.0;
  float eau = (pEau) ? *pEau : 0.0;

  html += "<div class='card' id='air-temp'>";
  html += "<h2>Air Temperature</h2>";
  html += "<div class='value'>" + String(air, 1) + "<span class='unit'>°C</span></div>";
  html += "</div>";

  html += "<div class='card' id='water-temp'>";
  html += "<h2>Water Temperature</h2>";
  html += "<div class='value'>" + String(eau, 1) + "<span class='unit'>°C</span></div>";
  html += "</div>";

  html += "</div>";
  
  // Add JavaScript for AJAX updates
  html += "<script>";
  html += "function updateData() {";
  html += "  fetch('/').then(r => r.text()).then(html => {";
  html += "    const parser = new DOMParser();";
  html += "    const doc = parser.parseFromString(html, 'text/html');";
  html += "    ['air-temp', 'water-temp'].forEach(id => {";
  html += "      const newValue = doc.getElementById(id).querySelector('.value').textContent;";
  html += "      const oldValue = document.getElementById(id).querySelector('.value').textContent;";
  html += "      if (newValue !== oldValue) {";
  html += "        const el = document.getElementById(id).querySelector('.value');";
  html += "        el.textContent = newValue;";
  html += "      }";
  html += "    });";
  html += "  });";
  html += "}";
  html += "setInterval(updateData, 5000);";
  html += "</script>";
  html += "</div></body></html>";
  return html;
}

static void handleRoot() {
  String html = buildHtml();
  server.send(200, "text/html", html);
}

void webSetDataPointers(float* airPtr, float* eauPtr, float* turbPtr) {
  pAir = airPtr;
  pEau = eauPtr;
  pTurb = turbPtr;
}

void webBegin(const char* ssid, const char* password) {
  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);

  Serial.println("WiFi AP Started");
  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP());

  if (!MDNS.begin("imcbuoy")) {
    Serial.println("Error starting mDNS");
  } else {
    Serial.println("mDNS started");
  }

  server.on("/", handleRoot);
  server.begin();
  Serial.println("HTTP server started");
}

void webHandleClient() {
  server.handleClient();
}
