# ESP32-CAM Video Streamer (Opcional)

Módulo de transmisión de video en tiempo real para el robot cuadrúpedo.

## ⚠️ Nota Importante

**Este módulo es COMPLETAMENTE OPCIONAL**. El robot cuadrúpedo puede funcionar perfectamente sin cámara, ya que:

- ✅ Todos los módulos son independientes entre sí
- ✅ El control de servomotores no depende de la cámara
- ✅ Puedes construir el robot sin este componente
- ✅ Puedes agregar la cámara después si lo deseas

La cámara solo añade la capacidad de ver lo que el robot está "viendo" en tiempo real.

## 📋 Descripción

Este módulo proporciona:

- 📹 **Streaming de video en tiempo real** (formato MJPEG)
- 📸 **Captura de imágenes estáticas** (BMP/JPEG)
- 💡 **Control del LED flash** para visión nocturna
- 🌐 **Interfaz web** para control remoto
- 🔧 **Múltiples resoluciones** configurables

## 🔧 Hardware Requerido

- **1x ESP32-CAM** (modelo AI-Thinker)
- **Cable FTDI** o **programador USB-TTL** (para cargar el código)
- **Fuente de alimentación 5V** (puede ser compartida con los servos)

### ⚡ Especificaciones

- Módulo de cámara OV2640 (2MP)
- Resoluciones: desde 160x120 hasta 1600x1200
- LED flash integrado (GPIO 4)
- Soporta WiFi 802.11 b/g/n

## 📚 Librerías Requeridas

Debes instalar las siguientes librerías en Arduino IDE:

1. **esp32cam** by Yoursunny

   - Arduino IDE: `Sketch > Include Library > Manage Libraries > Buscar "esp32cam"`
   - O instalar desde: https://github.com/yoursunny/esp32cam

2. **ESP32 Board Support**
   - `File > Preferences > Additional Board Manager URLs`
   - Añadir: `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json`
   - `Tools > Board > Boards Manager > Buscar "ESP32"`

## ⚙️ Configuración

### 1. Editar `config.h`

Personaliza los siguientes parámetros según tu configuración:

```cpp
// Credenciales WiFi
static const char* WIFI_SSID = "ESP32_Spyder";
static const char* WIFI_PASS = "EspSpyder";

// IP estática (debe coincidir con tu red)
const IPAddress STATIC_IP(192, 168, 4, 20);
const IPAddress GATEWAY_IP(192, 168, 4, 1);

// Resolución inicial
const int CAMERA_WIDTH = 1024;
const int CAMERA_HEIGHT = 768;

// Calidad JPEG (0-100)
const int JPEG_QUALITY = 80;
```

### 2. Subir el código

#### ⚠️ Importante: Modo de programación

El ESP32-CAM **no tiene puerto USB integrado**. Necesitas:

1. Conectar un **adaptador FTDI/USB-TTL**:

   ```
   FTDI          ESP32-CAM
   ----          ---------
   5V     -->    5V
   GND    -->    GND
   TX     -->    RX (U0R)
   RX     -->    TX (U0T)
   ```

2. **Para entrar en modo programación**:

   - Conecta GPIO 0 (IO0) a GND
   - Presiona el botón RESET
   - Sube el código
   - Desconecta GPIO 0 de GND
   - Presiona RESET de nuevo

3. **Configuración Arduino IDE**:
   - Board: "AI Thinker ESP32-CAM"
   - Upload Speed: 115200
   - Flash Frequency: 80MHz
   - Flash Mode: QIO
   - Partition Scheme: "Huge APP (3MB No OTA)"

### 3. Verificar funcionamiento

Abre el **Monitor Serial** (115200 baudios) y deberías ver:

```
========================================
ESP32-CAM - Robot Cuadrúpedo
========================================

💡 LED configurado
✅ IP estática configurada
📡 Conectando a WiFi: ESP32_Spyder
✅ Conectado a WiFi
🌐 IP asignada: 192.168.4.20
📷 Cámara inicializada correctamente
📐 Resolución: 1024x768
🎨 Calidad JPEG: 80%

✅ Sistema listo
🌐 Accede a: http://192.168.4.20
========================================
```

## 🌐 Uso de la Interfaz Web

### Acceder al stream de video

1. Abre un navegador web
2. Ve a: `http://192.168.4.20` (o la IP que configuraste)
3. Verás una tabla con las resoluciones disponibles
4. Haz clic en cualquier resolución en la columna **MJPEG** para ver el video en vivo

### Control del LED

Desde la interfaz web o mediante URLs:

- **Encender**: `http://192.168.4.20/led/on`
- **Apagar**: `http://192.168.4.20/led/off`

