#include "foco.h"
void encenderFocoSiEstaOscuro()
{
  if (estaOscuro())
  {
    digitalWrite(PIN_FOCO, HIGH);
    elFocoEstaEncendido = true;
  }
}
void apagarFoco()
{
  elFocoEstaEncendido = false;
  digitalWrite(PIN_FOCO, LOW);
}
