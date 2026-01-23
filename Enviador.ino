#include <SPI.h>
#include <LoRa.h>
#include <Wire.h>
#include <Adafruit_BMP280.h>
#include <MPU9250_asukiaaa.h>

// Pines definidos para RP2040 Zero con RA-02 SX1278
#define LORA_CS   1   // NSS
#define LORA_RST  4   // RESET
#define LORA_IRQ  5   // DIO0

// Pines SPI manuales
#define PIN_MISO  0
#define PIN_MOSI  3
#define PIN_SCK   2

// Pines I2C para RP2040 Zero
#define SDA_PIN 8
#define SCL_PIN 9
#define BMP280_ADDR 0x76   // Dirección típica del BMP280 en el GY-91

// Objetos de sensores
Adafruit_BMP280 bmp;            // Sensor barométrico
MPU9250_asukiaaa mySensor;      // Sensor IMU de 9 ejes

void setup() {
  // Configurar bus I2C
  Wire.setSDA(SDA_PIN);
  Wire.setSCL(SCL_PIN);
  Wire.begin();
  delay(500);

  // Inicializar BMP280
  if (!bmp.begin(BMP280_ADDR)) {
  } else {
    bmp.setSampling(Adafruit_BMP280::MODE_NORMAL,
                    Adafruit_BMP280::SAMPLING_X2,
                    Adafruit_BMP280::SAMPLING_X16,
                    Adafruit_BMP280::FILTER_X16,
                    Adafruit_BMP280::STANDBY_MS_500);
  }

  // Inicializar MPU9250
  mySensor.setWire(&Wire);
  mySensor.beginAccel();
  mySensor.beginGyro();
  mySensor.beginMag();

    // Configuración SPI
  SPI.setRX(PIN_MISO);
  SPI.setTX(PIN_MOSI);
  SPI.setSCK(PIN_SCK);
  SPI.setCS(LORA_CS);
  SPI.begin(true);   // SPI1 en el RP2040

  // Configuración LoRa
  LoRa.setPins(LORA_CS, LORA_RST, LORA_IRQ);

  if (!LoRa.begin(525E6)) {   // SX1278 opera en 433 MHz a 525
    while (1);
  }
}

long contador = 0;  // Contador de paquetes

void loop() {
    mySensor.accelUpdate();
  mySensor.gyroUpdate();
  mySensor.magUpdate();

  // Leer datos del BMP280
  float pressure = bmp.readPressure() / 100.0;     // hPa
  float temperature = bmp.readTemperature();       // °C
  float altitude = bmp.readAltitude(1013.25);      // m

  LoRa.beginPacket();
  LoRa.println(contador);
  LoRa.print("  ");
  LoRa.print(mySensor.accelX(), 3); LoRa.print(", ");
  LoRa.print(mySensor.accelY(), 3); LoRa.print(", ");
  LoRa.print(mySensor.accelZ(), 3);
  LoRa.print("  ");
  LoRa.print(mySensor.gyroX(), 3); LoRa.print(", ");
  LoRa.print(mySensor.gyroY(), 3); LoRa.print(", ");
  LoRa.print(mySensor.gyroZ(), 3);
  LoRa.print("  ");
  LoRa.print(mySensor.magX(), 1); LoRa.print(", ");
  LoRa.print(mySensor.magY(), 1); LoRa.print(", ");
  LoRa.print(mySensor.magZ(), 1);
  LoRa.print("  ");
  LoRa.print(pressure, 2); LoRa.print(F(" hPa"));
  LoRa.print("  ");
  LoRa.print(temperature, 2); LoRa.print(F(" °C"));
  LoRa.print("  ");
  LoRa.print(altitude, 2); LoRa.print(F(" m"));

  LoRa.endPacket();

  contador++;
  delay(1000);  // Envía cada 2 segundos
}
