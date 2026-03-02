#ifndef CAMARA_H
#define CAMARA_H
#include <Arduino.h>
#include <WiFiUDP.h>
#include <esp_camera.h>
#include <config.h>
#define FB_COUNT_CAMARA 2
#define COMPRESION_JPEG_INICIAL 22
#define RESOLUCION_INICIAL FRAMESIZE_SXGA
bool inicializarCamara();
bool configurarSensorCamara(int quality, framesize_t frame_size);
#endif