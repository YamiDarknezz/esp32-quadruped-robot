# Interfaz Web - Control del Robot Cuadrúpedo

Interfaz web interactiva para controlar el robot cuadrúpedo ESP32 de forma remota.

## 📋 Descripción

Esta interfaz permite controlar completamente el robot desde cualquier navegador web moderno:

- 🎮 **Control en tiempo real** via WebSocket
- 📹 **Visualización de video** desde ESP32-CAM (opcional)
- 💡 **Control del LED** flash de la cámara
- 🕹️ **Múltiples modos de movimiento** (continuo, por pasos, trucos)
- 📱 **Diseño responsivo** (funciona en PC, tablet y móvil)

## ⚠️ Requisitos Previos

### Hardware necesario

- ✅ **ESP32 con controlador de servos** funcionando (obligatorio)
- 📷 **ESP32-CAM** para video (opcional, puede usarse sin cámara)
- 📡 **Red WiFi activa** (puede ser el ESP32-C3 AP o tu router)

### Software necesario

- 🌐 **Navegador web moderno**:
  - Chrome 90+ (recomendado)
  - Firefox 88+
  - Safari 14+
  - Edge 90+
- 📱 Compatible con navegadores móviles (iOS/Android)

## 🚀 Instalación y Uso

### Opción 1: Uso Local (Recomendado)

**La forma más simple - sin necesidad de servidor:**

1. **Descarga el archivo** `index.html`
2. **Abre el archivo** directamente en tu navegador:
   - Doble clic en el archivo
   - O arrastra el archivo a tu navegador
3. **¡Listo!** La interfaz estará funcionando

### Opción 2: Servidor Web Local

Si prefieres usar un servidor local:

#### Usando Python (recomendado para desarrollo):

```bash
# Python 3.x
cd web-interface
python -m http.server 8000

# Luego abre en el navegador:
# http://localhost:8000
```

#### Usando Node.js:

```bash
# Instalar http-server globalmente
npm install -g http-server

# Ejecutar servidor
cd web-interface
http-server -p 8000

# Abrir: http://localhost:8000
```

#### Usando Live Server (VS Code):

1. Instala la extensión "Live Server"
2. Clic derecho en `index.html`
3. Selecciona "Open with Live Server"

### Opción 3: Hosting en un ESP32

Puedes alojar la interfaz en uno de los ESP32:

```cpp
// Agregar en el código del ESP32
#include <SPIFFS.h>
WebServer server(80);

void setup() {
  // ... código existente ...

  // Servir index.html desde SPIFFS
  server.on("/", HTTP_GET, []() {
    server.send(200, "text/html", indexHTML);
  });

  server.begin();
}
```

## 🎮 Guía de Uso

### 1. Conectar al Robot

![Sección Conexión](../../docs/images/interface-connection.png)

**Paso a paso:**

1. **Verifica que el ESP32 esté encendido**

   - Deberías ver su IP en el Monitor Serial

2. **Ingresa la IP del ESP32** (controlador de servos)

   - Por defecto: `192.168.4.10`
   - Si usas IP dinámica, verifica en el Monitor Serial

3. **Haz clic en "Conectar"**

   - Si todo está bien, verás: `✅ Conectado a ws://192.168.4.10:81/`

4. **(Opcional) Configura la cámara**
   - IP de la cámara: `192.168.4.20`
   - Resolución: `480x320` (puedes cambiarla)
   - Clic en "Iniciar Vista"

### 2. Control de Movimiento

#### 🕹️ Modo Joystick (Movimiento Continuo)

```
         [⬆️ Adelante]
[⬅️ Izq]  [⏹ Stop]  [➡️ Der]
         [⬇️ Atrás]
```

- **⬆️ Adelante**: El robot camina hacia adelante continuamente
- **⬇️ Retroceder**: Camina hacia atrás
- **⬅️ Izquierda**: Gira a la izquierda en el lugar
- **➡️ Derecha**: Gira a la derecha en el lugar
- **⏹ Detener**: Detiene cualquier movimiento

💡 **Tip**: Estos movimientos son continuos. El robot seguirá moviéndose hasta que presiones "Detener".

#### ✨ Movimientos Especiales

- **Pararse**: Robot se levanta a posición de pie
- **Sentarse**: Robot se sienta (baja el cuerpo)
- **Saludar (3)**: Levanta una pata y saluda 3 veces
- **Dar Mano (3)**: Simula dar la mano 3 veces
- **Bailar (3)**: Realiza una secuencia de baile (3 ciclos)

#### 📏 Movimientos por Pasos (Demo)

