# Comentarios Claude

## Introducción

Este documento reúne los informes que yo, Claude (un modelo de inteligencia artificial desarrollado por Anthropic), redacté durante el desarrollo del proyecto. Cada vez que el grupo me pidió revisar el README, el pseudocódigo o el código de una prueba (`codigos/test-XX`), dejé un mini informe con lo que hice: las decisiones tomadas, los cambios efectuados, los errores encontrados, los valores que elegí sin que estuvieran especificados y las preguntas o inconsistencias que quedaban pendientes.

Los informes están ordenados por versión (v01, v02…). Antes de ellos aparecen las instrucciones que el grupo me dio para generar código.

Lo reunimos aquí para dejar a la vista cómo y en qué momentos usamos esta herramienta. Así queda claro qué parte del trabajo fue apoyada por IA y cómo influyó en las decisiones de diseño y programación. Las decisiones finales y la revisión de lo propuesto quedaron siempre en manos del grupo.

> Este contenido estuvo originalmente en la sección "Comentarios Claude" del [README del grupo](../README.md). Se recuperó del historial de commits (commit `8259b47`, 8 de diciembre de 2026).

---

Acontinuación se presentan un listado de instrucciones a la hora de generar código:

No asumir nada, siempre realizar las preguntas necesarias hasta que exista claridad en la información
Considera cada explicación, pregunta o respuesta a un contexto de personas que están conociendo y aprendiendo de programación y microcontroladores
El código debe considerar variables / atributos y funciones / métodos con términos entregados o relacionados, en caso de no entender recurrír al punto 1
Se está trabajando en C++ con un Daisy Pot Rev 5, por ende el código debe respetar esto
En el caso de estar generando una clase, esta debe realizar 2 tipos de archivo, un .h y un .cpp

Solo se utilizan atributos públicos por el nivel de conocimiento actual
El código debe poseer comentarios que expliquen el porque de cada cosa, sumado a que este no puede utilizar tildes ni mayúsculas
Cualquier archivo que se crea debe ser en minúsculas, sin espacios y con alfabeto inglés y números arabicos. Solo en caso de corresponder a un archivo de una clase este debe iniciar con mayúscula y continuar con notación camello

### v01

Revisión de inconsistencias entre las secciones del README y el `diagram.json` de `codigos/proyecto-03-v02`, hecha antes de escribir el `main.cpp` para Wokwi (Raspberry Pi Pico SDK). En el código, la grabación y la reproducción de audio se reemplazan por mensajes en el Serial Monitor.

El `diagram.json` actual coincide con la tabla de **Conexiones**: el switch de encendido va al C12 del CD74HC4067 y el INMP441 está en GPIO 19, 28 y 27. Las inconsistencias que siguen están dentro del propio README.

#### Decisiones ya tomadas

| # | Tema | Inconsistencia en el README | Decisión |
| - | ---- | --------------------------- | -------- |
| 1 | Duración de la grabación | "Sobre el proyecto" dice 30 s; la interfaz, la coreografía y el pseudocódigo dicen 10 s. | Máximo de 30 s. Se puede cortar antes con una segunda pulsación, siempre que hayan pasado al menos 0,5 s. |
| 2 | Botón de reproducción | La interfaz y la coreografía dicen reproducir/pausar. "Sobre el proyecto" dice que no hay pausa. El pseudocódigo y el Modo Reproducir usan dos botones (`botonReproducir` y `botonDetener`), pero en las conexiones solo existe `botonReproducir` (C11). | Un solo botón que alterna: reproduce desde el segundo 0 en bucle y detiene volviendo al inicio. No hay pausa. |
| 3 | Llenado de la mezcla | "Sobre el proyecto" dice que al ocupar los 60 puntos ya no se puede grabar; la sección Audio permite superponer varios audios en un mismo segmento. | El segmento se asigna al azar entre los 60, con superposición. El límite son **120 audios**; al llegar a 120 se bloquea la grabación. Este límite no aparece en el README. |
| 4 | LEDs al seleccionar un efecto | La sección Luces dice que los efectos ya aplicados quedan encendidos fijos; el pseudocódigo dice que los demás se apagan. | Los aplicados quedan fijos, el seleccionado parpadea y un efecto aplicado se puede volver a seleccionar para reeditarlo. |
| 5 | Tarjeta SD | Se usa para almacenar el `conjuntoDeAudios`, pero el Pico SDK de Wokwi no incluye una librería FAT. | No se usa. El conjunto vive en RAM y el guardado se informa por serial. |
| 6 | DAC y amplificador | PCM5102A y PAM8302. | No se controlan sus pines. Todo lo que sonaría se informa por serial. |
| 7 | Pantalla | — | Se implementa lo descrito en la sección Pantalla: presentación al encender, contador de audios, grilla de 60 segmentos y cuenta regresiva con barra durante la grabación. |

#### Ambigüedades pendientes

Estas afectan directamente el código:

1. **Efectos que no calzan.** La tabla de *Modificadores de sonido* tiene 8 efectos más 2 volúmenes y no incluye High-pass. Las *Conexiones* tienen 9 botones de efecto e incluyen `fxHighPassF`, que no se describe en ningún lado.
2. **Agrupación de los efectos.** La tabla agrupa en Envolventes (2), FX/Modulación (6) y Niveles (2). Las conexiones agrupan de a 3 por slider: `fx0al2` (Attack, Release, HighPass), `fx3al5` (Pitching, Reverb, Trémolo) y `fx6al8` (BitCrushing, RingModulator, Velocidad).
3. **LEDs que no existen en el hardware.** El pseudocódigo pide un LED que indique que la máquina recibe corriente y 2 LEDs indicadores de modo (reproducción y grabación). No están en el BOM, en las conexiones ni en el diagrama.
4. **Animación al entrar a edición.** Hay tres versiones:
   - *Luces*: "se encienden progresivamente, aumentan su brillo y luego se apagan".
   - *Modo Editar*: el brillo sube y baja una sola vez durante 1,5 s.
   - *Pseudocódigo*: "empiezan a variar su brillo mediante PWM", sin decir que termine.

   Además, los LEDs van por 74HC595, que no tiene PWM, así que el brillo habría que simularlo por software.
