#ifndef TEMPERATURA_H
#define TEMPERATURA_H
#include "Arduino.h"
#include <DHT.h>
#define PIN_DHT22 GPIO_NUM_13
extern DHT dht;
void taskRevisarTemp(void *);
extern bool estaRecibiendoActualizaciones;
extern SemaphoreHandle_t semaforoActualizacionesOTA;
extern float ultimaTemperatura;
#endif