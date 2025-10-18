/**
 * ESP32 Access Point para Robot Cuadrúpedo
 * 
 * Este módulo configura el ESP32 como punto de acceso WiFi para permitir
 * la conexión de otros dispositivos (controlador de servos y ESP32-CAM)
 * 
 * NOTA: Este módulo es OPCIONAL. Puedes usar un router WiFi normal o
 * el hotspot de tu celular en su lugar.
 * 
 * Hardware: ESP32-C3 (o cualquier ESP32)
 */

#include <WiFi.h>
#include "esp_wifi.h"
#include "config.h"

// Variable para controlar el tiempo entre chequeos
unsigned long lastCheckTime = 0;

void setup() {
  // Inicializar comunicación serial
  Serial.begin(SERIAL_BAUDRATE);
  delay(1000);
  
  #ifdef DEBUG_ENABLED
  Serial.println("\n========================================");
  Serial.println("ESP32 Access Point - Robot Cuadrúpedo");
  Serial.println("========================================\n");
  #endif

  // Configurar ESP32 en modo Access Point
  WiFi.mode(WIFI_MODE_AP);
  
  // Iniciar el Access Point con configuración personalizada
  WiFi.softAP(
    AP_SSID, 
    AP_PASSWORD, 
    AP_CHANNEL, 
    AP_SSID_HIDDEN, 
    AP_MAX_CONNECTIONS
  );

  // Mostrar información de la red creada
  Serial.println("✓ Access Point iniciado correctamente");
  Serial.print("  SSID: ");
  Serial.println(AP_SSID);
  Serial.print("  IP: ");
  Serial.println(WiFi.softAPIP());
  Serial.print("  Canal: ");
  Serial.println(AP_CHANNEL);
  Serial.print("  Máximo de conexiones: ");
  Serial.println(AP_MAX_CONNECTIONS);
  Serial.println("\nEsperando conexiones...\n");
}

void loop() {
  unsigned long currentTime = millis();
  
  // Verificar clientes conectados cada cierto intervalo
  if (currentTime - lastCheckTime >= CLIENT_CHECK_INTERVAL) {
    lastCheckTime = currentTime;
    checkConnectedClients();
  }
}

/**
 * Verifica y muestra información de los dispositivos conectados al AP
 */
void checkConnectedClients() {
  wifi_sta_list_t clients;
  
  if (esp_wifi_ap_get_sta_list(&clients) == ESP_OK) {
    Serial.println("----------------------------------------");
    Serial.printf("Dispositivos conectados: %d\n", clients.num);
    
    if (clients.num == 0) {
      Serial.println("  (ningún dispositivo conectado)");
    } else {
      #ifdef SHOW_CLIENT_MAC
      for (int i = 0; i < clients.num; i++) {
        const wifi_sta_info_t& sta = clients.sta[i];
        char macAddress[18];
        
        snprintf(
          macAddress, 
          sizeof(macAddress), 
          "%02X:%02X:%02X:%02X:%02X:%02X",
          sta.mac[0], sta.mac[1], sta.mac[2],
          sta.mac[3], sta.mac[4], sta.mac[5]
        );
        
        Serial.printf("  • Cliente %d - MAC: %s\n", i + 1, macAddress);
      }
      #endif
    }
    
    Serial.println("----------------------------------------\n");
  } else {
    #ifdef DEBUG_ENABLED
    Serial.println("⚠ Error al obtener la lista de clientes.");
    #endif
  }
}