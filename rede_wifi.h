#ifndef REDE_WIFI_H
#define REDE_WIFI_H

#include <WiFi.h>
#include <WiFiManager.h>
#include <ArduinoOTA.h>
#include <WebServer.h>
#include "pagina.h" 

WebServer server(80); 

void handleResetWifi() {
  // Tela de aviso melhorada para combinar com o novo visual
  String html = "<body style='background:#1a1a1a; color:white; text-align:center; font-family:sans-serif; margin-top:20%;'>";
  html += "<h1 style='color:#f39c12;'>Limpando rede...</h1>";
  html += "<p>O Ninja_DMX vai reiniciar. Conecte na rede 'Ninja_DMX_Config' para reconfigurar.</p></body>";
  
  server.send(200, "text/html", html);
  delay(2000);
  
  WiFiManager wm;
  wm.resetSettings();
  ESP.restart();
}

void handleRoot() { 
  server.send(200, "text/html", index_html); 
}

void setupConexao() {
  WiFiManager wm;

  // Novo nome da rede caso o Node perca conexão com seu roteador
  if (!wm.autoConnect("Ninja_DMX_Config")) {
    Serial.println("Falha na conexão e timeout atingido");
    ESP.restart();
  }

  // Apenas rotas essenciais agora
  server.on("/", handleRoot);
  server.on("/reset_wifi", handleResetWifi);
  server.begin();

  // Novo nome para as atualizações sem fio (OTA)
  ArduinoOTA.setHostname("NINJA_DMX");

  ArduinoOTA.onStart([]() { Serial.println("Iniciando OTA..."); });
  ArduinoOTA.onEnd([]() { Serial.println("\nAtualização concluída!"); });
  ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
    Serial.printf("Progresso: %u%%\r", (progress / (total / 100)));
  });
  ArduinoOTA.onError([](ota_error_t error) {
    Serial.printf("Erro [%u]\n", error);
  });

  ArduinoOTA.begin();

  Serial.println("\n--- NINJA_DMX PRONTO ---");
  Serial.print("Acesse a pagina web em: http://");
  Serial.println(WiFi.localIP());
}

void loopConexao() {
  server.handleClient();
  ArduinoOTA.handle();
}

#endif