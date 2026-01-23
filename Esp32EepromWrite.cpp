#include<EEPROM.h>
#include <SPI.h>
#include <Adafruit_BMP280.h>
#include <MPU9250_asukiaaa.h>

// Pines I2C para RP2040 Zero
#define SDA_PIN 8
#define SCL_PIN 9
#define BMP280_ADDR 0x76   // Dirección típica del BMP280 en el GY-91

// Objetos de sensores
Adafruit_BMP280 bmp;            // Sensor barométrico
MPU9250_asukiaaa magnitudes;      // Sensor IMU de 9 ejes

void setup() {
  // Configurar bus I2C
  Wire.setSDA(SDA_PIN);
  Wire.setSCL(SCL_PIN);
  Wire.begin();
  delay(500);
  
  Serial.begin(115200);

  EEPROM.begin(512);

    uint8_t recordCount = EEPROM_readCounter();
    float allData[recordCount * 7];
    EEPROM_readAllRecords(allData);
    
    for (uint16_t i = 0; i < recordCount * FLOATS_PER_RECORD; i++) {
        Serial.print(allData[i], 6);
        Serial.print(',');
    }
    
    Serial.println();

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
  magnitudes.setWire(&Wire);
  magnitudes.beginAccel();
}

long contador = 0;  // Contador de paquetes
long tiempo=0;
int addr=0;

void loop() {
    tiempo=milis();
    magnitudes.accelUpdate();
    magnitudes.gyroUpdate();
    magnitudes.magUpdate();

    float pressure = bmp.readPressure() / 100.0;     // hPa
    float temperature = bmp.readTemperature();       // °C
    float altitude = bmp.readAltitude(1013.25);      // m

    addr +=EEPROM_writeAnything_onZero((float)contador);
    
    //7 float data per iteration written.
    addr +=EEPROM_writeAnything(addr,(float)tiempo);
    addr +=EEPROM_writeAnything(addr,magnitudes.accelX()); 
    addr +=EEPROM_writeAnything(addr,magnitudes.accelY()); 
    addr +=EEPROM_writeAnything(addr,magnitudes.accelZ());
    addr +=EEPROM_writeAnything(addr,pressure); 
    addr +=EEPROM_writeAnything(addr,temperature); 
    addr +=EEPROM_writeAnything(addr,altitude);

    contador++;
    delay(50);
}

template <typename T>
int EEPROM_writeAnything(int address, const T& value) {
  const byte* p = (const byte*)(const void*)&value;
  for (unsigned int i = 0; i < sizeof(T); i++) {
    EEPROM.update(address++, *p++);
  }
  return sizeof(T);
}

uint8_t EEPROM_readCounter() {
  return EEPROM.read(0);
}

void EEPROM_writeCounter(uint8_t count) {
  EEPROM.update(0, count);
}


template <typename T>
int EEPROM_readAnything(int address, T& value) {
  byte* p = (byte*)(void*)&value;
  for (unsigned int i = 0; i < sizeof(T); i++) {
    *p++ = EEPROM.read(address++);
  }
  return sizeof(T);
}

void EEPROM_readAllRecords(float* buffer) {
  uint8_t count = EEPROM_readCounter();
  int address = EEPROM_BASE;

  for (uint8_t r = 0; r < count; r++) {
    for (uint8_t i = 0; i < FLOATS_PER_RECORD; i++) {
      EEPROM.get(address, *buffer++);
      address += sizeof(float);
    }
  }
}