5. **Textos de la pantalla.**
   - No se dice cuál es "el nombre del proyecto" que aparece al encender.
   - "Memoria disponible" no tiene unidad (¿audios restantes de 120? ¿porcentaje?).
   - En *Modo Reproducir*, "El elemento de la pantalla muestra [...]" quedó incompleto.
   - "La frecuencia con la que pueden ingresar cada audio" no se entiende.
   - No se dice si la pantalla muestra algo distinto mientras se reproduce la mezcla.
6. **Reproducir y grabar a la vez.** El pseudocódigo bloquea la grabación mientras se reproduce la mezcla, pero no se dice qué pasa con la mezcla durante la grabación y la edición: ¿se bloquea el botón de reproducir o se detiene la mezcla?
7. **Apagar sin guardar.** No se dice qué pasa con un sonido que se está grabando o editando sin guardar si se apaga la máquina: ¿se descarta, se guarda solo o se bloquea el apagado?
8. **Guardar con un efecto parpadeando.** No se dice si ese efecto se aplica con el valor actual del slider o se descarta.
9. **Valor inicial al reeditar.** No se dice si un efecto reeditado parte del valor que tenía guardado o de la posición actual del slider.
10. **Volumen específico.** No se dice si se puede ajustar en cualquier momento de la edición o solo de una forma particular, ni si se guarda junto al audio.

Estas no cambian el código, pero conviene corregirlas en el README:

11. **Nombres que no coinciden.**
    - `guardadEfectos` (C9) en las conexiones, `guardarEdicion` en Modo Editar y "Botón guardar" en la interfaz.
    - `interruptorGeneral`, `interruptorEncendido` y `botonEncendido`. Además está listado como clase `Boton`, pero en el diagrama es un slide switch.
    - `Lucesita` / `Lucecita`.
    - HP4067 / CD74HC4067.
12. **"74HC595 Q8" no existe.** El 74HC595 tiene Q0 a Q7. `fxVelocidad` está en el Q0 del segundo 74HC595, encadenado desde el Q7S del primero.
13. **Conexiones incompletas.** La tabla no incluye el LCK del PCM5102A, que en el diagrama va a GPIO 22. El PAM8302 no aparece en la tabla.
14. **Cantidad de multiplexores.** El BOM indica 2 CD74HC4067, pero se usa uno solo (más un 74HC4051 para las perillas).
15. **Placa distinta.** El README habla de una Raspberry Pi Pico 2 W y el diagrama de Wokwi usa `wokwi-pi-pico`, que es la Pico 1 (RP2040).
16. **Modo Borrar.** La sección *Estructura* lista una clase `Borrar`, pero "Sobre el proyecto" dice que no se puede borrar.
17. **Persistencia al apagar.** Se pide que el `conjuntoDeAudios` quede almacenado al apagar. Sin la SD, en Wokwi solo se conserva en RAM mientras dure la simulación.
18. **Doble click en reproducir.** En *Modo Reproducir*, `botonReproducir` "ignora doble click, cuanto tiempo se presiona", y no queda claro qué comportamiento se busca.
19. **Pausa en la interfaz.** La tabla de interfaz y la coreografía todavía dicen "reproducción / pausa", lo que contradice la decisión 2.

### v02

`codigos/proyecto-03-v02/main.cpp` ya está escrito y compila sin errores ni advertencias con el Pico SDK 2.3.1. No se ha probado en Wokwi. Usa `pico_stdlib`, `hardware_adc` y `hardware_i2c`.

#### Decisiones nuevas

| # | Tema | Decisión |
| - | ---- | -------- |
| 1 | Duración de la grabación | Máximo de 30 s. La cuenta regresiva de la pantalla va de 30 a 0. Un audio puede seguir sonando en los 2 segmentos siguientes. |
| 2 | Límite de audios | 200, como dice *Modo Grabar* (reemplaza el 120 de la tabla de v01). |
| 3 | Animación al entrar a edición | Los 9 LEDs se encienden fijos un momento y se apagan, sin PWM. |
| 4 | Apagar sin guardar | El sonido que se estaba grabando o editando se descarta. El `conjuntoDeAudios` se conserva en RAM. |
| 5 | Presentación | "grupo-01" durante 2 s. |
| 6 | Memoria disponible | Porcentaje libre respecto de los 200 audios. |
| 7 | Pantalla durante la reproducción | La vista general, con un marco en el segmento que está sonando. |
| 8 | Volumen específico | Se mueve libremente durante la edición y su valor se guarda junto al audio. |
| 9 | Audios que se pasan del ciclo | Lo que sobra después de 10:00 suena al inicio de la vuelta siguiente. |
| 10 | Velocidad | De 45 a 55 es velocidad normal (1x). Bajo 45 va más lento, hasta 0,5x en 0; sobre 55 va más rápido, hasta 2x en 100. El serial muestra el valor, el texto (normal, más lento o más rápido) y el factor. |
| 11 | Grabar durante la reproducción | Mientras se reproduce la mezcla se puede presionar grabar. La mezcla se detiene y vuelve al inicio, y empieza la grabación. Después de guardar, la máquina queda en el modo general sin reproducir. |

#### Valores elegidos sin especificación (revisar)

