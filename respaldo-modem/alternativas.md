# Respaldo del módem: versiones posibles

Todavía no está decidida la implementación final. La candidata más fuerte es la **versión A (Wemos/ESP)**, con el Wemos D1 Mini Pro como placa por ser la más barata en Montevideo (29/12/2026), que está completa en [index.html](index.html) con su programa [respaldo_modem.ino](respaldo_modem.ino). Acá quedan las otras para comparar.

Precios en pesos uruguayos, tomados de las páginas de las tiendas el 27 y 28 de diciembre de 2026. Confirmar precio y stock antes de comprar.

## Partes comunes a todas

Todas las versiones comparten esto:

- **Alimentación desde la bornera** (salida de carga del regulador), con un **fusible de 2 A**.
- **Dos diodos que suman las dos fuentes** en la entrada del módem, sin relé inversor:
  - fuente del módem → **SB5100** (Schottky, cae unos 0,4 V) → + del módem
  - batería (línea encendida) → **1N5408** (cae unos 0,9 V) → + del módem
  - Con luz alimenta la fuente. Con la batería conectada, alimenta la que tenga más tensión. El 1N5408 además baja la batería de 11–13,8 V a unos 11–13 V para el módem.
- **El cable de la fuente se corta**: la punta con la ficha va al módem y la otra a la entrada del circuito. No hace falta comprar fichas.
- **Todos los − juntos**: − de la bornera, − de la fuente y − del módem.

