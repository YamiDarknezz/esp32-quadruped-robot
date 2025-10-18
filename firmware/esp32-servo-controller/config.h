/**
 * ESP32 Servo Controller Configuration
 * Robot Cuadrúpedo - Controlador Principal
 * 
 * Este archivo contiene todas las configuraciones del sistema de control de servos
 * y movimiento del robot cuadrúpedo.
 */

#ifndef CONFIG_H
#define CONFIG_H

// ========================================
// CONFIGURACIÓN DE RED
// ========================================

// Credenciales WiFi del Access Point
const char* WIFI_SSID = "ESP32_Spyder";
const char* WIFI_PASSWORD = "EspSpyder";

// Configuración de IP estática (recomendado para mejor estabilidad)
#define USE_STATIC_IP true

// IP estática del ESP32 controlador de servos
const IPAddress STATIC_IP(192, 168, 4, 10);

// IP del gateway (normalmente el router o AP)
const IPAddress GATEWAY_IP(192, 168, 4, 1);

// Máscara de subred
const IPAddress SUBNET_MASK(255, 255, 255, 0);

// Puerto del servidor WebSocket
const int WEBSOCKET_PORT = 81;


// ========================================
// CONFIGURACIÓN DE HARDWARE - PINES DE SERVOS
// ========================================

// Matriz de pines para los 12 servomotores (4 patas x 3 servos)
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
// DIMENSIONES FÍSICAS DEL ROBOT (en mm)
// ========================================

// Longitudes de los eslabones de cada pata
const float LENGTH_A = 55;    // Longitud del primer eslabón (superior)
const float LENGTH_B = 77.5;  // Longitud del segundo eslabón (inferior)
const float LENGTH_C = 27.5;  // Distancia del eje del servo a la articulación

// Dimensión del cuerpo
const float LENGTH_SIDE = 71; // Distancia entre patas opuestas

// Altura absoluta cuando está en reposo
const float Z_ABSOLUTE = -28;


// ========================================
// CONSTANTES DE POSICIONAMIENTO
// ========================================

// Altura predeterminada del robot (valores negativos = más bajo)
const float Z_DEFAULT = -50;  // Altura normal al estar de pie
const float Z_UP = -30;       // Altura al levantar una pata
const float Z_BOOT = Z_ABSOLUTE; // Altura inicial al arrancar

// Posición horizontal predeterminada
const float X_DEFAULT = 62;   // Distancia horizontal base
const float X_OFFSET = 0;     // Offset adicional en X

// Posición longitudinal y paso
const float Y_START = 0;      // Posición Y inicial
const float Y_STEP = 40;      // Longitud del paso al caminar
const float Y_DEFAULT = X_DEFAULT;


// ========================================
// VELOCIDADES DE MOVIMIENTO
// ========================================

// Velocidades base (valores mayores = más rápido)
const float SPOT_TURN_SPEED = 4;   // Velocidad de giro en el lugar
const float LEG_MOVE_SPEED = 8;    // Velocidad de movimiento de patas
const float BODY_MOVE_SPEED = 3;   // Velocidad de movimiento del cuerpo
const float STAND_SEAT_SPEED = 1;  // Velocidad para sentarse/levantarse

// Multiplicador de velocidad (puede modificarse en tiempo de ejecución)
float SPEED_MULTIPLE = 1.0;


// ========================================
// CONSTANTES DE CONTROL DE MOVIMIENTO
// ========================================

// Valor especial para mantener una coordenada sin cambios
const float KEEP = 255;

// Constante PI para cálculos trigonométricos
const float PI_CONSTANT = 3.1415926;

// Intervalo entre pasos al caminar continuamente (milisegundos)
const unsigned long STEP_INTERVAL = 400;


// ========================================
// CONFIGURACIÓN DEL SISTEMA
// ========================================

// Velocidad del puerto serial (bits por segundo)
const long SERIAL_BAUDRATE = 115200;

// Frecuencia del servicio de servos (Hz)
// El ticker se ejecutará cada 20ms = 50Hz
const int SERVO_SERVICE_INTERVAL_MS = 20;

// Tiempo de espera inicial antes de configurar WiFi (milisegundos)
const unsigned long WIFI_SETUP_DELAY = 5000;


// ========================================
// CONFIGURACIÓN AVANZADA (CÁLCULOS DE GIRO)
// ========================================

// Estas constantes se calculan automáticamente basándose en las dimensiones
// No modificar a menos que entiendas completamente la cinemática del robot

// Longitudes temporales para cálculos de giro
const float TEMP_A = sqrt(pow(2 * X_DEFAULT + LENGTH_SIDE, 2) + pow(Y_STEP, 2));
const float TEMP_B = 2 * (Y_START + Y_STEP) + LENGTH_SIDE;
const float TEMP_C = sqrt(pow(2 * X_DEFAULT + LENGTH_SIDE, 2) + pow(2 * Y_START + Y_STEP + LENGTH_SIDE, 2));
const float TEMP_ALPHA = acos((pow(TEMP_A, 2) + pow(TEMP_B, 2) - pow(TEMP_C, 2)) / 2 / TEMP_A / TEMP_B);

// Posiciones calculadas para el giro
const float TURN_X1 = (TEMP_A - LENGTH_SIDE) / 2;
const float TURN_Y1 = Y_START + Y_STEP / 2;
const float TURN_X0 = TURN_X1 - TEMP_B * cos(TEMP_ALPHA);
const float TURN_Y0 = TEMP_B * sin(TEMP_ALPHA) - TURN_Y1 - LENGTH_SIDE;


// ========================================
// OPCIONES DE DEBUG
// ========================================

// Habilitar mensajes de depuración detallados
#define DEBUG_ENABLED true

// Mostrar coordenadas de patas en tiempo real
#define DEBUG_SHOW_COORDINATES false

// Mostrar comandos recibidos por WebSocket
#define DEBUG_SHOW_COMMANDS true

#endif // CONFIG_H