Estos valores no están definidos en el README. Son constantes al inicio de `main.cpp` y se pueden cambiar:

- **Duración de la animación de entrada a edición:** 1,5 s, tomados de *Modo Editar*.
- **Parpadeo del efecto en edición:** 250 ms encendido y 250 ms apagado.
- **Anti-rebote de los botones:** 30 ms.
- **Al apagar, la pantalla se apaga.** El README solo dice que "se bloquean todas las funciones".
- **Al volver a encender, se muestra de nuevo la presentación de 2 s.**
- **Grilla de la pantalla:** 12 × 5 segmentos. Cada audio suma un bloque de 2×2 píxeles, con un máximo visible de 12 por segmento; desde el audio 13 de un mismo segmento la celda ya no cambia. Un segmento vacío se ve como un punto.
- **Primera vuelta de la mezcla:** lo que sobra de los audios de los últimos segmentos no suena al inicio, porque antes no había sonado nada.
- **El volumen general se informa por serial cada vez que cambia**, en cualquier modo mientras la máquina está encendida.
- **El switch de encendido (C12) en HIGH significa encendido.**
- **Aleatoriedad:** un *xorshift* cuya semilla se mezcla con el momento exacto en que se presiona cada botón.

#### Inconsistencias que siguen en el README

1. La interfaz ("Botón GRABAR: durante 10 segundos"), la coreografía (cuenta regresiva de 10 segundos), *Pantalla* (cuenta regresiva de 10 a 0) y *Audio* ("cada nuevo audio grabado tiene una duración de 10 segundos") todavía dicen 10 s.
2. *Sobre el proyecto* todavía dice que al ocupar los 60 puntos ya no se puede grabar, y no menciona el límite de 200.
3. *Luces* (punto 3) y *Modo Editar* todavía describen el brillo subiendo y bajando, en vez de encenderse fijo y apagarse.
4. La decisión 3 de la tabla de v01 todavía dice 120 audios.
5. `fxHighPassF` sigue sin descripción en la tabla de *Modificadores de sonido*.
6. En la interfaz, la zona de edición dice "3 perillas", pero son sliders.
7. En la tabla de conexiones dice `CD74HP4067`; el nombre del integrado es CD74HC4067.
8. El pseudocódigo todavía dice que al reproducir "se inhabilita el modo grabar mientras dure la reproducción", lo que contradice la decisión 11.

### v03 — revisión de factibilidad

Revisión de si el dispositivo descrito en el README se puede construir con el BOM actual y en el tiempo que queda. Se basa en el README, en el firmware más avanzado en hardware real (`codigos/50n1d0-v08`, con la variante con SD en `codigos/proyecto-03-v01`), en la simulación lógica (`codigos/proyecto-03-v02`) y en el script `convertir-raw`.

#### Veredicto

**Es factible, con ajustes.** La interfaz (botones, LEDs, sliders, pantalla) y la reproducción con efectos ya están resueltas o tienen poco riesgo. Lo que todavía no existe y concentra el riesgo es la **cadena de audio completa**: grabar con el micrófono, guardar en la SD, aplicar los efectos sobre lo grabado y reproducir la mezcla acumulada. Ninguna versión del código graba sonido todavía.

#### Estado actual

| Parte | Estado | Dónde |
| ----- | ------ | ----- |
| Lógica de modos, LEDs, botones, pantalla | Simulada, solo con mensajes en el Serial Monitor | `proyecto-03-v02` (Wokwi) |
| Salida de audio I2S con volumen | Funciona en hardware | `50n1d0-v08` (`Ampli`) |
| Velocidad (0,5x a 2x con interpolación) | Funciona en hardware | `50n1d0-v08` (`Velocidad`) |
| Filtro pasa bajos / pasa altos | Funciona en hardware | `50n1d0-v08` (`Tono`) |
| Lectura de audio desde la SD por bloques | Escrita, con FatFs en SPI1 | `proyecto-03-v01` (`LectorSD`) |
| Grabación con el INMP441 | **No existe** (en Wokwi es un chip simulado) | — |
| Escritura en la SD | **No existe** | — |
| Mezcla de varios audios a la vez | **No existe** (el `Ampli` reproduce un solo sonido) | — |
| Attack, Release, Pitching, Reverb, Trémolo, Bit crushing, Ring modulator | **No existen** en hardware | — |
| Pantalla OLED en hardware | **No existe** (solo en Wokwi) | — |
| Integración de todo en un mismo firmware | **No existe** | — |

#### Memoria: el punto más crítico

Con el formato que ya usa el firmware (11.025 Hz, 16 bits, mono) cada segundo de audio ocupa **22.050 bytes (~21,5 KB)**.

| Qué | Tamaño | ¿Dónde cabe? |
| --- | ------ | ------------ |
| 1 grabación de 10 s | ~220 KB | En la RAM de la Pico 2 W (520 KB), pero deja poco margen. No cabe en una Pico 1 (264 KB). |
| 1 grabación de 30 s | ~660 KB | **No cabe en RAM.** Hay que grabarla directo a la SD y editarla leyéndola desde ahí. |
| 200 grabaciones de 30 s guardadas por separado | ~132 MB | Solo en la SD. |
| Mezcla completa de 10 min ya mezclada en un solo archivo | ~13,2 MB | En la SD, sin problema. La flash de la Pico 2 W es de 4 MB. |

**Consecuencias:**

1. La decisión de 30 s de v02 obliga a grabar y editar en *streaming* desde la SD. Volver a **10 s** (lo que todavía dice la mayor parte del README) permite tener la grabación completa en RAM mientras se edita, y simplifica mucho el loop de edición. Se recomienda volver a 10 s.
2. La tarjeta SD deja de ser opcional: es la única forma de cumplir "el `conjuntoDeAudios` debe quedar almacenado" al apagar. Falta la tarjeta microSD en el BOM.

