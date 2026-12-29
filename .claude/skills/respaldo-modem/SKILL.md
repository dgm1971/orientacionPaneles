---
name: respaldo-modem
description: Usar antes de tocar algo del respaldo del módem (respaldo-modem/): el programa del Wemos, el esquema, la lista de componentes, el corte por baja tensión o las versiones alternativas, o para agregar una versión nueva (por ejemplo para ESP32).
---

# Respaldo del módem

**Objetivo de Daniel:** en un corte de luz, el módem de fibra no pasa a la batería solo. Daniel pulsa un botón, queda un tiempo alimentado desde la batería y se apaga solo. Apagado no debe gastar nada.

**Estado (29/12/2026):** la candidata más fuerte de Daniel es la versión con placa ESP, y pidió la placa más barata en Montevideo, cualquiera: quedó el Wemos D1 Mini Pro ($ 330 en MicroUniversos; la ESP32 más barata era la C3 SuperMini de Electrónica UY, $ 400). Los pasos para programarlo y la alimentación están en la sección "Programa" de la página. Nada está armado ni probado, el programa no está compilado y no se sabe qué tensión acepta su módem.

## Versión con Wemos D1 Mini Pro (ESP8266), la desarrollada

- **Automantenimiento:** ENCENDER (pulsador NA) alimenta el circuito; el Wemos arranca y pone D1 en HIGH; Q1 (BC337, 1 kΩ en la base) cierra el relé K1 (Songle 12 V), cuyo contacto está en paralelo con el botón. Para apagar, el programa pone D1 en LOW y todo queda sin alimentación.
- **Alimentación del Wemos:** 7805 con 100 µF a la entrada y a la salida, al pin 5V.
- **Diodo de rueda libre** 1N5408 en la bobina del relé.
- **Suma de fuentes en el módem:** batería → 1N5408 → +módem; fuente → SB5100 → +módem. Todos los − juntos.
- **Detección de luz:** Q2 BC337, base desde la fuente con 10 kΩ y 10 kΩ de base a GND, colector a D5 con `INPUT_PULLUP`. **LOW = hay luz.** Se hizo así para no meter tensión en un pin del Wemos cuando está apagado (un divisor directo lo alimentaba por el pin).
- **Tensión de batería:** A0 con 1,2 MΩ externos más el divisor de 220k/100k de la placa: `V_ESCALA = 15.2`. Calibrar con tester: `CALIBRACION = V_tester / V_mostrada`.
- **APAGAR:** pulsador de D6 a GND.
- **Caja:** va dentro de la caja de la batería (25×20×12 cm). El gabinete de 83×58×33 mm no entra con pulsadores de 16 mm (miden 25 mm de alto).

## El programa (`respaldo_modem.ino`)

Constantes que Daniel puede querer cambiar:

| Constante | Valor | Qué hace |
|---|---|---|
| `TIEMPO_MIN` | 120 | minutos encendido |
| `V_CORTE` | 11.9 | apaga si la batería queda debajo… |
| `SEG_CONFIRMA_BAT` | 30 | …durante estos segundos seguidos |
| `SEG_CONFIRMA_RED` | 300 | apaga si la luz volvió 5 minutos seguidos (pedido de Daniel) |
| `SEG_LUZ_AL_PRENDER` | 10 | si al pulsar ya hay luz, apaga a los 10 s |

El WiFi va apagado (no hace falta y gasta). Escribe el estado por serie cada 2 s.

**Para compilar (no hecho todavía):**

```sh
arduino-cli core update-index --additional-urls https://arduino.esp8266.com/stable/package_esp8266com_index.json
arduino-cli core install esp8266:esp8266 --additional-urls https://arduino.esp8266.com/stable/package_esp8266com_index.json
arduino-cli compile --fqbn esp8266:esp8266:d1_mini_pro respaldo-modem
```

Si lo compilás, decilo en el commit y en la página; si no, no digas que compila.

## Si Daniel pide una versión para ESP32

El programa actual **no sirve tal cual** en un ESP32: usa nombres de pin `D1`, `D5`, `D6` del Wemos y el A0 con el divisor de esa placa. Una versión ESP32 necesita:

- Archivo propio (por ejemplo `respaldo-modem/esp32/respaldo_modem_esp32.ino`) y su sección en la página o en `alternativas.md`; no pisar la del Wemos.
- Pines GPIO numerados, evitando los de arranque (0, 2, 12, 15) y los solo de entrada (34–39) para el relé.
- ADC1 (por ejemplo GPIO34) con divisor externo propio: el ESP32 no tiene el divisor del Wemos y su entrada aguanta unos 3,3 V. Recalcular la escala.
- Confirmar con Daniel qué placa compró o piensa comprar antes de fijar pines.

## Corte por baja tensión (para luces y cargador)

TL431 + IRFP9140 (MOSFET P) del lado positivo, entre la salida de carga del regulador y la bornera. Divisor 3×10k + preset multivuelta 20k arriba, 10k abajo, 10 µF en REF; histéresis 500k (2×1M en paralelo) de drenador a REF; 100k de drenador a GND; puerta con 10k a + y 1k al cátodo del TL431. Corta a 11,7 V, reconecta a unos 12,6 V, consume unos 1,2 mA. Calibración: V_REF = 2,495 · Vbat / 11,7.

## Agregar o cambiar una versión

1. Las versiones que no son la principal van en `alternativas.md`, con el mismo formato: cómo funciona, esquema en texto, tabla de partes con tienda y precio, a favor, en contra, a confirmar.
2. Actualizá la tabla de comparación al final.
3. Si cambia la versión principal, cambiá `index.html` de la carpeta y el README.
4. Partes comunes (diodos, fusible de 2 A, pulsador) no se repiten en cada versión.
