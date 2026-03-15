#include <camara.h>
#define PWDN_GPIO_NUM 32
#define RESET_GPIO_NUM -1
#define XCLK_GPIO_NUM 0
#define SIOD_GPIO_NUM 26
#define SIOC_GPIO_NUM 27
#define Y9_GPIO_NUM 35
#define Y8_GPIO_NUM 34
#define Y7_GPIO_NUM 39
#define Y6_GPIO_NUM 36
#define Y5_GPIO_NUM 21
#define Y4_GPIO_NUM 19
#define Y3_GPIO_NUM 18
#define Y2_GPIO_NUM 5
#define VSYNC_GPIO_NUM 25
#define HREF_GPIO_NUM 23
#define PCLK_GPIO_NUM 22
bool inicializarCamara()
{
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sccb_sda = SIOD_GPIO_NUM;
  config.pin_sccb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;
  config.frame_size = RESOLUCION_INICIAL;
  config.jpeg_quality = COMPRESION_JPEG_INICIAL; // calidad. Mejor calidad entre menor número. 0-63
  config.fb_count = FB_COUNT_CAMARA;
  // Mi anterior cámara se quemó o algo con el sol :'( y le puse otra XD pero está de cabeza
  if (esp_camera_init(&config) != ESP_OK)
  {
    return false;
  }
  sensor_t *s = esp_camera_sensor_get();
  if (s != NULL)
  {
    s->set_vflip(s, 1);
  }

  return true;
}

bool configurarSensorCamara(int quality, framesize_t frame_size)
{
  sensor_t *sensor = esp_camera_sensor_get();
  if (sensor == NULL)
  {
    return false;
  }
  if (quality < 0 || quality > 63)
  {
    return false;
  }
  if (frame_size < FRAMESIZE_96X96 || frame_size > FRAMESIZE_UXGA)
  {
    return false;
  }
  if (sensor->set_quality(sensor, quality) != ESP_OK)
  {
    return false;
  }
  if (sensor->set_framesize(sensor, frame_size) != ESP_OK)
  {
    return false;
  }
  return true;
}