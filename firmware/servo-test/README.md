# Servo Test - Herramienta de Calibración

Esta herramienta permite **probar y calibrar** todos los servomotores antes de usar el robot completo.

## 🎯 Propósito

Antes de ejecutar el código principal del robot, es **CRUCIAL** verificar que:

✅ Todos los servos están conectados correctamente  
✅ Los servos responden a los comandos  
✅ Las patas están en la posición correcta cuando los servos están a 90°  
✅ No hay servos invertidos o mal montados

## 🔧 ¿Cuándo usar este test?

Usa este programa en las siguientes situaciones:

1. **Primera vez que ensamblas el robot** - Verifica todo antes de pegarlo
2. **Reemplazaste un servo** - Asegúrate que esté bien alineado
3. **El robot se mueve de forma extraña** - Verifica la calibración base
4. **Antes de cada sesión importante** - Validación rápida

## 📋 Hardware Requerido

- **1x ESP32** (el mismo que usarás para el controlador principal)
- **12x Servomotores SG90** conectados
- **Fuente de alimentación 5V 3-5A**
- **Cable USB** para programación

## ⚙️ Instalación

### 1. Subir el código

1. Conecta el ESP32 al puerto USB
2. Abre `servo-test.ino` en Arduino IDE
3. Asegúrate de tener instalada la librería **ESP32Servo**
4. Selecciona tu placa: **Tools > Board > ESP32 Dev Module**
5. Haz clic en **Upload** ⬆️

### 2. Abrir Monitor Serial

1. **Tools > Serial Monitor** (o Ctrl+Shift+M)
2. Configura a **115200 baudios**
3. Verás la pantalla de bienvenida

## 🎮 Uso

### Pantalla inicial

```
========================================
🔧 Test de Calibración de Servos
   Robot Cuadrúpedo ESP32
========================================

⚙️  Inicializando servos...
✅ Servos inicializados correctamente
📐 Posición actual: 90°

========================================
📝 INSTRUCCIONES:
  1. Escribe un ángulo entre 0 y 180
  2. Presiona Enter
  3. Todos los servos se moverán a ese ángulo

💡 POSICIÓN CORRECTA:
  En 90° el robot debe estar como en 'start.png'
  (docs/images/start.png)
========================================

➤ Ingresa un ángulo: _
```

### Comandos

Simplemente escribe un número y presiona Enter:

```
➤ Ingresa un ángulo: 90
90°

🔄 Iniciando movimiento...
  Desde: 90°
  Hasta: 90°
  Duración: 2000ms

✅ Movimiento completado
📐 Posición actual: 90°

➤ Ingresa un ángulo: _
```

### Ejemplos de uso

```
➤ 0      → Todos los servos a 0° (límite mínimo)
➤ 45     → Todos los servos a 45°
➤ 90     → Todos los servos a 90° (POSICIÓN DE CALIBRACIÓN)
➤ 135    → Todos los servos a 135°
➤ 180    → Todos los servos a 180° (límite máximo)
```

## 📸 Posición Correcta de Calibración

### Cuando escribes `90` en el serial:

El robot debe quedar **exactamente** como en la imagen `start.png`:

![Posición START](../../docs/images/start.png)

**Características de la posición correcta:**

```
Vista Superior:

    [0]    [1]      ← Patas delanteras perpendiculares
     |      |
     |      |

     |      |
    [3]    [2]      ← Patas traseras perpendiculares

Vista Lateral:
    Todas las articulaciones deben formar ángulos de 90°
    El cuerpo debe estar horizontal
```

### ✅ Verificación visual:

- [ ] **Pata 0 (Delantera Izquierda)**: Perpendicular al cuerpo
- [ ] **Pata 1 (Delantera Derecha)**: Perpendicular al cuerpo
- [ ] **Pata 2 (Trasera Derecha)**: Perpendicular al cuerpo
- [ ] **Pata 3 (Trasera Izquierda)**: Perpendicular al cuerpo
- [ ] **Todas las articulaciones**: Formando ángulos rectos
- [ ] **Cuerpo**: Horizontal (no inclinado)

## 🔧 Calibración

### Si alguna pata NO está en posición correcta:

#### Opción 1: Reajuste físico (RECOMENDADO)

1. **Desconecta la alimentación**
2. **Retira el brazo del servo** (tornillo central)
3. **Posiciona el servo a 90°** usando este programa
4. **Vuelve a montar el brazo** en la posición correcta
5. **Aprieta el tornillo**
6. **Verifica nuevamente** con el test

#### Opción 2: Offset por software

Si no puedes ajustar físicamente, añade offsets en el código principal:

```cpp
// En config.h del controlador principal
const float OFFSET_PATA_0[3] = {0, +5, -3};  // Ejemplo: pata 0 necesita ajustes
const float OFFSET_PATA_1[3] = {0, 0, 0};
const float OFFSET_PATA_2[3] = {-2, 0, +4};
const float OFFSET_PATA_3[3] = {0, 0, 0};
```

### Tabla de diagnóstico

| Problema                | Causa probable       | Solución                         |
| ----------------------- | -------------------- | -------------------------------- |
| Pata apunta hacia atrás | Servo base invertido | Remontar brazo 180°              |
| Articulación doblada    | Servo mal alineado   | Remontar en posición correcta    |
| Pata no se mueve        | Conexión suelta      | Verificar cables                 |
| Movimiento errático     | Bajo voltaje         | Verificar fuente de alimentación |
| Servo hace ruido        | Obstrucción física   | Revisar montaje                  |