#### Reproducción de la mezcla: mezclar al guardar, no al reproducir

Si los 200 audios se guardan como archivos separados y se mezclan en el momento de reproducir, con audios de 30 s repartidos al azar entre 60 segmentos habría en promedio **~10 audios sonando a la vez** y en algunos segmentos 20 o más. Leer 20 archivos distintos de la SD al mismo tiempo por SPI (~440 KB/s con saltos entre archivos) probablemente produzca cortes.

**Recomendación:** al presionar `guardarEdicion`, aplicar los efectos al audio y **sumarlo de una vez a un único archivo maestro de 10 minutos** en la SD. La reproducción solo lee ese archivo, que es un único flujo de 21,5 KB/s, algo trivial para la SD. Esto además calza con el concepto del README: el pescado cocinado no se puede "descocinar", y la mezcla queda de verdad irreversible. Guardar sería leer, sumar y reescribir ~220 KB (10 s) o ~660 KB (30 s), lo que tarda alrededor de 1 a 2 s. Se puede usar ese tiempo para la animación de guardado.

Al sumar 200 audios de 16 bits la señal se va a saturar. Hay dos caminos y es una decisión de diseño, no técnica:

- Bajar el nivel de cada audio nuevo antes de sumarlo (por ejemplo, proporcional a cuántos audios ya hay en ese segmento) para que la mezcla siga limpia.
- Aplicar una saturación suave (*soft clipping*) y dejar que la acumulación se vuelva ruido, que es coherente con la pregunta del proyecto.

En cualquier caso hay que limitar la suma (como ya hace `Ampli::actualizar()`) para que no se desborde y suene como chasquidos digitales.

Junto al archivo maestro hay que guardar un archivo pequeño con la cantidad de audios y qué segmentos están ocupados, para reconstruir la pantalla al encender.

#### Micrófono INMP441

- La librería `pico_audio_i2s` de pico-extras que ya usa el proyecto **solo sirve para salida**. Para el micrófono hace falta un programa PIO de entrada I2S aparte (hay ejemplos públicos para RP2040/RP2350). La Pico 2 W tiene 3 bloques PIO con 4 máquinas cada uno, así que alcanza para micrófono y DAC al mismo tiempo.
- El INMP441 entrega 24 bits en una palabra de 32. Hay que desplazarlo a 16 bits, quitar el offset DC y aplicar ganancia (la voz a unos 30 cm suele quedar baja). La idea de `ganancia` por sonido que ya existe en `Audio.h` sirve, pero calculada al terminar la grabación.
- 11.025 Hz está dentro del rango de muestreo del INMP441. El audio queda con un ancho de banda de ~5,5 kHz: la voz se entiende pero suena lo-fi, lo que es coherente con el proyecto.
- Micrófono y parlante van en la misma caja. Como la mezcla se detiene al grabar (decisión 11 de v02), no hay riesgo de acople. Hay que mantenerlo así.

#### Efectos: costo de procesamiento

El RP2350 corre a 150 MHz con FPU de precisión simple. A 11.025 Hz hay **~13.600 ciclos por muestra**, suficiente para encadenar los 9 efectos en tiempo real sobre un solo audio.

| Efecto | Dificultad | Comentario |
| ------ | ---------- | ---------- |
| Attack / Release | Baja | En un audio de 10 s grabado, son un *fade in* y un *fade out*. Hay que definir el rango en segundos de cada slider. |
| Trémolo | Baja | Multiplicar por una onda lenta. |
| Bit crushing | Baja | Reducir bits y/o repetir muestras. |
| Ring modulator | Baja | Multiplicar por una senoidal. |
| High-pass | Hecho | Es el lado brillante de `Tono`. Sigue sin estar en la tabla de *Modificadores*. |
| Velocidad | Hecho | `Velocidad`. Al bajar a 0,5x un audio de 10 s dura 20 s y ocupa 2 segmentos: el archivo maestro lo resuelve solo. |
| Reverb | Media | Un reverb tipo Schroeder (4 combs + 2 all-pass) usa unos 30 a 60 KB de RAM a esta frecuencia. Cabe en la Pico 2 W junto a una grabación de 10 s, pero no junto a una de 30 s en RAM. |
| Pitching sin cambiar la duración | **Alta** | Es el único efecto realmente difícil (requiere un *pitch shifter* granular o similar). Si no hay tiempo, conviene reemplazarlo o fusionarlo con Velocidad, que ya cambia el tono. |

Se recomienda que los efectos tengan una sola implementación que sirva para dos cosas: escuchar en tiempo real durante la edición y procesar el audio completo al guardar. Así lo que se escucha es exactamente lo que se guarda.

#### Pantalla y tiempos del loop principal

- Enviar un cuadro completo a la OLED de 128×64 por I2C a 400 kHz toma ~23 a 25 ms. El `Ampli` trabaja con buffers de 256 muestras (~23 ms cada uno) y el `while` de `main.cpp` tiene que alimentarlos sin pausa. Una actualización de pantalla bloqueante puede cortar el audio.
- **Recomendación:** pasar el audio al **segundo núcleo** (`multicore_launch_core1`) y dejar en el primero los botones, los LEDs y la pantalla. Otra opción es actualizar solo las zonas que cambian de la pantalla. Esto conviene decidirlo antes de integrar todo.
- La OLED amarilla y azul tiene las primeras 16 filas en amarillo, lo que calza con poner el contador y la memoria arriba y la grilla de 60 segmentos abajo.

#### Pines (tabla de *Conexiones* con la Pico 2 W)