### Captura de imágenes

Para capturar una foto en resolución específica:

- **JPEG**: `http://192.168.4.20/1024x768.jpg`
- **BMP**: `http://192.168.4.20/640x480.bmp`

## 📊 Resoluciones Disponibles

| Nombre | Resolución | Uso recomendado                |
| ------ | ---------- | ------------------------------ |
| QQVGA  | 160x120    | Máxima velocidad, baja calidad |
| QVGA   | 320x240    | Streaming rápido               |
| VGA    | 640x480    | Balance velocidad/calidad      |
| SVGA   | 800x600    | Buena calidad                  |
| XGA    | 1024x768   | Alta calidad (recomendado)     |
| SXGA   | 1280x1024  | Muy alta calidad               |
| UXGA   | 1600x1200  | Máxima calidad, más lento      |

💡 **Tip**: Para streaming fluido en WiFi, usa XGA (1024x768) o inferior.

## 🔌 Integración con el Robot

### Conexión física

```
ESP32-CAM
├── 5V  ──→  Fuente de alimentación 5V
├── GND ──→  GND común
└── WiFi →  Conectado al mismo AP que el controlador
```

### Conexión de red

```
[Access Point WiFi]
       │
       ├── ESP32-CAM (192.168.4.20)
       ├── ESP32 Servos (192.168.4.10)
       └── Tu dispositivo de control
```

### Uso durante operación

1. El ESP32-CAM transmite video continuamente
2. Accede al stream desde tu celular/PC
3. Controla el robot mientras ves el video en tiempo real
4. Enciende el LED si hay poca luz

## 🎛️ Personalización

### Cambiar calidad de video

En `config.h`:

```cpp
// Para más velocidad pero menos calidad
const int JPEG_QUALITY = 60;

// Para más calidad pero menos velocidad
const int JPEG_QUALITY = 95;
```

### Cambiar resolución predeterminada

```cpp
// Para streaming más rápido
const int CAMERA_WIDTH = 640;
const int CAMERA_HEIGHT = 480;
```

### Deshabilitar IP estática

```cpp
// Usar DHCP en lugar de IP estática
#define USE_STATIC_IP false
```

## 🐛 Solución de Problemas

| Problema                      | Solución                                     |
| ----------------------------- | -------------------------------------------- |
| "Camera init failed"          | Verifica las conexiones físicas de la cámara |
| No se conecta a WiFi          | Verifica SSID y contraseña en `config.h`     |
| Video muy lento               | Reduce la resolución o calidad JPEG          |
| LED no enciende               | Verifica que el pin 4 no esté siendo usado   |
| No puedo programar            | Asegúrate de conectar GPIO0 a GND al subir   |
| Imagen oscura                 | Ajusta la exposición o enciende el LED       |
| "Brownout detector triggered" | Usa una fuente de 5V con al menos 500mA      |

## 💡 Consejos de Uso

1. **Alimentación**: El ESP32-CAM consume ~200-300mA durante streaming. Usa una fuente adecuada.

2. **Alcance WiFi**: El alcance es de ~30-50 metros. Para mayor distancia, usa una antena externa.

3. **Calor**: El módulo puede calentarse durante streaming prolongado. Es normal.

4. **Latencia**: El streaming MJPEG tiene ~200-500ms de latencia. No es adecuado para control de precisión.

5. **Múltiples clientes**: Solo 1-2 clientes pueden ver el stream simultáneamente.

## 🔗 Alternativas

Si no quieres usar el ESP32-CAM, puedes:

- 📱 Usar la cámara de tu celular con una app de streaming
- 🎥 Montar una cámara USB en una Raspberry Pi
- 🚫 Simplemente operar el robot sin video (funciona perfectamente)

## 🚀 Mejoras Futuras

Ideas para expandir este módulo:

- [ ] Agregar detección de movimiento
- [ ] Implementar reconocimiento facial
- [ ] Grabar video en tarjeta SD
- [ ] Control automático del LED según luminosidad
- [ ] Streaming a través de RTSP
- [ ] Modo de visión nocturna

## 📄 Licencia

GPL v3 - Ver LICENSE en la raíz del proyecto

## 🤝 Créditos

- **Autor:** Erick Plasencia
- **Email:** erick.plasencia54@gmail.com
- **GitHub:** [@YamiDarknezz](https://github.com/YamiDarknezz)

## 🔗 Referencias

- [esp32cam Library Documentation](https://github.com/yoursunny/esp32cam)
- [ESP32-CAM Datasheet](https://github.com/espressif/esp32-camera)
- [AI-Thinker ESP32-CAM Guide](https://randomnerdtutorials.com/esp32-cam-ai-thinker-pinout/)
