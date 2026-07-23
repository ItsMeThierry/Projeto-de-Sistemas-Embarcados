#include <WiFi.h>
#include <WebServer.h>
#include <OneWire.h>
#include <DallasTemperature.h>

#include "html/pagina_inicial.h"

const char* ssid     = "SEU_WIFI_SSID";
const char* password = "SUA_WIFI_SENHA";

#define ONE_WIRE_BUS   4     
#define TURBIDITY_PIN  34    
#define PUMP_PIN       26    
#define PELTIER_PIN    27    

#define RELAY_ON   HIGH
#define RELAY_OFF  LOW

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature tempSensor(&oneWire);
WebServer server(80);

float currentTemp        = -127.0; // -127 = erro de leitura do DS18B20
int   turbidityRaw       = 0;      // Leitura bruta do ADC (0-4095)
float turbidityVoltage   = 0.0;    // Leitura convertida em tensão (0-3.3V)

bool pumpState    = false;  
bool peltierState = false;
bool autoMode     = true; 

// Thresholds configuráveis pela interface (valores padrão)
float tempOnThreshold   = 28.0;  // Peltier LIGA quando temp >= este valor
float tempOffThreshold  = 25.0;  // Peltier DESLIGA quando temp <= este valor

float turbidityOnThreshold  = 2.00; // Bomba LIGA quando tensão <= este valor (água turva)
float turbidityOffThreshold = 2.50; // Bomba DESLIGA quando tensão >= este valor (água clara)

unsigned long lastSensorRead = 0;
const unsigned long SENSOR_INTERVAL_MS = 2000;

void setup() {
  Serial.begin(115200);

  pinMode(PUMP_PIN, OUTPUT);
  pinMode(PELTIER_PIN, OUTPUT);
  applyPumpState(false);
  applyPeltierState(false);

  tempSensor.begin();

  connectWiFi();

  // Rotas do servidor web
  server.on("/", HTTP_GET, handleRoot);
  server.on("/data", HTTP_GET, handleData);
  server.on("/setMode", HTTP_GET, handleSetMode);
  server.on("/setThresholds", HTTP_GET, handleSetThresholds);
  server.on("/pump", HTTP_GET, handlePump);
  server.on("/peltier", HTTP_GET, handlePeltier);

  server.begin();
  Serial.println("Servidor web iniciado.");
}

void loop() {
  server.handleClient();

  unsigned long now = millis();
  if (now - lastSensorRead >= SENSOR_INTERVAL_MS) {
    lastSensorRead = now;
    readSensors();

    if (autoMode) {
      controlAutomatic();
    }
  }
}

void connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  Serial.print("Conectando ao WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Conectado! IP local: ");
  Serial.println(WiFi.localIP());
}

void readSensors() {
  // --- Temperatura (DS18B20) ---
  tempSensor.requestTemperatures();
  float t = tempSensor.getTempCByIndex(0);
  if (t != DEVICE_DISCONNECTED_C) {
    currentTemp = t;
  } else {
    Serial.println("Erro: DS18B20 não respondeu.");
  }

  // --- Turbidez (sensor analógico) ---
  turbidityRaw = analogRead(TURBIDITY_PIN);        // 0-4095 (ADC 12 bits)
  turbidityVoltage = (turbidityRaw / 4095.0) * 3.3; // Converte para tensão

  Serial.printf("Temp: %.2f C | Turbidez: %d (%.2f V)\n", currentTemp, turbidityRaw, turbidityVoltage);
}

void controlAutomatic() {
  // --- Peltier baseado na temperatura ---
  if (!peltierState && currentTemp >= tempOnThreshold) {
    applyPeltierState(true);
  } else if (peltierState && currentTemp <= tempOffThreshold) {
    applyPeltierState(false);
  }

  // --- Bomba baseada na turbidez ---
  if (!pumpState && turbidityVoltage <= turbidityOnThreshold) {
    applyPumpState(true);
  } else if (pumpState && turbidityVoltage >= turbidityOffThreshold) {
    applyPumpState(false);
  }
}

void applyPumpState(bool state) {
  pumpState = state;
  digitalWrite(PUMP_PIN, state ? RELAY_ON : RELAY_OFF);
}

void applyPeltierState(bool state) {
  peltierState = state;
  digitalWrite(PELTIER_PIN, state ? RELAY_ON : RELAY_OFF);
}

// Página HTML principal (interface)
void handleRoot() {
  server.send(200, "text/html", buildHtmlPage());
}

// Retorna os dados atuais em JSON (usado pelo JavaScript da página)
void handleData() {
  String json = "{";
  json += "\"temp\":" + String(currentTemp, 2) + ",";
  json += "\"turbidityRaw\":" + String(turbidityRaw) + ",";
  json += "\"turbidityVoltage\":" + String(turbidityVoltage, 2) + ",";
  json += "\"pump\":" + String(pumpState ? "true" : "false") + ",";
  json += "\"peltier\":" + String(peltierState ? "true" : "false") + ",";
  json += "\"autoMode\":" + String(autoMode ? "true" : "false") + ",";
  json += "\"tempOn\":" + String(tempOnThreshold, 1) + ",";
  json += "\"tempOff\":" + String(tempOffThreshold, 1) + ",";
  json += "\"turbOn\":" + String(turbidityOnThreshold, 2) + ",";
  json += "\"turbOff\":" + String(turbidityOffThreshold, 2);
  json += "}";
  server.send(200, "application/json", json);
}

// Alterna entre modo automático e manual: /setMode?mode=auto  ou  /setMode?mode=manual
void handleSetMode() {
  if (server.hasArg("mode")) {
    String mode = server.arg("mode");
    autoMode = (mode == "auto");
  }
  server.send(200, "text/plain", "OK");
}

// Atualiza thresholds: /setThresholds?tempOn=..&tempOff=..&turbOn=..&turbOff=..
void handleSetThresholds() {
  if (server.hasArg("tempOn"))  tempOnThreshold  = server.arg("tempOn").toFloat();
  if (server.hasArg("tempOff")) tempOffThreshold = server.arg("tempOff").toFloat();
  if (server.hasArg("turbOn"))  turbidityOnThreshold  = server.arg("turbOn").toFloat();
  if (server.hasArg("turbOff")) turbidityOffThreshold = server.arg("turbOff").toFloat();
  server.send(200, "text/plain", "OK");
}

// Controle manual da bomba: /pump?state=on ou /pump?state=off
void handlePump() {
  if (!autoMode && server.hasArg("state")) {
    String st = server.arg("state");
    applyPumpState(st == "on");
  }
  server.send(200, "text/plain", "OK");
}

// Controle manual da peltier: /peltier?state=on ou /peltier?state=off
void handlePeltier() {
  if (!autoMode && server.hasArg("state")) {
    String st = server.arg("state");
    applyPeltierState(st == "on");
  }
  server.send(200, "text/plain", "OK");
}