- SD en GPIO 2 (SCK), 3 (MOSI) y 16 (MISO): los tres son pines válidos de **SPI0**; el CS (GPIO 9) es por software. Funciona, pero no coincide con `LectorSD` de `proyecto-03-v01`, que usa **SPI1 en 8 a 11**. Esos pines chocan con `lucecitasSCHP` (8), `botonesS2` (10) y `perillaS2` (11). Hay que elegir una sola asignación.
- DAC en GPIO 20 (DIN), 21 (BCK) y 22 (LCK): BCK y LCK son consecutivos, como exige `pico_audio_i2s`. Funciona. El LCK sigue sin estar en la tabla.
- Micrófono en GPIO 27 y 28: funciona con PIO, pero ocupa 2 de los 3 pines con ADC. Como las perillas pasan por el 74HC4051 a GPIO 26 no hay conflicto en el diseño final. Sí lo hay con `50n1d0-v08`, que usa 26, 27 y 28 como potenciómetros directos.
- Pantalla en GPIO 4 y 5: I2C0 válido.
- GPIO 23, 24, 25 y 29 los usa el chip inalámbrico de la Pico 2 W; la tabla no los ocupa. Bien.
- En total caben todos los pines; no hace falta otro microcontrolador.

#### Hardware y BOM

1. **Amplificador distinto en código y BOM.** `50n1d0-v08` está escrito para un **MAX98357A** (DAC + amplificador I2S en una sola placa). El BOM y las conexiones dicen PCM5102A + PAM8302. Si el MAX98357A ya funciona, simplifica el circuito y reemplaza dos placas. Hay que decidir uno y actualizar el BOM.
2. **Brillo de los LEDs sin PWM.** El 74HC595 no tiene PWM, pero sí tiene el pin **OE** (activo en bajo). Si se conecta OE a un GPIO con PWM, se controla el brillo de los 9 LEDs a la vez. Eso permite hacer la animación de "aumentan su brillo y luego se apagan" de *Luces* sin simularla por software.
3. **Resistencias de los botones.** `BotonGrupo1` necesita pull-down externa. Con el CD74HC4067 basta **una sola resistencia de pull-down en el pin SIG**, no una por botón.
4. **Faltan en el BOM:** tarjeta microSD, switch de encendido, resistencias de los LEDs y del pull-down, cables, alimentación (cable USB o batería con su cargador) y la carcasa.
5. **Cantidades.** El kit de botones trae 5 unidades a $1.500; para 12 botones hacen falta 3 kits. El BOM lista 2 CD74HC4067 y se usa uno (ya señalado en v01). Conviene aclarar si la columna *Valor* es por unidad o total. La suma de la columna tal como está da **~$50.116**.
6. **Módulo SD.** Muchos módulos lectores de SD baratos traen un regulador a 3,3 V y conversor de nivel pensados para 5 V. Si se alimentan con los 3,3 V de la Pico pueden fallar. Hay que alimentarlo desde VBUS (5 V) o confirmar que el módulo comprado acepta 3,3 V.
7. **Consumo.** El parlante de 3 W con el amplificador puede pedir picos de 0,5 a 0,8 A a 5 V. Por USB de un computador puede quedar justo; conviene un cargador de pared de al menos 1 A.
8. **Envíos.** Los componentes de AliExpress (DAC, amplificador, sliders, potenciómetros, LEDs, PCB) suelen tardar de 2 a 6 semanas en llegar a Chile. Si todavía no están comprados, es el principal riesgo de calendario. Las alternativas son afel.cl o mechatronicstore.cl.

#### Apagado y persistencia

- El switch se lee como una entrada (C12 del multiplexor), así que la Pico sigue encendida en "suspensión". Eso es bueno: permite terminar de escribir en la SD antes de "apagar".
- Si en algún momento el switch corta la alimentación de verdad, apagar durante una escritura puede **corromper la tarjeta**. Hay que cerrar el archivo (`f_close` / `f_sync`) apenas termine cada guardado y no escribir nada fuera de ese momento.

#### Aleatoriedad

La Pico 2 W tiene generador de números aleatorios por hardware. `get_rand_32()` de la librería `pico_rand` del SDK reemplaza al *xorshift* de v02 sin necesidad de semilla.

#### Riesgos ordenados

| # | Riesgo | Impacto | Mitigación |
| - | ------ | ------- | ---------- |
| 1 | Grabación con INMP441 aún no probada | Sin esto no hay proyecto | Probarla **ya**, aislada: grabar 10 s y reproducirlos por el ampli. |
| 2 | 30 s no caben en RAM | Edición en tiempo real compleja | Volver a 10 s. |
| 3 | Mezclar muchos audios al reproducir | Cortes de audio | Archivo maestro de 10 min mezclado al guardar. |
| 4 | Escritura en SD sin probar | No se guarda nada | Probar escritura junto a la lectura que ya existe. |
| 5 | Pantalla bloquea el audio | Cortes de audio | Audio en el núcleo 1. |
| 6 | Pitching sin cambiar duración | Efecto incompleto | Dejarlo para el final o reemplazarlo. |
| 7 | Compras internacionales | Atraso | Comprar local lo que falte. |
| 8 | Integrar v08, la SD y la lógica de v02 | Trabajo no estimado | Partir de `50n1d0-v08` e ir sumando de a una pieza. |

#### Orden de trabajo sugerido

1. Grabar 10 s con el INMP441 a RAM y reproducirlos por el ampli (sin efectos ni SD).
2. Guardar esa grabación en la SD y volver a leerla después de reiniciar.
3. Crear el archivo maestro de 10 min: guardar = sumar en un segmento al azar; reproducir = leer el maestro en loop.
4. Pasar la lógica de modos de `proyecto-03-v02` (botones por multiplexor, LEDs por 74HC595, sliders por 74HC4051) al firmware real.
5. Agregar los efectos de a uno, primero los de dificultad baja.
6. Pantalla OLED.
7. Reverb y Pitching al final.

