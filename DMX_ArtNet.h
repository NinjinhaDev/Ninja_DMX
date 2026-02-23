#ifndef DMX_ARTNET_H
#define DMX_ARTNET_H

#include <ArtnetWifi.h>
#include <esp_dmx.h>

const int TX_PIN = 17;   
const int EN_PIN = 4;    
const int RX_PIN = 16;   

dmx_port_t dmxPort = 1; 
byte dmxData[DMX_PACKET_SIZE];
ArtnetWifi artnet;

void onDmxFrame(uint16_t universe, uint16_t length, uint8_t sequence, uint8_t* data) {
  if (universe == 0) {
    for (int i = 0; i < length && i < 512; i++) {
      dmxData[i + 1] = data[i]; 
    }
    dmx_write(dmxPort, dmxData, DMX_PACKET_SIZE);
    
    // CORREÇÃO: Na versão nova da esp_dmx, dmx_send usa apenas 1 argumento
    dmx_send(dmxPort); 
  }
}

void setupDMXArtNet() {
  dmx_config_t config = DMX_CONFIG_DEFAULT;
  
  // CORREÇÃO: Adicionados os argumentos de personalidade (NULL e 0) para a versão nova
  dmx_driver_install(dmxPort, &config, NULL, 0); 
  
  dmx_set_pin(dmxPort, TX_PIN, RX_PIN, EN_PIN);
  
  memset(dmxData, 0, DMX_PACKET_SIZE);
  artnet.begin();
  artnet.setArtDmxCallback(onDmxFrame);
}

void loopArtNet() {
  artnet.read();
}

#endif