- **Avanzar 5 Pasos**: Camina 5 pasos hacia adelante y se detiene
- **Retroceder 5 Pasos**: Camina 5 pasos hacia atrás y se detiene
- **Girar Izquierda 5 Pasos**: Gira 5 veces a la izquierda
- **Girar Derecha 5 Pasos**: Gira 5 veces a la derecha

💡 **Diferencia**: Estos movimientos son finitos. El robot ejecuta los pasos y se detiene automáticamente.

### 3. Control de Cámara

#### Iniciar video

1. **Ingresa IP de la cámara**: `192.168.4.20`
2. **Selecciona resolución**:
   - `480x320` (recomendado, más rápido)
   - `640x480` (balance)
   - `800x600` (más calidad)
   - `1024x768` (mejor calidad, más lento)
3. **Clic en "Iniciar Vista"**

#### Control de LED

- **Encender LED**: Útil en ambientes oscuros
- **Apagar LED**: Para ahorrar energía

### 4. Monitor de Registro

La sección de registro muestra:

```
✅ Conectado a ws://192.168.4.10:81/
➡️ Enviado: caminar
📨 Recibido: (respuestas del robot)
💡 LED encendido
🔌 Conexión cerrada
```

## 🔧 Configuración Avanzada

### Cambiar IPs predeterminadas

Edita el archivo `index.html`, busca:

```html
<input type="text" id="ipInput" value="192.168.4.10" />
<input type="text" id="camIpInput" value="192.168.4.20" />
```

Cambia los valores `value=""` por tus IPs.

### Cambiar puerto WebSocket

Si modificaste el puerto en el ESP32, actualiza en la función `conectar()`:

```javascript
const url = `ws://${ip}:81/`; // Cambia 81 por tu puerto
```

### Personalizar resoluciones disponibles

Puedes añadir más opciones de resolución:

```html
<select id="resInput">
  <option value="320x240">320x240 (QVGA)</option>
  <option value="480x320">480x320 (Rápido)</option>
  <option value="640x480">640x480 (VGA)</option>
  <option value="800x600">800x600 (SVGA)</option>
  <option value="1024x768" selected>1024x768 (XGA)</option>
</select>
```

### Añadir nuevos comandos

Para agregar un nuevo botón de comando:

```html
<!-- En la sección de botones -->
<button onclick="enviar('tu_comando_aqui')">Nuevo Comando</button>
```

Asegúrate que el comando esté soportado en el ESP32.

## 📱 Uso Móvil

### Android

1. **Conecta tu celular** a la misma red WiFi que el robot
2. **Abre Chrome** o tu navegador preferido
3. **Ingresa la URL** donde está alojado el `index.html`
   - Si usas servidor: `http://TU_IP:8000`
   - Si lo abriste localmente, usa el método de compartir archivo

### iOS (iPhone/iPad)

1. **Conecta a la misma red WiFi**
2. **Abre Safari**
3. **Navega al archivo** o servidor
4. **Opcional**: Añade a pantalla de inicio para acceso rápido

💡 **Tip**: En móvil, los botones son táctiles. Perfecto para control tipo joystick.

## 🌐 Acceso Remoto

### Opción 1: Túnel Ngrok (Más fácil)

```bash
# Instalar ngrok: https://ngrok.com/download
ngrok http 8000

# Te dará una URL pública como:
# https://abc123.ngrok.io
```

**Ventajas:**

- ✅ Acceso desde cualquier lugar con internet
- ✅ No requiere configurar router
- ✅ HTTPS incluido

**Desventajas:**

- ⚠️ Latencia adicional
- ⚠️ URL cambia cada vez (versión gratis)

### Opción 2: Port Forwarding

1. **Configura port forwarding** en tu router

   - Puerto externo: 8000
   - Puerto interno: 8000
   - IP: La de tu PC con el servidor

2. **Obtén tu IP pública**: https://whatismyipaddress.com/

3. **Accede desde internet**: `http://TU_IP_PUBLICA:8000`

⚠️ **Seguridad**: Esto expone el servidor a internet. Usa con precaución.

## 🐛 Solución de Problemas

### No se conecta al WebSocket

**Error:** `❌ Error: Failed to connect`

**Soluciones:**

1. **Verifica que el ESP32 esté encendido**

   ```
   Monitor Serial debe mostrar:
   ✅ Servidor WebSocket iniciado
   ```

2. **Verifica la IP y puerto**

   - IP correcta del ESP32
   - Puerto 81 (por defecto)

3. **Verifica que estés en la misma red**

   ```bash
   # En terminal/cmd
   ping 192.168.4.10
   ```

4. **Revisa el firewall**
   - Puede estar bloqueando WebSocket
   - Temporalmente desactiva para probar

### Video no se muestra

**Problema:** La cámara no carga o muestra error

**Soluciones:**

