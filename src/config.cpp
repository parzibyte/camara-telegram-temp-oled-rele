#include "config.h"
bool conectarWifi()
{
  Serial.println("Conectando wifi...");
  WiFi.mode(WIFI_STA);

  WiFi.begin(NOMBRE_RED_WIFI, PASSWORD_RED_WIFI);

  WiFi.setTxPower(WIFI_POWER_19_5dBm);

  unsigned long inicio = millis();
  const unsigned long TIEMPO_LIMITE = 10000; // 10 segundos máximo de espera

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");

    if (millis() - inicio > TIEMPO_LIMITE)
    {
      Serial.println("\nError: Tiempo de espera agotado.");
      return false;
    }
  }

  Serial.println("\nWiFi Conectado!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
  if (!MDNS.begin(NOMBRE_HOST_DISPOSITIVO))
  {
    Serial.println("Error al iniciar mDNS");
  }
  else
  {
    Serial.print("mDNS iniciado. Acceder via: http://");
    Serial.print(NOMBRE_HOST_DISPOSITIVO);
    Serial.println(".local");
    MDNS.addService("http", "tcp", 80);
  }

  return true;
}
bool sincronizarNTP()
{
  // Esta es una función asíncrona, por eso debemos comprobar
  // si la sincronización ha sido exitosa usando delay más abajo
  configTime(0, 0, "pool.ntp.org", "time.nist.gov");
  time_t ahora = time(nullptr);
  unsigned long inicioSincronizacion = millis();

  /*
  Necesitamos saber si estamos al menos en el 2 de enero de 1970. Si no,
  es porque no se ha sincronizado correctamente, ya que por defecto
  si no sincronizamos nada se nos va a mostrar la fecha unix
  */

  while (ahora < UN_DIA_EN_SEGUNDOS && millis() - inicioSincronizacion < TIEMPO_MAXIMO_SINCRONIZACION_NTP)
  {
    delay(500);
    ahora = time(nullptr);
  }

  if (ahora < UN_DIA_EN_SEGUNDOS)
  {
    return false;
  }
  return true;
}