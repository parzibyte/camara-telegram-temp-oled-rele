#include "presencia.h"
void taskRevisarPIR(void *)
{
  unsigned long ultimaVezQueSeDetectoMovimiento = 0;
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
    if (digitalRead(PIN_PIR))
    {
      ultimaVezQueSeDetectoMovimiento = millis();
      if (!detectadaPresenciaConSensorPIR)
      {
        detectadaPresenciaConSensorPIR = true;
        if (modoEncendidoFoco == MODO_ENCENDIDO_FOCO::AUTOMATICO)
        {
          encenderFocoSiEstaOscuro();
        }
        // On encendido
      }
    }
    if (detectadaPresenciaConSensorPIR && millis() - ultimaVezQueSeDetectoMovimiento >= TIEMPO_MANTENER_ENCENDIDO_FOCO_SIN_PRESENCIA)
    {
      // On apagado

      detectadaPresenciaConSensorPIR = false;
      if (modoEncendidoFoco == MODO_ENCENDIDO_FOCO::AUTOMATICO)
      {
        apagarFoco();
      }
    }

    vTaskDelay(pdMS_TO_TICKS(50));
    // UBaseType_t stackLibre = uxTaskGetStackHighWaterMark(NULL);
    // Serial.printf("Libre en revisar PIR: %d\n", stackLibre);
  }
}