#include <SPI.h>
#include <LoRa.h>

// Pines definidos para RP2040 Zero con RA-02 SX1278
#define LORA_CS   1   // NSS
#define LORA_RST  4   // RESET
#define LORA_IRQ  5   // DIO0

// Pines SPI manuales
#define PIN_MISO  0
#define PIN_MOSI  3
#define PIN_SCK   2

void setup() {
  Serial.begin(115200);
  while (!Serial);

  // Configuración SPI
  SPI.setRX(PIN_MISO);
  SPI.setTX(PIN_MOSI);
  SPI.setSCK(PIN_SCK);
  SPI.setCS(LORA_CS);
  SPI.begin(true);

  // Configuración LoRa
  LoRa.setPins(LORA_CS, LORA_RST, LORA_IRQ);

  if (!LoRa.begin(525E6)) {
    Serial.println("Error iniciando LoRa!");
    while (1);
  }

  Serial.println("Receptor LoRa iniciado!");
}

void loop() {
  // Verifica si llegó un paquete
  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    Serial.print("Paquete recibido: '");

    // Leer contenido del paquete
    while (LoRa.available()) {
      Serial.print((char)LoRa.read());
    }

    Serial.print("' con RSSI: ");
    Serial.println(LoRa.packetRssi());
  }
}
