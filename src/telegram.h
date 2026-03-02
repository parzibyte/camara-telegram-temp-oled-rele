#ifndef TELEGRAM_H
#define TELEGRAM_H
#include "Arduino.h"
#include "ArduinoJson.h"
#include <esp_camera.h>
#include <WiFiClientSecure.h>
#include "credenciales.h"
#include "config.h"
#include "utiles.h"
#include "foco.h"
#include "camara.h"
extern uint32_t idUltimaActualizacionBotTelegram;
extern SemaphoreHandle_t semaforoActualizacionesOTA;
extern bool estaRecibiendoActualizaciones;
extern WiFiClientSecure client;
extern bool detectadaPresenciaConSensorPIR;
extern float ultimaTemperatura;
extern float ultimaTemperatura;
extern int ultimaCompresion;
extern int ultimaResolucion;
extern int ultimoModo;
extern MODO_ENCENDIDO_FOCO modoEncendidoFoco;
extern bool elFocoEstaEncendido;
extern String ultimoEstado;
// Robado de: https://github.com/witnessmenow/Universal-Arduino-Telegram-Bot/blob/master/src/TelegramCertificate.h
static const char TELEGRAM_CERTIFICATE_ROOT[] PROGMEM = R"=EOF=(
-----BEGIN CERTIFICATE-----
MIIDxTCCAq2gAwIBAgIBADANBgkqhkiG9w0BAQsFADCBgzELMAkGA1UEBhMCVVMx
EDAOBgNVBAgTB0FyaXpvbmExEzARBgNVBAcTClNjb3R0c2RhbGUxGjAYBgNVBAoT
EUdvRGFkZHkuY29tLCBJbmMuMTEwLwYDVQQDEyhHbyBEYWRkeSBSb290IENlcnRp
ZmljYXRlIEF1dGhvcml0eSAtIEcyMB4XDTA5MDkwMTAwMDAwMFoXDTM3MTIzMTIz
NTk1OVowgYMxCzAJBgNVBAYTAlVTMRAwDgYDVQQIEwdBcml6b25hMRMwEQYDVQQH
EwpTY290dHNkYWxlMRowGAYDVQQKExFHb0RhZGR5LmNvbSwgSW5jLjExMC8GA1UE
AxMoR28gRGFkZHkgUm9vdCBDZXJ0aWZpY2F0ZSBBdXRob3JpdHkgLSBHMjCCASIw
DQYJKoZIhvcNAQEBBQADggEPADCCAQoCggEBAL9xYgjx+lk09xvJGKP3gElY6SKD
E6bFIEMBO4Tx5oVJnyfq9oQbTqC023CYxzIBsQU+B07u9PpPL1kwIuerGVZr4oAH
/PMWdYA5UXvl+TW2dE6pjYIT5LY/qQOD+qK+ihVqf94Lw7YZFAXK6sOoBJQ7Rnwy
DfMAZiLIjWltNowRGLfTshxgtDj6AozO091GB94KPutdfMh8+7ArU6SSYmlRJQVh
GkSBjCypQ5Yj36w6gZoOKcUcqeldHraenjAKOc7xiID7S13MMuyFYkMlNAJWJwGR
tDtwKj9useiciAF9n9T521NtYJ2/LOdYq7hfRvzOxBsDPAnrSTFcaUaz4EcCAwEA
AaNCMEAwDwYDVR0TAQH/BAUwAwEB/zAOBgNVHQ8BAf8EBAMCAQYwHQYDVR0OBBYE
FDqahQcQZyi27/a9BUFuIMGU2g/eMA0GCSqGSIb3DQEBCwUAA4IBAQCZ21151fmX
WWcDYfF+OwYxdS2hII5PZYe096acvNjpL9DbWu7PdIxztDhC2gV7+AJ1uP2lsdeu
9tfeE8tTEH6KRtGX+rcuKxGrkLAngPnon1rpN5+r5N9ss4UXnT3ZJE95kTXWXwTr
gIOrmgIttRD02JDHBHNA7XIloKmf7J6raBKZV8aPEjoJpL1E/QYVN8Gb5DKj7Tjo
2GTzLH4U/ALqn83/B2gX2yKQOC16jdFU8WnjXzPKej17CuPKf1855eJ1usV2GDPO
LPAvTK33sefOT6jEm0pUBsV/fdUID+Ic/n4XuKxe9tQWskMJDE32p2u0mYRlynqI
4uJEvlz36hz1
-----END CERTIFICATE-----
)=EOF=";
#define HOST_TELEGRAM "api.telegram.org"
#define BOUNDARY_FOTO_TELEGRAM "----ESP32Cam"

#define ENCABEZADO_HTTP_CHAT_ID "--" BOUNDARY_FOTO_TELEGRAM "\r\n" \
                   "Content-Disposition: form-data; name=\"chat_id\"\r\n\r\n"

#define ENCABEZADO_HTTP_DESCRIPCION_FOTO "\r\n--" BOUNDARY_FOTO_TELEGRAM "\r\n" \
                     "Content-Disposition: form-data; name=\"caption\"\r\n\r\n"
#define ENCABEZADO_HTTP_FOTO "\r\n--" BOUNDARY_FOTO_TELEGRAM "\r\n"                                         \
                   "Content-Disposition: form-data; name=\"photo\"; filename=\"esp32s3.jpg\"\r\n" \
                   "Content-Type: image/jpeg\r\n\r\n"
#define FINAL_ENCABEZADO_HTTP "\r\n--" BOUNDARY_FOTO_TELEGRAM "--\r\n"
#define TAMANO_FRAGMENTO_ENVIO_FOTO (size_t)14600
/* Cuántos bytes leer de petición de Telegram */
#define TIMEOUT_OPERACIONES_HTTP_TELEGRAM 5000
#define CANTIDAD_ACTUALIZACIONES_POR_PETICION 1
bool enviarMensajeATelegram(String &apuntadorUltimoEstado);
bool enviarFotoATelegram(bool forzar, String &apuntadorUltimoEstado);
bool revisarTelegram(String &apuntadorUltimoEstado);
void taskEnviarFotoTelegram(void *);
#endif