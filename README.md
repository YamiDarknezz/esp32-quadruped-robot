# 🤖 Robot Cuadrúpedo ESP32

<div align="center">

![Robot Assembled](docs/images/robot-assembled.jpg)

**Robot araña de cuatro patas con transmisión de video en tiempo real y control remoto vía WiFi**

[![License: GPL v3](https://img.shields.io/badge/License-GPLv3-blue.svg)](https://www.gnu.org/licenses/gpl-3.0)
[![Platform](https://img.shields.io/badge/Platform-ESP32-green.svg)](https://www.espressif.com/en/products/socs/esp32)
[![Arduino](https://img.shields.io/badge/Arduino-Compatible-teal.svg)](https://www.arduino.cc/)

[Características](#-características) • [Demostración](#-demostración) • [Hardware](#-hardware-requerido) • [Instalación](#-instalación) • [Uso](#-uso) • [Documentación](#-documentación)

</div>

---

## 📖 Descripción

Robot cuadrúpedo impreso en 3D con 12 servomotores controlado por ESP32, capaz de caminar, girar, realizar trucos y transmitir video en tiempo real desde una cámara ESP32-CAM. Control total desde una interfaz web responsiva.

### ✨ Características

- 🦿 **12 Servomotores SG90** - 3 servos por pata (base, medio, extremo)
- 🚶 **Movimiento autónomo** - Caminar, retroceder, girar en el lugar
- 🎭 **Gestos y trucos** - Saludar, dar la mano, bailar
- 📹 **Video en tiempo real** - Streaming MJPEG desde ESP32-CAM
- 🌐 **Control WiFi** - Interfaz web con WebSockets
- 💡 **LED flash** - Control de iluminación para visión nocturna
- 🎮 **Control tipo joystick** - Movimiento continuo desde la web
- 📱 **Diseño responsivo** - Compatible con PC, tablet y móvil
- 🔧 **Totalmente modular** - Cada componente es independiente

## 🎥 Demostración

### Video de Funcionamiento

https://github.com/YamiDarknezz/esp32-quadruped-robot/assets/funcionamiento-final.mp4

### Posición Inicial (Calibración)

<div align="center">
<img src="docs/images/start.png" width="400" alt="Posición START">
<p><i>Posición de calibración - Todos los servos a 90°</i></p>
</div>

### Componentes Impresos en 3D

<table>
<tr>
<td><img src="docs/images/body_u.png" width="200"><br><i>Cuerpo Superior</i></td>
<td><img src="docs/images/body_d.png" width="200"><br><i>Cuerpo Inferior</i></td>
<td><img src="docs/images/femur_1.png" width="200"><br><i>Fémur</i></td>
</tr>
<tr>
<td><img src="docs/images/coxa_l.png" width="200"><br><i>Coxa Izquierda</i></td>
<td><img src="docs/images/tibia_l.png" width="200"><br><i>Tibia Izquierda</i></td>
<td><img src="docs/images/s_hold.png" width="200"><br><i>Soporte Servo</i></td>
</tr>
</table>

## 🔧 Hardware Requerido

### Componentes Principales

| Componente                 | Cantidad | Notas                               |
| -------------------------- | -------- | ----------------------------------- |
| **ESP32 Dev Board**        | 1        | Controlador principal de servos     |
| **ESP32-CAM (AI-Thinker)** | 1        | Opcional, para video                |
| **ESP32-C3 (AP)**          | 1        | Opcional, puede usar router WiFi    |
| **Servomotor SG90**        | 12       | 180° (metal gear recomendado)       |
| **Fuente 5V 5A**           | 1        | Alimentación de servos              |
| **Cables Dupont**          | ~40      | Macho-macho y macho-hembra          |
| **Protoboard**             | 1        | Opcional, para organizar conexiones |

### Piezas Impresas en 3D

Todos los archivos STL están en la carpeta [`/3d-models`](3d-models/)

- 1x Cuerpo superior (`body_u.stl`)
- 1x Cuerpo inferior (`body_d.stl`)
- 4x Coxa izquierda (`coxa_l.stl`)
- 4x Coxa derecha (`coxa_r.stl`)
- 4x Fémur (`femur_1.stl`)
- 4x Tibia izquierda (`tibia_l.stl`)
- 4x Tibia derecha (`tibia_r.stl`)
- 12x Soporte servo (`s_hold.stl`)

**Tiempo de impresión estimado:** 15-20 horas  
**Filamento requerido:** ~250g PLA

> **Créditos 3D:** Diseño original por [regishsu](https://www.thingiverse.com/regishsu) en Thingiverse  
> Licencia: GNU GPL - [Spider robot (quad robot, quadruped)-SG90](https://www.thingiverse.com/thing:1009659)

### Herramientas Necesarias

- Impresora 3D
- Soldador (para cables)
- Destornilladores pequeños
- Pegamento cianoacrilato
- Multímetro (recomendado)

## 📦 Instalación

### 1. Preparación del Hardware

#### Guía de Ensamblaje

Sigue el tutorial en video de [@MuyfacildeHacer](https://www.youtube.com/@MuyfacildeHacer):

[![Tutorial de Ensamblaje](https://img.youtube.com/vi/vDSJxl-McLs/0.jpg)](https://youtu.be/vDSJxl-McLs)

**Nota:** El tutorial original es para Arduino Nano. Simplemente reemplaza el Arduino por un ESP32 y sigue las mismas conexiones.

#### Conexiones ESP32

**Controlador de Servos (ESP32 Principal):**

| Pata   | Servo Base | Servo Medio | Servo Extremo |
| ------ | ---------- | ----------- | ------------- |
| 0 (DI) | GPIO 23    | GPIO 22     | GPIO 18       |
| 1 (DD) | GPIO 15    | GPIO 5      | GPIO 4        |
| 2 (TD) | GPIO 32    | GPIO 33     | GPIO 25       |
| 3 (TI) | GPIO 14    | GPIO 12     | GPIO 13       |

**Alimentación:**

```
[Fuente 5V 5A]
    |
    ├─> VCC (12 servos en paralelo)
    ├─> VIN ESP32 (regulado)
    |
   GND ── GND común (ESP32 + Servos)
```

⚠️ **IMPORTANTE:** NO alimentes los servos desde el ESP32. Usa una fuente externa.

### 2. Instalación del Software

#### Requisitos

- [Arduino IDE 2.x](https://www.arduino.cc/en/software)
- [Soporte para placas ESP32](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html)

#### Librerías Necesarias

Instala desde el Library Manager de Arduino:

```
ESP32Servo by Kevin Harrington
WebSockets by Markus Sattler
esp32cam by Yoursunny (solo para ESP32-CAM)
```

#### Subir el Código

**Paso 1: Test de Servos (RECOMENDADO)**

Antes de ensamblar completamente:

1. Navega a [`firmware/test/`](firmware/test/)
2. Abre `servo-test.ino`
3. Edita `config.h` si es necesario
4. Sube al ESP32
5. Abre Monitor Serial (115200 baudios)
6. Escribe `90` y verifica que todas las patas estén en posición correcta

Ver [guía completa de calibración](firmware/test/README.md)

**Paso 2: Controlador Principal**

1. Navega a [`firmware/esp32-servo-controller/`](firmware/esp32-servo-controller/)
2. Edita `config.h`:
   ```cpp
   const char* WIFI_SSID = "TU_WIFI";
   const char* WIFI_PASSWORD = "TU_PASSWORD";
   ```
3. Sube al ESP32
4. Anota la IP asignada (aparece en Monitor Serial)

**Paso 3: ESP32-CAM (Opcional)**

1. Navega a [`firmware/esp32cam-video-streamer/`](firmware/esp32cam-video-streamer/)
2. Edita `config.h` con tus credenciales WiFi
3. Sube al ESP32-CAM usando adaptador FTDI
4. Anota la IP de la cámara

Ver [guía de configuración ESP32-CAM](firmware/esp32cam-video-streamer/README.md)

## 🎮 Uso

### Interfaz Web

1. Abre [`web-interface/index.html`](web-interface/index.html) en tu navegador
2. Ingresa la IP del ESP32 (ej: `192.168.4.10`)
3. Haz clic en **Conectar**
4. ¡Listo! Usa los controles para mover el robot

![Interfaz Web](docs/images/interface-preview.png)

### Controles Disponibles

#### 🕹️ Movimiento Continuo (Joystick)

```
     [⬆️ Adelante]
[⬅️ Izq] [⏹] [➡️ Der]
     [⬇️ Atrás]
```

- **⬆️ Adelante**: Camina hacia adelante
- **⬇️ Retroceder**: Camina hacia atrás
- **⬅️ Izquierda**: Gira a la izquierda
- **➡️ Derecha**: Gira a la derecha
- **⏹ Detener**: Detiene el movimiento

#### ✨ Movimientos Especiales

- **Pararse**: Se levanta a posición de pie
- **Sentarse**: Baja el cuerpo al suelo
- **Saludar (3x)**: Levanta una pata y saluda
- **Dar la Mano (3x)**: Simula apretón de manos
- **Bailar (3x)**: Secuencia de baile

#### 📹 Control de Cámara

- **Iniciar Vista**: Activa streaming de video
- **Detener Vista**: Desactiva streaming
- **Encender LED**: Enciende flash para visión nocturna
- **Apagar LED**: Apaga el flash

Ver [guía completa de la interfaz web](web-interface/README.md)

## 📚 Documentación

### Estructura del Proyecto

```
esp32-quadruped-robot/
├── 📁 firmware/
│   ├── 📁 esp32-servo-controller/    # Controlador principal ⭐
│   │   ├── esp32-servo-controller.ino
│   │   ├── config.h
│   │   └── README.md
│   ├── 📁 esp32cam-video-streamer/   # Módulo de cámara (opcional)
│   │   ├── esp32cam-video-streamer.ino
│   │   ├── config.h
│   │   └── README.md
│   ├── 📁 esp32c3-access-point/      # Access Point WiFi (opcional)
│   │   ├── esp32c3-access-point.ino
│   │   ├── config.h
│   │   └── README.md
│   └── 📁 test/                      # Herramienta de calibración
│       ├── servo-test.ino
│       ├── config.h
│       └── README.md
├── 📁 web-interface/                 # Interfaz de control web
│   ├── index.html
│   └── README.md
├── 📁 3d-models/                     # Archivos STL para impresión
│   ├── body_u.stl
│   ├── body_d.stl
│   ├── coxa_l.stl
│   ├── coxa_r.stl
│   ├── femur_1.stl
│   ├── tibia_l.stl
│   ├── tibia_r.stl
│   ├── s_hold.stl
│   ├── LICENSE-3D-MODELS.txt
│   └── README.md
├── 📁 docs/                          # Documentación e imágenes
│   ├── 📁 images/
│   └── 📁 videos/
├── README.md                         # Este archivo
├── LICENSE                           # Licencia GPL v3
└── .gitignore

```

### Guías Detalladas

- 📖 [Controlador de Servos](firmware/esp32-servo-controller/README.md) - Configuración del ESP32 principal
- 📷 [ESP32-CAM](firmware/esp32cam-video-streamer/README.md) - Configuración de la cámara
- 🔧 [Test de Calibración](firmware/test/README.md) - Herramienta de prueba
- 🌐 [Interfaz Web](web-interface/README.md) - Uso de la interfaz de control
- 🖨️ [Modelos 3D](3d-models/README.md) - Información de impresión

## 🔬 Especificaciones Técnicas

### Dimensiones del Robot

- **Largo:** ~20 cm
- **Ancho:** ~18 cm (con patas extendidas)
- **Alto:** ~8 cm (posición de pie)
- **Peso:** ~350g (con componentes)

### Rendimiento

- **Velocidad máxima:** ~10 cm/s
- **Autonomía:** 30-60 min (con batería 5V/2A)
- **Alcance WiFi:** 30-50 metros (espacio abierto)
- **Latencia control:** 50-100ms (red local)
- **Frame rate video:** 10-15 FPS (1024x768)

### Consumo de Energía

| Componente             | Consumo  |
| ---------------------- | -------- |
| ESP32 (servos)         | ~200mA   |
| ESP32-CAM              | ~250mA   |
| 12 Servos (reposo)     | ~720mA   |
| 12 Servos (movimiento) | 1.5-3A   |
| **Total estimado**     | **3-5A** |

## 🐛 Solución de Problemas

### Robot no se mueve

- ✅ Verifica alimentación de servos (5V/5A)
- ✅ Revisa conexiones de pines
- ✅ Ejecuta el test de calibración
- ✅ Verifica Monitor Serial por errores

### No conecta a WiFi

- ✅ Verifica SSID y contraseña en `config.h`
- ✅ Asegúrate de estar en la misma red
- ✅ Reinicia el ESP32
- ✅ Revisa el Monitor Serial para ver la IP asignada

### Video no funciona

- ✅ Verifica que el ESP32-CAM esté encendido
- ✅ Prueba acceder directamente a `http://IP_CAM`
- ✅ Usa Chrome (mejor soporte para MJPEG)
- ✅ Reduce la resolución (480x320)

### Patas desalineadas

- ✅ Ejecuta `firmware/test/servo-test.ino`
- ✅ Verifica posición a 90° con imagen `start.png`
- ✅ Reajusta físicamente los brazos de los servos
- ✅ Ver [guía de calibración](firmware/test/README.md)

Para más problemas, consulta las guías específicas de cada módulo.

## 🚀 Mejoras Futuras

Ideas para expandir el proyecto:

- [ ] Sensor ultrasónico para evitar obstáculos
- [ ] IMU para auto-balanceo
- [ ] Batería recargable integrada
- [ ] Control por Bluetooth además de WiFi
- [ ] Reconocimiento facial con ESP32-CAM
- [ ] Modo autónomo con IA
- [ ] Aplicación móvil nativa (Android/iOS)
- [ ] Sensores de fuerza en las patas
- [ ] Modos de movimiento adicionales (saltar, correr)

## 🤝 Contribuciones

¡Las contribuciones son bienvenidas! Si tienes ideas para mejorar el proyecto:

1. Fork el repositorio
2. Crea una rama para tu feature (`git checkout -b feature/MejoraNueva`)
3. Commit tus cambios (`git commit -m 'Añade nueva funcionalidad'`)
4. Push a la rama (`git push origin feature/MejoraNueva`)
5. Abre un Pull Request

### Áreas donde puedes contribuir

- 🐛 Reportar bugs
- 📝 Mejorar documentación
- 🎨 Diseñar mejores interfaces
- 🔧 Optimizar código
- 🌍 Traducir a otros idiomas
- 🎥 Crear tutoriales en video

## 📄 Licencia

Este proyecto está bajo la **Licencia GNU GPL v3**. Ver [LICENSE](LICENSE) para más detalles.

### Licencias de Terceros

- **Diseño 3D:** [regishsu](https://www.thingiverse.com/regishsu) - GNU GPL  
  [Spider robot (quad robot, quadruped)-SG90](https://www.thingiverse.com/thing:1009659)

- **Código base original:** Sunfounder Crawling Robot  
  Autor: panerqiang@sunfounder.com (2015)

- **Tutorial de ensamblaje:** [@MuyfacildeHacer](https://www.youtube.com/@MuyfacildeHacer)  
  [Video tutorial](https://youtu.be/vDSJxl-McLs)

## 👨‍💻 Autor

**Erick Plasencia**

- GitHub: [@YamiDarknezz](https://github.com/YamiDarknezz)
- Email: erick.plasencia54@gmail.com

## 🌟 Agradecimientos

- **Sunfounder** - Por el código base del robot cuadrúpedo
- **regishsu** - Por el diseño 3D del robot
- **@MuyfacildeHacer** - Por el excelente tutorial de ensamblaje
- **Comunidad ESP32** - Por las librerías y soporte

## 📞 Soporte

¿Tienes preguntas o problemas?

- 🐛 [Abrir un Issue](https://github.com/YamiDarknezz/esp32-quadruped-robot/issues)
- 💬 [Iniciar una Discusión](https://github.com/YamiDarknezz/esp32-quadruped-robot/discussions)
- 📧 Email: erick.plasencia54@gmail.com

## ⭐ Muestra tu apoyo

Si este proyecto te fue útil, considera:

- ⭐ Darle una estrella al repositorio
- 🍴 Hacer un fork para tus propias modificaciones
- 📢 Compartir con otros makers
- 💬 Dejar comentarios y sugerencias

---

<div align="center">

**¡Construido con ❤️ y mucho código!**

[⬆ Volver arriba](#-robot-cuadrúpedo-esp32)

</div>
