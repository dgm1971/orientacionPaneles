---
name: calculos-12v
description: Usar para calcular o revisar números del sistema de 12 V (caída de tensión, cuánto dura la batería, fusibles, cuánto genera el panel, si se puede ampliar), en la memoria, en el respaldo del módem o al responder una pregunta.
---

# Cálculos del sistema de 12 V

Mostrá siempre la fórmula y los valores usados, y redondeá al final. Si un dato es supuesto, decilo.

## Caída de tensión en un cable

ΔV = 2 · ρ · L · I / A, con ρ del cobre = 0,0175 Ω·mm²/m.

- **Panel, 2×4 mm², 9 m, 3,29 A:** 2 · 0,0175 · 9 · 3,29 / 4 ≈ 0,26 V (1,4 % de 18,24 V). Bien.
- **Regulador ↔ batería, 2×2 mm², 0,3 m:** a 10 A da unos 0,05 V; con la corriente real (menos de 4 A) unos 0,02 V.

Criterio: menos de 3 % en el panel; lo más bajo posible entre regulador y batería, porque el regulador mide ahí.

## Fusibles y secciones

- El fusible protege el cable: su corriente no puede superar la que aguanta el cable.
- 2×2 mm² con fusible de 10 A: correcto.
- El fusible va lo más cerca posible del + de la batería.

## Cuánto dura la batería

Se usa **la mitad** de la capacidad (6,5 Ah de 13 Ah), para no castigar una batería de plomo-ácido.

Horas ≈ 6,5 Ah / corriente total en A. Consumos de referencia:

| Consumo | Corriente aproximada |
|---|---|
| Una luz de 5 W | 0,42 A |
| Módem de fibra (12 V, unos 10 W, supuesto) | 0,8–0,9 A |
| Una carga de celular | unos 2 Ah por carga |

Resultados que ya se le pasaron a Daniel: una luz y el módem ≈ 5 h (≈ 7 h si el módem es de 6 W); las dos luces y el módem ≈ 4 h; cada carga de celular resta unos 2 Ah (una luz y el módem bajan a unas 3,5 h).

Aclarar siempre que las luces y el cargador solo se cortan a los 10,8 V del regulador, que es una descarga más profunda que la mitad. El corte casero por baja tensión (página del respaldo) corta a 11,7 V.

## Cuánto genera el panel

Ah por día ≈ Imp · horas de sol pico en el plano del panel. `index.html` lo calcula por mes con la inclinación elegida. En invierno nublado en Montevideo puede bajar mucho: no prometer números de días despejados.

## Ampliar

- **Paneles:** iguales y en paralelo. Con el HF210 (10 A), hasta 2 paneles (unos 7 A). Más que eso pide un regulador de 20 o 30 A.
- **Baterías:** iguales (mismo modelo y edad), en paralelo con cableado cruzado (el + de una punta y el − de la otra) y fusible de 10 A en cada +.
- **Corriente de carga:** con 2 paneles sobre una sola batería de 13 Ah serían unos 0,5 C, contra el 0,25–0,3 C habitual en plomo-ácido. Por eso un panel por batería. No hay hoja de datos de la Kaise: decirlo.
- No mezclar litio con plomo-ácido.

## Lámparas de 220 V conectadas a 12 V por error

LED de 220 V: no prende, no se rompe. Incandescente de 220 V: un brillo naranja tenue (60 W toma unos 0,17 A; 100 W unos 0,3 A). El peligro real es al revés: una lámpara de 12 V en un enchufe de 220 V.
