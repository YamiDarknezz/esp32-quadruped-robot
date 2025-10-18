# 🤝 Guía de Contribución

¡Gracias por tu interés en contribuir al proyecto Robot Cuadrúpedo ESP32!

## 🌟 Formas de Contribuir

Hay muchas formas de ayudar a mejorar este proyecto:

### 🐛 Reportar Bugs

Si encuentras un error:

1. Verifica que no haya sido reportado antes en [Issues](https://github.com/YamiDarknezz/esp32-quadruped-robot/issues)
2. Abre un nuevo issue con el template "Bug Report"
3. Incluye:
   - Descripción clara del problema
   - Pasos para reproducirlo
   - Comportamiento esperado vs actual
   - Screenshots/videos si es posible
   - Información del hardware (ESP32 model, servos, etc.)
   - Logs del Monitor Serial

### 💡 Sugerir Mejoras

¿Tienes una idea genial?

1. Abre un issue con el template "Feature Request"
2. Describe la funcionalidad deseada
3. Explica por qué sería útil
4. Proporciona ejemplos si es posible

### 📝 Mejorar Documentación

La documentación siempre puede mejorar:

- Corregir errores tipográficos
- Añadir ejemplos
- Clarificar instrucciones confusas
- Traducir a otros idiomas
- Crear tutoriales en video

### 💻 Contribuir Código

#### Áreas donde necesitamos ayuda:

- 🔧 Optimización de movimientos
- 🎨 Mejoras en la interfaz web
- 📱 Aplicación móvil nativa
- 🤖 Modos de movimiento adicionales
- 🧪 Tests automatizados
- 🌍 Internacionalización

## 🔄 Proceso de Contribución

### 1. Fork y Clone

```bash
# Fork el repositorio desde GitHub
# Luego clona tu fork

git clone https://github.com/TU_USUARIO/esp32-quadruped-robot.git
cd esp32-quadruped-robot
```

### 2. Crear una Rama

```bash
# Crea una rama descriptiva
git checkout -b feature/nueva-funcionalidad
# o
git checkout -b fix/correccion-bug
# o
git checkout -b docs/mejora-documentacion
```

**Convención de nombres:**

- `feature/` - Nueva funcionalidad
- `fix/` - Corrección de bugs
- `docs/` - Documentación
- `style/` - Formateo, sin cambios funcionales
- `refactor/` - Refactorización de código
- `test/` - Añadir tests

### 3. Hacer Cambios

- Mantén cambios enfocados y pequeños
- Sigue el estilo de código existente
- Comenta código complejo
- Actualiza documentación relacionada

### 4. Probar

Antes de enviar tu PR:

```bash
# Para cambios en firmware:
- Compila y sube al ESP32
- Verifica en Monitor Serial
- Prueba todas las funcionalidades afectadas

# Para cambios en web:
- Prueba en Chrome, Firefox y Safari
- Verifica responsividad (PC, tablet, móvil)
- Prueba todos los controles
```

### 5. Commit

Usa mensajes descriptivos:

```bash
git add .
git commit -m "feat: añade control por gamepad USB"
```

**Formato de commits:**

```
tipo: descripción corta

[Descripción detallada opcional]

[Footer opcional - issues relacionados]
```

**Tipos:**

- `feat`: Nueva funcionalidad
- `fix`: Corrección de bug
- `docs`: Documentación
- `style`: Formateo
- `refactor`: Refactorización
- `test`: Tests
- `chore`: Mantenimiento

**Ejemplos:**

```
feat: añade sensor ultrasónico para evitar obstáculos
fix: corrige desconexión WebSocket después de 5 minutos
docs: actualiza guía de instalación para Windows
refactor: separa funciones de movimiento en módulo independiente
```

### 6. Push

```bash
git push origin feature/nueva-funcionalidad
```

### 7. Pull Request

1. Ve a tu fork en GitHub
2. Click "New Pull Request"
3. Completa el template:
   - Descripción de cambios
   - Issues relacionados
   - Screenshots/videos (si aplica)
   - Checklist de tests
4. Espera revisión

## 📋 Estándares de Código

### Arduino/C++

```cpp
// ✅ Buenas prácticas

// Usa nombres descriptivos
const int LED_PIN = 4;
float calculateServoAngle(int leg, int joint);

// Comenta secciones complejas
// Calcula cinemática inversa para la pata
// usando coordenadas cartesianas
float alpha = atan2(z, v) + acos(...);

// Evita magic numbers
const int MAX_SERVOS = 12;
const float Z_DEFAULT = -50.0;

// Usa constantes en lugar de #define cuando sea posible
const int SERVO_FREQUENCY = 50;  // ✅
#define SERVO_FREQ 50             // ❌ (solo cuando sea necesario)
```

### JavaScript

```javascript
// ✅ Buenas prácticas

// Usa const/let, no var
const socket = new WebSocket(url);
let isConnected = false;

// Funciones descriptivas
function conectarRobot(ip, puerto) {
  // ...
}

// Usa async/await para promesas
async function enviarComando(comando) {
  try {
    await socket.send(comando);
  } catch (error) {
    console.error("Error:", error);
  }
}
```

### HTML/CSS

```html
<!-- ✅ Buenas prácticas -->

<!-- Usa clases semánticas -->
<div class="control-panel">
  <button class="btn btn-primary">Conectar</button>
</div>

<!-- CSS organizado -->
<style>
  /* Variables para consistencia */
  :root {
    --color-primary: #4caf50;
    --spacing-md: 1rem;
  }

  /* Mobile-first */
  .control-panel {
    padding: var(--spacing-md);
  }

  @media (min-width: 768px) {
    .control-panel {
      padding: calc(var(--spacing-md) * 2);
    }
  }
</style>
```

## 🧪 Testing

### Tests Manuales

Antes de enviar un PR, verifica:

**Hardware:**

- [ ] Compila sin errores
- [ ] Se sube correctamente al ESP32
- [ ] No hay errores en Monitor Serial
- [ ] Todas las funcionalidades funcionan
- [ ] No hay regresiones (bugs nuevos)

**Software:**

- [ ] Interfaz web carga correctamente
- [ ] Botones responden correctamente
- [ ] WebSocket conecta/desconecta bien
- [ ] Video streaming funciona (si aplica)
- [ ] Funciona en diferentes navegadores

### Tests Automatizados

(En desarrollo - contribuciones bienvenidas!)

## 📚 Documentación

Al añadir código nuevo:

### En el código

```cpp
/**
 * FUNCIÓN: calcularCinematica
 * DESCRIPCIÓN: Calcula ángulos de servo usando cinemática inversa
 *
 * PARÁMETROS:
 *   - x: Posición X del extremo de la pata (mm)
 *   - y: Posición Y del extremo de la pata (mm)
 *   - z: Posición Z del extremo de la pata (mm)
 *
 * RETORNA:
 *   - Array con 3 ángulos [alpha, beta, gamma] en grados
 *
 * EJEMPLO:
 *   float angulos[3] = calcularCinematica(62.0, 40.0, -50.0);
 */
float* calcularCinematica(float x, float y, float z) {
  // ...
}
```

### En README.md

Si añades funcionalidad nueva, actualiza:

- README.md principal
- README.md del módulo específico
- Sección de uso/comandos
- Troubleshooting si es necesario

## 🎨 Diseño 3D

Si contribuyes modelos 3D:

1. Usa formato STL
2. Asegúrate que sea imprimible (sin geometría imposible)
3. Prueba imprime antes de enviar
4. Documenta parámetros de impresión recomendados
5. Respeta la licencia GPL

## 🌍 Internacionalización

¿Quieres traducir la documentación?

1. Crea carpeta `docs/i18n/[idioma]/`
2. Traduce archivos markdown
3. Mantén formato y estructura
4. Actualiza enlaces internos

Idiomas necesitados:

- 🇺🇸 Inglés
- 🇵🇹 Portugués
- 🇫🇷 Francés
- 🇩🇪 Alemán
- 🇨🇳 Chino

## ⚖️ Licencia

Al contribuir, aceptas que tus contribuciones serán licenciadas bajo GNU GPL v3, la misma licencia del proyecto.

## 💬 Código de Conducta

### Nuestro Compromiso

Este proyecto está comprometido con proporcionar una experiencia libre de acoso para todos.

### Comportamiento Esperado

- Usa lenguaje acogedor e inclusivo
- Respeta diferentes puntos de vista
- Acepta críticas constructivas con gracia
- Enfócate en lo que es mejor para la comunidad
- Muestra empatía hacia otros miembros

### Comportamiento Inaceptable

- Lenguaje o imágenes sexualizadas
- Trolling, comentarios insultantes
- Acoso público o privado
- Publicar información privada sin permiso
- Conducta no profesional

## 📞 ¿Preguntas?

Si tienes dudas sobre cómo contribuir:

- 💬 Abre una [Discussion](https://github.com/YamiDarknezz/esp32-quadruped-robot/discussions)
- 📧 Email: erick.plasencia54@gmail.com
- 🐛 Para bugs específicos: [Issues](https://github.com/YamiDarknezz/esp32-quadruped-robot/issues)

## 🙏 Reconocimientos

Todos los contribuidores serán añadidos a la sección de agradecimientos en el README.md

¡Gracias por hacer de este proyecto algo mejor! 🚀

---

<div align="center">

**¿Listo para contribuir?**

[Ver Issues Abiertos](https://github.com/YamiDarknezz/esp32-quadruped-robot/issues) • [Iniciar Discusión](https://github.com/YamiDarknezz/esp32-quadruped-robot/discussions)

</div>
