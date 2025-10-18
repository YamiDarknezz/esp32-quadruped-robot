/**
 * ESP32-CAM Configuration
 * 
 * Este archivo contiene todas las configuraciones del módulo de cámara
 * Modifica estos valores según tus necesidades
 */

#ifndef CONFIG_H
#define CONFIG_H

#include <esp32cam.h>

// ========================================
// CONFIGURACIÓN DE RED
// ========================================

// Credenciales WiFi del Access Point
static const char* WIFI_SSID = "ESP32_Spyder";
static const char* WIFI_PASS = "EspSpyder";

// Configuración de IP estática (recomendado para mejor estabilidad)
#define USE_STATIC_IP true

// IP estática del ESP32-CAM
const IPAddress STATIC_IP(192, 168, 4, 20);

// IP del gateway (normalmente el router o AP)
const IPAddress GATEWAY_IP(192, 168, 4, 1);

// Máscara de subred
const IPAddress SUBNET_MASK(255, 255, 255, 0);

// Puerto del servidor web
const int WEB_SERVER_PORT = 80;


// ========================================
// CONFIGURACIÓN DE LA CÁMARA
// ========================================

// Resolución inicial de la cámara (ancho x alto)
// Opciones comunes:
// - 160x120   (QQVGA)
// - 320x240   (QVGA)
// - 640x480   (VGA)
// - 800x600   (SVGA)
// - 1024x768  (XGA)
// - 1280x1024 (SXGA)
// - 1600x1200 (UXGA)
const int CAMERA_WIDTH = 1024;
const int CAMERA_HEIGHT = 768;

// Calidad JPEG (0-100, mayor = mejor calidad pero más datos)
// Recomendado: 60-80 para streaming, 80-95 para fotos
const int JPEG_QUALITY = 80;

// Tipo de placa de cámara (no modificar a menos que uses otro modelo)
// Opciones: pins::AiThinker, pins::WROVER_KIT, pins::ESP_EYE, pins::M5STACK_PSRAM
#define CAMERA_MODEL_AI_THINKER


// ========================================
// CONFIGURACIÓN DEL LED FLASH
// ========================================

// Pin del LED flash integrado
const int LED_PIN = 4;

// Estado inicial del LED (LOW = apagado, HIGH = encendido)
const int LED_INITIAL_STATE = LOW;

// Brillo del LED PWM (0-255) - si quieres usar PWM en lugar de ON/OFF
// const int LED_BRIGHTNESS = 128;


// ========================================
// CONFIGURACIÓN DEL SISTEMA
// ========================================

// Velocidad del puerto serial (bits por segundo)
const long SERIAL_BAUDRATE = 115200;

// Tiempo de espera antes de reiniciar en caso de error (milisegundos)
const unsigned long RESTART_DELAY = 5000;

// Tiempo de espera inicial al inicio (milisegundos)
const unsigned long INITIAL_DELAY = 2000;


// ========================================
// CONFIGURACIÓN AVANZADA
// ========================================

// Habilitar CORS (permite acceso desde cualquier origen)
// Útil si vas a acceder desde una página web externa
#define ENABLE_CORS true

// Timeout de conexión WiFi (milisegundos)
const unsigned long WIFI_TIMEOUT = 10000;

// Habilitar mensajes de depuración detallados
#define DEBUG_VERBOSE false


// ========================================
// CONFIGURACIÓN DE ENDPOINTS
// ========================================

// Rutas del servidor web (puedes personalizarlas)
#define ENDPOINT_HOME "/"
#define ENDPOINT_LED_ON "/led/on"
#define ENDPOINT_LED_OFF "/led/off"
#define ENDPOINT_RESOLUTIONS "/resolutions.csv"
#define ENDPOINT_IMAGE "/{width}x{height}.{format}"

#endif // CONFIG_H