#include "foco.h"
void encenderFoco()
{
  digitalWrite(PIN_FOCO, HIGH);
  elFocoEstaEncendido = true;
}
void apagarFoco()
{
  elFocoEstaEncendido = false;
  digitalWrite(PIN_FOCO, LOW);
}

