#include <Arduino.h>
#include "rede_wifi.h" 
#include "DMX_ArtNet.h"

void setup() {
  Serial.begin(115200);
  delay(2000); // Dá um tempo para o Monitor Serial abrir
  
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