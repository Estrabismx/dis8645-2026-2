# test-08

Versión completa del dispositivo para **Daisy Pod Rev 5**: grabar, editar con 8 efectos, guardar en la mezcla de 60 s y reproducirla. La mezcla queda en la tarjeta SD, así se conserva al apagar.

Parte de `test-07` y revisa el funcionamiento de la pantalla TFT 2,4" (ILI9341) (ver *Cambios respecto a test-07*). Se compara con `test-06`, la versión de referencia. Las vistas son las mismas de `test-07`. Toma como base el `Modo Editar` de `test-05`, las correcciones de la revisión v04 y lo que el README describe en *Coreografía*, *Audio* y *Luces*. La pantalla sigue [`funcionamiento_pantalla_sampler.json`](./funcionamiento_pantalla_sampler.json) y, para medidas y colores, [`pdfs/visuales.pdf`](../../pdfs/visuales.pdf).

Compila sin errores ni advertencias. **Todavía no se ha probado en el Pod.**

## Controles

| Control | Neutro | Grabando | Editando |
|---|---|---|---|
| SW1 (`botonGrabar`) | Empieza a grabar | Corta la grabación (mínimo 0,5 s) | Guarda el audio en la mezcla |
| SW2 (`botonReproducir`) | Reproduce o detiene la mezcla | — | — |
| Giro del encoder | — | — | Elige el efecto (9 posiciones) |
| Botón del encoder (`guardarEdicion`) | — | — | Aplica el efecto al audio |
| Perillas 1 y 2 | — | — | Los 2 parámetros del efecto |
| Potenciómetro en D22 (`volumenGeneral`) | Volumen | Volumen | Volumen |

- La grabación dura como máximo 6 s y entra por el jack de audio del Pod.
- Al editar, un audio puede crecer hasta 24 s (por ejemplo con Velocidad a 0,25x). Si se corta, la pantalla muestra **guardado 24s**.
- Al terminar de grabar se pasa directo a editar.
- Si se cambia de efecto sin presionar `guardarEdicion`, los cambios se pierden.
- Grabar mientras suena la mezcla la detiene. Después de guardar, la mezcla queda detenida.
- Con 60 audios (60/60) ya no se puede grabar.

## Efectos

| # | Nombre | Color | Perilla 1 | Perilla 2 |
|---|---|---|---|---|
| 1 | Neutro | `#FF1432` | — | — |
| 2 | Ascenso-caída | `#46EB14` | Attack 0,005–3 s | Release 0,005–3 s |
| 3 | Rebote | `#9614F0` | Tamaño (feedback 0,30–0,97) | Mezcla seco/mojado |
| 4 | Tono | `#1432FF` | −12 a +12 semitonos | Mezcla seco/mojado |
| 5 | Pulsación | `#FFDC00` | Rapidez 0,5–15 Hz | Profundidad |
| 6 | Triturador | `#00D7FF` | Bits | Muestras por segundo |
| 7 | Roboto | `#FF8200` | Frecuencia 20–2000 Hz | Mezcla seco/mojado |
| 8 | Velocidad | `#FFFFFF` | 0,25x a 2x (de 0,45 a 0,55 = 1x) | Inercia |
| 9 | Filtro | `#FF32AA` (no está en el JSON) | Pasa altos 20–5000 Hz | Pasa bajos 200–14000 Hz |

Los colores son los del JSON, más saturados para que se vean fuertes. Los usan la pantalla y los LEDs. La fuente de la pantalla no trae tildes: las vocales con tilde (á é í ó ú) se dibujan como la vocal con una rayita encima.

- **Ascenso-caída**: el audio aparece desde el silencio al inicio de cada vuelta (attack) y se apaga antes de terminar (release).
- **Tono**: usa el cambio de tono propio de `test-04`, porque el `PitchShifter` de DaisySP baja mal el tono (revisión v04).
- **Velocidad**: funciona como una cinta: más rápido también suena más agudo.

## Cambios respecto a test-07

Solo cambia la pantalla. Las vistas, el audio, los controles y la SD son los de `test-07`.

