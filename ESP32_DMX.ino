/*
  ================================================================================
  PROJETO: NINJA_DMX - Node Art-Net para DMX Wireless
  AUTOR: Marlon Rodrigues Fernandes
  DATA: 23 de Fevereiro de 2026
  STATUS: 100% Funcional (Versão 1.0)
  
  DESCRIÇÃO:
  Este sistema transforma um ESP32-S3 em um receptor Art-Net sem fio, 
  convertendo o sinal recebido via rede em pacotes DMX512 físicos. 
  Ideal para controle de iluminação de palco sem necessidade de cabos de rede longos.
  
  RECURSOS IMPLEMENTADOS:
  - WiFiManager: Conexão automática ou criação do Ponto de Acesso "Ninja_DMX_Config".
  - Interface Web WebServer: Página em Dark Mode para reset do Wi-Fi.
  - ArduinoOTA: Atualização de firmware via Wi-Fi (Hostname: NINJA_DMX).
  - esp_dmx: Controle nativo de transmissão UART para o módulo MAX485.
  
  HARDWARE (Ligação ESP32-S3 -> MAX485):
  - Pino 17 (TX) -> DI do MAX485
  - Pino 16 (RX) -> RO do MAX485
  - Pino 04 (EN) -> Jumper unindo DE e RE do MAX485
  ================================================================================
*/

#include <Arduino.h>
#include "rede_wifi.h" 
#include "DMX_ArtNet.h"

void setup() {
  Serial.begin(115200);
  delay(2000); 
  
  Serial.println("\n--- INICIANDO PASSO 1: REDE ---");
  setupConexao();
  
  Serial.println("--- INICIANDO PASSO 2: DMX e ART-NET ---");
  setupDMXArtNet();

  Serial.println("--- TUDO CARREGADO COM SUCESSO! ---");
}

void loop() {
  loopConexao(); 
  loopArtNet();  
}