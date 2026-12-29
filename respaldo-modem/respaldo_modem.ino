/*
  Respaldo del módem con la batería solar
  Placa: Wemos D1 Mini Pro (ESP8266). Arduino IDE con el paquete esp8266,
  placa "LOLIN(WEMOS) D1 mini Pro".

  Cómo funciona
  - Apagado no gasta nada: el Wemos queda sin alimentación.
  - Al mantener apretado ENCENDER 1 segundo, la batería alimenta el Wemos
    y el módem. Lo primero que hace el programa es cerrar el relé K1,
    que queda en paralelo con el botón: así se automantiene.
  - Abre el relé (y se apaga todo, el Wemos incluido) cuando:
      * pasaron TIEMPO_MIN minutos,
      * la batería está por debajo de V_CORTE durante SEG_CONFIRMA_BAT segundos,
      * volvió la luz (la fuente del módem prende Q2) durante SEG_CONFIRMA_RED segundos,
      * se mantiene apretado APAGAR 1 segundo.
  - Si se pulsa ENCENDER con luz, se apaga solo a los SEG_LUZ_AL_PRENDER segundos.
  - Si la luz vuelve y se vuelve a cortar antes de los 5 minutos, la cuenta empieza de nuevo.

  Conexiones
  - D1 (GPIO5): base de Q1 (BC337) por 1 kΩ. El colector va a la bobina de K1.
  - A0: SW+ por 1,2 MΩ (1 MΩ + 100 kΩ + 100 kΩ). La placa ya trae 220 kΩ + 100 kΩ.
  - D5 (GPIO14): colector de Q2 (BC337). La base de Q2 va a la fuente del módem por 10 kΩ,
    con 10 kΩ de base a GND. Con luz Q2 conduce y D5 lee LOW. Sin luz, la resistencia
    interna lleva D5 a HIGH. Así la fuente nunca inyecta corriente en el Wemos apagado.
  - D6 (GPIO12): pulsador APAGAR a GND.
  - 5V: salida del 7805.
*/

#include <ESP8266WiFi.h>

// ---------- Pines ----------
const uint8_t PIN_RELE   = D1;           // GPIO5
const uint8_t PIN_RED    = D5;           // GPIO14, colector de Q2
const uint8_t PIN_APAGAR = D6;           // GPIO12
const uint8_t PIN_LED    = LED_BUILTIN;  // D4, se prende con LOW

// ---------- Ajustes ----------
const uint32_t TIEMPO_MIN       = 120;   // minutos encendido
const float    V_CORTE          = 11.9;  // tensión de batería con el módem andando (V)
const uint32_t SEG_CONFIRMA_BAT = 30;    // la batería tiene que estar baja este tiempo seguido
const uint32_t SEG_CONFIRMA_RED = 300;   // la luz tiene que volver 5 minutos seguidos para apagar
const uint32_t SEG_LUZ_AL_PRENDER = 10;  // si al pulsar ENCENDER ya hay luz, apaga a los 10 s

// A0 lee 1023 con 1,0 V en el chip. Con 1,2 MΩ externos más 220 kΩ + 100 kΩ de la placa:
// (1200 + 320) / 100 = 15,2 V de batería dan 1023.
const float V_ESCALA    = 15.2;
const float CALIBRACION = 1.000;         // ajustar comparando con el tester (ver abajo)

// ---------- Estado ----------
uint32_t tInicio = 0;
uint32_t tBajo = 0, tRed = 0, tBoton = 0;
bool bajo = false, red = false, boton = false, redInicio = false;
uint32_t tRedInicio = 0;

float leerBateria() {
  uint32_t suma = 0;
  for (int i = 0; i < 16; i++) {
    suma += analogRead(A0);
    delay(2);
  }
  return (suma / 16.0f) * V_ESCALA / 1023.0f * CALIBRACION;
}

void apagar(const char *motivo) {
  Serial.print("Apago: ");
  Serial.println(motivo);
  Serial.flush();
  digitalWrite(PIN_LED, HIGH);
  digitalWrite(PIN_RELE, LOW);   // se abre K1 y se corta la alimentación
  while (true) {                 // si ENCENDER sigue apretado, espera acá hasta que lo sueltes
    delay(100);
  }
}

// true si la condición se mantiene "segundos" seguidos
bool confirmado(bool condicion, bool &activo, uint32_t &desde, uint32_t segundos) {
  uint32_t ahora = millis();
  if (!condicion) {
    activo = false;
    return false;
  }
  if (!activo) {
    activo = true;
    desde = ahora;
  }
  return ahora - desde >= segundos * 1000UL;
}

void setup() {
  pinMode(PIN_RELE, OUTPUT);
  digitalWrite(PIN_RELE, HIGH);  // primero que nada: automantenerse
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, HIGH);
  pinMode(PIN_RED, INPUT_PULLUP); // Q2 lo lleva a LOW cuando hay luz
  pinMode(PIN_APAGAR, INPUT_PULLUP);

  WiFi.mode(WIFI_OFF);           // no se usa WiFi: gasta menos
  WiFi.forceSleepBegin();

  Serial.begin(115200);
  tInicio = millis();
}

void loop() {
  uint32_t ahora = millis();
  float v = leerBateria();
  bool hayLuz = digitalRead(PIN_RED) == LOW;   // lógica invertida por Q2

  if (ahora - tInicio >= TIEMPO_MIN * 60000UL) apagar("tiempo cumplido");
  if (confirmado(v < V_CORTE, bajo, tBajo, SEG_CONFIRMA_BAT)) apagar("batería baja");
  if (confirmado(hayLuz, red, tRed, SEG_CONFIRMA_RED)) apagar("volvió la luz hace 5 minutos");
  if (ahora - tInicio < 60000UL && confirmado(hayLuz, redInicio, tRedInicio, SEG_LUZ_AL_PRENDER))
    apagar("ya había luz al prender");
  if (confirmado(digitalRead(PIN_APAGAR) == LOW, boton, tBoton, 1)) apagar("botón APAGAR");

  // Para calibrar: con el circuito encendido, conectá el USB y abrí el monitor serie.
  static uint32_t tLog = 0;
  if (ahora - tLog >= 2000) {
    tLog = ahora;
    Serial.printf("Batería %.2f V | luz %s | quedan %lu min\n", v, hayLuz ? "sí" : "no",
                  (unsigned long)(TIEMPO_MIN - (ahora - tInicio) / 60000UL));
  }

  // LED: un destello corto cada 2 s mientras está encendido
  digitalWrite(PIN_LED, (ahora % 2000) < 80 ? LOW : HIGH);
  delay(50);
}
