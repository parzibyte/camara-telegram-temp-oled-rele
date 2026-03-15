#include "telegram.h"

bool enviarMensajeATelegram(String &apuntadorUltimoEstado)
{

  if (!client.connect(HOST_TELEGRAM, 443))
  {
    apuntadorUltimoEstado = "EEMT";
    return false;
  }
  apuntadorUltimoEstado = "EMT";

  String payload = "{\"chat_id\": \"" + String(ID_CHAT_TELEGRAM) +
                   "\",\"parse_mode\":\"HTML\",\"text\": \"" +
                   "Modo foco: <b>" + (modoEncendidoFoco == MODO_ENCENDIDO_FOCO::AUTOMATICO ? "Automático 🤖" : "Manual 🛠️") + "</b>.\nEstado foco: <b>" +
                   (elFocoEstaEncendido ? "Encendido 💡" : "Apagado ⚫") + "</b>.\n📸 Compresión JPEG <b>" + String(ultimaCompresion) +
                   "</b> resolución <b>" + String(ultimaResolucion) + "</b>.\n¿Hay alguien ahí? " + (detectadaPresenciaConSensorPIR ? "Sí" : "No") +
                   ".\n🌡️ <b>" + String(ultimaTemperatura) + " °C</b>" +
                   ".\n/start: mostrar este mensaje"
                   ".\n/apagar: cambiar foco a estado manual y forzar apagado"
                   ".\n/encender: cambiar foco a estado manual y forzar encendido"
                   ".\n/automatico: cambiar foco a estado automático"
                   ".\n/manual: cambiar foco a estado manual"
                   ".\n/set_config compresión resolución: cambiar configuración cámara 📸. Compresión debe ser 0-63, resolución 0-13. Ejemplos:\nBalanceado: <code>/set_config 22 12</code>\nMáxima calidad: <code>/set_config 5 13</code>\nMáximo FPS: <code>/set_config 32 8</code>"
                   ".\n/foto: enviar una foto"
                   "\"}";

  client.print("POST /bot");
  client.print(TOKEN_BOT_TELEGRAM);
  client.println("/sendMessage HTTP/1.1");
  client.print("Host: ");
  client.println(HOST_TELEGRAM);
  client.println("Content-Type: application/json");
  client.print("Content-Length: ");
  client.println(payload.length());
  client.println("Connection: close");
  client.println();

  client.print(payload);

  char estadoRespuestaHttp[32];
  size_t i = 0;

  unsigned long inicioDeEnvioDeMensaje = millis();
  while (client.connected() && millis() - inicioDeEnvioDeMensaje < TIMEOUT_OPERACIONES_HTTP_TELEGRAM)
  {
    if (client.available())
    {
      char c = client.read();
      if (c == '\n')
        break;
      if (i < sizeof(estadoRespuestaHttp) - 1)
        estadoRespuestaHttp[i++] = c;
    }
  }
  estadoRespuestaHttp[i] = '\0';

  client.stop();
  client.flush();
  return strstr(estadoRespuestaHttp, "200 OK") != nullptr;
}

