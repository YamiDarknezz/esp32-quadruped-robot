# ESP32 Servo Controller - Controlador Principal

Este es el **cerebro del robot cuadrúpedo**. Controla los 12 servomotores que dan vida al movimiento de las cuatro patas.

## 📋 Descripción

Este módulo es el **NÚCLEO** del robot y proporciona:

- 🦿 **Control de 12 servomotores** (3 por pata, 4 patas)
- 🚶 **Movimientos de caminata** hacia adelante y atrás
- 🔄 **Giros** en el lugar (izquierda y derecha)
- 👋 **Gestos y trucos** (saludo, apretón de manos, baile)
- 🌐 **Control por WebSocket** desde una interfaz web
- 📡 **Comunicación WiFi** para control remoto

## ⚠️ Nota Importante

Este módulo es **INDEPENDIENTE** de los demás:

- ✅ Funciona sin cámara (ESP32-CAM)
- ✅ Puede conectarse a cualquier WiFi (no necesita el ESP32-C3 AP)
- ✅ Los otros módulos son completamente opcionales

## 🔧 Hardware Requerido

### Componentes Esenciales

- **1x ESP32** (cualquier variante con suficientes pines GPIO)
- **12x Servomotores SG90** (o equivalentes de 180°)
- **Fuente de alimentación 5V 3-5A** (los servos consumen mucha corriente)
- **Estructura 3D impresa** del robot (archivos en `/3d-models`)

### Distribución de Patas y Servos

```
         FRENTE
    [0]         [1]
     |           |


     |           |
    [3]         [2]
        ATRÁS

Pata 0: Delantera Izquierda
Pata 1: Delantera Derecha
Pata 2: Trasera Derecha
Pata 3: Trasera Izquierda

Cada pata tiene 3 servos:
  [0] = Base (rotación horizontal)
  [1] = Medio (articulación superior - "cadera")
  [2] = Extremo (articulación inferior - "rodilla")
```

### Conexiones de Pines

| Pata   | Servo Base | Servo Medio | Servo Extremo |
| ------ | ---------- | ----------- | ------------- |
| 0 (DI) | GPIO 23    | GPIO 22     | GPIO 18       |
| 1 (DD) | GPIO 15    | GPIO 5      | GPIO 4        |
| 2 (TD) | GPIO 32    | GPIO 33     | GPIO 25       |
| 3 (TI) | GPIO 14    | GPIO 12     | GPIO 13       |

**Nota:** Puedes cambiar estos pines editando `SERVO_PINS` en `config.h`

## 📚 Librerías Requeridas

Instala las siguientes librerías en Arduino IDE:

1. **ESP32Servo** by Kevin Harrington

   - `Sketch > Include Library > Manage Libraries > Buscar "ESP32Servo"`

2. **WebSockets** by Markus Sattler

   - `Sketch > Include Library > Manage Libraries > Buscar "WebSockets"`

3. **Ticker** (incluida en el core de ESP32)

## ⚙️ Configuración

### 1. Editar `config.h`

Personaliza según tu configuración:

```cpp
// Credenciales WiFi
const char* WIFI_SSID = "ESP32_Spyder";
const char* WIFI_PASSWORD = "EspSpyder";

// IP estática del controlador
const IPAddress STATIC_IP(192, 168, 4, 10);
const IPAddress GATEWAY_IP(192, 168, 4, 1);

// Puerto WebSocket
const int WEBSOCKET_PORT = 81;
```

### 2. Ajustar dimensiones físicas (si es necesario)

Si modificaste el diseño 3D o usas servos diferentes:

```cpp
// Longitudes de los eslabones (en mm)
const float LENGTH_A = 55;    // Eslabón superior
const float LENGTH_B = 77.5;  // Eslabón inferior
const float LENGTH_C = 27.5;  // Offset del servo
```

### 3. Ajustar velocidades

Para un movimiento más rápido o lento:

```cpp
const float SPOT_TURN_SPEED = 4;   // Giros (mayor = más rápido)
const float LEG_MOVE_SPEED = 8;    // Patas
const float BODY_MOVE_SPEED = 3;   // Cuerpo
```

### 4. Subir el código

1. Conecta tu ESP32 al puerto USB
2. Abre `esp32-servo-controller.ino` en Arduino IDE
3. Selecciona tu placa: **Tools > Board > ESP32 Dev Module**
4. Selecciona el puerto: **Tools > Port > COMX**
5. Haz clic en **Upload** ⬆️

### 5. Verificar funcionamiento

Abre el **Monitor Serial** (115200 baudios):

```
========================================
🤖 Robot Cuadrúpedo ESP32
   Controlador de Servos
========================================

📡 Conectando a WiFi: ESP32_Spyder
✅ IP estática configurada
...........
✅ WiFi conectado
🌐 IP asignada: 192.168.4.10
🔌 Puerto WebSocket: 81
✅ Servidor WebSocket iniciado

⚙️  Iniciando configuración del robot...
✅ Servicio de servos iniciado (50Hz)
✅ Servos inicializados y asociados

========================================
✅ Robot listo para recibir comandos
========================================
```

