/* -----------------------------------------------------------------------------
  - Project: ESP32 Quadruped Robot - Servo Controller
  - Original Project: Remote control Crawling robot
  - Original Author: panerqiang@sunfounder.com
  - Original Date: 2015/1/27
  - Modified by: Regis for spider project (3D design)
  - Adapted by: Erick Plasencia (erick.plasencia54@gmail.com)
  - GitHub: https://github.com/YamiDarknezz
  - Adaptation Date: 2025
   -----------------------------------------------------------------------------
  - Overview
  - This project is an adaptation of the Sunfounder Crawling robot for ESP32.
  - Original robot designed for Arduino Nano, adapted to work with:
    * ESP32 microcontroller
    * WebSocket control instead of hardcoded movements
    * Support for ESP32-CAM integration
    * WiFi connectivity for remote control
  
  - Hardware
  - ESP32 board with 12 servos (4 legs x 3 servos each)
  - Optional: ESP32-CAM for video streaming
  - Optional: ESP32-C3 as WiFi Access Point
  
  - Changes from original
  - ✓ Ported from Arduino Nano to ESP32
  - ✓ Added WiFi and WebSocket communication
  - ✓ Added continuous movement modes (walk, turn, etc.)
  - ✓ Separated configuration into config.h
  - ✓ Improved code documentation in Spanish
  - ✓ Compatible with web-based control interface
   ---------------------------------------------------------------------------*/

/* Includes ------------------------------------------------------------------*/
#include <ESP32Servo.h>           // Librería para definir y controlar servos en ESP32
#include <Ticker.h>               // Librería para establecer temporizadores periódicos
#include <WiFi.h>                 // Librería WiFi para ESP32
#include <WebSocketsServer.h>     // Librería para comunicación WebSocket
#include "config.h"               // Archivo de configuración del robot

/* Servos --------------------------------------------------------------------*/
// Definir 12 servos para las 4 patas (3 servos por pata)
Servo servo[4][3];

/* Variables para el movimiento ---------------------------------------------*/
// Coordenadas en tiempo real del extremo de cada pata [pata][eje]
volatile float site_now[4][3];

// Coordenadas esperadas (objetivo) del extremo de cada pata [pata][eje]
volatile float site_expect[4][3];

// Velocidad temporal en cada eje, se recalcula antes de cada movimiento [pata][eje]
float temp_speed[4][3];

// Velocidad de movimiento actual
float move_speed;

// Multiplicador de velocidad (puede ajustarse en tiempo real)
float speed_multiple = SPEED_MULTIPLE;

// Contador de reposo (+1 cada 20ms, para reposo automático si se requiere)
volatile int rest_counter;

/* Control de movimiento continuo -------------------------------------------*/
// Objeto Ticker utilizado para ejecutar funciones de forma periódica (50Hz)
Ticker ticker;

// Banderas para indicar el estado de movimiento actual
volatile bool caminando = false;      // true si el robot está caminando hacia adelante
volatile bool retrocediendo = false;  // true si el robot está retrocediendo
volatile bool girandoIzq = false;     // true si el robot está girando a la izquierda
volatile bool girandoDer = false;     // true si el robot está girando a la derecha

// Control de tiempo para movimientos continuos
unsigned long ultimoPaso = 0;         // Marca de tiempo del último paso ejecutado
unsigned long intervaloPaso = STEP_INTERVAL; // Intervalo entre pasos (ms)

/* WebSocket Server ---------------------------------------------------------*/
WebSocketsServer webSocket = WebSocketsServer(WEBSOCKET_PORT);

/* ---------------------------------------------------------------------------
   FUNCIÓN: webSocketEvent
   DESCRIPCIÓN: Maneja los eventos del WebSocket (conexión, desconexión, mensajes)
   PARÁMETROS:
     - num: número de cliente conectado
     - type: tipo de evento WebSocket
     - payload: datos recibidos
     - length: longitud de los datos
   ---------------------------------------------------------------------------*/
void webSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length) {
  if (type == WStype_TEXT) {
    String mensaje = String((char*)payload);
    
    #if DEBUG_SHOW_COMMANDS
    Serial.println("📨 Mensaje recibido: " + mensaje);
    #endif

    // Comandos de posición básica
    if (mensaje == "stand") {
      stand();
    } 
    else if (mensaje == "sit") {
      sit();
    }
    
    // Comandos de movimiento continuo
    else if (mensaje == "caminar") {
      detenerTodo();
      caminando = true;
      ultimoPaso = millis();
      Serial.println("🚶 Comenzando a caminar adelante...");
    }
    else if (mensaje == "retroceder") {
      detenerTodo();
      retrocediendo = true;
      ultimoPaso = millis();
      Serial.println("↩️  Comenzando a retroceder...");
    }
    else if (mensaje == "girar_izquierda") {
      detenerTodo();
      girandoIzq = true;
      ultimoPaso = millis();
      Serial.println("🔄 Girando a la izquierda...");
    }
    else if (mensaje == "girar_derecha") {
      detenerTodo();
      girandoDer = true;
      ultimoPaso = millis();
      Serial.println("🔁 Girando a la derecha...");
    }
    else if (mensaje == "detener") {
      detenerTodo();
      Serial.println("🛑 Movimiento detenido");
    }
    
    // Comandos de movimiento con cantidad específica
    else if (mensaje.startsWith("step_forward")) {
      int cantidad = mensaje.substring(mensaje.indexOf(":") + 1).toInt();
      step_forward(cantidad);
    } 
    else if (mensaje.startsWith("step_back")) {
      int cantidad = mensaje.substring(mensaje.indexOf(":") + 1).toInt();
      step_back(cantidad);
    } 
    else if (mensaje.startsWith("turn_left")) {
      int cantidad = mensaje.substring(mensaje.indexOf(":") + 1).toInt();
      turn_left(cantidad);
    } 
    else if (mensaje.startsWith("turn_right")) {
      int cantidad = mensaje.substring(mensaje.indexOf(":") + 1).toInt();
      turn_right(cantidad);
    } 
    
    // Comandos de gestos/trucos
    else if (mensaje.startsWith("hand_wave")) {
      int cantidad = mensaje.substring(mensaje.indexOf(":") + 1).toInt();
      hand_wave(cantidad);
    } 
    else if (mensaje.startsWith("hand_shake")) {
      int cantidad = mensaje.substring(mensaje.indexOf(":") + 1).toInt();
      hand_shake(cantidad);
    } 
    else if (mensaje.startsWith("body_dance")) {
      int cantidad = mensaje.substring(mensaje.indexOf(":") + 1).toInt();
      body_dance(cantidad);
    } 
    
    // Comando no reconocido
    else {
      Serial.println("⚠️  Comando no reconocido: " + mensaje);
    }
  }
}

/* ---------------------------------------------------------------------------
   FUNCIÓN: setup_wifi
   DESCRIPCIÓN: Configura la conexión WiFi con IP estática
   ---------------------------------------------------------------------------*/
void setup_wifi() {
  delay(WIFI_SETUP_DELAY);
  
  Serial.println();
  Serial.print("📡 Conectando a WiFi: ");
  Serial.println(WIFI_SSID);

  #if USE_STATIC_IP
  // Configurar IP estática
  if (!WiFi.config(STATIC_IP, GATEWAY_IP, SUBNET_MASK)) {
    Serial.println("⚠️  Error al configurar IP estática");
  } else {
    Serial.println("✅ IP estática configurada");
  }
  #endif

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  // Esperar conexión
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\n✅ WiFi conectado");
  Serial.print("🌐 IP asignada: ");
  Serial.println(WiFi.localIP());
  Serial.print("🔌 Puerto WebSocket: ");
  Serial.println(WEBSOCKET_PORT);
}

/* ---------------------------------------------------------------------------
   FUNCIÓN: setup
   DESCRIPCIÓN: Inicialización del sistema
   ---------------------------------------------------------------------------*/
void setup() {
  // Iniciar comunicación serial para depuración
  Serial.begin(SERIAL_BAUDRATE);
  
  Serial.println("\n========================================");
  Serial.println("🤖 Robot Cuadrúpedo ESP32");
  Serial.println("   Controlador de Servos");
  Serial.println("========================================\n");
  
  // Configurar WiFi
  setup_wifi();
  
  // Iniciar servidor WebSocket
  webSocket.begin();
  webSocket.onEvent(webSocketEvent);
  Serial.println("✅ Servidor WebSocket iniciado\n");
  
  Serial.println("⚙️  Iniciando configuración del robot...");
  
  // Inicializar posiciones predeterminadas de las patas
  set_site(0, X_DEFAULT - X_OFFSET, Y_START + Y_STEP, Z_BOOT);
  set_site(1, X_DEFAULT - X_OFFSET, Y_START + Y_STEP, Z_BOOT);
  set_site(2, X_DEFAULT + X_OFFSET, Y_START, Z_BOOT);
  set_site(3, X_DEFAULT + X_OFFSET, Y_START, Z_BOOT);
  
  // Copiar posiciones esperadas a posiciones actuales (inicio sincronizado)
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 3; j++) {
      site_now[i][j] = site_expect[i][j];
    }
  }
  
  // Iniciar el servicio de control de servos (interrupción cada 20ms = 50Hz)
  ticker.attach_ms(SERVO_SERVICE_INTERVAL_MS, servo_service);
  Serial.println("✅ Servicio de servos iniciado (50Hz)");
  
  // Inicializar servos (asociar a pines)
  servo_attach();
  Serial.println("✅ Servos inicializados y asociados");
  
  Serial.println("\n========================================");
  Serial.println("✅ Robot listo para recibir comandos");
  Serial.println("========================================\n");
}

/* ---------------------------------------------------------------------------
   FUNCIÓN: detenerTodo
   DESCRIPCIÓN: Detiene todos los movimientos continuos
   ---------------------------------------------------------------------------*/
void detenerTodo() {
  caminando = false;
  retrocediendo = false;
  girandoIzq = false;
  girandoDer = false;
}

/* ---------------------------------------------------------------------------
   FUNCIÓN: servo_attach
   DESCRIPCIÓN: Asocia cada servo a su pin GPIO correspondiente
   ---------------------------------------------------------------------------*/
void servo_attach(void) {
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 3; j++) {
      servo[i][j].attach(SERVO_PINS[i][j]);
      delay(100); // Pequeña pausa para asegurar correcta inicialización
    }
  }
}