Si los pasos 1 a 3 funcionan, el proyecto es viable. Lo demás es interfaz y efectos, donde el grupo ya demostró avance.

### v04 — revisión de `codigos/test-05`

Revisión del Modo Editar de `codigos/test-05`, comparado con las iteraciones anteriores (`test-01` a `test-04`) y con las instrucciones para generar código de esta sección.

#### Lo que mejoró

Hasta `test-04` todo estaba en un solo `MiAudio.cpp` de 1.394 líneas. En `test-05` cada efecto es una clase aparte que hereda de `Efecto`, y `ModoEditar` junta el modo completo. Agregar o cambiar un efecto ya no exige tocar todo el programa. También se mantuvo una buena idea de `test-04`: aplicar el efecto a todo el audio de una vez al guardar (`Renderizar`, que viene de `AplicarEfectos`).

#### Errores (corregir primero)

**a) No compila tal como está subido.** [`ModoEditar.cpp`](../codigos/test-05/ModoEditar.cpp) busca `#include "efectos/Filtros.h"` y cada efecto busca `#include "../Efecto.h"`, pero todos los archivos están en la misma carpeta. Además `test-05` no tiene `Makefile` ni `main`, y no hay carpeta `build/`. Todo indica que nunca se compiló ni se probó en el Daisy Pod.

**b) El cambio de tono de DaisySP funciona mal hacia abajo.** En `DaisySP/Source/Effects/pitchshifter.h`, dentro de `SetTransposition`:

- **Solo acepta semitonos enteros.** Si se le piden 3,7 semitonos, aplica 3.
- **Al bajar el tono se equivoca.** Si se le piden −7 semitonos, baja casi una octava. Si se le piden −12, el audio queda prácticamente congelado.

Esto afecta a dos efectos:

- **Pitch** ([`Pitch.h`](../codigos/test-05/Pitch.h)): la mitad izquierda de la perilla suena mal.
- **Velocidad** ([`Velocidad.h`](../codigos/test-05/Velocidad.h)): la corrección de tono falla. A 2x queda congelado, a 1,5x el tono baja en vez de mantenerse y a 0,25x la corrección se queda corta. Además el tono avanza a saltos mientras la inercia cambia la velocidad.

Cómo arreglarlo:

- **Velocidad:** la tabla de *Modificadores de sonido* ya dice que *"al cambiar el ritmo también suele alterar qué tan agudo o grave se escucha"*. Basta con quitar la corrección de tono. Se arregla el error, se ahorra memoria y se ahorra procesamiento.
- **Pitch:** volver al cambio de tono propio de `test-04` (`ProcesarPitch`, en [`test-04/MiAudio.cpp`](../codigos/test-04/MiAudio.cpp)). Ese funciona bien en ambas direcciones, acepta cualquier valor y usa menos memoria (4.096 muestras en vez de 16.384). Se puede convertir en la clase `EfectoPitch`.

**c) Velocidad lenta corta el audio sin avisar.** Con `SEGUNDOS_MAX = 6` ([`ModoEditar.h`](../codigos/test-05/ModoEditar.h)), un audio de 6 s a 0,25x se guarda solo hasta el segundo 1,5 y el resto se pierde. `test-04` resolvía esto con un tope de 60 s y un aviso.

**d) La reverb arrastra sonido viejo.** Al girar el encoder, `Seleccionar()` no reinicia el efecto nuevo. Al volver a Reverb suena un resto de la última vez que estuvo activa.

#### Diferencias con el README

| README | `test-05` |
|---|---|
| La grabación dura 10 s (Modo Grabar) o 30 s (pseudocódigo) | `SEGUNDOS_MAX = 6` |
| Attack y Release: cómo **empieza** y cómo **termina** el sonido | `Envolvente` hace que el volumen suba y baje en bucle, que en la práctica es otro trémolo |
| Volumen de audio y volumen general | El Pod tiene solo 2 perillas y las dos van al efecto: no queda control de volumen (`test-04` lo tenía en la perilla 2) |
| El LED del modo debe oscilar | No hay LEDs |
| Efecto `fxHighPassF` (tabla de *Conexiones*) | `Filtros` hace pasa altos y pasa bajos, así que no coincide del todo |
| *"los cambios se perderán"* y *"siempre que se cambie de efecto se deberá guardar el valor"* | El código sigue la primera frase. **El README se contradice en este punto** |
| — | Después de guardar vuelve a la posición "Limpio". Es una decisión que no está en el README |

#### Instrucciones para generar código

| Instrucción | Estado en `test-05` |
|---|---|
| Solo atributos públicos | ❌ `ModoEditar` usa `private`, `Efecto` usa `protected` y cada efecto tiene `private` |
| Cada clase con `.h` y `.cpp` | ❌ Solo `ModoEditar` tiene `.cpp`. `Efecto` y los 8 efectos son solo `.h` |
| Comentarios sin tildes ni mayúsculas | ❌ Tienen tildes en todos los archivos y títulos como `AL ENCENDER` o `CALLBACK` |
| Comentarios que expliquen el *porqué* | ⚠️ Muchos explican *qué* hace el código y no por qué |
| Usar los términos del README | ⚠️ Hay nombres que no salen del README: `Renderizar`, `Procesar`, `MezclaDryWet`, `TieneCola`. `guardarEdicion` aparece solo en un comentario |
| Archivos de clase con nombre en notación camello | ⚠️ El archivo `BitCrush.h` contiene la clase `EfectoBitCrush`. Conviene que el nombre del archivo y el de la clase coincidan |
| Daisy Pod Rev 5 | ⚠️ El módulo no usa nada del Pod, así que no se puede probar sin un `main` |
| No asumir | ⚠️ Hay valores supuestos sin confirmar: 6 s, la envolvente en bucle, los rangos de cada perilla, la "inercia" y volver a Limpio después de guardar |

