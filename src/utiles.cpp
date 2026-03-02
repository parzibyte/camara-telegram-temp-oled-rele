#include "utiles.h"

int obtenerMsActual()
{
  struct timeval tv;
  gettimeofday(&tv, NULL);
  return (tv.tv_usec / 1000);
}