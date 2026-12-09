# test-09

Versión completa del dispositivo para **Daisy Pod Rev 5**: grabar, editar con 8 efectos, guardar en la mezcla de 60 s y reproducirla. La mezcla queda en la tarjeta SD, así se conserva al apagar.

Parte de `test-08` y suma los cambios de pantalla e interacción de la revisión de diciembre (ver *Cambios respecto a test-08*): presentación con el nombre **YARETA**, sin la palabra "neutro" en la espera, botones de grabar y reproducir intercambiados, interruptor de salida y botón borrar. La pantalla sigue [`funcionamiento_pantalla_sampler.json`](./funcionamiento_pantalla_sampler.json) y, para medidas y colores, [`pdfs/visuales.pdf`](../../pdfs/visuales.pdf).

Compila sin errores ni advertencias. **Todavía no se ha probado en el Pod.**

## Controles

| Control | Neutro | Grabando | Editando |
|---|---|---|---|
| SW1, izquierda (`botonReproducir`) | Reproduce o detiene la mezcla | — | — |
| SW2, derecha (`botonGrabar`) | Empieza a grabar | Corta la grabación (mínimo 0,5 s) | Guarda el audio en la mezcla |
| Botón en D9 (`botonBorrar`) | Mantenido 1,5 s: borra todos los audios | — | — |
| Giro del encoder | — | — | Elige el efecto (9 posiciones) |
| Botón del encoder (`guardarEdicion`) | — | — | Aplica el efecto al audio |
| Perillas 1 y 2 | — | — | Los 2 parámetros del efecto |
| Potenciómetro en D22 (`volumenGeneral`) | Volumen | Volumen | Volumen |
| Interruptor en A1 (`interruptorSalida`) | `true`: audífonos · `false`: solo parlante | igual | igual |

Reproducir queda a la izquierda y grabar a la derecha, junto a las perillas y el encoder, que son los controles del modo grabar/editar. Cada LED del Pod va sobre su botón, así que también se intercambiaron: LED 1 es el de reproducir y LED 2 el de grabar.

- La grabación dura como máximo 6 s y entra por el jack de audio del Pod.
- Al editar, un audio puede crecer hasta 24 s (por ejemplo con Velocidad a 0,25x). Si se corta, la pantalla muestra **guardado 24s**.
- Al terminar de grabar se pasa directo a editar.
- Si se cambia de efecto sin presionar `guardarEdicion`, los cambios se pierden.
- Grabar mientras suena la mezcla la detiene. Después de guardar, la mezcla queda detenida.
- Con 60 audios (60/60) ya no se puede grabar.
- **Borrar**: se mantiene presionado unos 2 s. Se borra apenas se cumplen 1,5 s (mínimo), y solo una vez por cada vez que se presiona. Funciona solo en neutro (también mientras suena la mezcla, que se detiene). La pantalla muestra **borrando** con una barra y los dos LEDs parpadean en rojo. Después queda en 0/60.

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

## Cambios respecto a test-08

**Pantalla**

- **Presentación**: el nombre del proyecto es **YARETA**, en rosado (`#FF32AA`), con la barra de carga de la SD debajo. Se quitaron los puntos que se ordenaban en las 3 líneas. La barra se ve durante toda la presentación y queda llena al terminar de leer, para que se note que el dispositivo está partiendo. Dura al menos 2 s (antes 3,2 s: 1,5 s de nombre + 1,5 s de animación).
- **Neutro**: ya no dice "neutro". Esa palabra es solo la posición neutro de los efectos en modo editar, donde se sigue viendo. El resto (círculos, contador x/60, "sin sd") se mantiene.
- **Borrando**: vista nueva, con el texto y una barra que avanza mientras se crea la mezcla vacía en la SD.

**Interacción**

- **Grabar y reproducir intercambiados**: SW1 (izquierda) reproduce y SW2 (derecha) graba, edita y guarda. Los LEDs se intercambiaron con ellos.
- **Interruptor de salida en A1**: `true` = audífonos, `false` = solo parlante. En audífonos apaga el parlante con el pin SD del PAM8302. Ver *Interruptor de salida* en *Conexiones*.
- **Botón borrar en D9**: borra todos los audios de la memoria y de la tarjeta SD (`mezcla.wav` y `audios.txt`) y crea la mezcla vacía de nuevo, para poder seguir guardando.

## Cambios de test-08 respecto a test-07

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

### Botón borrar

| Botón | Daisy Seed |
|---|---|
| Pata 1 | 3V3 digital (pin 38) |
| Pata 2 | D9 (pin 10) |
| Resistencia pull-down (10 kΩ) | Entre D9 y DGND (pin 40) |

Suelto, D9 lee bajo (0 V); presionado, lee alto (3,3 V). En el código la polaridad es normal (alto = presionado) y además está activada la resistencia interna hacia tierra (pull-down): va en el mismo sentido que la física, así que no interfiere, y si la de 10 kΩ falta o hace mal contacto el pin no queda al aire. Un pin al aire lee ruido como si el botón se presionara solo, y eso hacía que se borrara constantemente.

