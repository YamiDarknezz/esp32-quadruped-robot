/**
 * Servo Test Configuration
 * Robot Cuadrúpedo - Herramienta de Calibración
 * 
 * Este archivo contiene la configuración para probar y calibrar
 * la posición de los servomotores antes de usar el robot.
 */

#ifndef CONFIG_H
#define CONFIG_H

// ========================================
// CONFIGURACIÓN DE HARDWARE - PINES DE SERVOS
// ========================================

// Matriz de pines para los 12 servomotores (4 patas x 3 servos)
// IMPORTANTE: Estos pines DEBEN coincidir con los del controlador principal
// Formato: [pata][articulación] donde:
//   - Pata 0: Delantera Izquierda
//   - Pata 1: Delantera Derecha
//   - Pata 2: Trasera Derecha
//   - Pata 3: Trasera Izquierda
// Para cada pata:
//   - [0]: Servo base (rotación horizontal)
//   - [1]: Servo medio (articulación superior)
//   - [2]: Servo extremo (articulación inferior)
const int SERVO_PINS[4][3] = {
  {23, 22, 18},  // Pata 0 - Delantera Izquierda
  {15,  5,  4},  // Pata 1 - Delantera Derecha
  {32, 33, 25},  // Pata 2 - Trasera Derecha
  {14, 12, 13}   // Pata 3 - Trasera Izquierda
};


// ========================================
// CONFIGURACIÓN DE SERVOS
// ========================================

// Frecuencia de control PWM (Hz)
// 50Hz = 20ms por ciclo (estándar para servos analógicos)
const int SERVO_FREQUENCY = 50;

// Ancho de pulso mínimo (microsegundos)
// Controla el límite de 0 grados
const int SERVO_MIN_PULSE = 500;

// Ancho de pulso máximo (microsegundos)
// Controla el límite de 180 grados
const int SERVO_MAX_PULSE = 2400;


// ========================================
// CONFIGURACIÓN DE CALIBRACIÓN
// ========================================

// Ángulo inicial al arrancar (posición neutra)
// TODOS los servos deben estar a 90° para la posición START
const int ANGULO_INICIAL = 90;

// Duración de la transición entre ángulos (milisegundos)
// Mayor valor = movimiento más lento y suave
const int TIEMPO_TRANSICION = 2000;  // 2 segundos

// Número de pasos en la interpolación
// Mayor valor = movimiento más suave pero más uso de CPU
const int PASOS_INTERPOLACION = 100;


// ========================================
// LÍMITES DE SEGURIDAD
// ========================================

// Ángulo mínimo permitido (grados)
const int ANGULO_MIN = 0;

// Ángulo máximo permitido (grados)
const int ANGULO_MAX = 180;


// ========================================
// CONFIGURACIÓN DEL SISTEMA
// ========================================

// Velocidad del puerto serial (bits por segundo)
const long SERIAL_BAUDRATE = 115200;

// Tiempo de espera para lectura serial (milisegundos)
const unsigned long SERIAL_TIMEOUT = 1000;


// ========================================
// OPCIONES DE DEBUG
// ========================================

// Mostrar información detallada del movimiento
#define DEBUG_MOVEMENT true

// Mostrar confirmación de cada paso
#define DEBUG_VERBOSE false

#endif // CONFIG_H