# Orientación de paneles

Para trabajar con Claude Code en este repo: [CLAUDE.md](CLAUDE.md) y las skills de [.claude/skills/](.claude/skills/).

Página para orientar un panel solar con el celular:

- toma la ubicación por GPS (o a mano);
- calcula el mediodía solar, la altura del sol el 21 de junio y hacia dónde va la sombra de un palo;
- corrige sola la desviación de la brújula con el modelo magnético WMM 2025;
- con el celular apoyado sobre el panel mide la inclinación y hacia dónde mira, o con el celular horizontal marca el norte verdadero;
- pitido y vibración al llegar al ángulo elegido (55°, 45° o 30°) y al norte;
- estima los Ah por día de cada mes según la corriente del panel, el ángulo y el consumo;
- marca árboles o muros apuntando con el celular y dice si tapan el sol del 21 de junio.

Abrila en Chrome o Safari por https (GitHub Pages, Cloudflare Pages). El GPS y los sensores piden permiso la primera vez.

## Memoria de la instalación

[memoria.html](memoria.html): diagrama de la instalación de 12 V (panel Trisol 60 W, regulador HF210, batería Kaise 13 Ah, fusible, bornera y dos luces de 5 W), ángulos de montaje del panel (50° y 23° al oeste del norte verdadero), componentes, cálculos y notas de mantenimiento. Diciembre de 2026.

## Respaldo del módem

[respaldo-modem/index.html](respaldo-modem/index.html): circuito para alimentar el módem de fibra desde la batería en un corte de luz (se prende con un botón, se automantiene con un Wemos D1 Mini Pro y se apaga por tiempo, batería baja, cuando la luz volvió hace 5 minutos o con un botón), con esquema, conexiones, componentes, prueba en un corte y un corte casero por baja tensión (TL431 + MOSFET) para luces y cargador. Programa: [respaldo-modem/respaldo_modem.ino](respaldo-modem/respaldo_modem.ino), sin compilar ni probar todavía.

Otras versiones posibles (temporizador Koson con botón, YYC-2 con botón, YYC-2 automática y variante con convertidor), con conexiones, precios y comparación: [respaldo-modem/alternativas.md](respaldo-modem/alternativas.md). La del Wemos es la candidata principal.
