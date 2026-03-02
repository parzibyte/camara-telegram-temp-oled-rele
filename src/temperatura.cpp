#include "temperatura.h"
void taskRevisarTemp(void *)
{

  while (true)
  {

    // Revisión de actualizaciones OTA
    bool recibiendoActualizacionesOTALocal = false;
    if (xSemaphoreTake(semaforoActualizacionesOTA, pdMS_TO_TICKS(100)) == pdTRUE)
    {
      recibiendoActualizacionesOTALocal = estaRecibiendoActualizaciones;
      xSemaphoreGive(semaforoActualizacionesOTA);
    }
    if (recibiendoActualizacionesOTALocal)
    {
      vTaskDelay(pdMS_TO_TICKS(10));
      continue;
    }
    float temperatura = dht.readTemperature();
    if (!isnan(temperatura))
    {
      ultimaTemperatura = temperatura;
    }
    vTaskDelay(pdMS_TO_TICKS(500));
    // UBaseType_t stackLibre = uxTaskGetStackHighWaterMark(NULL);
    // Serial.printf("Libre en revisar TEMP: %d\n", stackLibre);
  }
}