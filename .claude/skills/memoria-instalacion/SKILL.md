---
name: memoria-instalacion
description: Usar antes de cambiar memoria.html (la memoria de la instalación solar): una corrección de Daniel, un componente nuevo, un cálculo, la sección de ampliar o el diagrama.
---

# Cambiar la memoria de la instalación

`memoria.html` es el registro de lo que está instalado. Daniel la usa como referencia, así que tiene que decir lo que hay, no lo que se planeó.

## Secciones (en este orden)

1. **Diagrama de la instalación:** SVG dentro del HTML. Panel → cable 2×4 mm² 9 m → regulador HF210 → fusible 10 A → batería; salida de carga del regulador → bornera → dos luces con llave; USB del regulador para celulares.
2. **Montaje del panel:** 50°, 23° al oeste del norte verdadero, soporte de caños huecos reciclados, cómo se midió (con `index.html`).
3. **Componentes:** tabla con modelo, datos y dónde se compró.
4. **Cálculos:** caída de tensión, autonomía, sección y fusible. Fórmulas en la skill `calculos-12v`.
5. **Cómo ampliar paneles y baterías:** máximo 2 paneles iguales en paralelo con el HF210; baterías iguales en paralelo, cableado cruzado, fusible en cada +; un panel por batería y el segundo panel junto con la segunda batería o después; la segunda batería no entra en la caja actual; no mezclar litio con plomo-ácido.
6. **Notas para el mantenimiento.**

## Cuando Daniel corrige algo

1. Cambiá el dato en todos los lugares donde aparece: texto, tabla, diagrama y cálculos. Buscalo con `grep` (por ejemplo `MC4`, `solar`, `antena`, `9 W`), porque suele repetirse.
2. Rehacé los cálculos que dependan del dato (una sección de cable cambia la caída y el fusible; un consumo cambia la autonomía).
3. Actualizá la lista de "La instalación real" en `CLAUDE.md`.
4. Mirá el diagrama renderizado antes de subir: los textos del SVG se superponen con facilidad. Una forma rápida es `python3 -m pip install cairosvg` y convertir el SVG a PNG para verlo.

## Correcciones ya hechas, que no deben volver

- No hay extensión MC4: los cables del panel están soldados.
- El cable es bajo goma 2×4 mm², no cable solar.
- Las dos luces son de 5 W 12 V.
- El soporte es de caños huecos reciclados, no de antena.
- Regulador ↔ batería: 2×2 mm², 30 cm.

## Estilo

Texto corto, frases completas, sin jerga innecesaria. Tablas para datos que se comparan. Fecha del cambio cuando suma (por ejemplo "diciembre de 2026").
