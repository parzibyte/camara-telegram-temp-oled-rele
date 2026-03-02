#ifndef FOCO_H
#define FOCO_H
#include "Arduino.h"

enum class MODO_ENCENDIDO_FOCO
{
  AUTOMATICO,
  MANUAL
};

extern MODO_ENCENDIDO_FOCO modoEncendidoFoco;

#define PIN_FOCO GPIO_NUM_12
extern bool elFocoEstaEncendido;
void encenderFoco();
void apagarFoco();

#endif