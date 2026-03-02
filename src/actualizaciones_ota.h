#ifndef ACTUALIZACIONES_OTA_H
#define ACTUALIZACIONES_OTA_H
#include <Arduino.h>
#include <ArduinoOTA.h>
#include <Adafruit_SSD1306.h>
#include "pantalla.h"
#include "config.h"
extern SemaphoreHandle_t semaforoActualizacionesOTA;
extern bool estaRecibiendoActualizaciones;
extern Adafruit_SSD1306 display;
void configurarOTA();
#endif