- **Velocidad del SPI corregida.** `test-06` y `test-07` decían ir a la velocidad de `test-04` (12,5 MHz, unos 8 a 10 cuadros por segundo), pero el código tenía `PS_8` (6,25 MHz, unos 5 cuadros por segundo). Ahora usa `PS_4`, como `test-04`. Si la imagen sale con errores se vuelve a `PS_8` en `PANTALLA_VELOCIDAD_SPI`.
- **Pines en un solo lugar.** Los pines y la velocidad de la pantalla son constantes en `PantallaILI9341.h` (`PANTALLA_PIN_CS`, `PANTALLA_PIN_SCK`, `PANTALLA_PIN_MOSI`, `PANTALLA_PIN_DC`, `PANTALLA_PIN_RESET`, `PANTALLA_VELOCIDAD_SPI`), y coinciden con la tabla de *Conexiones*.
- **Dibujo más rápido.** Los círculos y rectángulos se pintan por filas y no píxel por píxel. La imagen es la misma, pero cada cuadro se arma en menos tiempo (la esfera de grabación tiene 240 círculos).
- **Táctil**: sigue sin usarse. Sus pines (T_CLK, T_CS, T_DIN, T_DO, T_IRQ) quedan sin conectar.
- Tabla de conexiones completa, con el pin físico del Seed y el resumen de todos los pines usados.

## Cambios de test-07 respecto a test-06

- Colores de los efectos y de la esfera más fuertes (más saturados).
- **Neutro reproduciendo**: sin los puntos de las 3 líneas, círculos más grandes (1,6x), 4 veces más rápidos y pulsando (brillo y tamaño, 2 veces por segundo). No se muestra "neutro".
- **Grabando**: la esfera ya no tiene anillos: los círculos están repartidos al azar y alternan los 5 colores.
- **Editando**: en vez de las líneas se ve la esfera de círculos, del color del efecto, creciendo y achicándose.
- Textos: "Pulsación" (con tilde) y "Ascenso-caída".

## Conexiones

### Pantalla TFT 2,4" (ILI9341, 240 × 320, se usa acostada)

Módulo TFT Touch 2,4" SPI de 240 × 320 con controlador ILI9341. Usa los mismos pines de `test-06`/`test-07` (y de la ST7789 de `test-04`). El táctil no se usa y sus pines quedan sin conectar.

| Pin del módulo | Para qué sirve | Daisy Seed | Pin físico del Seed | En el código |
|---|---|---|---|---|
| VCC | Alimentación | 3V3 digital | 38 | — |
| GND | Tierra | DGND | 40 | — |
| CS | Elige la pantalla en el SPI | D7 | 8 | `PANTALLA_PIN_CS` |
| RESET | Reinicio | D12 | 13 | `PANTALLA_PIN_RESET` |
| DC | Comando (bajo) o dato (alto) | D11 | 12 | `PANTALLA_PIN_DC` |
| SDI (MOSI) | Datos hacia la pantalla (SPI1) | D10 | 11 | `PANTALLA_PIN_MOSI` |
| SCK | Reloj del SPI1 | D8 | 9 | `PANTALLA_PIN_SCK` |
| LED | Luz de fondo (siempre encendida) | 3V3 digital | 38 | — |
| SDO (MISO) | Datos desde la pantalla | sin conectar | — | — |
| T_CLK | Táctil | sin conectar | — | — |
| T_CS | Táctil | sin conectar | — | — |
| T_DIN | Táctil | sin conectar | — | — |
| T_DO | Táctil | sin conectar | — | — |
| T_IRQ | Táctil | sin conectar | — | — |

Los pines están definidos en `PantallaILI9341.h`. Si se cambia uno, hay que cambiarlo ahí y en esta tabla.

Si la imagen sale de cabeza o con el rojo y el azul cambiados, ver `PANTALLA_ORIENTACION` en `PantallaILI9341.h`. Si sale con rayas o colores al azar, bajar la velocidad del SPI con `PANTALLA_VELOCIDAD_SPI` (de `PS_4` a `PS_8`).

### Potenciómetro de volumen general

| Potenciómetro | Daisy Seed |
|---|---|
| Extremo 1 | 3V3 analógico |
| Centro | D22 (ADC7) |
| Extremo 2 | AGND |

### Resumen de pines del Daisy Seed

Pines que usa el programa. Los del Pod ya vienen conectados en la placa; los otros hay que cablearlos.

