#include "pantalla.h"
void refrescarPantalla(void *)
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

    time_t now;
    struct tm timeinfo;

    time(&now);
    localtime_r(&now, &timeinfo);
    char hora[9];   // HH:MM:SS
    char fecha[11]; // 13/01/2025
    char segundosCadena[3];
    strftime(hora, sizeof(hora), "%H:%M", &timeinfo);
    strftime(fecha, sizeof(fecha), "%d/%m/%Y", &timeinfo);
    strftime(segundosCadena, sizeof(segundosCadena), "%S", &timeinfo);
    int milisegundos = obtenerMsActual();
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.print(modoEncendidoFoco == MODO_ENCENDIDO_FOCO::AUTOMATICO ? "AUTO" : "MANUAL");
    display.setCursor(0, 9);
    display.print(ultimoEstado);
    if (detectadaPresenciaConSensorPIR)
    {
      display.fillCircle(45, 4, 4, SSD1306_WHITE);
    }
    else
    {
      display.drawCircle(45, 4, 4, SSD1306_WHITE);
    }
    //  La temperatura mide 5 letras, tiene tamaño 2 (12*16) así que de ancho ocupa 60px, y luego ocupa su °c entonces son 72px
    display.setTextSize(2);
    display.setCursor(ANCHO_OLED - 72, 0);
    display.print(ultimaTemperatura);
    display.drawBitmap(ANCHO_OLED - 12, 0, gradoC_12x16, 12, 16, SSD1306_WHITE);
    // La hora mide 5 letras, y como su textSize es 4 mide 24x32, 24 de ancho * 5 es 120, la oled mide 128 de ancho, nos quedan 8 pixeles, para centrar empezamos x=4
    display.setTextSize(4);
    display.setCursor(4, 17);
    display.print(hora);
    /*
    ANCHO
    128 pixeles -> 59 segundos
    X           -> N segundos

    128*N/59



    */
    // display.drawLine(0,50, ANCHO_OLED*timeinfo.tm_sec/59, 50, SSD1306_WHITE);
    // El rectángulo segundero, comentado por el momento
    // display.fillRect(0, 50, ANCHO_OLED * timeinfo.tm_sec / 59, 4, SSD1306_WHITE);
    int anchoRect = 2;
    int altoRect = 4;

    // Pero sería el sobrante de pixeles, es decir ANCHO_OLED - (ANCHO*timeinfo)
    int arenaAcumulada = ANCHO_OLED * timeinfo.tm_sec / 60;
    int espacioVacio = ANCHO_OLED - arenaAcumulada;
    int xGrano = milisegundos * espacioVacio / 1000;
    int yGrano = 50;
    display.fillRect(xGrano, yGrano, anchoRect, altoRect, SSD1306_WHITE);
    // Inicia en 120-ANCHO_OLED*time, termina en 120
    display.fillRect(espacioVacio, yGrano, (arenaAcumulada), altoRect, SSD1306_WHITE);
    // Ya estamos hasta 54
    display.setTextSize(1);
    display.setCursor(ANCHO_OLED / 2 - 6, 42);
    display.print(segundosCadena);
    // Segundos chiquitos
    // Esta es centrada, pero la comento porque quiero probar MS
    display.setCursor((ANCHO_OLED / 2) - (60 / 2), 55);
    // Esta es al inicio de la línea o sea x=0, para probar ms
    // display.setCursor(0, 55);
    // display.print(fecha);
    display.print(fecha);
    display.display();
    // timeinfo.tm_sec;

    // UBaseType_t stackLibre = uxTaskGetStackHighWaterMark(NULL);
    // Serial.printf("Libre en update Screen: %d\n", stackLibre);
    // Original que nunca me dio problemas: pdMS_TO_TICKS(100). Si
    // lo bajo es por los frames del "reloj de arena"
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}