/* ---------------------------------------------------------------------------
   FUNCIÓN: servo_detach
   DESCRIPCIÓN: Desasocia los servos de sus pines (libera recursos)
   ---------------------------------------------------------------------------*/
void servo_detach(void) {
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 3; j++) {
      servo[i][j].detach();
      delay(100);
    }
  }
}

/* ---------------------------------------------------------------------------
   FUNCIÓN: loop
   DESCRIPCIÓN: Bucle principal del programa
   ---------------------------------------------------------------------------*/
void loop() {
  // Procesar eventos WebSocket
  webSocket.loop();
  
  // Ejecutar movimientos continuos según el estado actual
  if (millis() - ultimoPaso >= intervaloPaso) {
    ultimoPaso = millis();
    
    if (caminando) {
      step_forward(1);
    } 
    else if (retrocediendo) {
      step_back(1);
    } 
    else if (girandoIzq) {
      turn_left(1);
    } 
    else if (girandoDer) {
      turn_right(1);
    }
  }
}

/* ===========================================================================
   FUNCIONES DE MOVIMIENTO BÁSICO
   ===========================================================================*/

/* ---------------------------------------------------------------------------
   FUNCIÓN: sit
   DESCRIPCIÓN: Sienta el robot (baja el cuerpo)
   BLOQUEA hasta completar el movimiento
   ---------------------------------------------------------------------------*/
void sit(void) {
  move_speed = STAND_SEAT_SPEED;
  for (int leg = 0; leg < 4; leg++) {
    set_site(leg, KEEP, KEEP, Z_BOOT);
  }
  wait_all_reach();
}

/* ---------------------------------------------------------------------------
   FUNCIÓN: stand
   DESCRIPCIÓN: Levanta el robot a posición de pie
   BLOQUEA hasta completar el movimiento
   ---------------------------------------------------------------------------*/
void stand(void) {
  move_speed = STAND_SEAT_SPEED;
  for (int leg = 0; leg < 4; leg++) {
    set_site(leg, KEEP, KEEP, Z_DEFAULT);
  }
  wait_all_reach();
}

/* ===========================================================================
   FUNCIONES DE GIRO
   ===========================================================================*/

/* ---------------------------------------------------------------------------
   FUNCIÓN: turn_left
   DESCRIPCIÓN: Gira el robot hacia la izquierda en el lugar
   PARÁMETRO: step - número de pasos a girar
   BLOQUEA hasta completar el movimiento
   ---------------------------------------------------------------------------*/
void turn_left(unsigned int step) {
  move_speed = SPOT_TURN_SPEED;
  while (step-- > 0) {
    if (site_now[3][1] == Y_START) {
      // Mover patas 3 y 1
      set_site(3, X_DEFAULT + X_OFFSET, Y_START, Z_UP);
      wait_all_reach();
      
      set_site(0, TURN_X1 - X_OFFSET, TURN_Y1, Z_DEFAULT);
      set_site(1, TURN_X0 - X_OFFSET, TURN_Y0, Z_DEFAULT);
      set_site(2, TURN_X1 + X_OFFSET, TURN_Y1, Z_DEFAULT);
      set_site(3, TURN_X0 + X_OFFSET, TURN_Y0, Z_UP);
      wait_all_reach();
      
      set_site(3, TURN_X0 + X_OFFSET, TURN_Y0, Z_DEFAULT);
      wait_all_reach();
      
      set_site(0, TURN_X1 + X_OFFSET, TURN_Y1, Z_DEFAULT);
      set_site(1, TURN_X0 + X_OFFSET, TURN_Y0, Z_DEFAULT);
      set_site(2, TURN_X1 - X_OFFSET, TURN_Y1, Z_DEFAULT);
      set_site(3, TURN_X0 - X_OFFSET, TURN_Y0, Z_DEFAULT);
      wait_all_reach();
      
      set_site(1, TURN_X0 + X_OFFSET, TURN_Y0, Z_UP);
      wait_all_reach();
      
      set_site(0, X_DEFAULT + X_OFFSET, Y_START, Z_DEFAULT);
      set_site(1, X_DEFAULT + X_OFFSET, Y_START, Z_UP);
      set_site(2, X_DEFAULT - X_OFFSET, Y_START + Y_STEP, Z_DEFAULT);
      set_site(3, X_DEFAULT - X_OFFSET, Y_START + Y_STEP, Z_DEFAULT);
      wait_all_reach();
      
      set_site(1, X_DEFAULT + X_OFFSET, Y_START, Z_DEFAULT);
      wait_all_reach();
    }
    else {
      // Mover patas 0 y 2
      set_site(0, X_DEFAULT + X_OFFSET, Y_START, Z_UP);
      wait_all_reach();
      
      set_site(0, TURN_X0 + X_OFFSET, TURN_Y0, Z_UP);
      set_site(1, TURN_X1 + X_OFFSET, TURN_Y1, Z_DEFAULT);
      set_site(2, TURN_X0 - X_OFFSET, TURN_Y0, Z_DEFAULT);
      set_site(3, TURN_X1 - X_OFFSET, TURN_Y1, Z_DEFAULT);
      wait_all_reach();
      
      set_site(0, TURN_X0 + X_OFFSET, TURN_Y0, Z_DEFAULT);
      wait_all_reach();
      
      set_site(0, TURN_X0 - X_OFFSET, TURN_Y0, Z_DEFAULT);
      set_site(1, TURN_X1 - X_OFFSET, TURN_Y1, Z_DEFAULT);
      set_site(2, TURN_X0 + X_OFFSET, TURN_Y0, Z_DEFAULT);
      set_site(3, TURN_X1 + X_OFFSET, TURN_Y1, Z_DEFAULT);
      wait_all_reach();
      
      set_site(2, TURN_X0 + X_OFFSET, TURN_Y0, Z_UP);
      wait_all_reach();
      
      set_site(0, X_DEFAULT - X_OFFSET, Y_START + Y_STEP, Z_DEFAULT);
      set_site(1, X_DEFAULT - X_OFFSET, Y_START + Y_STEP, Z_DEFAULT);
      set_site(2, X_DEFAULT + X_OFFSET, Y_START, Z_UP);
      set_site(3, X_DEFAULT + X_OFFSET, Y_START, Z_DEFAULT);
      wait_all_reach();
      
      set_site(2, X_DEFAULT + X_OFFSET, Y_START, Z_DEFAULT);
      wait_all_reach();
    }
  }
}

