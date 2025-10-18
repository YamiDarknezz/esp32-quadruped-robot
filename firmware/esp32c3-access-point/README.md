# ESP32 Access Point (Opcional)

Este módulo configura un ESP32 como punto de acceso WiFi para el robot cuadrúpedo.

## ⚠️ Nota Importante

**Este módulo es OPCIONAL**. Puedes reemplazarlo fácilmente con:

- 📱 Hotspot de tu celular
- 🌐 Router WiFi convencional
- 📡 Cualquier otro punto de acceso WiFi

## 📋 Descripción

El ESP32 en modo Access Point (AP) crea una red WiFi propia a la que se pueden conectar:

- El ESP32 controlador de servomotores
- El ESP32-CAM para transmisión de video
- Tu dispositivo móvil o computadora para controlar el robot

## 🔧 Hardware Requerido

- **1x ESP32-C3** (o cualquier variante de ESP32)
- **Cable USB** para programación y alimentación

## ⚙️ Configuración

### 1. Configurar credenciales WiFi

Edita el archivo `config.h` y modifica los siguientes parámetros:

```cpp
// Nombre de la red WiFi
const char* AP_SSID = "ESP32_Spyder";

// Contraseña (mínimo 8 caracteres)
const char* AP_PASSWORD = "EspSpyder";

// Canal WiFi (recomendado: 1, 6 u 11)
const int AP_CHANNEL = 6;

// Máximo de dispositivos conectados
const int AP_MAX_CONNECTIONS = 4;
```

### 2. Subir el código

1. Abre `esp32c3-access-point.ino` en Arduino IDE
2. Selecciona tu placa ESP32 en **Herramientas > Placa**
3. Selecciona el puerto correcto en **Herramientas > Puerto**
4. Haz clic en **Subir**

### 3. Verificar funcionamiento

1. Abre el **Monitor Serial** (115200 baudios)
2. Deberías ver algo como:

```
========================================
ESP32 Access Point - Robot Cuadrúpedo
========================================

✓ Access Point iniciado correctamente
  SSID: ESP32_Spyder
  IP: 192.168.4.1
  Canal: 6
  Máximo de conexiones: 4

Esperando conexiones...
```

## 📊 Monitoreo

El sistema muestra cada 5 segundos:

- Número de dispositivos conectados
- Direcciones MAC de cada cliente (opcional)

```
----------------------------------------
Dispositivos conectados: 2
  • Cliente 1 - MAC: AA:BB:CC:DD:EE:FF
  • Cliente 2 - MAC: 11:22:33:44:55:66
----------------------------------------
```

## 🔍 Depuración

Si tienes problemas, puedes habilitar/deshabilitar opciones de debug en `config.h`:

```cpp
// Habilitar mensajes de depuración
#define DEBUG_ENABLED true

// Mostrar direcciones MAC
#define SHOW_CLIENT_MAC true
```

## 📝 Notas Técnicas

- **IP del AP**: Por defecto es `192.168.4.1`
- **Rango DHCP**: `192.168.4.2` a `192.168.4.254`
- **Consumo**: ~80mA en operación normal
- **Alcance**: Aproximadamente 50-100 metros en espacio abierto

## 🚀 Alternativas

Si decides no usar este módulo, simplemente conecta los otros ESP32 a tu red WiFi existente modificando sus respectivos archivos de configuración.

## 📚 Librerías Requeridas

- **WiFi.h** (incluida en el core de ESP32)
- **esp_wifi.h** (incluida en el core de ESP32)

No se requieren librerías adicionales.

## 🐛 Solución de Problemas

| Problema                           | Solución                                          |
| ---------------------------------- | ------------------------------------------------- |
| No aparece la red WiFi             | Verifica que `AP_SSID_HIDDEN = false` en config.h |
| No se pueden conectar dispositivos | Aumenta `AP_MAX_CONNECTIONS` en config.h          |
| Conexión inestable                 | Prueba cambiando el canal WiFi (1, 6 u 11)        |
| No compila                         | Asegúrate de tener instalado el core de ESP32     |

## 🤝 Créditos

- **Autor:** Erick Plasencia
- **Email:** erick.plasencia54@gmail.com
- **GitHub:** [@YamiDarknezz](https://github.com/YamiDarknezz)

## 📄 Licencia

GPL v3 - Ver LICENSE en la raíz del proyecto