## 🧪 Pruebas Recomendadas

### Test básico (5 minutos)

1. **Arrancar en 90°** - Verificar posición START
2. **Mover a 0°** - Verificar límite mínimo
3. **Mover a 180°** - Verificar límite máximo
4. **Regresar a 90°** - Verificar repetibilidad

### Test completo (15 minutos)

1. Ejecutar test básico
2. Probar ángulos intermedios (45°, 135°)
3. Hacer movimientos lentos (0→180 en 5 segundos)
4. Hacer movimientos rápidos (0→180 en 0.5 segundos)
5. Ciclos repetidos (90→0→180→90 x5)

### Checklist pre-ensamblaje

Antes de pegar/atornillar permanentemente las patas:

- [ ] Test básico pasado sin errores
- [ ] Todas las patas en posición correcta a 90°
- [ ] Servos responden suavemente (sin saltos)
- [ ] Sin ruidos extraños en los servos
- [ ] Cables bien conectados y sin tensión
- [ ] Alimentación estable (no resetea el ESP32)

## ⚙️ Configuración Avanzada

### Cambiar tiempo de transición

En `config.h`:

```cpp
// Más lento = más suave pero toma más tiempo
const int TIEMPO_TRANSICION = 3000;  // 3 segundos

// Más rápido = menos tiempo pero menos suave
const int TIEMPO_TRANSICION = 1000;  // 1 segundo
```

### Ajustar límites de pulso

Si tus servos tienen un rango diferente:

```cpp
const int SERVO_MIN_PULSE = 500;   // Ajustar si 0° no es el límite
const int SERVO_MAX_PULSE = 2400;  // Ajustar si 180° no es el límite
```

### Habilitar debug detallado

```cpp
#define DEBUG_MOVEMENT true    // Muestra inicio/fin de movimiento
#define DEBUG_VERBOSE true     // Muestra cada paso (mucha info)
```

## 🐛 Solución de Problemas

### No compila

```
Error: 'ESP32Servo.h' file not found
```

**Solución:** Instala la librería ESP32Servo

- Arduino IDE: `Sketch > Include Library > Manage Libraries`
- Buscar "ESP32Servo" by Kevin Harrington
- Click "Install"

### Servos no se mueven

1. **Verificar alimentación**

   - ¿Está conectada la fuente de 5V?
   - ¿Es de suficiente amperaje (3-5A)?

2. **Verificar conexiones**

   - ¿Los cables están bien conectados?
   - ¿Los pines en el código coinciden con el hardware?

3. **Verificar código**
   - ¿Los pines en `SERVO_PINS` son correctos?
   - ¿Seleccionaste la placa correcta en Arduino IDE?

### Movimiento errático

```
Servos se mueven de forma irregular o hacen ruidos
```

**Causas:**

1. **Voltaje insuficiente** - Usa una fuente de 5V/5A
2. **Cable muy largo** - Acorta los cables de señal
3. **Interferencias** - Añade capacitor 100µF en VCC
4. **Servo dañado** - Prueba con otro servo

### ESP32 se resetea al mover servos

```
brownout detector triggered
```

**Solución:**

- Los servos consumen demasiada corriente
- **SEPARA** la alimentación del ESP32 y los servos
- Usa dos fuentes o un regulador separado para el ESP32

## 📊 Valores de Referencia

### Consumo esperado

| Condición              | Corriente |
| ---------------------- | --------- |
| Servos en reposo (90°) | ~720mA    |
| Movimiento lento       | ~1.5A     |
| Movimiento rápido      | ~3A       |
| Pico máximo            | ~6A       |

### Tiempos de respuesta

| Acción               | Tiempo esperado      |
| -------------------- | -------------------- |
| Mover de 0° a 180°   | 2 segundos (default) |
| Respuesta al comando | < 100ms              |
| Inicio del programa  | 1-2 segundos         |

## 🚀 Próximos Pasos

Una vez que el test muestre que todo está correcto:

1. ✅ **Anota cualquier offset necesario** (si usaste opción 2)
2. ✅ **Fotografía la posición correcta** de cada pata
3. ✅ **Ensambla permanentemente** (pegamento/tornillos)
4. ✅ **Sube el código principal** (esp32-servo-controller)
5. ✅ **Disfruta de tu robot! 🤖**

## 📝 Notas Importantes

⚠️ **NUNCA** fuerces un servo físicamente mientras esté energizado  
⚠️ **SIEMPRE** desconecta la alimentación antes de reajustar  
⚠️ **VERIFICA** dos veces antes de pegar permanentemente  
⚠️ **GUARDA** registro de cualquier offset que necesites

💡 **TIP:** Toma fotos/videos del robot en posición correcta para referencia futura

## 📄 Licencia

Este programa es parte del proyecto Robot Cuadrúpedo ESP32.

GPL v3 - Ver LICENSE en la raíz del proyecto

## 🤝 Créditos

- **Autor:** Erick Plasencia
- **Email:** erick.plasencia54@gmail.com
- **GitHub:** [@YamiDarknezz](https://github.com/YamiDarknezz)

---

**¿Problemas? Abre un issue en GitHub:** https://github.com/YamiDarknezz

---

**¿Todo funciona correctamente? ¡Hora de hacer que el robot camine! 🦾**