#### Optimizaciones (menor prioridad)

- **Recalcular solo cuando cambia la perilla.** Hoy `CambiarParametros` se ejecuta en cada bloque de audio y hace cálculos pesados (`powf`) aunque la perilla no se haya movido.
- **Una sola memoria de cambio de tono.** Si se quita la corrección de Velocidad, sobra `memoriaPitchVelocidad`.
- **Zona muerta al centro de la perilla.** En Velocidad y Pitch es casi imposible dejar la perilla justo en 0,5, que es "sin cambio".
- **Pitch en semitonos exactos.** Redondear la perilla a semitonos enteros hace que el control sea predecible.
- **Memoria al juntar con la mezcla.** Los audios se guardan como `float` mono. En `test-04` se guardaban como `int16_t`, que ocupa la mitad. Hay que decidirlo antes de integrar la mezcla.
- **Copiar el audio antes de grabar otro.** `Audio()` apunta a un espacio de memoria que se reutiliza en el próximo `Entrar()`. El programa principal tiene que copiarlo primero.

#### Preguntas pendientes (antes de corregir)

1. **Attack y Release:** ¿deben ser una entrada y una salida del audio (al inicio y al final de cada vuelta del bucle) o una oscilación continua?
2. **Duración máxima de la grabación:** ¿10 s o 30 s?
3. **Velocidad:** ¿se acepta que al cambiar la velocidad también cambie el tono, como en una cinta?
4. **Volumen con solo 2 perillas:** ¿dónde va el volumen en el Pod?
5. **La contradicción del README:** al cambiar de efecto sin presionar el botón del encoder, ¿se pierde el cambio o se guarda?

### v06 — `codigos/test-06`

Primera versión completa para el Daisy Pod Rev 5: grabar, editar, guardar en la mezcla, reproducir, pantalla, luces y tarjeta SD. Parte de `test-05` y corrige los errores de la revisión v04. Compila sin errores ni advertencias, pero **no se ha probado en el Pod**. Detalle de controles y conexiones en [`codigos/test-06/README.md`](../codigos/test-06/README.md).

#### Decisiones del grupo

| # | Tema | Decisión |
|---|---|---|
| 1 | Efectos | 9 posiciones: Neutro + los 7 de la tabla de colores + **Filtro** (rosado), que es el pasa altos y pasa bajos de `test-05`. |
| 2 | Ascenso | Attack y release reales: el audio aparece al inicio de cada vuelta y se apaga al final (responde la pregunta 1 de v04). |
| 3 | Volumen | Un potenciómetro extra en D22 (ADC7) para el volumen general. No hay volumen específico (pregunta 4 de v04). |
| 4 | Pantalla | TFT 2,4" de afel, controlador ILI9341, sin táctil, con los mismos pines de `test-04`. |
| 5 | Mezcla | Un solo buffer de 60 s donde se suma cada audio (irreversible), guardado en la SD. Al sumar se satura y la distorsión queda para siempre. |
| 6 | Cambiar de efecto sin `guardarEdicion` | Los cambios se pierden (pregunta 5 de v04). |
| 7 | Velocidad | Como una cinta: también cambia el tono (pregunta 3 de v04). |
| 8 | Tres líneas | Cada audio va en la primera línea donde no se superpone con otro. Si choca en las tres, va en la tercera. |
| 9 | Grabación | Por el jack de entrada del Pod, 6 s máximo (pregunta 2 de v04). |

#### Errores de v04 corregidos

- **a)** Ahora tiene `makefile` y `main.cpp`, y las rutas de los `#include` calzan con las carpetas.
- **b)** Tono usa el cambio de tono de `test-04`. Velocidad ya no corrige el tono.
- **c)** Un audio en edición puede crecer hasta 24 s (6 s a 0,25x). Si se corta, la pantalla muestra **guardado 24s**.
- **d)** Al girar el encoder se reinicia el efecto nuevo: no suena la cola vieja del rebote.

También se siguen las instrucciones de esta sección: solo atributos públicos, cada clase con `.h` y `.cpp`, comentarios sin tildes ni mayúsculas, nombres de archivo en minúsculas salvo las clases y términos del README (`botonGrabar`, `guardarEdicion`, `volumenGeneral`, `conjuntoDeAudios`, `Lucecitas`, `SDCard`).

#### Valores elegidos sin especificación (revisar)

Ninguno de estos está definido en el README:

- **Nombre en la presentación:** `GRUPO-01` (decisión 5 de v02). Se cambia en `NOMBRE_PROYECTO`, en `Pantalla.h`.
- **Un audio por segmento:** como el contador es `X/60`, cada audio empieza en un segundo distinto, elegido al azar entre los libres. Los audios se siguen superponiendo porque duran más de 1 s.
- **Saturación al sumar:** bajo 0,8 el sonido pasa igual; sobre 0,8 se comprime suave hacia 1.
- **Después de `guardarEdicion` se sigue en el mismo efecto** (Luces, punto 7). Por eso el efecto se sigue escuchando encima del audio ya modificado, y presionar de nuevo lo aplica otra vez.
- **Rangos de cada perilla:** ver la tabla de efectos en `test-06/readme.md`.
- **Color de cada círculo en Neutro:** el del último efecto aplicado a ese audio. Rojo si no tiene efectos.
- **Esfera de grabación:** 9 anillos de puntos con los colores del PDF; solo se ve la mitad de adelante. El tamaño en cada segundo está medido en `pdfs/visuales.pdf`.
- **Círculos en las líneas:** radio de 2 a 7 píxeles (1 a 6 s), dibujados al centro del tiempo que dura cada audio. Cada segundo libre se marca con un punto pequeño.
- **Guardado:** dura al menos 1,5 s y los colores cambian cada 300 ms.
- **Luces:** led 1 sobre SW1 y led 2 sobre SW2. Led 1 se apaga con la mezcla llena y led 2 si no hay audios. Mientras suena la mezcla, led 2 queda fijo. La confirmación de `guardarEdicion` apaga led 1 durante 200 ms.
- **Desvanecer entre vistas:** 0,25 s para apagar y 0,25 s para encender.