/* ---------------------------------------------------------------------------
   FUNCIÓN: turn_right
   DESCRIPCIÓN: Gira el robot hacia la derecha en el lugar
   PARÁMETRO: step - número de pasos a girar
   BLOQUEA hasta completar el movimiento
   ---------------------------------------------------------------------------*/
void turn_right(unsigned int step) {
  move_speed = SPOT_TURN_SPEED;
  while (step-- > 0) {
    if (site_now[2][1] == Y_START) {
      // Mover patas 2 y 0
      set_site(2, X_DEFAULT + X_OFFSET, Y_START, Z_UP);
      wait_all_reach();
      
      set_site(0, TURN_X0 - X_OFFSET, TURN_Y0, Z_DEFAULT);
      set_site(1, TURN_X1 - X_OFFSET, TURN_Y1, Z_DEFAULT);
      set_site(2, TURN_X0 + X_OFFSET, TURN_Y0, Z_UP);
      set_site(3, TURN_X1 + X_OFFSET, TURN_Y1, Z_DEFAULT);
      wait_all_reach();
      
      set_site(2, TURN_X0 + X_OFFSET, TURN_Y0, Z_DEFAULT);
      wait_all_reach();
      
      set_site(0, TURN_X0 + X_OFFSET, TURN_Y0, Z_DEFAULT);
      set_site(1, TURN_X1 + X_OFFSET, TURN_Y1, Z_DEFAULT);
      set_site(2, TURN_X0 - X_OFFSET, TURN_Y0, Z_DEFAULT);
      set_site(3, TURN_X1 - X_OFFSET, TURN_Y1, Z_DEFAULT);
      wait_all_reach();
      
      set_site(0, TURN_X0 + X_OFFSET, TURN_Y0, Z_UP);
      wait_all_reach();
      
      set_site(0, X_DEFAULT + X_OFFSET, Y_START, Z_UP);
      set_site(1, X_DEFAULT + X_OFFSET, Y_START, Z_DEFAULT);
      set_site(2, X_DEFAULT - X_OFFSET, Y_START + Y_STEP, Z_DEFAULT);
      set_site(3, X_DEFAULT - X_OFFSET, Y_START + Y_STEP, Z_DEFAULT);
      wait_all_reach();
      
      set_site(0, X_DEFAULT + X_OFFSET, Y_START, Z_DEFAULT);
      wait_all_reach();
    }
    else {
      // Mover patas 1 y 3
      set_site(1, X_DEFAULT + X_OFFSET, Y_START, Z_UP);
      wait_all_reach();
      
      set_site(0, TURN_X1 + X_OFFSET, TURN_Y1, Z_DEFAULT);
      set_site(1, TURN_X0 + X_OFFSET, TURN_Y0, Z_UP);
      set_site(2, TURN_X1 - X_OFFSET, TURN_Y1, Z_DEFAULT);
      set_site(3, TURN_X0 - X_OFFSET, TURN_Y0, Z_DEFAULT);
      wait_all_reach();
      
      set_site(1, TURN_X0 + X_OFFSET, TURN_Y0, Z_DEFAULT);
      wait_all_reach();
      
      set_site(0, TURN_X1 - X_OFFSET, TURN_Y1, Z_DEFAULT);
      set_site(1, TURN_X0 - X_OFFSET, TURN_Y0, Z_DEFAULT);
      set_site(2, TURN_X1 + X_OFFSET, TURN_Y1, Z_DEFAULT);
      set_site(3, TURN_X0 + X_OFFSET, TURN_Y0, Z_DEFAULT);
      wait_all_reach();
      
      set_site(3, TURN_X0 + X_OFFSET, TURN_Y0, Z_UP);
      wait_all_reach();
      
      set_site(0, X_DEFAULT - X_OFFSET, Y_START + Y_STEP, Z_DEFAULT);
      set_site(1, X_DEFAULT - X_OFFSET, Y_START + Y_STEP, Z_DEFAULT);
      set_site(2, X_DEFAULT + X_OFFSET, Y_START, Z_DEFAULT);
      set_site(3, X_DEFAULT + X_OFFSET, Y_START, Z_UP);
      wait_all_reach();
      
      set_site(3, X_DEFAULT + X_OFFSET, Y_START, Z_DEFAULT);
      wait_all_reach();
    }
  }
}