| Parte común | Dónde | Precio |
|---|---|---|
| Diodo 1N5408 | [Electrónica UY](https://www.electronica.uy/producto/componentes/diodos-y-tiristores/rectificadores/1n5408-dir-rectificador-3a-1000v/) | $ 30 |
| Diodo Schottky SB5100 | [Electrónica UY](https://www.electronica.uy/producto/componentes/diodos-y-tiristores/schottky/sb5100-dis-diodo-schottky-5a-100v-do-201ad/) | $ 50 |
| Pulsador redondo 16 mm (en las versiones con botón) | [Electrónica UY](https://www.electronica.uy/producto/componentes/interruptores-y-reles/interruptores-de-pulsar/pulsador-redondo-momentaneo-off-on-16mm/) | $ 60 |
| Fusible de cuchilla 2 A | casa de repuestos | pocos pesos |

Antes de cualquier versión: confirmar en la etiqueta del módem qué tensión acepta.

---

## A. Wemos D1 Mini Pro que se automantiene (candidata principal)

**Cómo funciona:** apagado no gasta nada. Al pulsar ENCENDER, el Wemos arranca y cierra un relé en paralelo con el botón, que lo mantiene alimentado. Se apaga a las 2 horas, con la batería por debajo de 11,9 V, cuando la luz volvió hace 5 minutos seguidos, o con el botón APAGAR. Si al pulsar ya hay luz, se apaga a los 10 segundos.

- Todo el detalle (esquema, conexiones, lista y programa) está en [index.html](index.html).
- **Costo:** unos $ 1.300.
- **A favor:** consumo cero en espera, tiempos y tensión de corte programables, se puede sumar registro de cortes o aviso.
- **En contra:** hay que programarlo y armar más partes.

---

## B. Temporizador Koson con botón y autorretención (la más barata)

**Cómo funciona:** el botón le da corriente al temporizador. El temporizador, en modo "prende y corta", cierra su contacto apenas recibe alimentación, y ese contacto queda en paralelo con el botón y lo mantiene prendido. Al terminar el tiempo el contacto se abre, el temporizador se queda sin alimentación y se apaga todo, sin gastar nada en espera.

```
BAT+ ── F 2 A ──┬── [ENCENDER] ──┬── SW+
                │                │
                └── [NA Koson] ──┘

SW+ ── + Koson          − Koson ── GND
SW+ ── 1N5408 ──► + módem
Fuente + ── SB5100 ──► + módem
```

| Parte | Dónde | Precio |
|---|---|---|
| Relé temporizado Koson RELE12T, 0,15 s a 1 h | [Distriseg](https://www.distriseg.uy/shop/rele12t-rele-temporizado-12v-0-15-seg-a-1-hora-364) | USD 7,50 |
| Diodos, pulsador y fusible | partes comunes | unos $ 140 |
| **Total** | | **unos $ 450** |

- **A favor:** la más barata, sin programar y sin consumo en espera.
- **En contra:** máximo 1 hora; no corta sola cuando vuelve la luz ni por batería baja; mantené apretado el botón hasta que el relé haga clic.
- **A confirmar:** en la foto, el relé del módulo dice SRD-09VDC; hay que confirmar con la tienda que funcione con 12 V. Distriseg cierra del 1 al 17 de enero.

---

## C. Temporizador YYC-2 con botón

**Cómo funciona:** el YYC-2 queda alimentado de la batería. Al pulsar el botón (entrada de disparo) prende la salida por el tiempo fijado y la apaga. En modo P-4, cada pulsación reinicia la cuenta, así que sirve para estirar el tiempo.

```
BAT+ ── F 2 A ──┬── + YYC-2        − YYC-2 ── GND
                │
                ├── [ENCENDER] ── entrada de disparo del YYC-2
                │
                └── COM relé YYC-2 ── NA ── 1N5408 ──► + módem
Fuente + ── SB5100 ──► + módem
```

| Parte | Dónde | Precio |
|---|---|---|
| Temporizador YYC-2 (modos P-1 a P-4, 10–16 V) | [Electrónica UY](https://www.electronica.uy/producto/robotica/tarjetas-accesorias-de-desarrollo/modulo-temporizador-digital/), sin stock | $ 900 |
| Diodos, pulsador y fusible | partes comunes | unos $ 140 |
| **Total** | | **unos $ 1.050** |

- **A favor:** tiempos de más de 1 hora, sin programar, display para fijar el tiempo.
- **En contra:** queda conectado a la batería y gasta un poco aun sin usarse (el display); no corta solo cuando vuelve la luz ni por batería baja; hoy sin stock.

---

## D. Temporizador YYC-2 automático (espera y después prende)

**Cómo funciona:** un relé de 12 V alimentado por la fuente del módem detecta si hay luz. Cuando se corta, su contacto NC le da alimentación al YYC-2 en modo P-2: espera T1 (por ejemplo 30 min), prende la batería T2 (por ejemplo 2 h) y apaga. Cuando vuelve la luz, el relé abre y el YYC-2 se reinicia. Con luz no consume nada de la batería.

```
Fuente + ── bobina relé 12 V ── GND          (relé = detector de luz)

BAT+ ── F 2 A ── COM relé ── NC ──┬── + YYC-2 y entrada de disparo
                                  │
                                  └── COM relé YYC-2 ── NA ── 1N5408 ──► + módem
Fuente + ── SB5100 ──► + módem
```

| Parte | Dónde | Precio |
|---|---|---|
| Temporizador YYC-2 | [Electrónica UY](https://www.electronica.uy/producto/robotica/tarjetas-accesorias-de-desarrollo/modulo-temporizador-digital/), sin stock | $ 900 |
| Relé 12 V | [Electrónica UY](https://www.electronica.uy/producto/componentes/interruptores-y-reles/reles-mecanicos/relay-1pdt-6a-bobina-12vdc/) o [MicroUniversos](https://www.microuniversos.com/productos/643-rele-songle-10a-12vdc/) | $ 250 / $ 150 |
| Diodos y fusible | partes comunes | unos $ 80 |
| **Total** | | **unos $ 1.150 a $ 1.300** |

- **A favor:** totalmente automática, sin programar, sin consumo en espera.
- **En contra:** si el corte es corto (menos de T1) no prende; no corta por batería baja.

---

## Variante: con convertidor en lugar del diodo de la batería

Si el módem no acepta hasta 13 V, en cualquier versión se puede cambiar el 1N5408 de la batería por un convertidor elevador-reductor (buck-boost) fijado en 12 V, seguido del mismo diodo o directamente al módem a través del contacto.

| Parte | Dónde | Precio |
|---|---|---|
| XL6009 elevador-reductor | [Electrónica UY](https://www.electronica.uy/producto/robotica/modulos-regulador-voltaje/modulo-conversor-dc-dc-1-5a-step-up-down-xl6009/), sin stock | $ 350 |
| Módulo 8 A elevador-reductor | [Electrónica UY](https://www.electronica.uy/producto/robotica/modulos-regulador-voltaje/modulo-dc-dc-8a-up-down-ajustable/) | $ 1.400 |

Va después del contacto que prende la batería, para que no gaste mientras está apagado.

---

## Comparación rápida

| Versión | Costo | Cómo prende | Cómo apaga | Consumo en espera |
|---|---|---|---|---|
| A. Wemos | $ 1.300 | botón | tiempo, batería baja, luz 5 min, botón | cero |
| B. Koson | $ 450 | botón | tiempo (hasta 1 h) | cero |
| C. YYC-2 botón | $ 1.050 | botón | tiempo | un poco (display) |
| D. YYC-2 automática | $ 1.150–1.300 | solo, tras T1 de corte | tiempo T2, o vuelve la luz | cero con luz |

Ninguna versión fue armada ni probada todavía.
