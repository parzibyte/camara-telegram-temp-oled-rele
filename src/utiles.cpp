#include "utiles.h"

int obtenerMsActual()
{
  struct timeval tv;
  gettimeofday(&tv, NULL);
  return (tv.tv_usec / 1000);
}

bool estaOscuro()
{
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo))
  {
    return false;
  }
  int hora = timeinfo.tm_hour;
  return (hora >= 18 || hora < 6);
}