bool enviarFotoATelegram(bool forzar, String &apuntadorUltimoEstado)
{

  if (!detectadaPresenciaConSensorPIR && !forzar)
  {
    vTaskDelay(pdMS_TO_TICKS(100));
    return true;
  }

  apuntadorUltimoEstado = "TF";
  camera_fb_t *foto;
  // Obtenemos un frame fresco como lechuga
  for (uint8_t i = 0; i < FB_COUNT_CAMARA; i++)
  {
    foto = esp_camera_fb_get();
    if (foto == NULL)
    {
      break;
    }
    esp_camera_fb_return(foto);
  }
  foto = esp_camera_fb_get();

  if (!foto)
  {
    apuntadorUltimoEstado = "EF";
    return false;
  }

  client.setTimeout(TIMEOUT_OPERACIONES_HTTP_TELEGRAM);
  if (!client.connect(HOST_TELEGRAM, 443))
  {
    apuntadorUltimoEstado = "ETF";
    Serial.println("Conexión fallida");
    esp_camera_fb_return(foto);
    return false;
  }

  uint32_t ahora = time(NULL);
  char cadenaContenedoraFechaYHora[32];
  time_t ahoraComoTimeT = ahora;
  struct tm *tm_info = localtime(&ahoraComoTimeT);
  strftime(cadenaContenedoraFechaYHora, sizeof(cadenaContenedoraFechaYHora), "%Y-%m-%d %H:%M:%S", tm_info);
  String descripcionFoto = "Parece que hay alguien cerca a las " + String(cadenaContenedoraFechaYHora) + " mientras la temperatura era " + String(ultimaTemperatura, 2) + " grados celsius.\nEsta pesó " + String(foto->len) + " bytes\n¿Otra foto? usa /foto";
  if (forzar)
  {
    descripcionFoto = "Aquí tienes la foto solicitada tomada a las " + String(cadenaContenedoraFechaYHora) + " mientras la temperatura era " + String(ultimaTemperatura, 2) + " grados celsius.\nEsta pesó " + String(foto->len) + " bytes\n¿Otra foto? usa /foto";
  }

  const uint32_t longitudPeticion =
      (sizeof(ENCABEZADO_HTTP_CHAT_ID) - 1) +
      (sizeof(ID_CHAT_TELEGRAM) - 1) +
      (sizeof(ENCABEZADO_HTTP_DESCRIPCION_FOTO) - 1) +
      descripcionFoto.length() +
      (sizeof(ENCABEZADO_HTTP_FOTO) - 1) +
      foto->len +
      (sizeof(FINAL_ENCABEZADO_HTTP) - 1);

  client.print("POST /bot");
  client.print(TOKEN_BOT_TELEGRAM);
  client.print("/sendPhoto HTTP/1.1\r\n");
  client.print("Host: ");
  client.println(HOST_TELEGRAM);
  client.printf("Content-Type: multipart/form-data; boundary=%s\r\n", BOUNDARY_FOTO_TELEGRAM);
  client.printf("Content-Length: %u\r\n", longitudPeticion);
  client.println("Connection: close");
  client.println();

  client.print(ENCABEZADO_HTTP_CHAT_ID);
  client.print(ID_CHAT_TELEGRAM);

  client.print(ENCABEZADO_HTTP_DESCRIPCION_FOTO);
  client.print(descripcionFoto);
  client.print(ENCABEZADO_HTTP_FOTO);

  size_t bytesFotoEnviadosATelegram = 0;

  uint32_t ultimaVezQueEnviamos = millis();
  while (bytesFotoEnviadosATelegram < foto->len)
  {
    if (millis() - ultimaVezQueEnviamos > TIMEOUT_OPERACIONES_HTTP_TELEGRAM)
    {
      apuntadorUltimoEstado = "TOF";
      client.stop();
      esp_camera_fb_return(foto);
      return false;
    }

    size_t cantidadBytesParaEnviarEnEstaInvocacion = min(TAMANO_FRAGMENTO_ENVIO_FOTO, foto->len - bytesFotoEnviadosATelegram);
    size_t bytesEscritosEnEstaInvocacion = client.write(foto->buf + bytesFotoEnviadosATelegram, cantidadBytesParaEnviarEnEstaInvocacion);

    if (bytesEscritosEnEstaInvocacion > 0)
    {
      bytesFotoEnviadosATelegram += bytesEscritosEnEstaInvocacion;
      ultimaVezQueEnviamos = millis();
    }
    else
    {
      yield();
    }
  }

  client.print(FINAL_ENCABEZADO_HTTP);

  esp_camera_fb_return(foto);
  /*
  Lo que podríamos lograr con un readUntil y un indexOf pero queremos
  ahorrar RAM
  */
  char status[32];
  size_t i = 0;
  uint32_t inicioDeRespuestaHttp = millis();

  while (millis() - inicioDeRespuestaHttp < TIMEOUT_OPERACIONES_HTTP_TELEGRAM)
  {
    if (client.available())
    {
      char c = client.read();
      inicioDeRespuestaHttp = millis();
      if (c == '\n')
        break;
      if (i < sizeof(status) - 1)
        status[i++] = c;
    }

    if (!client.connected() && !client.available())
    {
      break;
    }
    yield();
  }

  status[i] = '\0';
  client.stop();

  bool exito = (strstr(status, "200 OK") != nullptr);

  if (!exito)
  {
    apuntadorUltimoEstado = "ETO";
  }
  return exito;
}

