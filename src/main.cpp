#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <config.h>
#include "telegram.h"
#include "config.h"
#include "camara.h"
#include "foco.h"
#include "pantalla.h"
#include "utiles.h"
#include "temperatura.h"
#include "presencia.h"
#include "actualizaciones_ota.h"

Adafruit_SSD1306 display(ANCHO_OLED, ALTO_OLED, &Wire, -1);
DHT dht(PIN_DHT22, DHT22);
WiFiClientSecure client;
float ultimaTemperatura = 0.0;
bool detectadaPresenciaConSensorPIR = false;
int ultimaCompresion = COMPRESION_JPEG_INICIAL;
int ultimaResolucion = RESOLUCION_INICIAL;
String ultimoEstado = "";
bool estaRecibiendoActualizaciones = false;
SemaphoreHandle_t semaforoActualizacionesOTA = NULL;
MODO_ENCENDIDO_FOCO modoEncendidoFoco = MODO_ENCENDIDO_FOCO::AUTOMATICO;
bool elFocoEstaEncendido = false;
uint32_t idUltimaActualizacionBotTelegram = 0;

void setup()
{
  Serial.begin(115200);
  dht.begin();
  pinMode(PIN_PIR, INPUT);
  pinMode(PIN_FOCO, OUTPUT);
  if (!conectarWifi())
  {
    ESP.restart();
  }
  if (!sincronizarNTP())
  {
    ESP.restart();
  }
  setenv("TZ", "CST6", 1);
  tzset();

  client.setCACert(TELEGRAM_CERTIFICATE_ROOT);
  if (!inicializarCamara())
  {
    ESP.restart();
  }

  semaforoActualizacionesOTA = xSemaphoreCreateMutex();
  configurarOTA();
  Wire.begin(OLED_SDA, OLED_SCL);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  xTaskCreate(taskRevisarPIR, "pir", 1800, NULL, 1, NULL);       // Originalmente todas tenían 8196 Decía que sobran 6624, ocupa solo 1400 aproximadamente, pero le daré 1800
  xTaskCreate(taskRevisarTemp, "temp", 1500, NULL, 2, NULL);     // Sobran 6800, lo mismo
  xTaskCreate(refrescarPantalla, "screen", 8196, NULL, 2, NULL); // Sobran 6500. Con 1500 me daba stackoverflow
  xTaskCreate(taskEnviarFotoTelegram, "telegram", 16000, NULL, 1, NULL);
}
void loop()
{
  ArduinoOTA.handle();
}