## 🎮 Comandos Disponibles

### Comandos Básicos (WebSocket)

```javascript
// Posiciones básicas
"stand"; // Levantarse
"sit"; // Sentarse

// Movimiento continuo
"caminar"; // Caminar hacia adelante
"retroceder"; // Caminar hacia atrás
"girar_izquierda"; // Girar a la izquierda
"girar_derecha"; // Girar a la derecha
"detener"; // Detener movimiento

// Movimientos específicos (cantidad de pasos)
"step_forward:5"; // Avanzar 5 pasos
"step_back:3"; // Retroceder 3 pasos
"turn_left:2"; // Girar izquierda 2 veces
"turn_right:4"; // Girar derecha 4 veces

// Trucos y gestos
"hand_wave:3"; // Saludar 3 veces
"hand_shake:2"; // Apretón de manos 2 veces
"body_dance:10"; // Bailar 10 ciclos
```

### Ejemplo de uso en JavaScript

```javascript
// Conectar al WebSocket
const ws = new WebSocket("ws://192.168.4.10:81");

ws.onopen = () => {
  console.log("Conectado al robot");

  // Enviar comandos
  ws.send("stand"); // Levantarse

  setTimeout(() => {
    ws.send("caminar"); // Empezar a caminar
  }, 2000);

  setTimeout(() => {
    ws.send("detener"); // Detener
  }, 10000);
};
```

## 🔌 Conexión de Alimentación

⚠️ **MUY IMPORTANTE:** Los servomotores NO deben alimentarse desde el ESP32.

### Esquema de Conexión Recomendado

```
[Fuente 5V 5A]
      |
      ├─────> VCC (12 servos en paralelo)
      ├─────> VIN del ESP32 (a través de regulador)
      |
     GND ──── GND común (ESP32 + servos)

[ESP32]
  GPIO23 ──> Señal Servo 0-Base
  GPIO22 ──> Señal Servo 0-Medio
  GPIO18 ──> Señal Servo 0-Extremo
  ... (resto de servos)
```

### ⚡ Consumo de Corriente

- **ESP32**: ~200mA
- **12 Servos SG90 (sin carga)**: ~60mA c/u = 720mA
- **12 Servos (bajo carga)**: ~500mA c/u = 6A pico
- **Consumo total estimado**: 3-5A en operación normal

💡 **Recomendación:** Usa una fuente de 5V/5A mínimo. Si los servos hacen ruido extraño o el robot se resetea, probablemente sea por falta de corriente.

## 🧮 Cinemática del Robot

### Sistema de Coordenadas

```
        Z (altura)
        ↑
        |
        |
        └────> X (lateral)
       /
      /
    Y (longitudinal)

Valores negativos de Z = más cerca del suelo
Z = 0 sería "a nivel del origen"
Z = -50 es la altura predeterminada
```

### Dimensiones Predeterminadas

- **Z_DEFAULT = -50**: Altura normal al estar de pie
- **Z_UP = -30**: Altura al levantar una pata
- **Z_BOOT = -28**: Altura inicial al arrancar
- **Y_STEP = 40**: Longitud del paso al caminar
- **X_DEFAULT = 62**: Posición lateral base

### Algoritmo de Cinemática Inversa

El código utiliza cinemática inversa para convertir:

1. **Coordenadas cartesianas** (x, y, z) del extremo de la pata
2. A **ángulos de los servos** (alpha, beta, gamma)

```
cartesian_to_polar() → Calcula ángulos articulares
polar_to_servo() → Convierte a señales PWM
```

## 🎯 Calibración

### Ajuste Fino de Servos

Si alguna pata no está bien alineada:

1. **Verifica la posición inicial**: Los servos deben estar en ~90° antes de ensamblar
2. **Ajusta en el código**: En `polar_to_servo()` puedes añadir offsets:

```cpp
void polar_to_servo(int leg, float alpha, float beta, float gamma) {
  if (leg == 0) {
    alpha = 90 - alpha + OFFSET_0_ALPHA;  // Añadir offset
    beta = beta + OFFSET_0_BETA;
    gamma += 90 + OFFSET_0_GAMMA;
  }
  // ... resto del código
}
```

3. **Crea variables de offset** en `config.h`:

```cpp
// Offsets de calibración (en grados)
const float OFFSET_0_ALPHA = 0;
const float OFFSET_0_BETA = 0;
const float OFFSET_0_GAMMA = 0;
// Repite para patas 1, 2, 3
```

### Prueba de Calibración

1. Sube el código sin modificar
2. Envía comando `stand`
3. Observa qué patas están desalineadas
4. Ajusta los offsets de esa pata
5. Repite hasta que todas las patas estén rectas

## 🐛 Solución de Problemas

