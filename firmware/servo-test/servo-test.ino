/**
 * Servo Test - Herramienta de Calibración
 * Robot Cuadrúpedo ESP32
 * 
 * PROPÓSITO:
 * Este programa permite probar y calibrar la posición de todos los servomotores
 * antes de ensamblar completamente el robot o ejecutar el código principal.
 * 
 * USO:
 * 1. Sube este código al ESP32 que controla los servos
 * 2. Abre el Monitor Serial (115200 baudios)
 * 3. Ingresa un ángulo (0-180) y presiona Enter
 * 4. Todos los servos se moverán a ese ángulo de forma suave
 * 
 * POSICIÓN INICIAL CORRECTA:
 * Al escribir "90" en el serial, el robot debe quedar en la posición mostrada
 * en la imagen "start.png" (docs/images/start.png)
 * - Todas las patas perpendiculares al cuerpo
 * - Articulaciones en posición neutra
 * 
 * Si alguna pata está desalineada, es necesario:
 * - Reajustar físicamente el servo
 * - O añadir offsets de calibración en el código principal
 * 
 * Autor: Erick Plasencia (erick.plasencia54@gmail.com)
 * GitHub: https://github.com/YamiDarknezz
 * Fecha: 2025
 */

#include <ESP32Servo.h>
#include "config.h"

// Array de objetos Servo (4 patas x 3 servos)
Servo servos[4][3];

// Ángulo actual de todos los servos
int angulo_actual = ANGULO_INICIAL;

/**
 * SETUP
 * Inicializa los servos y el puerto serial
 */
void setup() {
  // Iniciar comunicación serial
  Serial.begin(SERIAL_BAUDRATE);
  Serial.setTimeout(SERIAL_TIMEOUT);
  
  Serial.println("\n========================================");
  Serial.println("🔧 Test de Calibración de Servos");
  Serial.println("   Robot Cuadrúpedo ESP32");
  Serial.println("========================================\n");
  
  Serial.println("⚙️  Inicializando servos...");
  
  // Inicializar y configurar todos los servos
  for (int pata = 0; pata < 4; pata++) {
    for (int articulacion = 0; articulacion < 3; articulacion++) {
      // Configurar frecuencia PWM
      servos[pata][articulacion].setPeriodHertz(SERVO_FREQUENCY);
      
      // Asociar servo al pin con límites de pulso personalizados
      servos[pata][articulacion].attach(
        SERVO_PINS[pata][articulacion], 
        SERVO_MIN_PULSE, 
        SERVO_MAX_PULSE
      );
      
      // Posicionar en ángulo inicial
      servos[pata][articulacion].write(angulo_actual);
      
      #if DEBUG_VERBOSE
      Serial.printf("  ✓ Servo [Pata %d][Art %d] en GPIO %d\n", 
        pata, articulacion, SERVO_PINS[pata][articulacion]);
      #endif
    }
  }
  
  Serial.println("✅ Servos inicializados correctamente");
  Serial.printf("📐 Posición actual: %d°\n\n", angulo_actual);
  
  Serial.println("========================================");
  Serial.println("📝 INSTRUCCIONES:");
  Serial.println("  1. Escribe un ángulo entre 0 y 180");
  Serial.println("  2. Presiona Enter");
  Serial.println("  3. Todos los servos se moverán a ese ángulo");
  Serial.println();
  Serial.println("💡 POSICIÓN CORRECTA:");
  Serial.println("  En 90° el robot debe estar como en 'start.png'");
  Serial.println("  (docs/images/start.png)");
  Serial.println("========================================\n");
  
  Serial.print("➤ Ingresa un ángulo: ");
}

/**
 * LOOP
 * Espera comandos del usuario por serial
 */
void loop() {
  if (Serial.available()) {
    // Leer entrada del usuario
    String entrada = Serial.readStringUntil('\n');
    entrada.trim();
    
    // Convertir a número entero
    int angulo_objetivo = entrada.toInt();
    
    // Validar rango
    if (angulo_objetivo >= ANGULO_MIN && angulo_objetivo <= ANGULO_MAX) {
      Serial.print(angulo_objetivo);
      Serial.println("°");
      
      #if DEBUG_MOVEMENT
      Serial.println();
      Serial.println("🔄 Iniciando movimiento...");
      Serial.printf("  Desde: %d°\n", angulo_actual);
      Serial.printf("  Hasta: %d°\n", angulo_objetivo);
      Serial.printf("  Duración: %dms\n", TIEMPO_TRANSICION);
      Serial.println();
      #endif
      
      // Mover todos los servos de forma suave
      moverParabolico(angulo_actual, angulo_objetivo, TIEMPO_TRANSICION);
      
      // Actualizar ángulo actual
      angulo_actual = angulo_objetivo;
      
      Serial.println("✅ Movimiento completado");
      Serial.printf("📐 Posición actual: %d°\n\n", angulo_actual);
      Serial.print("➤ Ingresa un ángulo: ");
      
    } else {
      Serial.println(entrada);
      Serial.print("⚠️  Error: Ingresa un valor entre ");
      Serial.print(ANGULO_MIN);
      Serial.print(" y ");
      Serial.println(ANGULO_MAX);
      Serial.print("➤ Ingresa un ángulo: ");
    }
  }
}

/**
 * MOVER_PARABOLICO
 * Mueve todos los servos de forma suave usando interpolación parabólica
 * 
 * Parámetros:
 *   inicio - Ángulo inicial (grados)
 *   fin - Ángulo objetivo (grados)
 *   duracion_ms - Tiempo total del movimiento (milisegundos)
 * 
 * Nota: Usa función de easing (ease-in-out) para movimiento más natural
 */
void moverParabolico(int inicio, int fin, int duracion_ms) {
  // Calcular delay entre cada paso
  int delay_por_paso = duracion_ms / PASOS_INTERPOLACION;
  
  for (int i = 0; i <= PASOS_INTERPOLACION; i++) {
    // Normalizar progreso de 0.0 a 1.0
    float t = (float)i / PASOS_INTERPOLACION;
    
    // Interpolación parabólica suave (ease-in-out)
    // Fórmula: f(t) = 3t² - 2t³
    // Esto crea aceleración al inicio y desaceleración al final
    float easing = 3 * t * t - 2 * t * t * t;
    
    // Calcular ángulo interpolado
    float angulo_interpolado = inicio + (fin - inicio) * easing;
    
    // Aplicar a todos los servos
    for (int pata = 0; pata < 4; pata++) {
      for (int articulacion = 0; articulacion < 3; articulacion++) {
        servos[pata][articulacion].write(angulo_interpolado);
      }
    }
    
    #if DEBUG_VERBOSE
    if (i % 10 == 0) {  // Mostrar cada 10 pasos para no saturar el serial
      Serial.printf("  Paso %d/%d - Ángulo: %.1f°\n", 
        i, PASOS_INTERPOLACION, angulo_interpolado);
    }
    #endif
    
    // Pequeña pausa entre pasos
    delay(delay_por_paso);
  }
}