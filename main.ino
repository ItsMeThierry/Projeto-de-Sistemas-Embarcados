#include <WiFi.h>
#include <WebServer.h>

#include <OneWire.h>
#include <DallasTemperature.h>

#include "html/pagina_inicial.h"

// Configurações do Access Point
const char* ap_ssid = "ESP32-Piscina";
const char* ap_password = "676767";

// Configurações dos pinos
const int PIN_TERMOMETRO = 4; 
const int PIN_TURBIDEZ = 34; 

// Componentes
OneWire oneWire(PIN_TERMOMETRO);
DallasTemperature termometro(&oneWire);

WebServer server(80);

unsigned long timer = 0;

void setup() {
  Serial.begin(115200);

  // Inicia o Access Point
  WiFi.softAP(ap_ssid, ap_password);
  
  // Mostra o IP no Monitor Serial
  Serial.println("Access Point iniciado!");
  Serial.print("SSID: ");
  Serial.println(ap_ssid);
  Serial.print("Senha: ");
  Serial.println(ap_password);
  Serial.print("IP do servidor: ");
  Serial.println(WiFi.softAPIP()); // Sempre 192.168.4.1

  // Página HTML
  server.on("/", []() {
    String html = inicio_HTML;
    server.send(200, "text/html", html);
  });

  server.begin();
  Serial.println("Servidor HTTP iniciado!");

  // Inicia os componentes
  termometro.begin();

  Serial.println("Lendo temperatura do modulo DS18B20...");

  timer = millis();
}

void loop() {
  server.handleClient();

  if (millis() - timer >= 1000) {
    // Envia o comando para o termometro realizar a medição
    termometro.requestTemperatures(); 
    
    // Lê a temperatura em Graus Celsius do primeiro sensor encontrado (índice 0)
    float temperatura = termometro.getTempCByIndex(0);
    
    // Verifica se o sensor está conectado corretamente antes de exibir
    if (temperatura == DEVICE_DISCONNECTED_C) {
      Serial.println("Erro: Sensor nao encontrado. Verifique as conexoes!");
    // } else {
    //   Serial.print("Temperatura: ");
    //   Serial.print(temperatura, 2); // Exibe com duas casas decimais
    //   Serial.println(" *C");
    }

    // 1. Lê o valor bruto do conversor analógico-digital (ADC) do ESP32 (0 a 4095)
    int leituraADC = analogRead(PINO_TURBIDEZ);
    
    // 2. Converte a leitura do ADC em tensão elétrica (0V a 3.3V)
    float tensao = leituraADC * 3.3 / 4095.0;
    
    // // 3. Exibe os dados de forma simples e direta no monitor serial
    // Serial.print("Leitura ADC: ");
    // Serial.print(leituraADC);
    // Serial.print(" | Tensao: ");
    // Serial.print(tensao, 2);
    // Serial.println(" V");
    
    timer = millis();
  }
}