| Daisy Seed | Pin físico | Qué conecta | Dónde |
|---|---|---|---|
| D7 | 8 | Pantalla CS | Agregado |
| D8 | 9 | Pantalla SCK (SPI1) | Agregado |
| D10 | 11 | Pantalla SDI / MOSI (SPI1) | Agregado |
| D11 | 12 | Pantalla DC | Agregado |
| D12 | 13 | Pantalla RESET | Agregado |
| D13 | 14 | Botón del encoder (`guardarEdicion`) | Pod |
| D15 | 22 | Perilla 2 | Pod |
| D17, D24, D23 | 24, 31, 30 | LED 2 (rojo, verde, azul) | Pod |
| D18, D19, D20 | 25, 26, 27 | LED 1 (azul, verde, rojo) | Pod |
| D21 | 28 | Perilla 1 | Pod |
| D22 | 29 | Potenciómetro `volumenGeneral` (ADC7) | Agregado |
| D25, D26 | 32, 33 | Giro del encoder | Pod |
| D27 | 34 | SW1 (`botonGrabar`) | Pod |
| D28 | 35 | SW2 (`botonReproducir`) | Pod |
| D1 a D6 | 2 a 7 | Tarjeta SD (SDMMC) | Pod |
| 3V3 analógico / AGND | 21 / 20 | Potenciómetro de volumen | Agregado |
| 3V3 digital / DGND | 38 / 40 | Pantalla VCC, LED y GND | Agregado |

D9 (pin 10) es el MISO del SPI1 y queda libre: la pantalla no necesita responder.

## Tarjeta SD

Formateada en FAT32. Al encender se carga la mezcla mientras se ve la presentación. Si la tarjeta está vacía se crea `mezcla.wav` con 60 s de silencio, lo que demora unos segundos la primera vez.

| Archivo | Qué es |
|---|---|
| `mezcla.wav` | Los 60 s de la mezcla (32 kHz, mono, 16 bits, 3,8 MB). Se puede escuchar en el computador. |
| `audios.txt` | Una línea por audio: `segmento largo linea efectosUsados ultimoEfecto`. Solo sirve para dibujar los círculos. |

Sin tarjeta el dispositivo funciona igual, pero la mezcla se pierde al apagar y la pantalla muestra **sin sd**.

Una `mezcla.wav` de la versión anterior (48 kHz) no calza en tamaño y se reemplaza por una vacía.

## Memoria

| Qué | Formato | Tamaño |
|---|---|---|
| Mezcla (60 s) | `int16_t`, 32 kHz | 3,8 MB en SDRAM |
| 2 buffers de edición (24 s cada uno) | `int16_t`, 32 kHz | 1,5 MB cada uno en SDRAM |
| Grabación | Directo en el buffer de edición | 0 |
| Imagen de la pantalla | 1 byte por píxel (paleta de 256 colores) | 75 KB en SRAM |

En total la SDRAM usa 7,3 MB de 64 MB.

La mezcla se guarda en 16 bits, que no admite valores sobre 1. Por eso, al sumar cada audio, lo que pasa de 0,8 se satura suave. Con muchos audios encima la mezcla se va distorsionando para siempre.

## Archivos

| Archivo | Qué es |
|---|---|
| `main.cpp` | Estados de la máquina, controles y audio |
| `ajustes.h` | Duraciones, cantidades, estados y colores de los efectos |
| `Grabar.h/.cpp` | Modo grabar (graba directo en la memoria de `ModoEditar`) |
| `ModoEditar.h/.cpp` | Modo editar: encoder, perillas y `guardarEdicion` |
| `Mezcla.h/.cpp` | La mezcla de 60 s: sumar audios al azar y reproducir |
| `SDCard.h/.cpp` | Leer y escribir la mezcla en la tarjeta |
| `Pantalla.h/.cpp` | Las vistas: presentación, neutro, grabación, edición y guardado |
| `PantallaILI9341.h/.cpp` | Controlador de la pantalla, con paleta de 256 colores |
| `Lucecitas.h/.cpp` | Los 2 LEDs del Pod |
| `texto.h` | Escribir números como texto (reemplaza a `snprintf`) |
| `efectos/` | Un `.h` y un `.cpp` por efecto, más la clase base `Efecto` |
| `funcionamiento_pantalla_sampler.json` | Especificación de la pantalla |

## Compilar y cargar

```
make
make program-dfu
```

Se compila con `-Os` (optimizar tamaño): con `-O2` el programa llenaba el 99,97 % de la memoria flash del Daisy (128 KB). Con `-Os` ocupa el **97,6 %**. Si se agrega algo más y no cabe, hay que usar el bootloader de Daisy (`APP_TYPE = BOOT_SRAM` en el `makefile`).