#### Para probar en el Pod

1. La pantalla: orientación y colores (`PANTALLA_ORIENTACION`) y velocidad del SPI (`PS_4`, o `PS_8` si sale con errores).
2. Que D22 esté libre en el Pod y que el potenciómetro responda.
3. La tarjeta SD: la primera vez crea `mezcla.wav` (3,8 MB); conviene medir cuánto demora.
4. La pantalla se actualiza unas 8 a 10 veces por segundo. Si se ve lenta, se puede enviar solo la zona central.

#### Inconsistencias que siguen en el README

1. *Interfaz* dice que el botón GRABAR graba 10 s; *Coreografía* y *Audio* dicen 6 s.
2. *Interfaz* dice "Perilla Encoder: selecciona los 8 efectos" y la tabla de colores tiene 7 efectos más Neutro. Falta agregar **Filtro (rosado)**.
3. *Interfaz* pone un botón de reproducción/detener y un volumen en la zona de reproducción, y un "Botón GUARDAR" en la coreografía. En el Pod, guardar es el mismo botón de grabar.
4. *Luces*, punto 1: "cada luz corresponde a uno de los nueve efectos", pero ahora son 2 luces.
5. *Pseudocódigo*, *Modo Grabar* y *Conexiones* siguen describiendo la Raspberry Pi Pico, 9 botones, sliders, 30 s y 200 audios.
6. La *Coreografía*, punto 03, todavía nombra el "volumen específico", que se quitó.
7. El BOM todavía lista la pantalla OLED de 0,96" en vez de la TFT de 2,4".

#### Memoria y visuales (segunda parte de v06)

Cambios pedidos después de la primera entrega de `test-06`. Las visuales siguen `codigos/test-06/funcionamiento_pantalla_sampler.json` y, para medidas y colores, `pdfs/visuales.pdf`.

**Memoria**

| # | Cambio | Ahorro |
|---|---|---|
| 1 | Un audio en edición dura como máximo 24 s. El bucle general sigue durando 60 s. | Buffers de edición: de 60 s a 24 s |
| 2 | Audios, edición y mezcla en `int16_t` (16 bits) en vez de `float`. La mezcla se satura al sumar. | La mitad de cada buffer |
| 3 | Frecuencia de muestreo de 48 kHz a 32 kHz. | Un tercio de cada buffer |
| 4 | Se graba directo en la memoria del modo editar, sin copiar. | 1,15 MB y la copia al pasar a editar |
| 5 | Pantalla con paleta de 256 colores (1 byte por píxel). | 75 KB |

La SDRAM pasa de **36,3 MB a 7,3 MB** (de 54 % a 11 %). La imagen de la pantalla ahora cabe en la memoria interna, que es más rápida, por eso la SRAM sube de 91 KB a 169 KB (33 %).

Consecuencias:

- A 32 kHz el sonido llega hasta 16 kHz. El pasa bajos de Filtro ahora llega hasta 14 kHz.
- `mezcla.wav` ahora es de 16 bits a 32 kHz (3,8 MB). Una mezcla grabada con la versión anterior se reemplaza por una vacía.
- La flash quedó al 99,97 % con `-O2`. Se compila con `-Os` (optimizar tamaño) y queda en 97,2 %.

**Visuales**

| Elemento | Antes | Ahora |
|---|---|---|
| Colores de los efectos | Aproximados | Los del JSON (`#F04455`, `#83D64A`, …). Filtro no está en el JSON y queda rosado. |
| Nombres de los efectos | `ASCENSO`, `PULSACION`… | `Ascenso`, `Pulsacion`… en el color del efecto |
| Textos de estado | `NEUTRO`, `GRABANDO`, `EDITAR...` | `neutro`, `Grabando`, `editar...`, `guardado` |
| Durante la reproducción | `REPRODUCIENDO` | `neutro` (el JSON lo llama "Neutro / reproducción") |
| Líneas | Separadas 40 px, al centro | Juntas (19 px), como en el PDF |
| Esfera de grabación | 60 puntos blancos que giran | Anillos de colores; crece hasta el segundo 2 y se achica hasta 00:00 |
| Edición | Con un círculo extra para el audio nuevo | Solo la composición de las 3 líneas, del color del efecto |
| Guardando | Texto `GUARDANDO` | Sin texto, solo el contador |

**Diferencias que quedan entre el JSON, el PDF y el README**

1. El JSON tiene 8 efectos; el dispositivo tiene 9 porque se agregó Filtro.
2. El JSON escribe `neutro`, `editar...` y `guardado` en minúscula, pero `Grabando` con mayúscula. El PDF usa `Editar...` y `Guardado`. Se siguió el JSON.
3. El JSON deja para después la velocidad de desplazamiento, los diámetros, la separación, la animación de inicio, la esfera, el reparto entre líneas y qué mostrar con 60/60. Se usaron los valores de arriba y los de "Valores elegidos sin especificación".
4. La tabla de colores del README (*Identificación de efectos*) dice "Naranjo", "Celeste"… pero no tiene los códigos del JSON.