/* ===========================================================================
   FUNCIONES DE CAMINATA
   ===========================================================================*/

/* ---------------------------------------------------------------------------
   FUNCIÓN: step_forward
   DESCRIPCIÓN: Avanza hacia adelante
   PARÁMETRO: step - número de pasos a avanzar
   BLOQUEA hasta completar el movimiento
   ---------------------------------------------------------------------------*/
void step_forward(unsigned int step) {
  move_speed = LEG_MOVE_SPEED;
  
  while (step-- > 0) {
    if (site_now[2][1] == Y_START) {
      // Mover patas 2 y 1
      set_site(2, X_DEFAULT + X_OFFSET, Y_START, Z_UP);
      wait_all_reach();
      set_site(2, X_DEFAULT + X_OFFSET, Y_START + 2 * Y_STEP, Z_UP);
      wait_all_reach();
      set_site(2, X_DEFAULT + X_OFFSET, Y_START + 2 * Y_STEP, Z_DEFAULT);
      wait_all_reach();
      
      move_speed = BODY_MOVE_SPEED;
      
      set_site(0, X_DEFAULT + X_OFFSET, Y_START, Z_DEFAULT);
      set_site(1, X_DEFAULT + X_OFFSET, Y_START + 2 * Y_STEP, Z_DEFAULT);
      set_site(2, X_DEFAULT - X_OFFSET, Y_START + Y_STEP, Z_DEFAULT);
      set_site(3, X_DEFAULT - X_OFFSET, Y_START + Y_STEP, Z_DEFAULT);
      wait_all_reach();
      
      move_speed = LEG_MOVE_SPEED;
      
      set_site(1, X_DEFAULT + X_OFFSET, Y_START + 2 * Y_STEP, Z_UP);
      wait_all_reach();
      set_site(1, X_DEFAULT + X_OFFSET, Y_START, Z_UP);
      wait_all_reach();
      set_site(1, X_DEFAULT + X_OFFSET, Y_START, Z_DEFAULT);
      wait_all_reach();
    }
    else {
      // Mover patas 0 y 3
      set_site(0, X_DEFAULT + X_OFFSET, Y_START, Z_UP);
      wait_all_reach();
      set_site(0, X_DEFAULT + X_OFFSET, Y_START + 2 * Y_STEP, Z_UP);
      wait_all_reach();
      set_site(0, X_DEFAULT + X_OFFSET, Y_START + 2 * Y_STEP, Z_DEFAULT);
      wait_all_reach();
      
      move_speed = BODY_MOVE_SPEED;
      
      set_site(0, X_DEFAULT - X_OFFSET, Y_START + Y_STEP, Z_DEFAULT);
      set_site(1, X_DEFAULT - X_OFFSET, Y_START + Y_STEP, Z_DEFAULT);
      set_site(2, X_DEFAULT + X_OFFSET, Y_START, Z_DEFAULT);
      set_site(3, X_DEFAULT + X_OFFSET, Y_START + 2 * Y_STEP, Z_DEFAULT);
      wait_all_reach();
      
      move_speed = LEG_MOVE_SPEED;
      
      set_site(3, X_DEFAULT + X_OFFSET, Y_START + 2 * Y_STEP, Z_UP);
      wait_all_reach();
      set_site(3, X_DEFAULT + X_OFFSET, Y_START, Z_UP);
      wait_all_reach();
      set_site(3, X_DEFAULT + X_OFFSET, Y_START, Z_DEFAULT);
      wait_all_reach();
    }
  }
}

/* ---------------------------------------------------------------------------
   FUNCIÓN: step_back
   DESCRIPCIÓN: Retrocede
   PARÁMETRO: step - número de pasos a retroceder
   BLOQUEA hasta completar el movimiento
   ---------------------------------------------------------------------------*/
