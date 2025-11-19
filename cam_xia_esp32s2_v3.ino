/* Programa minimo para acceder a los datos de la camara OV2640
   del modulo  XIAO ESP32-S3 sense

**************************************
   Código para la CAMARA ROJA ⠀⠀
**************************************

   (c) 2025 Fernando Angeles
   Instituto de Astronomía
   Universidad Nacional Autónoma de México 
*/
#include "esp_camera.h"
#include "Wire.h"

// Pines para modulo XIAO ESP32S3 (definidos por el hardware)
#define PWDN_GPIO_NUM  -1
#define RESET_GPIO_NUM -1
#define XCLK_GPIO_NUM  10
#define SIOD_GPIO_NUM  40
#define SIOC_GPIO_NUM  39

#define Y9_GPIO_NUM    48
#define Y8_GPIO_NUM    11
#define Y7_GPIO_NUM    12
#define Y6_GPIO_NUM    14
#define Y5_GPIO_NUM    16
#define Y4_GPIO_NUM    18
#define Y3_GPIO_NUM    17
#define Y2_GPIO_NUM    15
#define VSYNC_GPIO_NUM 38
#define HREF_GPIO_NUM  47
#define PCLK_GPIO_NUM  13

#define I2C_SDA        4
#define I2C_SCL        5

// inicialización de la camara
void setup_camera() {
  camera_config_t       config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer   = LEDC_TIMER_0;
  config.pin_d0       = Y2_GPIO_NUM;
  config.pin_d1       = Y3_GPIO_NUM;
  config.pin_d2       = Y4_GPIO_NUM;
  config.pin_d3       = Y5_GPIO_NUM;
  config.pin_d4       = Y6_GPIO_NUM;
  config.pin_d5       = Y7_GPIO_NUM;
  config.pin_d6       = Y8_GPIO_NUM;
  config.pin_d7       = Y9_GPIO_NUM;
  config.pin_xclk     = XCLK_GPIO_NUM;
  config.pin_pclk     = PCLK_GPIO_NUM;
  config.pin_vsync    = VSYNC_GPIO_NUM;
  config.pin_href     = HREF_GPIO_NUM;
  config.pin_sscb_sda = SIOD_GPIO_NUM;
  config.pin_sscb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn     = PWDN_GPIO_NUM;
  config.pin_reset    = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.frame_size   = FRAMESIZE_VGA;      // 640x480 resolución VGA
  config.pixel_format = PIXFORMAT_RGB565;   // formato de pixel 2BPP  byte bajo: RRRRRGGG byte alto: GGGBBBBB
  config.grab_mode    = CAMERA_GRAB_LATEST;
  config.fb_location  = CAMERA_FB_IN_PSRAM;
  config.jpeg_quality = 15;
  config.fb_count     = 1;

  // Inicializa la cámara
  if (esp_camera_init(&config) != ESP_OK) {
    while (1); // Ciclo infinito de error
  }
}

void setup() {
  Serial.begin(115200);      // inicia puerto serie
//  setup_camera();            // inicia camara
  Wire.begin(I2C_SDA, I2C_SCL);              // inicia I2C
  delay(10);
}

void loop() {
  char chanel;
  
  if (Serial.available()>0)
  {
    while (Serial.available()>0)
      chanel = Serial.read();
    Serial.flush();
    setup_camera();            // inicia camara
    camera_fb_t *fb = esp_camera_fb_get(); // captura imagen
    if (fb)
      {
        switch (chanel)
        {
          case 'r': 
            for (int i=0; i<fb->len ; i+=2)
              fb->buf[i >> 1] = (fb->buf[i] & 0xF8) >> 3; // extrae el canal rojo
            Serial.write(fb->buf, (fb->len) >> 1);
          break;
          case 'b':
            for (int i=0; i<fb->len ; i+=2)
              fb->buf[i >> 1] = (fb->buf[i+1] & 0x1F); // extrae el canal azul
            Serial.write(fb->buf, (fb->len) >> 1);
          break;  
        }
        Serial.flush();
        esp_camera_return_all();
//        esp_camera_fb_return(fb);                     // libera buffer
      }
  }
  delay(10);                             // retardo de ciclo
}