# Instalación solar de 12 V de Daniel

Repo de un sistema solar chico de 12 V en una casa de Montevideo (luces y carga de celulares), instalado en diciembre de 2026, y de los proyectos que cuelgan de él. Todo en español rioplatense.

## Archivos

| Archivo | Qué es |
|---|---|
| `index.html` | Página para orientar el panel con el celular (GPS, brújula con declinación WMM 2025, inclinación, energía por mes, sombras). |
| `memoria.html` | Memoria de la instalación: diagrama, montaje, componentes, cálculos, cómo ampliar, mantenimiento. |
| `respaldo-modem/index.html` | Respaldo del módem de fibra desde la batería (versión con Wemos) y corte casero por baja tensión. |
| `respaldo-modem/respaldo_modem.ino` | Programa de la versión con Wemos D1 Mini Pro (ESP8266). |
| `respaldo-modem/alternativas.md` | Otras versiones del respaldo para comparar (Koson, YYC-2 con botón, YYC-2 automática, convertidor). |
| `README.md` | Índice para quien entra al repo. |

Las páginas son HTML de un solo archivo: estilos y scripts adentro, sin librerías ni pasos de compilación. Lo único externo son las fuentes de Google (si no cargan, la página sigue andando) y los links a tiendas.

## La instalación real (no cambiar sin que Daniel lo diga)

Estos datos los midió o corrigió Daniel. Lo que él dice manda sobre cualquier dato de fábrica o suposición:

- **Panel:** Trisol 60 W (Vmp 18,24 V, Imp 3,29 A, Voc 21,8 V), a **50°** de inclinación y **23° al oeste del norte verdadero** (azimut 337°). Declinación magnética en su casa: unos −14,5°.
- **Soporte:** armado con caños huecos reciclados. No es un soporte de antena.
- **Cable del panel:** los cables del panel están **soldados** (no hay extensión MC4) a **9 m de cable bajo goma 2×4 mm²** (no es cable solar).
- **Regulador:** HF210 PWM 10 A, corte de carga a 10,8 V.
- **Batería:** Kaise 13 Ah EV (plomo-ácido), **fusible de cuchilla 10 A** aéreo en el +.
- **Regulador ↔ batería:** 30 cm de cable bajo goma 2×2 mm².
- **Bornera:** Steck 5+5, dos lugares usados.
- **Consumos:** dos luces LED de **5 W, 12 V** (comedor y baño), cada una con su llave, y carga de celulares por USB.

Si un cambio en el código o en una página contradice esta lista, la lista gana. Si Daniel corrige algo, actualizá la lista **y** `memoria.html` en el mismo cambio.

## Reglas de trabajo

- **Antes de tocar nada:** `git pull --ff-only`. Daniel también sube desde su PC y desde el celular.
- **Subir a `main` solo cuando Daniel lo pide.** Commits chicos con mensaje en español que diga qué cambió para él. Si el commit lo hace Claude, cerrarlo con la línea `Co-Authored-By` que indique la sesión.
- **Nada está probado salvo lo que Daniel probó.** El programa del Wemos no está compilado; el respaldo y el corte por baja tensión no están armados; no sabemos qué tensión acepta su módem ni si hay internet en un corte. No escribas "funciona" ni "probado" sin que él lo haya dicho.
- **Precios con fecha y tienda.** Cambian seguido: cada precio va con la tienda y el día en que se vio, y la nota de confirmar antes de comprar.
- **No inventar datos de fábrica.** No se encontró la hoja de datos de la batería Kaise 13 Ah EV; lo que se dice de su corriente de carga es criterio general de plomo-ácido y se aclara así.
- **Unidades y formato:** coma decimal en el texto para Daniel (12,6 V), punto en el código. Pesos uruguayos como `$ 1.300`, dólares como `USD 115`.
- **Al cambiar una página,** revisá que el README siga describiéndola bien.
- **Respaldo del módem:** Daniel dijo (29/12/2026) que su candidata más fuerte es la placa ESP, y que la placa sea la más barata en Montevideo, cualquiera. Quedó el **Wemos D1 Mini Pro (ESP8266)**, $ 330 en MicroUniversos. Mantené las otras versiones en `alternativas.md` por si cambia de idea.

## Skills

En `.claude/skills/`:

- `memoria-instalacion`: cómo cambiar `memoria.html` (secciones, diagrama SVG, qué recalcular).
- `calculos-12v`: fórmulas y valores de referencia (caída de tensión, autonomía, fusibles, ampliación).
- `respaldo-modem`: el diseño con Wemos, el programa, las versiones y cómo agregar una.
- `orientacion-panel`: cómo está hecha `index.html` y cómo probarla.
- `compras-montevideo`: dónde se compró y se cotizó cada cosa, y cómo actualizar precios.
