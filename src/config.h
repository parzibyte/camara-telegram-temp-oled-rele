#ifndef CONFIG_H
#define CONFIG_H
#include <WiFi.h>
#include <ESPmDNS.h>
#include "time.h"
#include "credenciales.h"
#define NOMBRE_HOST_DISPOSITIVO "esp32cam-ota"
#define UN_DIA_EN_SEGUNDOS (24 * 60 * 60)
#define TIEMPO_MAXIMO_SINCRONIZACION_NTP 20000
bool sincronizarNTP();
bool conectarWifi();
#endif