void step_back(unsigned int step) {
  move_speed = LEG_MOVE_SPEED;
  
  while (step-- > 0) {
    if (site_now[3][1] == Y_START) {
      // Mover patas 3 y 0
      set_site(3, X_DEFAULT + X_OFFSET, Y_START, Z_UP);
      wait_all_reach();
      set_site(3, X_DEFAULT + X_OFFSET, Y_START + 2 * Y_STEP, Z_UP);
      wait_all_reach();
      set_site(3, X_DEFAULT + X_OFFSET, Y_START + 2 * Y_STEP, Z_DEFAULT);
      wait_all_reach();
      
      move_speed = BODY_MOVE_SPEED;
      
      set_site(0, X_DEFAULT + X_OFFSET, Y_START + 2 * Y_STEP, Z_DEFAULT);
      set_site(1, X_DEFAULT + X_OFFSET, Y_START, Z_DEFAULT);
      set_site(2, X_DEFAULT - X_OFFSET, Y_START + Y_STEP, Z_DEFAULT);
      set_site(3, X_DEFAULT - X_OFFSET, Y_START + Y_STEP, Z_DEFAULT);
      wait_all_reach();
      
      move_speed = LEG_MOVE_SPEED;
      
      set_site(0, X_DEFAULT + X_OFFSET, Y_START + 2 * Y_STEP, Z_UP);
      wait_all_reach();
      set_site(0, X_DEFAULT + X_OFFSET, Y_START, Z_UP);
      wait_all_reach();
      set_site(0, X_DEFAULT + X_OFFSET, Y_START, Z_DEFAULT);
      wait_all_reach();
    }
    else {
      // Mover patas 1 y 2
      set_site(1, X_DEFAULT + X_OFFSET, Y_START, Z_UP);
      wait_all_reach();
      set_site(1, X_DEFAULT + X_OFFSET, Y_START + 2 * Y_STEP, Z_UP);
      wait_all_reach();
      set_site(1, X_DEFAULT + X_OFFSET, Y_START + 2 * Y_STEP, Z_DEFAULT);
      wait_all_reach();
      
      move_speed = BODY_MOVE_SPEED;
      
      set_site(0, X_DEFAULT - X_OFFSET, Y_START + Y_STEP, Z_DEFAULT);
      set_site(1, X_DEFAULT - X_OFFSET, Y_START + Y_STEP, Z_DEFAULT);
      set_site(2, X_DEFAULT + X_OFFSET, Y_START + 2 * Y_STEP, Z_DEFAULT);
      set_site(3, X_DEFAULT + X_OFFSET, Y_START, Z_DEFAULT);
      wait_all_reach();
      
      move_speed = LEG_MOVE_SPEED;
      
      set_site(2, X_DEFAULT + X_OFFSET, Y_START + 2 * Y_STEP, Z_UP);
      wait_all_reach();
      set_site(2, X_DEFAULT + X_OFFSET, Y_START, Z_UP);
      wait_all_reach();
      set_site(2, X_DEFAULT + X_OFFSET, Y_START, Z_DEFAULT);
      wait_all_reach();
    }
  }
}

/* ===========================================================================
   FUNCIONES DE MOVIMIENTO DEL CUERPO
   ===========================================================================*/

/* ---------------------------------------------------------------------------
   FUNCIÓN: body_left
   DESCRIPCIÓN: Mueve el cuerpo hacia la izquierda sin mover patas del suelo
   PARÁMETRO: i - distancia del desplazamiento (positivo)
   ---------------------------------------------------------------------------*/
void body_left(int i) {
  set_site(0, site_now[0][0] + i, KEEP, KEEP);
  set_site(1, site_now[1][0] + i, KEEP, KEEP);
  set_site(2, site_now[2][0] - i, KEEP, KEEP);
  set_site(3, site_now[3][0] - i, KEEP, KEEP);
  wait_all_reach();
}

/* ---------------------------------------------------------------------------
   FUNCIÓN: body_right
   DESCRIPCIÓN: Mueve el cuerpo hacia la derecha sin mover patas del suelo
   PARÁMETRO: i - distancia del desplazamiento (positivo)
   ---------------------------------------------------------------------------*/
void body_right(int i) {
  set_site(0, site_now[0][0] - i, KEEP, KEEP);
  set_site(1, site_now[1][0] - i, KEEP, KEEP);
  set_site(2, site_now[2][0] + i, KEEP, KEEP);
  set_site(3, site_now[3][0] + i, KEEP, KEEP);
  wait_all_reach();
}

/* ===========================================================================
   FUNCIONES DE GESTOS/TRUCOS
   ===========================================================================*/

/* ---------------------------------------------------------------------------
   FUNCIÓN: hand_wave
   DESCRIPCIÓN: Realiza un gesto de saludo ("ola" con una pata)
   PARÁMETRO: i - número de veces que se realiza el gesto
   ---------------------------------------------------------------------------*/
void hand_wave(int i) {
  float x_tmp, y_tmp, z_tmp;
  move_speed = 1;
  
  if (site_now[3][1] == Y_START) {
    body_right(15);
    x_tmp = site_now[2][0];
    y_tmp = site_now[2][1];
    z_tmp = site_now[2][2];
    move_speed = BODY_MOVE_SPEED;
    
    for (int j = 0; j < i; j++) {
      set_site(2, TURN_X1, TURN_Y1, 50);
      wait_all_reach();
      set_site(2, TURN_X0, TURN_Y0, 50);
      wait_all_reach();
    }
    
    set_site(2, x_tmp, y_tmp, z_tmp);
    wait_all_reach();
    move_speed = 1;
    body_left(15);
  }
  else {
    body_left(15);
    x_tmp = site_now[0][0];
    y_tmp = site_now[0][1];
    z_tmp = site_now[0][2];
    move_speed = BODY_MOVE_SPEED;
    
    for (int j = 0; j < i; j++) {
      set_site(0, TURN_X1, TURN_Y1, 50);
      wait_all_reach();
      set_site(0, TURN_X0, TURN_Y0, 50);
      wait_all_reach();
    }
    
    set_site(0, x_tmp, y_tmp, z_tmp);
    wait_all_reach();
    move_speed = 1;
    body_right(15);
  }
}

