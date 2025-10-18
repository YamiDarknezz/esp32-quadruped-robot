/**
 * ESP32 Access Point Configuration
 * 
 * Este archivo contiene todas las configuraciones del punto de acceso WiFi
 * Modifica estos valores según tus necesidades
 */

#ifndef CONFIG_H
#define CONFIG_H

// ========================================
// CONFIGURACIÓN DE RED
// ========================================

// Nombre de la red WiFi del robot (SSID)
const char* AP_SSID = "ESP32_Spyder";

// Contraseña de la red WiFi (mínimo 8 caracteres)
const char* AP_PASSWORD = "EspSpyder";

// Canal WiFi (1-13, se recomienda 1, 6 u 11 para evitar interferencias)
const int AP_CHANNEL = 6;

// Número máximo de dispositivos conectados simultáneamente (1-4)
const int AP_MAX_CONNECTIONS = 4;

// Ocultar SSID (true = oculto, false = visible)
const bool AP_SSID_HIDDEN = false;


// ========================================
// CONFIGURACIÓN DEL SISTEMA
// ========================================

// Velocidad del puerto serial (bits por segundo)
const long SERIAL_BAUDRATE = 115200;

// Intervalo de tiempo entre reportes de clientes conectados (milisegundos)
const unsigned long CLIENT_CHECK_INTERVAL = 5000;  // 5 segundos


// ========================================
// CONFIGURACIÓN DE DEBUG
// ========================================

// Habilitar mensajes de depuración en el Serial Monitor
#define DEBUG_ENABLED true

// Mostrar direcciones MAC de dispositivos conectados
#define SHOW_CLIENT_MAC true

#endif // CONFIG_H/**
 * ESP32 Access Point Configuration
 * 
 * Este archivo contiene todas las configuraciones del punto de acceso WiFi
 * Modifica estos valores según tus necesidades
 */

#ifndef CONFIG_H
#define CONFIG_H

// ========================================
// CONFIGURACIÓN DE RED
// ========================================

// Nombre de la red WiFi del robot (SSID)
const char* AP_SSID = "ESP32_Spyder";

// Contraseña de la red WiFi (mínimo 8 caracteres)
const char* AP_PASSWORD = "EspSpyder";

// Canal WiFi (1-13, se recomienda 1, 6 u 11 para evitar interferencias)
const int AP_CHANNEL = 6;

// Número máximo de dispositivos conectados simultáneamente (1-4)
const int AP_MAX_CONNECTIONS = 4;

// Ocultar SSID (true = oculto, false = visible)
const bool AP_SSID_HIDDEN = false;


// ========================================
// CONFIGURACIÓN DEL SISTEMA
// ========================================

// Velocidad del puerto serial (bits por segundo)
const long SERIAL_BAUDRATE = 115200;

// Intervalo de tiempo entre reportes de clientes conectados (milisegundos)
const unsigned long CLIENT_CHECK_INTERVAL = 5000;  // 5 segundos


// ========================================
// CONFIGURACIÓN DE DEBUG
// ========================================

// Habilitar mensajes de depuración en el Serial Monitor
#define DEBUG_ENABLED true

// Mostrar direcciones MAC de dispositivos conectados
#define SHOW_CLIENT_MAC true

#endif // CONFIG_H