bool revisarTelegram(String &apuntadorUltimoEstado)
{
  if (!client.connect(HOST_TELEGRAM, 443))
  {
    Serial.println("Fallo conexión Telegram");
    apuntadorUltimoEstado = "UER";
    return false;
  }
  apuntadorUltimoEstado = "UPD";

  client.print("GET /bot");
  client.print(TOKEN_BOT_TELEGRAM);
  //client.print("/getUpdates?limit=1&offset=");
  client.print("/getUpdates?limit=");
  client.print(CANTIDAD_ACTUALIZACIONES_POR_PETICION);
  client.print("&offset=");
  client.print(idUltimaActualizacionBotTelegram + 1);
  client.println(" HTTP/1.1");
  client.print("Host: ");
  client.println(HOST_TELEGRAM);
  client.println("Connection: close");
  client.println();

  while (client.connected())
  {
    String line = client.readStringUntil('\n');
    if (line == "\r")
      break;
  }

  String cuerpoRespuesta;
  while (client.available())
  {
    cuerpoRespuesta += char(client.read());
  }
  client.stop();

  JsonDocument documentoJsonActualizacionBotTelegram;
  DeserializationError errorAlDecodificarJson = deserializeJson(documentoJsonActualizacionBotTelegram, cuerpoRespuesta);
  if (errorAlDecodificarJson)
  {
    Serial.println("JSON inválido");
    apuntadorUltimoEstado = "EJU";
    return false;
  }

  JsonArray actualizacionesTelegram = documentoJsonActualizacionBotTelegram["result"].as<JsonArray>();
  for (JsonObject actualizacionTelegram : actualizacionesTelegram)
  {
    uint32_t idActualizacion = actualizacionTelegram["update_id"];
    if (idActualizacion > idUltimaActualizacionBotTelegram)
    {
      idUltimaActualizacionBotTelegram = idActualizacion;
    }

    const char *contenidoDelMensaje = actualizacionTelegram["message"]["text"];
    if (contenidoDelMensaje)
    {
      if (strcmp(contenidoDelMensaje, "/automatico") == 0)
      {
        modoEncendidoFoco = MODO_ENCENDIDO_FOCO::AUTOMATICO;
      }

      if (strcmp(contenidoDelMensaje, "/manual") == 0)
      {
        modoEncendidoFoco = MODO_ENCENDIDO_FOCO::MANUAL;
      }

      if (strcmp(contenidoDelMensaje, "/encender") == 0)
      {
        modoEncendidoFoco = MODO_ENCENDIDO_FOCO::MANUAL;
        encenderFocoSiEstaOscuro();
      }

      if (strcmp(contenidoDelMensaje, "/apagar") == 0)
      {
        modoEncendidoFoco = MODO_ENCENDIDO_FOCO::MANUAL;
        apagarFoco();
      }
      if (strcmp(contenidoDelMensaje, "/foto") == 0)
      {
        return enviarFotoATelegram(true, apuntadorUltimoEstado);
      }
      if (strncmp(contenidoDelMensaje, "/set_config", 11) == 0)
      {
        int compresionJpeg, resolucion;
        if (sscanf(contenidoDelMensaje, "/set_config %d %d", &compresionJpeg, &resolucion) == 2)
        {
          configurarSensorCamara(compresionJpeg, (framesize_t)resolucion);
          ultimaCompresion = compresionJpeg;
          ultimaResolucion = resolucion;
        }
      }
    }
  }
  if (actualizacionesTelegram.size() > 0)
  {
    return enviarMensajeATelegram(apuntadorUltimoEstado);
  }
  return true;
}

void taskEnviarFotoTelegram(void *)
{
  bool leTocaALafoto = true;
  int cantidadErrores = 0;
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
    if (leTocaALafoto || detectadaPresenciaConSensorPIR)
    {
      Serial.println("Turno de foto");
      if (!enviarFotoATelegram(false, ultimoEstado))
      {
        cantidadErrores++;
      }
      else
      {
        cantidadErrores = 0;
      }
    }
    else
    {
      if (!revisarTelegram(ultimoEstado))
      {
        cantidadErrores++;
      }
      else
      {
        cantidadErrores = 0;
      }
    }
    leTocaALafoto = !leTocaALafoto;
    if (cantidadErrores > 5)
    {
      cantidadErrores = 0; // No vaya a ser que la variable se queda así
      ESP.restart();
    }
    vTaskDelay(pdMS_TO_TICKS(100));
  }
}