| Problema              | Posible Causa             | Solución                              |
| --------------------- | ------------------------- | ------------------------------------- |
| Robot no se mueve     | Servos no conectados      | Verifica conexiones y alimentación    |
| Servos hacen ruido    | Bajo voltaje              | Usa fuente de 5V/5A mínimo            |
| ESP32 se reinicia     | Pico de corriente         | Separa alimentación ESP32/servos      |
| Movimiento errático   | WiFi inestable            | Acerca el router o usa IP estática    |
| Patas desalineadas    | Servos mal calibrados     | Ver sección "Calibración"             |
| No compila            | Librerías faltantes       | Instala ESP32Servo y WebSockets       |
| No conecta a WiFi     | SSID/Password incorrectos | Verifica config.h                     |
| WebSocket no responde | Puerto bloqueado          | Verifica firewall, prueba otro puerto |

### Comandos de Debug

Para ver información detallada, habilita en `config.h`:

```cpp
#define DEBUG_ENABLED true
#define DEBUG_SHOW_COMMANDS true
#define DEBUG_SHOW_COORDINATES true  // Ver posición de patas
```

## 📊 Rendimiento

- **Frecuencia de control**: 50Hz (actualización cada 20ms)
- **Latencia WebSocket**: ~50-100ms
- **Velocidad máxima**: ~10 cm/s (configurable)
- **Duración batería**: ~30-60 min con batería 5V/2A (portátil)

## 🚀 Mejoras Futuras

Ideas para expandir este módulo:

- [ ] Guardar offsets de calibración en EEPROM
- [ ] Añadir sensor ultrasónico para evitar obstáculos
- [ ] IMU (giroscopio) para auto-balanceo
- [ ] Control por joystick físico
- [ ] Modos de movimiento adicionales (saltar, correr)
- [ ] Interpolación suave de movimientos
- [ ] Secuencias de movimiento programables
- [ ] Control por Bluetooth además de WiFi

## 🔗 Integración con Otros Módulos

### Con ESP32-CAM

1. Ambos deben estar en la misma red WiFi
2. El ESP32-CAM transmite video en `http://192.168.4.20`
3. El controlador de servos responde en `ws://192.168.4.10:81`
4. La interfaz web se conecta a ambos

### Con Interfaz Web

La interfaz web (`/web-interface/index.html`) se conecta automáticamente:

```javascript
// Conexión al controlador de servos
const ws = new WebSocket("ws://192.168.4.10:81");

// Conexión a la cámara (opcional)
const videoSrc = "http://192.168.4.20/1024x768.mjpeg";
```

## 📖 Créditos Originales

Este proyecto está basado en el robot cuadrúpedo de Sunfounder:

### Código Original

- **Proyecto**: Remote control Crawling robot
- **Autor original**: panerqiang@sunfounder.com
- **Fecha**: 2015/1/27
- **Plataforma original**: Arduino Nano

### Diseño 3D

- **Creador**: Thingiverse user **regishsu**
- **Licencia**: GNU GPL
- **Link**: https://www.thingiverse.com/thing:1009659

### Adaptación a ESP32

- **Adaptado por**: Erick Plasencia
- **Email**: erick.plasencia54@gmail.com
- **GitHub**: https://github.com/YamiDarknezz
- **Fecha**: 2025

### Modificaciones Realizadas

✅ **Portado de Arduino Nano a ESP32**

- Reemplazo de biblioteca Servo por ESP32Servo
- Adaptación de pines GPIO para ESP32
- Uso de Ticker en lugar de interrupciones Timer

✅ **Añadido control WiFi y WebSocket**

- Comunicación inalámbrica en tiempo real
- Control remoto desde interfaz web
- Comandos de movimiento continuo

✅ **Integración con ESP32-CAM**

- Soporte para transmisión de video
- Sistema modular independiente

✅ **Mejoras en el código**

- Separación de configuración (config.h)
- Documentación extensa en español
- Sistema de debug mejorado
- Variables con nombres más descriptivos

## 📄 Licencia

Este proyecto mantiene la licencia **GNU GPL v3** del proyecto original.

Ver archivo `LICENSE` en la raíz del proyecto para más detalles.

## 🤝 Contribuciones

¿Quieres mejorar el proyecto? ¡Las contribuciones son bienvenidas!

1. Fork el repositorio
2. Crea una rama para tu feature (`git checkout -b feature/MejoraNueva`)
3. Commit tus cambios (`git commit -m 'Añade nueva funcionalidad'`)
4. Push a la rama (`git push origin feature/MejoraNueva`)
5. Abre un Pull Request

## 📞 Soporte

Si tienes problemas o preguntas:

- 🐛 **Issues**: Abre un issue en GitHub
- 📧 **Email**: erick.plasencia54@gmail.com
- 💬 **GitHub**: [@YamiDarknezz](https://github.com/YamiDarknezz)

## 🎓 Recursos Adicionales

- [ESP32 Arduino Core Documentation](https://docs.espressif.com/projects/arduino-esp32/)
- [ESP32Servo Library](https://github.com/madhephaestus/ESP32Servo)
- [WebSockets Protocol](https://developer.mozilla.org/en-US/docs/Web/API/WebSockets_API)
- [Cinemática Inversa Explicada](https://en.wikipedia.org/wiki/Inverse_kinematics)
- [Tutorial de Servomotores](https://learn.adafruit.com/adafruit-arduino-lesson-14-servo-motors)

---

**¡Disfruta construyendo tu robot cuadrúpedo! 🤖🦿**
