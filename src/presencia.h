#ifndef PRESENCIA_H
#define PRESENCIA_H
#include "Arduino.h"
#include "foco.h"
#define PIN_PIR GPIO_NUM_2
#define TIEMPO_MANTENER_ENCENDIDO_FOCO_SIN_PRESENCIA 10000
extern bool estaRecibiendoActualizaciones;
extern bool detectadaPresenciaConSensorPIR;
extern SemaphoreHandle_t semaforoActualizacionesOTA;
extern MODO_ENCENDIDO_FOCO modoEncendidoFoco;
void taskRevisarPIR(void *);
#endif