1. **Verifica que el ESP32-CAM esté funcionando**

   - Accede directamente: `http://192.168.4.20`
   - Deberías ver la interfaz de la cámara

2. **Prueba otra resolución**

   - Usa `480x320` que es más ligera

3. **Verifica CORS**

   - El ESP32-CAM debe tener CORS habilitado
   - Ya está incluido en el código proporcionado

4. **Usa Chrome**
   - Tiene mejor soporte para MJPEG

### Comandos no funcionan

**Problema:** Los botones no hacen nada

**Soluciones:**

1. **Verifica conexión WebSocket**

   - Debe decir `✅ Conectado...`

2. **Revisa el registro**

   - ¿Aparece "➡️ Enviado: comando"?
   - ¿Hay respuestas del robot?

3. **Verifica en Monitor Serial del ESP32**

   - Debería mostrar comandos recibidos

4. **Reconecta**
   - Desconectar y volver a conectar

### Interfaz se ve mal en móvil

**Problema:** Botones muy pequeños o desalineados

**Soluciones:**

1. **Activa zoom**

   - Pellizca la pantalla para hacer zoom

2. **Rota el dispositivo**

   - Prueba orientación horizontal

3. **Usa navegador actualizado**
   - Chrome o Safari más recientes

## 🎨 Personalización

### Cambiar colores

Edita la sección `<style>`:

```css
/* Cambiar color de las tarjetas */
.tarjeta {
  background: #f5f5f5; /* Color de fondo */
  border: 1px solid #333; /* Color del borde */
}

/* Cambiar color de botones */
button {
  background: #4caf50; /* Verde */
  color: white;
}
```

### Añadir atajos de teclado

Agrega al final del `<script>`:

```javascript
document.addEventListener("keydown", (event) => {
  switch (event.key) {
    case "w":
      enviar("caminar");
      break;
    case "s":
      enviar("retroceder");
      break;
    case "a":
      enviar("girar_izquierda");
      break;
    case "d":
      enviar("girar_derecha");
      break;
    case " ":
      enviar("detener");
      break; // Espacio
  }
});
```

### Añadir gamepad (control de videojuegos)

```javascript
// Soporte básico para gamepad USB
window.addEventListener("gamepadconnected", (e) => {
  console.log("Gamepad conectado:", e.gamepad);

  setInterval(() => {
    const gamepad = navigator.getGamepads()[0];
    if (!gamepad) return;

    // Eje vertical (adelante/atrás)
    if (gamepad.axes[1] < -0.5) enviar("caminar");
    else if (gamepad.axes[1] > 0.5) enviar("retroceder");

    // Eje horizontal (izquierda/derecha)
    if (gamepad.axes[0] < -0.5) enviar("girar_izquierda");
    else if (gamepad.axes[0] > 0.5) enviar("girar_derecha");
  }, 100);
});
```

## 📊 Rendimiento

### Latencia esperada

| Conexión           | Latencia  |
| ------------------ | --------- |
| Mismo WiFi (local) | 50-100ms  |
| WiFi + ngrok       | 200-500ms |
| WiFi débil         | 500ms+    |

### Consumo de datos

| Actividad                | Consumo/minuto |
| ------------------------ | -------------- |
| Solo control (WebSocket) | ~10 KB         |
| Video 480x320            | ~5-10 MB       |
| Video 1024x768           | ~15-25 MB      |

## 🔒 Seguridad

### Recomendaciones

✅ **Usa solo en redes confiables**  
✅ **No expongas a internet sin autenticación**  
✅ **Cambia las IPs predeterminadas**  
✅ **No uses en redes públicas**

### Añadir autenticación básica (opcional)

```javascript
// Al inicio del script
const PASSWORD = "tu_password_aqui";

function conectar() {
  const pass = prompt("Ingresa la contraseña:");
  if (pass !== PASSWORD) {
    alert("Contraseña incorrecta");
    return;
  }
  // ... resto del código ...
}
```

## 📄 Licencia

Este archivo es parte del proyecto Robot Cuadrúpedo ESP32.

GPL v3 - Ver LICENSE en la raíz del proyecto

## 🤝 Créditos

- **Autor:** Erick Plasencia
- **Email:** erick.plasencia54@gmail.com
- **GitHub:** [@YamiDarknezz](https://github.com/YamiDarknezz)

## 🔗 Enlaces Útiles

- [WebSocket API Documentation](https://developer.mozilla.org/en-US/docs/Web/API/WebSockets_API)
- [MJPEG Streaming](https://en.wikipedia.org/wiki/Motion_JPEG)
- [Responsive Design Guide](https://web.dev/responsive-web-design-basics/)

---

**¿Problemas? Abre un issue en GitHub:** https://github.com/YamiDarknezz
