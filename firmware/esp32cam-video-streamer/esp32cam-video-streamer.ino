/**
 * ESP32-CAM Video Streamer para Robot Cuadrúpedo
 * 
 * Este módulo proporciona:
 * - Transmisión de video en tiempo real (MJPEG)
 * - Captura de imágenes estáticas (BMP/JPEG)
 * - Control del LED flash integrado
 * 
 * NOTA: Este módulo es OPCIONAL. El robot puede funcionar sin cámara,
 * ya que los módulos son independientes entre sí.
 * 
 * Hardware: ESP32-CAM (AI-Thinker)
 */

#include <WiFi.h>
#include <esp32cam.h>
#include <WebServer.h>
#include <StreamString.h>
#include <uri/UriBraces.h>
#include "config.h"

// Variables globales
esp32cam::Resolution resolucionInicial;
WebServer servidor(WEB_SERVER_PORT);

// HTML de la interfaz web
static const char PAGINA_INICIO[] = R"EOT(
<!doctype html>
<html lang="es">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>ESP32-CAM - Robot Cuadrúpedo</title>
<style>
body { 
  font-family: Arial, sans-serif; 
  max-width: 800px; 
  margin: 2rem auto; 
  padding: 1rem;
  background: #f5f5f5;
}
h1 { color: #333; }
table,th,td { 
  border: solid 1px #ddd; 
  border-collapse: collapse; 
  background: white;
}
th,td { padding: 0.6rem; }
th { background: #4CAF50; color: white; }
a { 
  text-decoration: none; 
  color: #2196F3;
  transition: color 0.3s;
}
a:hover { color: #0b7dda; }
footer { 
  margin-top: 2rem; 
  text-align: center;
  color: #666;
}
.controls {
  margin: 1rem 0;
  padding: 1rem;
  background: white;
  border-radius: 8px;
  box-shadow: 0 2px 4px rgba(0,0,0,0.1);
}
.btn {
  padding: 0.5rem 1rem;
  margin: 0.25rem;
  border: none;
  border-radius: 4px;
  cursor: pointer;
  font-size: 1rem;
  transition: background 0.3s;
}
.btn-on { background: #4CAF50; color: white; }
.btn-on:hover { background: #45a049; }
.btn-off { background: #f44336; color: white; }
.btn-off:hover { background: #da190b; }
</style>
</head>
<body>
<h1>📷 ESP32-CAM - Robot Cuadrúpedo</h1>

<div class="controls">
  <h3>Control del LED</h3>
  <button class="btn btn-on" onclick="toggleLED('on')">🔦 Encender LED</button>
  <button class="btn btn-off" onclick="toggleLED('off')">⚫ Apagar LED</button>
  <p id="led-status"></p>
</div>

<h3>Resoluciones disponibles</h3>
<table>
<thead>
<tr><th>BMP<th>JPG<th>MJPEG (Video)
<tbody id="resolutions">
<tr><td colspan="3">Cargando...
</table>

<footer>
<p>Robot Cuadrúpedo ESP32 | <a href="https://github.com/YamiDarknezz" target="_blank">GitHub</a></p>
</footer>

<script>
async function fetchText(uri, init) {
  const response = await fetch(uri, init);
  if (!response.ok) {
    throw new Error(await response.text());
  }
  return (await response.text()).trim().replaceAll("\r\n", "\n");
}

async function toggleLED(state) {
  try {
    const response = await fetch(`/led/${state}`);
    const text = await response.text();
    document.getElementById('led-status').textContent = text;
  } catch (err) {
    document.getElementById('led-status').textContent = '❌ Error: ' + err.message;
  }
}

async function loadResolutions() {
  try {
    const list = (await fetchText("/resolutions.csv")).split("\n");
    document.querySelector("#resolutions").innerHTML = list.map((r) => `<tr>${
      ["bmp", "jpg", "mjpeg"].map((fmt) => {
        const icon = fmt === 'mjpeg' ? '🎥' : '📸';
        return `<td><a href="/${r}.${fmt}" target="_blank">${icon} ${r}</a>`;
      }).join("")
    }`).join("");
  } catch (err) {
    document.querySelector("#resolutions td").textContent = '❌ ' + err.toString();
  }
}

loadResolutions();
</script>
</body>
</html>
)EOT";

/**
 * Captura una imagen estática
 * @param formatoBmp true para BMP, false para JPEG
 */
void capturarImagen(bool formatoBmp) {
  auto fotograma = esp32cam::capture();
  if (fotograma == nullptr) {
    Serial.println("❌ Error en captura de imagen");
    servidor.send(500, "text/plain", "Error en captura de imagen\n");
    return;
  }
  
  #if DEBUG_VERBOSE
  Serial.printf("✅ Captura exitosa: %dx%d %zub\n", 
    fotograma->getWidth(), fotograma->getHeight(), fotograma->size());
  #endif

  if (formatoBmp && !fotograma->toBmp()) {
    Serial.println("❌ Error en conversión a BMP");
    servidor.send(500, "text/plain", "Error en conversión a BMP\n");
    return;
  }

  servidor.setContentLength(fotograma->size());
  servidor.send(200, formatoBmp ? "image/bmp" : "image/jpeg");
  fotograma->writeTo(servidor.client());
}

/**
 * Transmite video en formato MJPEG
 */
void transmitirMjpeg() {
  Serial.println("🎥 Iniciando transmisión MJPEG...");
  WiFiClient cliente = servidor.client();
  int nFrames = esp32cam::Camera.streamMjpeg(cliente);
  Serial.printf("⏹️  Transmisión MJPEG terminada: %d fotogramas\n", nFrames);
}

/**
 * Configura todos los endpoints del servidor web
 */
void configurarManejadores() {
  // Página principal
  servidor.on(ENDPOINT_HOME, HTTP_GET, [] {
    servidor.setContentLength(sizeof(PAGINA_INICIO));
    servidor.send(200, "text/html");
    servidor.sendContent(PAGINA_INICIO, sizeof(PAGINA_INICIO));
  });

  // Robots.txt para crawlers
  servidor.on("/robots.txt", HTTP_GET, [] {
    servidor.send(200, "text/plain", "User-Agent: *\nDisallow: /\n");
  });

  // Lista de resoluciones disponibles
  servidor.on(ENDPOINT_RESOLUTIONS, HTTP_GET, [] {
    StreamString buffer;
    for (const auto& r : esp32cam::Camera.listResolutions()) {
      buffer.println(r);
    }
    servidor.send(200, "text/csv", buffer);
  });

  // Captura/streaming con resolución personalizada
  servidor.on(UriBraces(ENDPOINT_IMAGE), HTTP_GET, [] {
    long ancho = servidor.pathArg(0).toInt();
    long alto = servidor.pathArg(1).toInt();
    String formato = servidor.pathArg(2);
    
    // Validar parámetros
    if (ancho == 0 || alto == 0 || 
        !(formato == "bmp" || formato == "jpg" || formato == "mjpeg")) {
      servidor.send(404, "text/plain", "Parámetros inválidos\n");
      return;
    }

    // Verificar que la resolución exista
    auto resolucion = esp32cam::Camera.listResolutions().find(ancho, alto);
    if (!resolucion.isValid()) {
      servidor.send(404, "text/plain", "Resolución no soportada\n");
      return;
    }

    // Cambiar resolución
    if (!esp32cam::Camera.changeResolution(resolucion)) {
      Serial.printf("❌ Error al cambiar resolución a %ldx%ld\n", ancho, alto);
      servidor.send(500, "text/plain", "Error al cambiar resolución\n");
      return;
    }

    Serial.printf("📐 Resolución cambiada a %ldx%ld\n", ancho, alto);

    // Procesar según formato
    if (formato == "bmp") capturarImagen(true);
    else if (formato == "jpg") capturarImagen(false);
    else if (formato == "mjpeg") transmitirMjpeg();
  });

  // Control del LED - Encender
  servidor.on(ENDPOINT_LED_ON, HTTP_GET, [] {
    digitalWrite(LED_PIN, HIGH);
    #if ENABLE_CORS
    servidor.sendHeader("Access-Control-Allow-Origin", "*");
    #endif
    servidor.send(200, "text/plain", "💡 LED encendido\n");
    Serial.println("💡 LED encendido");
  });

  // Control del LED - Apagar
  servidor.on(ENDPOINT_LED_OFF, HTTP_GET, [] {
    digitalWrite(LED_PIN, LOW);
    #if ENABLE_CORS
    servidor.sendHeader("Access-Control-Allow-Origin", "*");
    #endif
    servidor.send(200, "text/plain", "⚫ LED apagado\n");
    Serial.println("⚫ LED apagado");
  });
}

void setup() {
  Serial.begin(SERIAL_BAUDRATE);
  Serial.println();
  delay(INITIAL_DELAY);

  Serial.println("========================================");
  Serial.println("ESP32-CAM - Robot Cuadrúpedo");
  Serial.println("========================================\n");

  // Configurar LED
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LED_INITIAL_STATE);
  Serial.println("💡 LED configurado");

  // Configurar WiFi
  WiFi.mode(WIFI_STA);

  #if USE_STATIC_IP
  if (!WiFi.config(STATIC_IP, GATEWAY_IP, SUBNET_MASK)) {
    Serial.println("⚠️  Advertencia: Error al configurar IP estática");
  } else {
    Serial.println("✅ IP estática configurada");
  }
  #endif

  Serial.printf("📡 Conectando a WiFi: %s\n", WIFI_SSID);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  
  if (WiFi.waitForConnectResult() != WL_CONNECTED) {
    Serial.println("❌ Error en conexión WiFi");
    Serial.println("🔄 Reiniciando en 5 segundos...");
    delay(RESTART_DELAY);
    ESP.restart();
  }
  
  Serial.println("✅ Conectado a WiFi");
  Serial.print("🌐 IP asignada: ");
  Serial.println(WiFi.localIP());

  // Configurar cámara
  using namespace esp32cam;
  
  resolucionInicial = Resolution::find(CAMERA_WIDTH, CAMERA_HEIGHT);
  Config cfg;
  
  #ifdef CAMERA_MODEL_AI_THINKER
  cfg.setPins(pins::AiThinker);
  #endif
  
  cfg.setResolution(resolucionInicial);
  cfg.setJpeg(JPEG_QUALITY);

  if (!Camera.begin(cfg)) {
    Serial.println("❌ Error al inicializar la cámara");
    Serial.println("🔄 Reiniciando en 5 segundos...");
    delay(RESTART_DELAY);
    ESP.restart();
  }
  
  Serial.println("📷 Cámara inicializada correctamente");
  Serial.printf("📐 Resolución: %dx%d\n", CAMERA_WIDTH, CAMERA_HEIGHT);
  Serial.printf("🎨 Calidad JPEG: %d%%\n", JPEG_QUALITY);

  // Configurar servidor web
  configurarManejadores();
  servidor.begin();
  
  Serial.println("\n✅ Sistema listo");
  Serial.print("🌐 Accede a: http://");
  Serial.println(WiFi.localIP());
  Serial.println("========================================\n");
}

void loop() {
  servidor.handleClient();
}