/* ---------------------------------------------------------------------------
   FUNCIÓN: hand_shake
   DESCRIPCIÓN: Realiza un gesto de apretón de manos (subir y bajar la pata)
   PARÁMETRO: i - número de veces que se realiza el apretón
   ---------------------------------------------------------------------------*/
void hand_shake(int i) {
  float x_tmp, y_tmp, z_tmp;
  move_speed = 1;
  
  if (site_now[3][1] == Y_START) {
    body_right(15);
    x_tmp = site_now[2][0];
    y_tmp = site_now[2][1];
    z_tmp = site_now[2][2];
    move_speed = BODY_MOVE_SPEED;
    
    for (int j = 0; j < i; j++) {
      set_site(2, X_DEFAULT - 30, Y_START + 2 * Y_STEP, 55);
      wait_all_reach();
      set_site(2, X_DEFAULT - 30, Y_START + 2 * Y_STEP, 10);
      wait_all_reach();
    }
    
    set_site(2, x_tmp, y_tmp, z_tmp);
    wait_all_reach();
    move_speed = 1;
    body_left(15);
  }
  else {
    body_left(15);
    x_tmp = site_now[0][0];
    y_tmp = site_now[0][1];
    z_tmp = site_now[0][2];
    move_speed = BODY_MOVE_SPEED;
    
    for (int j = 0; j < i; j++) {
      set_site(0, X_DEFAULT - 30, Y_START + 2 * Y_STEP, 55);
      wait_all_reach();
      set_site(0, X_DEFAULT - 30, Y_START + 2 * Y_STEP, 10);
      wait_all_reach();
    }
    
    set_site(0, x_tmp, y_tmp, z_tmp);
    wait_all_reach();
    move_speed = 1;
    body_right(15);
  }
}

/* ---------------------------------------------------------------------------
   FUNCIÓN: head_up
   DESCRIPCIÓN: Inclina la "cabeza" del robot hacia arriba
   PARÁMETRO: i - cantidad de desplazamiento vertical
   ---------------------------------------------------------------------------*/
void head_up(int i) {
  set_site(0, KEEP, KEEP, site_now[0][2] - i);
  set_site(2, KEEP, KEEP, site_now[2][2] - i);
  set_site(1, KEEP, KEEP, site_now[1][2] + i);
  set_site(3, KEEP, KEEP, site_now[3][2] + i);
  wait_all_reach();
}

/* ---------------------------------------------------------------------------
   FUNCIÓN: head_down
   DESCRIPCIÓN: Inclina la "cabeza" del robot hacia abajo
   PARÁMETRO: i - cantidad de desplazamiento vertical
   ---------------------------------------------------------------------------*/
void head_down(int i) {
  set_site(0, KEEP, KEEP, site_now[0][2] + i);
  set_site(2, KEEP, KEEP, site_now[2][2] + i);
  set_site(1, KEEP, KEEP, site_now[1][2] - i);
  set_site(3, KEEP, KEEP, site_now[3][2] - i);
  wait_all_reach();
}

/* ---------------------------------------------------------------------------
   FUNCIÓN: body_dance
   DESCRIPCIÓN: El robot realiza un movimiento de "baile"
   PARÁMETRO: i - cantidad de repeticiones del movimiento
   ---------------------------------------------------------------------------*/
void body_dance(int i) {
  float body_dance_speed = 2;
  
  sit();
  move_speed = 1;
  
  set_site(0, X_DEFAULT, Y_DEFAULT, KEEP);
  set_site(1, X_DEFAULT, Y_DEFAULT, KEEP);
  set_site(2, X_DEFAULT, Y_DEFAULT, KEEP);
  set_site(3, X_DEFAULT, Y_DEFAULT, KEEP);
  wait_all_reach();
  
  set_site(0, X_DEFAULT, Y_DEFAULT, Z_DEFAULT - 20);
  set_site(1, X_DEFAULT, Y_DEFAULT, Z_DEFAULT - 20);
  set_site(2, X_DEFAULT, Y_DEFAULT, Z_DEFAULT - 20);
  set_site(3, X_DEFAULT, Y_DEFAULT, Z_DEFAULT - 20);
  wait_all_reach();
  
  move_speed = body_dance_speed;
  head_up(30);
  
  for (int j = 0; j < i; j++) {
    if (j > i / 4)
      move_speed = body_dance_speed * 2;
    if (j > i / 2)
      move_speed = body_dance_speed * 3;
    
    set_site(0, KEEP, Y_DEFAULT - 20, KEEP);
    set_site(1, KEEP, Y_DEFAULT + 20, KEEP);
    set_site(2, KEEP, Y_DEFAULT - 20, KEEP);
    set_site(3, KEEP, Y_DEFAULT + 20, KEEP);
    wait_all_reach();
    
    set_site(0, KEEP, Y_DEFAULT + 20, KEEP);
    set_site(1, KEEP, Y_DEFAULT - 20, KEEP);
    set_site(2, KEEP, Y_DEFAULT + 20, KEEP);
    set_site(3, KEEP, Y_DEFAULT - 20, KEEP);
    wait_all_reach();
  }
  
  move_speed = body_dance_speed;
  head_down(30);
}

/* ===========================================================================
   FUNCIONES DE CONTROL DE SERVOS Y CINEMÁTICA
   ===========================================================================*/

