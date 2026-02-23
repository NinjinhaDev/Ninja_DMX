# 🥷 NINJA_DMX (Art-Net to DMX Wireless Node)

Um node Art-Net para DMX totalmente sem fio, desenvolvido para o microcontrolador **ESP32-S3**. Ideal para produções ao vivo e controle de iluminação de palco de forma rápida, dispensando cabos de rede até a mesa de luz.

## 🚀 Funcionalidades

* **Recepção Art-Net via Wi-Fi:** Recebe universos DMX diretamente pela rede local (UDP).
* **WiFiManager Integrado:** Interface web intuitiva para configuração de rede. Se o Node não encontrar um Wi-Fi conhecido, ele cria o Ponto de Acesso `Ninja_DMX_Config` para reconfiguração rápida pelo celular.
* **Atualização OTA (Over-The-Air):** Atualize o firmware via rede (`NINJA_DMX`) sem precisar de cabo USB.
* **Interface Web Dark Mode:** Acesso via IP do dispositivo para manutenção e reset do Wi-Fi de forma segura.

## 🛠️ Hardware Necessário

* Placa de Desenvolvimento: **ESP32-S3**
* Módulo Transceptor: **MAX485** (RS-485)
* Fonte de Alimentação 5V

### Esquema de Ligação (ESP32-S3 -> MAX485)

| ESP32-S3 | MAX485 | Função |
| :--- | :--- | :--- |
| `Pino 17 (TX)` | `DI` | Transmissão de dados DMX |
| `Pino 4` | `DE` e `RE` | Habilita a transmissão (Jumper entre DE e RE) |
| `Pino 16 (RX)` | `RO` | Recepção (Opcional para envio) |
| `3.3V` ou `5V` | `VCC` | Alimentação do módulo |
| `GND` | `GND` | Terra comum |

*(Os pinos A e B do MAX485 vão para os Pinos 3 e 2 do cabo/conector DMX do refletor).*

## 💻 Configuração da IDE do Arduino

Para compilar este projeto, certifique-se de configurar a IDE da seguinte maneira:

1.  **Placa:** ESP32S3 Dev Module
2.  **Versão do Core ESP32:** `v2.0.17` (Necessário para compatibilidade da HAL do UART).
3.  **PSRAM:** `Disabled` (Evita bootloop).
4.  **USB CDC On Boot:** `Enabled` (Para leitura do Monitor Serial via USB).

### Bibliotecas Utilizadas
* `WiFiManager` por tablatronix
* `ArtnetWifi` por Hideaki Tai
* `esp_dmx` por Mitch Bradley

## 💡 Como Usar

1. Alimente o ESP32-S3.
2. Na primeira execução, conecte-se à rede Wi-Fi `Ninja_DMX_Config`.
3. Selecione a rede local (roteador do evento) e insira a senha.
4. O ESP32 irá reiniciar e conectar à rede principal.
5. No seu software de iluminação (Resolume, QLC+, Freestyler, etc.), envie o sinal Art-Net para o endereço IP do Node no **Universo 0**.
