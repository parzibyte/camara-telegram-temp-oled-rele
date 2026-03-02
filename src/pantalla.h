#ifndef PANTALLA_H
#define PANTALLA_H
#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "utiles.h"
#include "foco.h"
#define OLED_SDA 14
#define OLED_SCL 15
#define ANCHO_OLED 128
#define ALTO_OLED 64
extern SemaphoreHandle_t semaforoActualizacionesOTA;
extern bool estaRecibiendoActualizaciones;
extern Adafruit_SSD1306 display;
extern MODO_ENCENDIDO_FOCO modoEncendidoFoco;
extern String ultimoEstado;
extern bool detectadaPresenciaConSensorPIR;
extern float ultimaTemperatura;
const uint8_t gradoC_12x16[] PROGMEM = {
    0b00111000, 0b00000000,
    0b01000100, 0b00000000,
    0b01000100, 0b00000000,
    0b00111000, 0b00000000,

    0b00000000, 0b00000000,

    0b00111110, 0b00000000,
    0b01000000, 0b00000000,
    0b01000000, 0b00000000,
    0b01000000, 0b00000000,
    0b01000000, 0b00000000,
    0b00111110, 0b00000000,

    0b00000000, 0b00000000,
    0b00000000, 0b00000000,
    0b00000000, 0b00000000,
    0b00000000, 0b00000000,
    0b00000000, 0b00000000};
void refrescarPantalla(void *);
#endif