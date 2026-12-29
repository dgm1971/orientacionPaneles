---
name: orientacion-panel
description: Usar antes de cambiar index.html, la página que orienta el panel con el celular (GPS, brújula, inclinación, energía por mes, sombras).
---

# Página para orientar el panel

## Qué hace

1. **Dónde va el panel:** toma la ubicación por GPS o a mano; calcula el mediodía solar, la altura del sol el 21 de junio y hacia dónde cae la sombra de un palo al mediodía.
2. **Sensores del celular:** pide permiso a la orientación del dispositivo (en iPhone hace falta tocar un botón).
3. **Dirección:** con el celular apoyado en el panel, el frente tiene que mirar al norte verdadero. Corrige la brújula con la declinación del modelo WMM 2025 (coeficientes dentro del archivo, `function declination`).
4. **Inclinación:** objetivos de 55°, 45° y 30°, con pitido y vibración al llegar.
5. **Energía de cada mes:** Ah por día según la corriente del panel, el ángulo y el consumo (`function tiltedDaily`, `function energy`).
6. **¿Algo tapa el sol?:** apuntando con el celular marca obstáculos y los compara con el recorrido del sol del 21 de junio (`function drawPath`).

## Reglas

- Un solo archivo, sin librerías. Funciones clave: `sun`, `noonOf`, `declination`, `magHeadingTop`, `onOri`, `aim`.
- El GPS y los sensores solo andan por **https** (GitHub Pages o Cloudflare Pages) o en `localhost`. GitHub Pages no está activado en este repo: activarlo lo decide Daniel.
- El modelo WMM 2025 vale hasta 2030. Si se cambia, actualizá los coeficientes completos y el año base, no solo un valor.
- Daniel terminó usando 50° y 23° al oeste del norte (por el lugar disponible). La página no tiene que "corregirlo": sus objetivos son sugerencias.

## Cómo probar

- Cálculos solares: comparalos con una fuente conocida (por ejemplo NOAA Solar Calculator) para Montevideo (−34,9; −56,2) el 21 de junio y el 21 de diciembre.
- Declinación: compará con la calculadora de NOAA para WMM en la misma ubicación (unos −14,5° en Montevideo, fines de 2026).
- Sensores: en un celular real por https; en la PC solo se puede probar la parte de cálculo.