/* ---------------------------------------------------------------------------
   FUNCIÓN: servo_service
   DESCRIPCIÓN: Servicio periódico para el control de servos (interrupción 50Hz)
   Mueve gradualmente cada pata desde su posición actual a la esperada
   ---------------------------------------------------------------------------*/
void servo_service(void) {
  static float alpha, beta, gamma;
  
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 3; j++) {
      if (abs(site_now[i][j] - site_expect[i][j]) >= abs(temp_speed[i][j]))
        site_now[i][j] += temp_speed[i][j];
      else
        site_now[i][j] = site_expect[i][j];
    }
    
    cartesian_to_polar(alpha, beta, gamma, site_now[i][0], site_now[i][1], site_now[i][2]);
    polar_to_servo(i, alpha, beta, gamma);
  }
  
  rest_counter++;
}

/* ---------------------------------------------------------------------------
   FUNCIÓN: set_site
   DESCRIPCIÓN: Establece la posición objetivo de una pata
   PARÁMETROS:
     - leg: número de pata (0-3)
     - x, y, z: coordenadas objetivo (usar KEEP para mantener)
   ---------------------------------------------------------------------------*/
void set_site(int leg, float x, float y, float z) {
  float length_x = 0, length_y = 0, length_z = 0;
  
  if (x != KEEP)
    length_x = x - site_now[leg][0];
  if (y != KEEP)
    length_y = y - site_now[leg][1];
  if (z != KEEP)
    length_z = z - site_now[leg][2];
  
  float length = sqrt(pow(length_x, 2) + pow(length_y, 2) + pow(length_z, 2));
  
  temp_speed[leg][0] = length_x / length * move_speed * speed_multiple;
  temp_speed[leg][1] = length_y / length * move_speed * speed_multiple;
  temp_speed[leg][2] = length_z / length * move_speed * speed_multiple;
  
  if (x != KEEP)
    site_expect[leg][0] = x;
  if (y != KEEP)
    site_expect[leg][1] = y;
  if (z != KEEP)
    site_expect[leg][2] = z;
}

/* ---------------------------------------------------------------------------
   FUNCIÓN: wait_reach
   DESCRIPCIÓN: Espera hasta que una pata llegue a su posición objetivo
   PARÁMETRO: leg - número de pata (0-3)
   BLOQUEA hasta completar
   ---------------------------------------------------------------------------*/
void wait_reach(int leg) {
  while (1)
    if (site_now[leg][0] == site_expect[leg][0])
      if (site_now[leg][1] == site_expect[leg][1])
        if (site_now[leg][2] == site_expect[leg][2])
          break;
}

/* ---------------------------------------------------------------------------
   FUNCIÓN: wait_all_reach
   DESCRIPCIÓN: Espera hasta que todas las patas lleguen a sus posiciones
   BLOQUEA hasta completar
   ---------------------------------------------------------------------------*/
void wait_all_reach(void) {
  for (int i = 0; i < 4; i++)
    wait_reach(i);
}

/* ---------------------------------------------------------------------------
   FUNCIÓN: cartesian_to_polar
   DESCRIPCIÓN: Convierte coordenadas cartesianas a ángulos polares
   Modelo matemático de cinemática inversa
   ---------------------------------------------------------------------------*/
void cartesian_to_polar(volatile float &alpha, volatile float &beta, volatile float &gamma, 
                        volatile float x, volatile float y, volatile float z) {
  float v, w;
  w = (x >= 0 ? 1 : -1) * (sqrt(pow(x, 2) + pow(y, 2)));
  v = w - LENGTH_C;
  
  alpha = atan2(z, v) + acos((pow(LENGTH_A, 2) - pow(LENGTH_B, 2) + pow(v, 2) + pow(z, 2)) / 
          (2 * LENGTH_A * sqrt(pow(v, 2) + pow(z, 2))));
  
  beta = acos((pow(LENGTH_A, 2) + pow(LENGTH_B, 2) - pow(v, 2) - pow(z, 2)) / 
         (2 * LENGTH_A * LENGTH_B));
  
  gamma = (w >= 0) ? atan2(y, x) : atan2(-y, -x);
  
  alpha = alpha / PI_CONSTANT * 180;
  beta = beta / PI_CONSTANT * 180;
  gamma = gamma / PI_CONSTANT * 180;
}

/* ---------------------------------------------------------------------------
   FUNCIÓN: polar_to_servo
   DESCRIPCIÓN: Convierte ángulos polares en señales PWM para los servos
   Ajustes específicos según la posición física de cada pata
   ---------------------------------------------------------------------------*/
void polar_to_servo(int leg, float alpha, float beta, float gamma) {
  if (leg == 0) {
    alpha = 90 - alpha;
    beta = beta;
    gamma += 90;
  }
  else if (leg == 1) {
    alpha += 90;
    beta = 180 - beta;
    gamma = 90 - gamma;
  }
  else if (leg == 2) {
    alpha += 90;
    beta = 180 - beta;
    gamma = 90 - gamma;
  }
  else if (leg == 3) {
    alpha = 90 - alpha;
    beta = beta;
    gamma += 90;
  }
  
  servo[leg][0].write(alpha);
  servo[leg][1].write(beta);
  servo[leg][2].write(gamma);
}