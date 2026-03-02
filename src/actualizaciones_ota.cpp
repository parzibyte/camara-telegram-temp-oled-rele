#include "actualizaciones_ota.h"

void configurarOTA()
{
  ArduinoOTA.setHostname(NOMBRE_HOST_DISPOSITIVO);

  // Opcional pero no probado: poner una contraseña
  // ArduinoOTA.setPassword("hunter2");

  ArduinoOTA.onStart([]()
                     {
                      // Avisamos a todas las tareas que estamos actualizando
                       if (xSemaphoreTake(semaforoActualizacionesOTA, pdMS_TO_TICKS(100)) == pdTRUE)
                       {
                         estaRecibiendoActualizaciones = true;
                         xSemaphoreGive(semaforoActualizacionesOTA);
                       }
                       // Me espero un poco, por paranoia
                       vTaskDelay(pdMS_TO_TICKS(200));
                       // Ya estoy seguro de que nadie más va a querer usar display
                       display.clearDisplay();
                       display.setTextColor(SSD1306_WHITE);
                       display.setTextSize(3);
                       display.setCursor(0, 0);
                       display.print("OTA");
                       display.display(); });

  ArduinoOTA.onEnd([]()
                   {
                     display.clearDisplay();
                     display.setTextColor(SSD1306_WHITE);
                     display.setTextSize(2);
                     display.setCursor(0, ALTO_OLED / 2);
                     display.print("OTA END");
                     display.display();
                     ESP.restart(); });
  ArduinoOTA.onProgress([](unsigned int bytesTransferidos, unsigned int bytesTotales)
                        {
                          /*
                          100 % --> bytes totales
                          X --> bytesTransferidos

                          X =100*bytesTransferidos/bytesTotales

                          */
                          double progresoComoPorcentaje = 100 * bytesTransferidos / bytesTotales;
                          display.clearDisplay();
                          display.setTextColor(SSD1306_WHITE);
                          // La barra completa vacía
                          // display.drawRect(0, 16, ANCHO_OLED, ALTO_OLED / 2, SSD1306_WHITE);
                          /*
                          100 % -> ANCHO_OLED
                          porcentaje -> x

                          barraRellena = porcentaje/ANCHO_OLED*100;
                           */
                          int barraRellena = progresoComoPorcentaje * ANCHO_OLED / 100;
                          display.drawRect(0, 18, ANCHO_OLED, ALTO_OLED / 2, SSD1306_WHITE);
                          display.fillRect(0, 18, barraRellena, ALTO_OLED / 2, SSD1306_WHITE);
                          display.setTextSize(2);
                          display.setCursor((ANCHO_OLED / 2) - (6 * 12 / 2), 0);
                          display.printf("%6.2f%%", progresoComoPorcentaje);
                          display.display(); });
  ArduinoOTA.onError([](ota_error_t error)
                     {
                       const char *errorComoCadena;
                       switch (error)
                       {
                       case OTA_AUTH_ERROR:
                         errorComoCadena = "AUTH";
                         break;
                       case OTA_BEGIN_ERROR:
                         errorComoCadena = "BEGIN";
                         break;
                       case OTA_CONNECT_ERROR:
                         errorComoCadena = "CONNECT";
                         break;
                       case OTA_RECEIVE_ERROR:
                         errorComoCadena = "RECEIVE";
                         break;
                       case OTA_END_ERROR:
                         errorComoCadena = "END";
                         break;
                       default:
                         errorComoCadena = "UNKNOWN";
                         break;
                       }

                       display.clearDisplay();
                       display.setTextColor(SSD1306_WHITE);
                       display.setTextSize(2);
                       display.setCursor(0, (ALTO_OLED / 2) - 8); 
                       display.printf("OTA ERR:\n%s", errorComoCadena);
                       display.display();
                       delay(2000); 
                       ESP.restart(); });

  ArduinoOTA.begin();
}