Además, el borrado solo empieza si el botón estuvo suelto al menos 300 ms antes de presionarlo (`MS_SUELTO_PARA_BORRAR` en `ajustes.h`), así el ruido no puede armarlo.

### Interruptor de salida

El Pod manda el mismo sonido al jack de audífonos y a la salida de línea (donde va el parlante), porque los dos salen del mismo códec. Por software no se puede elegir a dónde va el sonido, así que el parlante se apaga por hardware con el pin **SD** (shutdown) del PAM8302: en bajo apaga el amplificador y en alto lo enciende.

El mismo switch SPDT hace las dos cosas: la pata común va al pin SD **y** a A1, así apaga el parlante y le avisa al Seed en qué posición está.

| Pata del switch | Va a |
|---|---|
| Común (pata del medio) | A1 / D16 del Seed (pin 23) **y** pin SD del PAM8302 |
| Posición audífonos | DGND (pin 40) → amplificador apagado, `audifonos = true` |
| Posición parlante | 3V3 digital (pin 38) → amplificador encendido, `audifonos = false` |

- En audífonos el pin queda en bajo, por eso el código invierte la lectura (`SalidaAudifonos()` en `main.cpp`).
- El pin SD del PAM8302 se considera alto desde 1,4 V, así que los 3,3 V del Seed alcanzan aunque el amplificador se alimente con 5 V.
- Muchos módulos PAM8302 traen una resistencia en SD hacia su alimentación. No es problema: el switch siempre deja el pin conectado a 3V3 o a tierra.
- Si el módulo no tiene la pata SD a la vista, hay que cortar la alimentación (VIN) del parlante con un switch DPDT (2 polos: uno para A1 y otro para VIN).

`GANANCIA_AUDIFONOS` y `GANANCIA_PARLANTE` en `ajustes.h` permiten además un volumen distinto para cada salida (por ahora los dos en 1).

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
| D9 | 10 | Botón borrar (`botonBorrar`) | Agregado |
| D10 | 11 | Pantalla SDI / MOSI (SPI1) | Agregado |
| D11 | 12 | Pantalla DC | Agregado |
| D12 | 13 | Pantalla RESET | Agregado |
| D13 | 14 | Botón del encoder (`guardarEdicion`) | Pod |
| D15 | 22 | Perilla 2 | Pod |
| D16 (A1) | 23 | Interruptor de salida (`interruptorSalida`), unido al SD del PAM8302 | Agregado |
| D17, D24, D23 | 24, 31, 30 | LED 2 (rojo, verde, azul) | Pod |
| D18, D19, D20 | 25, 26, 27 | LED 1 (azul, verde, rojo) | Pod |
| D21 | 28 | Perilla 1 | Pod |
| D22 | 29 | Potenciómetro `volumenGeneral` (ADC7) | Agregado |
| D25, D26 | 32, 33 | Giro del encoder | Pod |
| D27 | 34 | SW1 (`botonReproducir`) | Pod |
| D28 | 35 | SW2 (`botonGrabar`) | Pod |
| D1 a D6 | 2 a 7 | Tarjeta SD (SDMMC) | Pod |
| 3V3 analógico / AGND | 21 / 20 | Potenciómetro de volumen | Agregado |
| 3V3 digital / DGND | 38 / 40 | Pantalla VCC, LED y GND; interruptor; botón borrar | Agregado |

D9 (pin 10) es el MISO del SPI1, pero la pantalla no lo usa (no necesita responder), así que queda para el botón borrar.

## Tarjeta SD

Formateada en FAT32. Al encender se carga la mezcla mientras se ve la presentación. Si la tarjeta está vacía se crea `mezcla.wav` con 60 s de silencio, lo que demora unos segundos la primera vez.

| Archivo | Qué es |
|---|---|
| `mezcla.wav` | Los 60 s de la mezcla (32 kHz, mono, 16 bits, 3,8 MB). Se puede escuchar en el computador. |
| `audios.txt` | Una línea por audio: `segmento largo linea efectosUsados ultimoEfecto`. Solo sirve para dibujar los círculos. |

El botón borrar elimina los dos archivos y crea `mezcla.wav` vacía de nuevo (unos segundos, con la barra en pantalla). Sin tarjeta, borra solo la mezcla de la memoria.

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
| `Pantalla.h/.cpp` | Las vistas: presentación, neutro, grabación, edición, guardado y borrado |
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

Se compila con `-Os` (optimizar tamaño): con `-O2` el programa llenaba el 99,97 % de la memoria flash del Daisy (128 KB). Con `-Os` ocupa el **98,4 %**. Si se agrega algo más y no cabe, hay que usar el bootloader de Daisy (`APP_TYPE = BOOT_SRAM` en el `makefile`).
