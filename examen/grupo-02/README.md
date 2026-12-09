# grupo-02

<p align="center">
  <img src="./animaciones/figuras.gif" alt="figuras" />
</p>

<h1 align="center">Lenguaje que existe solo cuando nos encontramos</h1>

## Integrantes y roles
+ ***Antonia Loch*** @antoloch

    Participó en todas las etapas del proyecto: desde la idea y el diseño, hasta el montaje y las pruebas finales. Estuvo a cargo del diseño y construcción de la carcasa, y apoyó el desarrollo del código y la resolución de problemas durante todo el proceso.
    
+ ***Anais Marschhausen*** @anaisbmg

    Participó en todas las etapas del proyecto: desde la idea y el diseño, hasta el montaje y las pruebas finales. Estuvo a cargo del diseño y construcción de la carcasa, y apoyó el desarrollo del código y la resolución de problemas durante todo el proceso.
    
+ ***Carla Nuñez*** @ccarlabelenn

    Participó en todas las etapas del proyecto: desde la idea y el diseño, hasta el montaje y las pruebas finales. Lideró el desarrollo del código y la resolución de problemas técnicos, además de colaborar en la carcasa y el armado del proyecto. 
      
+ ***Hugo Montoya*** @hugomontoya

    Colaboración inicial: conversación del proyecto y esquemático

## Descripción conceptual del proyecto

Hoy en día vivimos hiperconectados, pero cada vez tenemos menos momentos de encuentro real, nos estamos olvidando de cómo empezar una charla con un desconocido. Este proyecto busca volver a lo básico, conectar antes de las palabras, a través de los gestos y la escucha. Acá, los botones y los sonidos funcionan como un lenguaje previo al habla, un espacio de prueba donde la máquina no guarda memoria, pero lo que queda es el cambio en las personas.

La propuesta consiste en dos objetos separados, por una parte tenemos un teclado con cuatro botones con sonido digital y en el otro lado tenemos un micrófono con sonido humano, que invita a dos personas a interactuar usando distintos sonidos y de distintas formas. Cuando se juntan que logran armar una melodía que nadie podría hacer por su cuenta. Al mezclarse ambos sonidos, el sistema los transforma en vivo en una figura visual única e irrepetible, que es el reflejo exacto de ese encuentro.

La idea es poner el foco en ese primer contacto humano, usando la tecnología solo como una excusa para acercarnos. Es una experiencia que te obliga a colaborar: no se puede completar en soledad y el resultado solo existe si los dos participan. En una época donde todo se graba, se archiva y se sube a las redes, proponemos una pequeña rebeldía, **una tecnología con amnesia**. Al no quedar ningún registro, lo que pasa ahí es totalmente privado y pasajero. Ese instante les pertenece solo a esas dos personas, convirtiendo un momento fugaz en el inicio de un vínculo real.

## Descripción técnica del proyecto

### 1. Resumen

El sistema es una instalación interactiva para dos personas: una pulsa cuatro botones (cada uno dispara un audio) y la otra habla a un micrófono. Solo cuando ambas interacciones ocurren a la vez, el audio del botón y la voz se **fusionan** en un sonido nuevo que sale por el parlante. El firmware está escrito en **C con el Pico SDK 2.3.1** (toolchain 15_2_Rel1, C11) para una **Raspberry Pi Pico 2 W**. La salida de audio es digital (I2S, 16 bits) mediante el bloque **PIO**, hacia un DAC PCM5102A. Los datos de la visualización viajan por USB serial a un sketch de **p5.js**.

```
Botones (GP2–GP5) ─┐
                   ├─► Núcleo 1: audio_muestra() ─► FIFO del PIO ─► I2S ─► PCM5102A ─► PAM8403 ─► Parlante
MAX4466 (GP26/ADC) ┘          │
                              └─► buffer de la figura ─► Núcleo 0 ─► USB serial ─► p5.js
```

### 2. Hardware y conexiones

| Componente | Señal | Pin de la Pico |
| :--- | :--- | :--- |
| 4 botones (A1–A4) | Entrada con pull-up interno, activa en bajo | GPIO 2, 3, 4, 5 (el otro extremo a GND) |
| Micrófono MAX4466 | Salida analógica → ADC0 (12 bits) | GPIO 26 |
| DAC PCM5102A | BCK (reloj de bit) | GPIO 16 |
| | LRCK (reloj de canal), pin siguiente a BCK | GPIO 17 |
| | DIN (datos) | GPIO 18 |
| | SCK, FMT, FLT, DEMP | GND (SCK a GND hace que el DAC genere su reloj interno) |
| | XSMT | 3,3 V (si queda en bajo, el DAC permanece en silencio) |
| Amplificador PAM8403 + parlante | Recibe la salida de línea del DAC | Según el montaje |

El mismo valor de muestra se envía a los canales izquierdo y derecho (salida mono). Además, al inicio se activa el pin WL_GPIO1 del chip CYW43 (`cyw43_arch_gpio_put(1, 1)`), que fuerza el modo PWM del regulador de la placa para reducir el ruido de alimentación sobre el ADC y el amplificador. Por eso se enlaza `pico_cyw43_arch_none`.

### 3. Arquitectura del firmware

| Núcleo | Tarea | Detalle |
| :--- | :--- | :--- |
| **Núcleo 1** | Generar audio sin parar | `core1_audio()` llama a `audio_muestra()` y entrega la muestra al FIFO del PIO con `pio_sm_put_blocking()`. Esa llamada espera a que el DAC pida la siguiente muestra, así el ritmo queda fijado por el reloj I2S (exactamente 16 kHz) y no por un temporizador de software. |
| **Núcleo 0** | Inicialización y comunicación | Configura GPIO, ADC y PIO, lanza el núcleo 1 y envía por USB serial (≈30 veces por segundo) el estado para p5.js, o el texto de diagnóstico si `MODO_DIAGNOSTICO` es 1. |

Las variables compartidas (`g_boton`, `g_nivel`, `g_amp`, `g_env_out`, `g_scope`) son `volatile`. Cada una la escribe un solo núcleo y la lee el otro, sin bloqueos, lo cual es suficiente para datos de visualización. El envío por USB no interfiere con el audio porque este corre en otro núcleo y su temporización la marca el hardware.

### 4. Salida de audio I2S con PIO

El programa `i2s.pio` implementa I2S estándar con 2 pines de *side-set* (BCK y LRCK) y un pin de salida (DIN). Cada palabra de 32 bits del FIFO contiene `[canal 1 (16 bits) | canal 2 (16 bits)]`, con el bit más significativo primero (*autopull* de 32 bits).

| Parámetro | Valor |
| :--- | :--- |
| Frecuencia de muestreo (LRCK) | 16 000 Hz |
| Bits por cuadro | 32 (16 por canal) |
| Reloj de bit (BCK) | 16 000 × 32 = 512 kHz |
| Reloj del PIO | 16 000 × 64 = 1,024 MHz (2 ciclos de PIO por bit) |
| Divisor de reloj | `clk_sys / (SAMPLE_RATE × 64)` = 146,484375 con `clk_sys` = 150 MHz |
| FIFO | Unido en TX: 8 cuadros ≈ 0,5 ms de colchón |

El programa se carga con `pio_claim_free_sm_and_add_program()`, que elige un PIO con espacio libre, porque el chip Wi-Fi también usa uno. El archivo `i2s.pio.h` lo genera CMake con `pico_generate_pio_header()`.

### 5. Audios grabados

Los cuatro audios originales son WAV estéreo de 44,1 kHz y 16 bits (36 s, 26 s, 36 s y 36 s). El script `convertir_audios.py` los prepara para la flash:

1. Mezcla a **mono**.
2. Recorta el silencio del inicio y del final (umbral de amplitud 0,001), para que suenen apenas se pulsa el botón y el bucle no tenga pausas.
3. Quita el offset DC.
4. Remuestrea a **8 kHz** con `resample_poly` (filtro polifásico, incluye anti-aliasing).
5. Normaliza el pico a 0,95.
6. Cuantiza a **8 bits sin signo** con *dither* triangular, y aplica un fade de 2 ms en los extremos (evita clicks al repetir).

El resultado es `audio_data.h`: un arreglo `static const uint8_t AUDIO_DATA[]` de 1 023 937 muestras (≈1 MB) más las tablas `CLIP_OFFSET` y `CLIP_LEN`, que quedan en la flash del microcontrolador (de 4 MB).

| Botón | Archivo | Muestras | Duración a 8 kHz |
| :--- | :--- | ---: | ---: |
| A1 | a.wav | 277 566 | 34,7 s |
| A2 | b.wav | 187 516 | 23,4 s |
| A3 | c.wav | 277 034 | 34,6 s |
| A4 | d.wav | 281 821 | 35,2 s |

Los audios están a 8 kHz y el motor funciona a 16 kHz. La reproducción avanza en **punto fijo Q8** a `RATE_BASE = 128` (media muestra del clip por cada muestra de salida) con **interpolación lineal**. Casi toda la energía de los audios está bajo 1,3 kHz, así que los 8 kHz no limitan el resultado.

### 6. Procesamiento de cada muestra (`audio_muestra`)

Se ejecuta 16 000 veces por segundo, es decir, con un presupuesto de 62,5 µs por muestra.

**6.1 Botones.** Se leen todos los pines de una vez (`gpio_get_all`). Si hay varios pulsados, gana el de menor número. Una pulsación se confirma tras 53 muestras (≈3,3 ms), lo que descarta picos de ruido eléctrico en los pines (el contador `g_glitch` cuenta los rechazados). Soltar se confirma tras 160 muestras (10 ms, antirrebote). Si se cambia de botón sin soltar, el clip anterior se apaga con una rampa antes de arrancar el nuevo, para evitar clicks.

**6.2 Micrófono.** Se promedian 4 lecturas del ADC por muestra (≈2 µs por conversión según la especificación del ADC, unos 8 µs en total) para bajar el ruido. El nivel DC se estima con un filtro de un polo (constante de tiempo ≈128 ms) y se resta, de modo que la voz queda con signo y conserva sus 12 bits (±2048). Además se calcula una envolvente de la voz (ataque ≈0,5 ms, liberación ≈32 ms).

**6.3 Nivel de voz y anti-acople.** Cada ventana de 20 ms (320 muestras) se mide la amplitud pico a pico del ADC. Para no confundir el sonido del propio parlante con voz, se resta `out_avg × ANTI_ACOPLE_K`, donde `out_avg` es el promedio suavizado del pico de salida. Con la amplitud resultante se asigna el nivel de distorsión:

| Nivel | Amplitud (cuentas del ADC) | Equivalente a 3,3 V | Tratamiento |
| :--- | :--- | :--- | :--- |
| 0 | ≤ 350 | ≈ 0,28 V | Sin voz (clip limpio, parlante en silencio) |
| 1 | > 350 | ≈ 0,28 V | Saturación suave |
| 2 | > 650 | ≈ 0,52 V | Recorte duro |
| 3 | > 1000 | ≈ 0,81 V | Reducción de bits y de muestras |

El nivel sube de inmediato, pero para bajar espera 10 ventanas (200 ms), así las pausas entre sílabas no cortan el sonido.

**6.4 Regla del par y envolventes.** El parlante suena solo si hay botón **y** voz (`BOTON_SUENA_SOLO = 0`, `VOZ_SOLA_SUENA = 0`). Tres envolventes de 0 a 256 (clip, voz y salida) suavizan los cambios: suben en ≈1 ms y bajan en ≈16 ms. Por eso al soltar o callar el sonido se apaga sin clicks. Con ello se implementa la idea de que, si falta uno de los dos participantes, no hay sonido.

**6.5 Fusión.** La voz (`vs = v12 × VOZ_GANANCIA × env / 4096`) se suma al clip **antes** de distorsionar, de modo que ambos pasan juntos por la misma no linealidad y se mezclan sus armónicos. Los tratamientos son:

- **Nivel 1:** saturación suave cúbica, `y = x(3·128² − x²) / (2·128²)`, con la entrada amplificada 1,5 veces y limitada a ±128.
- **Nivel 2:** recorte duro a ±80, amplificado 1,5 veces.
- **Nivel 3:** *bitcrusher*, con 4 bits de resolución y retención de muestra cada 2 (8 kHz efectivos).

Además, el tono del clip sube hasta un 37 % cuanto más fuerte y más alto es el nivel de la voz (*pitch bend*). Al resultado distorsionado se le suma un término de **modulación en anillo** entre clip y voz, `(clip × voz) / 256`, que produce un timbre que ninguna de las dos fuentes tiene por separado.

**6.6 Salida.** Un filtro pasa-bajos de un polo (coeficiente 3/4, corte ≈3,5 kHz) suaviza los bordes de la distorsión. La señal, limitada a ±127, se multiplica por la envolvente de salida (máximo ±32 512, la escala completa de 16 bits) y se atenúa con `VOLUMEN_SHIFT = 2` (−12 dB) para no saturar el amplificador. Esa muestra de 16 bits se duplica en los canales L y R.

### 7. Del concepto a la implementación

| Concepto | Implementación |
| :--- | :--- |
| **Par** (dos personas) | Sonido solo con botón + voz; si falta uno, hay figura pero el parlante queda en silencio |
| **Dualidad** (fusión) | Mezcla previa a la distorsión, *pitch bend* por voz y modulación en anillo |
| **Tres niveles** de distorsión | Niveles 1–3 según la amplitud de la voz, con histéresis |
| **Unión** (lo que se deja ir, se va) | Rampas de envolvente: al soltar o callar el sonido se detiene en ≈16 ms |
| **Sin memoria** | La voz no se graba: se procesa muestra a muestra. Solo existe una ventana circular de 256 muestras (16 ms) que se sobrescribe constantemente y se usa para dibujar |
| **Visualizar** | La mezcla se envía por USB serial a p5.js |

### 8. Comunicación con p5.js

El núcleo 0 envía por USB (CDC) una línea de texto unas 30 veces por segundo:

```
D,boton,nivel,amplitud,envSalida,w0,w1,...,w63
```

- `boton` (0–4), `nivel` (0–3), `amplitud` (voz efectiva en cuentas del ADC), `envSalida` (0–256, qué tanto suena el parlante).
- `w0…w63`: 64 puntos de la mezcla (valores 0–255, centrados en 128), tomados cada 4 muestras sobre los últimos 16 ms. Se copian primero a un arreglo local para que la figura no cambie mientras se imprime.

El sketch de p5.js lee el puerto con la API Web Serial (Chrome o Edge) y dibuja curvas polares con esos 64 puntos. Cuando `envSalida` es bajo (solo participa una persona), la figura se muestra tenue y sin sonido.

### 9. Compilación y parámetros ajustables

El `CMakeLists.txt` construye el ejecutable `examen-v02` para la placa `pico2_w`, genera `i2s.pio.h` y enlaza `pico_stdlib`, `hardware_adc`, `hardware_pio`, `pico_multicore` y `pico_cyw43_arch_none`. La salida USB está activada y la UART, desactivada.

| Constante (`main.c`) | Valor | Función |
| :--- | :--- | :--- |
| `SAMPLE_RATE` | 16000 | Frecuencia de muestreo del motor y del DAC |
| `UMBRAL_VOZ`, `NIVEL_DIST_2`, `NIVEL_DIST_3` | 350, 650, 1000 | Umbrales de los niveles de voz |
| `HOLD_VENTANAS` | 10 | Sostén entre sílabas (200 ms) |
| `ANTI_ACOPLE_K` | 3 | Cuánto se descuenta del sonido propio del parlante |
| `VOZ_GANANCIA` | 2 | Peso de la voz en la mezcla |
| `SUAVIZADO` | 3 | Filtro pasa-bajos final (4 = sin filtro) |
| `PITCH_BEND_SHIFT` | 10 | Cuánto sube el tono del clip al hablar fuerte |
| `VOLUMEN_SHIFT` | 2 | Atenuación digital hacia el DAC (−12 dB) |
| `MODO_DIAGNOSTICO` | 0 | 1 = imprime ruido del micrófono, nivel y pulsos falsos para calibrar |

### 10. Decisiones de diseño y limitaciones

- **Evolución PWM → I2S.** La primera versión (respaldada en `main_pwm_original_c.bak`) generaba el audio por PWM de 8 bits en GPIO 15, con una interrupción de temporizador a 16 kHz. Pasar al DAC I2S da resolución de 16 bits, elimina la portadora de PWM que había que filtrar y fija el ritmo de muestreo por hardware.
- **Dependencia de la ganancia del micrófono.** Los umbrales de voz dependen de cuánto se abra el trimmer del MAX4466 y de la distancia a la boca. Hay que calibrarlos con `MODO_DIAGNOSTICO`.
- **Acople acústico.** Como la voz forma parte del sonido que sale por el parlante, existe un lazo micrófono → parlante → micrófono. El código lo mitiga (anti-acople, sostén, filtro pasa-bajos) pero no lo elimina: se necesita separar físicamente micrófono y parlante y no abusar del volumen.
- **Ancho de banda.** Los clips se almacenan a 8 kHz (hasta 4 kHz de ancho de banda), suficiente porque su energía está bajo 1,3 kHz.
- **Parámetros empíricos.** Los valores de la tabla de la sección 9 se ajustaron probando en el montaje real y pueden requerir cambios con otro micrófono o parlante.

## Descripción del proceso de desarrollo

Partimos del proyecto 3, que fue nuestro gran avance de propuesta y el primer paso hacia este trabajo final. Desde ahí, el desarrollo tuvo cuatro etapas:

**1. Idea y referentes.** Buscamos referentes y fuimos afinando la propuesta. Durante las clases hicimos lluvias de ideas sobre lo que se podía lograr y las cosas que había que descartar.

**2. Materiales y sonidos.** En la semana de avances nos enfocamos en comprar los materiales y armamos el Excel con la lista. Grabamos notas de guitarra, pero no era lo que queríamos, así que, a partir de lo que nos recomendó Aarón, creamos nuestras propias melodías de piano en GarageBand.

**3. Código, conexiones y carcasa.** Empezamos el código de a poco y probamos las conexiones en protoboard. Al mismo tiempo, diseñamos la carcasa en 3D y la imprimimos para hacer pruebas de ajuste. Cerca del examen tuvimos que conectar el código con los audios, y la voz saturaba el sonido. Lo resolvimos simplificando el micrófono para que solo detecte si hay voz y con qué intensidad.

**3. Visuales en p5.js.** Después de definir el sonido, pasamos a las visuales. En p5.js hicimos una previsualización en el computador con los 4 audios que ya habíamos grabado, uno para cada uno de los 4 botones, para ver cómo se verían las figuras y cómo reaccionaban a las notas.

**4. Integración y documentación.** El domingo 06-12-2026 logramos que todo funcionara junto: conexiones, código y visuales. Los días previos al examen nos enfocamos en terminar el README y las carcasas finales.

En las fotos se ve parte de este proceso: el modelado 3D, las pruebas de conexiones y código, y la impresión de la carcasa.

<table align="center">
  <tr>
    <td align="center" width="33%">
      <img src="imagenes/proceso1.jpg" width="100%"><br>
      <sub>Modelado 3D del proyecto final</sub>
    </td>
    <td align="center" width="33%">
      <img src="imagenes/proceso2.jpg" width="100%"><br>
      <sub>Pruebas de conexiones y código</sub>
    </td>
    <td align="center" width="33%">
      <img src="imagenes/proceso3.jpg" width="100%"><br>
      <sub>Impresión y pruebas de modelado 3D</sub>
    </td>
  </tr>
</table>

<p align="center">
  <img src="imagenes/foto3dcarcasa.png" width="40%"><br>
  <sub>Modelado 3D de las piezas finales</sub>
</p>


## Diagramas de flujo

![diagramaexamen](imagenes/diagramaexamen.png)
## Bajada de la visualización

La visualización final está compuesta por cuatro figuras, de un color representante del grupo, cada una con su propio color y forma. Ninguna es igual a otra, pero todas componen el proyecto. Esa es la lógica de todo el proyecto, así como un sonido digital y una voz humana forman algo que no podría haber creado por separado, estas cuatro figuras conviven y construyen una visualización.

Decidimos que cada figura representa a un integrante del equipo. Somos cuatro personas distintas, durante el desarrollo del proyecto, compartimos frustraciones, tomamos decisiones y nos hicimos cargo de los errores juntos. Al igual que en referentes como Patatap, donde cada tecla tiene su propia animación y sonido, aquí cada una aporta su propia voz a un resultado colectivo.

Nuestro proyecto trabaja bajo la amnesia de cómo las figuras aparecen y desaparecen sin dejar registro. Pero al terminar este trabajo, quedaron los lazos que creamos entre nosotros, lo que esperamos que pase con las personas que interactúen con la instalación, es la prueba viviente que el proyecto cumple lo que propone.

## Pseudocódigo

**Inicio**

```cpp
disponible proyector
disponible parlante
disponible botón A1, A2, A3 y A4
//sonido digital
disponible micrófono
//sonido humano

//mínimo y máximo de 2 personas
//no existe memoria, no se guarda el sonido

estado = activo
```
**Intervenir**

```cpp
cada persona se ubica frente a un objeto

//las personas deben conversar y decidir juntas qué boton pulsar y que decir en el micrófono  
//generando una interacción humana, con la máquina como medio

Si solo hay una persona participando
la máquina no reaccionara 
//así queda claro que la experiencia no se puede completar sola 
```
**Intervenir** 

```cpp
Presionar botones de A (a1, a2, a3, a4)
Hablar en el micrófono 

Si se presiona un botón de a
Se reproducirá un sonido digital predeterminado
    
Si se habla por el micrófono
Se reproducirá el sonido humano

//cada botón tiene un sonido predeterminado dentro del rango
//el micrófono capta la intensidad de la voz de la persona 
//así se genera nuevas características para la visualización en común
```

**Dualidad** 

```cpp
Si A da sonido y el micrófono da sonido al mismo tiempo
se reproduce el sonido A con las caracteristicas del micrófono
generando una nueva visualización

Se transmite el sonido por el parlante

//ninguna persona podría haber creado esta vizualización por separado
```
**Visualizar**

```cpp
Los sonidos generados se proyectan en forma de figuras de las características entregadas


//la figura cambia según el sonido de los botones y la intensidad del micrófono
//Así la figura creada es única y representa el encuentro de las dos personas
//Figura de botones y el micrófono fusionadas
```
**Unión**

```cpp
Si las personas dejan de pulsar o de hablar
se detiene el sonido

//no se guarda nada, lo que ocurrió solo le pertenece a las personas de ese instante
//lo que se deja ir, se va, pero antes se convierte en una relación e interacción nueva
//cada figura es distinta
```

## Esquemático  
![esquematicoexamen](imagenes/esquematicoexamen.jpg)

## Lista de materiales
| Material | Proveedor | Precio unitario | Enlace | Cantidad grupo-02 | Cantidad total | Precio total |  
|---|---|---:|---|---:|---:|---:|
| raspberry pi pico 2w | MCI Electronics | $14.990 | [Comprar](https://mcielectronics.cl/shop/product/raspberry-pi-pico-2-w-con-headers/) | 1 | 1 | $14.990 |
| cable micro usb | Mechatronic Store | $2.190 | [Comprar](https://www.mechatronicstore.cl/cable-micro-usb-de-datos/) | 1 | 1 | $2.190 | 
| protoboard | Mechatronic Store | $3.790 | [Comprar](https://www.mechatronicstore.cl/breadboard-830-puntos-mb102/) | 4 | 4 | $15.160| 
| parlante | Afel | $3.000 | [Comprar](https://afel.cl/products/mini-parlante-altavoz-de-3w) | 1 | 1 | $3.000 | 
| boton pulsador | Afel | $100 | [Comprar](https://afel.cl/products/boton-tactil-tapa-12x12x7-3-interruptor) | 5 | 5 | $500 |
| Proyector | Mercado Libre | $35.450 | [Comprar](https://www.mercadolibre.cl/proyector-android-h300p-philco-usb-hdmi-smart-4k-compatible-con-audio-video-imagen-textos/p/MLC61688106?p) | 1 | 1 | $48.499 | 
| cables dupont macho-macho (pack 20) | Afel | $1.000 | [Comprar](https://afel.cl/products/pack-20-cables-de-conexion-macho-macho) | 1 | 1 | $1.000 | 
| cables dupont macho-hembra (pack 20) | Afel | $1.000 | [Comprar](https://afel.cl/products/pack-20-cables-de-conexion-macho-hembra) | 1 | 1 | $1.000 |
| cables dupont hembra-hembra (pack 20) | Afel | $1.000 | [Comprar](https://afel.cl/products/pack-20-cables-de-conexion-hembra-hembra) | 1 | 1 | $1.000 | 
| cables caiman a dupont macho (kit 10) | Afel | $2.500 | [Comprar](https://afel.cl/products/kit-10-cables-caiman-a-dupont-macho) | 1 | 1 | $2.500| 
| micrófono MAX4466 | Afel | $2.990 | [Comprar](https://afel.cl/products/modulo-microfono-amplificador-max4466) | 1 | 1 | $2.990 | 
| acrílico | Sodimac | $15.000 | [Comprar](https://norglas.cl/?srsltid=AY6E962ENhAJjkmaPLsx7MtpS95zZKCVaiMqpRLO8RY6cOnRgUGE66eT) | 1 | 1 | $15.000|
| Amplificador PAM8403 3w x 2 con Potenciometro | Afel | $2.500 | [Comprar](https://afel.cl/products/amplificador-pam8403-3w-x-2-con-potenciometro/) | 1 | 1 | $2.500 |
| Impresión 3D para soporte Láser | LID - UDP | — | — | — | — | $0 |

 total: $110.329 

 ## Origen de los materiales

- **Raspberry Pi Pico 2 W:** prestada por el LID.
- **Cable micro USB:** comprado por el grupo.
- **Protoboards:** aportadas por cada integrante del grupo.
- **Parlante:** aportado por el grupo.
- **Botones pulsadores:** comprados por el grupo.
- **Proyector:** prestado gracias a Renata Arévalo.
- **Cables:** comprados por el grupo.
  - Pack de 20 cables dupont macho-macho
  - Pack de 20 cables dupont macho-hembra
  - Pack de 20 cables dupont hembra-hembra
  - Kit de 10 cables caimán a dupont macho
- **Micrófono MAX4466:** comprado por el grupo.
- **Acrílico:** comprado por Camila Ramírez.
- **Amplificador PAM8403:** comprado por el grupo.
- **Impresión 3D del soporte láser:** realizada gracias al LID.

## Horas de trabajo

El proyecto 3 fue nuestro gran avance de propuesta y nos dio un primer paso para el trabajo final.

Después de eso, buscamos referentes y trabajamos en mejorar la idea del proyecto. Durante las clases avanzamos con lluvias de ideas sobre lo que se podría lograr y las cosas que había que descartar. También empezamos el código de a poco.

En la semana de avances nos enfocamos en la compra de los materiales que necesitábamos y armamos el Excel. Luego volvimos al código y comenzamos el README.

El domingo 06-12-2026 logramos que todo funcionara: las conexiones, el código y el proyecto en general, y ya teníamos los modelados de las partes de la carcasa. Los días previos al examen nos enfocamos en terminar el README con lo que nos faltaba.

## Uso de IA

**claude**

| Etapa | Prompt Utilizado | Avance / Resultado en el Proyecto |
| :--- | :--- | :--- |
| **1. Revisión del código base** | *"Me podrías ayudar a revisar este código"* (sintetizador con 4 botones, micrófono MAX4466 y salida PWM a un PAM8403). | Detección de un desbordamiento en el cálculo de `freq_fusionada` (suma de `uint32_t` con un `int` negativo), de un `printf` que cortaba el audio dentro del lazo de muestreo y del centro fijo del ADC en 2048. |
| **2. Audios y hardware real** | *"Tenemos Raspberry Pi Pico 2 W, micrófono MAX4466 y amplificador PAM8403. Quiero que cada uno de mis cuatro botones tenga un audio que hicimos."* | Diseño para guardar los audios en la flash y reproducirlos por PWM con una interrupción de temporizador. Corrección de dos errores previos: el GPIO23 no sirve en la Pico 2 W y el regulador se controla desde el chip CYW43. |
| **3. Del pseudocódigo a las reglas** | *"Tengo un pseudocódigo, ¿quieres verlo?"* (Intervenir, Par, Dualidad, Visualizar, Unión). | Traducción del concepto a lógica de programa: dos personas (botones y micrófono), sonido solo con el par, sin memoria, tres niveles de distorsión según el volumen de la voz y visualización enviada por USB serial. |
| **4. Conversión de audios y visualización** | *"En p5 queremos hacer la visualización, te doy los audios, explícame paso a paso cómo cargar el script."* | Script en Python que convierte los 4 WAV (estéreo, 44,1 kHz) a mono, 8 kHz y 8 bits en `audio_data.h` (~1 MB de flash), firmware completo en C (Pico SDK) y sketch de p5.js que lee el puerto con Web Serial. |
| **5. Errores de VS Code y CMake** | *"No se encuentra main.c en compile_commands.json"*, *"ninja: error: loading build.ninja"* y *"CMake Error: Parse error"*. | Diferenciar avisos del editor de errores reales y corregir el `CMakeLists.txt`: nombres de proyecto que no coincidían (`examen-v01` / `examen-v02`), una palabra suelta del bloque de código y comentarios sin `#`. |
| **6. Fusión voz y sonido** | *"Me gustaría que la voz y el sonido se fusionaran mejor, se escuchan muchos pitidos y acople."* | Mezcla de voz y clip antes de distorsionar, tono del clip modulado por el volumen de la voz, modulación en anillo y un anti-acople que descuenta lo que el micrófono recoge del propio parlante. |
| **7. Retraso al pulsar y voz robótica** | *"Los botones tienen un delay, queremos que suenen apenas se presionan. El micrófono suena demasiado robótico, ¿hay algún filtro o ajuste?"* | Hallazgo de que los audios empezaban con 0,8 a 1,7 s de silencio (recortado en el conversor). Lectura de botones dentro de la interrupción, motor a 16 kHz con interpolación lineal, voz con resolución de 12 bits y filtro pasa-bajos. |
| **8. Regla del par y ruido eléctrico** | *"Los botones suenan sin el micrófono y eso no debe pasar. El parlante suena sin apretar nada, mi teoría es que recibe ruido eléctrico de la misma Raspberry."* | Sonido solo con botón y voz a la vez, confirmación de 3 ms al pulsar para rechazar picos de ruido en los pines y modo de diagnóstico por serial (`ruido_micro`, `pulsos_falsos`). |
| **9. Cableado y seguridad** | *"Hice conexiones y se calentó el micrófono y la Raspberry, ¿podrías ayudarme con las conexiones de todo?"* | Tabla de conexiones por número de pin (micrófono, 4 botones, PAM8403 y parlante) y protocolo de prueba por pasos, con revisión de cortocircuito y polaridad antes de encender. |
| **10. Salida mono y filtro de entrada** | *"Lo usaremos mono y este tiene LOUT y ROUT"*, *"Lo desconecté, dejó de sonar, lo conecto y suena muy feo, tengo un 104 y una resistencia de 470"*. | Parlante solo en LOUT, `INPUT R` a GND y filtro RC (470 Ω + condensador 104) entre GP15 y la entrada del PAM8403 para quitar la portadora PWM. |
| **11. Pitidos y acople** | *"Suena robótico, se acopla y nada que ver con lo que queremos. Debe sonar solo cuando se habla y se aprietan los botones, y sonar limpio."* | Análisis de los videos de prueba: aparecen tonos puros y fijos (3,3 a 3,5 kHz) que no existen en los audios originales, típicos de un pitido de acople. Propuesta de un modo donde la voz controla el audio del botón sin salir por el parlante *(en pruebas)*. |

**gemini**

## Uso de IA
| Etapa | Prompt Utilizado | Avance / Resultado en el Proyecto |
| :--- | :--- | :--- |
| **1. Flasheo y prueba de estados en placa** | *"No accessible RP-series devices in BOOTSEL mode were found... mira como funciona"* | Resolución de la carga mediante `picotool` en modo `BOOTSEL` (`RP2350`) y validación en tiempo real por monitor serie (`screen`) de los estados de reposo, participación individual (`1 PERSONA`) y encuentro simultáneo (`PAR ACTIVO`). |
| **2. Síntesis de timbres y distorsión vocal** | *"Queremos evaluar el sonido, cada botón debería tener un sonido"* | Implementación de síntesis de audio por PWM a $20\text{ kHz}$ en `GP15` con 4 formas de onda distintas (`A1`: senoidal $220\text{ Hz}$, `A2`: triangular $294\text{ Hz}$, `A3`: sierra $330\text{ Hz}$, `A4`: cuadrada $440\text{ Hz}$) fusionadas con 3 niveles de distorsión modulados por la amplitud del micrófono `MAX4466`. |
| **3. Conexión segura del amplificador y parlante** | *"Quiero reproducir sonido en un parlante pasivo y tengo un Amplificador PAM8403 3W x 2 con potenciómetro... mira tengo este me puedes ayudar a conectarlo y que no haga cortocircuito y tengo este parlante / ¿cuál es este solo me sale 3.3?"* | Mapeo columna por columna en la protoboard para evitar cortocircuitos: identificación del pin `VBUS` ($5\text{ V}$) en la esquina superior derecha de la Pico 2 W, entrada de señal en `GP15` (`L`) y conexión en puente `lout +/-` hacia el parlante pasivo de $8\,\Omega / 1\text{ W}$. |


## Aprendizajes 
- **Tolerancia a la frustración** aprendimos que no todo salió o saldrá como lo planeamos, y que en el avance, debemos ir resolviendo sobre la marcha, si nos dejábamos llevar por la frustración no hubiéramos podido sacar el proyecto adelante, tanto para este o para la vida

- **Toma de decisiones** entendemos como influye la necesidad y capacidad de priorizar, al priorizar ganamos tiempo para concentramos en lo que humanamente consideramos más importante 

- **Responsabilidad** debemos y aprendimos a hacernos cargo de nuestras decisiones y también que cada una de estas puede repercutir en el equipo

***Equivocarse o fallar esta bien y esto es parte del proceso***

## Dificultades 
- Durante los primeros días del proyecto, **la Raspberry no encendía**. Nos preocupamos porque pensamos que la habíamos echado a perder, así que compramos otro cable para conectarla, pero ese no era el problema. Después de investigar, creímos que el led debía estar siempre encendido, pero no era así, y además el computador la detectaba sin problemas. Aprendimos que conviene probar primero antes de volvernos locas buscando una solución. 

- Teníamos en mente y grabamos unas **notas de guitarra**, al presentarlas, decidimos que no era lo que realmente queríamos para nuestro proyecto, así que buscamos y preguntamos cómo podríamos generar melodías propias, así Aaron Montoya nos habló sobre patatap y garageband, así fuimos  probando distintos sonidos propios desde garageband y patatap nos ayudó abrir un poco más la mente sobre las figuras

- Cerca del exámen, nuestro código ya funcionaba, pero **necesitábamos conectarlo con los audios** que habíamos realizado. El audio se escuchaba muy saturado y no se escuchaba la melodía que habíamos grabado. Fue difícil, porque no sabíamos cuál era el problema, así que decidimos ordenarlo y volver a revisarlo con la mente fresca. Finalmente, según nosotras, el problema era que el sistema transmitía demasiados sonidos y demasiada información, ya que la voz tiene matices y no es un sonido continuo. Lo simplificamos para que solo detecte si hay voz o no, junto a la intensidad, y ese fue el último cambio que le hicimos al proyecto. Esta experiencia nos enseñó a que, cuando algo no está saliendo bien, tenemos que hacernos cargo, por muy encima de la fecha de entrega que estemos.


## Referentes
<p align="center">
  <img src="imagenes/benlaposky.png" alt="benlaposky" width="400">
</p>

[Ben Laposky](https://computer-arts-society.com/casarchive/computerartsthesis/index115.html) en 1950, es un generador de ondas con una cámara, el cual Laposky manipulaba las ondas, creando abstracciones electronicas. Lo tomamos como referente ya que fue uno de los primeros casos de electrónica analógica.

<p align="center">
  <img src="imagenes/colloquyofmobiles.png" alt="colloquyofmobiles" width="400">
</p>

[Colloquy of Mobiles, Gordon Pask](https://zkm.de/en/artworks/the-colloquy-of-mobiles) en 1968, comunicación entre luz y sonido, que se satisfacen entre sí, hablando entre ellas y con las personas de alrededor.

<p align="center">
  <img src="imagenes/sam.png" alt="sam" width="400">
</p>

[SAM, Edward Ihnnatowicz](https://laboralcentrodearte.org/es/obras-y-proyectos/sam-sound-activated-mobile-1968/) en 1968, escultura que vela y espera un intercambio, generando un movimiento de la escultura con luces dependiendo de las voces de las personas al rededor.

<p align="center">
  <img src="imagenes/homage.png" alt="homage" width="400">
</p>

[Homage to New York, Jean Tinguely](https://smarthistory.org/tinguely-homage-new-york/) en 1960, es una máquina que nos habla y se refleja perfectamente la autodestrucción, o llevado a nuestro proyecto a la amnesia, consiste en una máquina que se autodestruye. 

<p align="center">
  <img src="imagenes/tenori.png" alt="tenori" width="400">
</p>

[Tenori-on, Toshio Iwai](https://proyectoidis.org/tenori-on/) en 2005, matriz led donde cada luz es una nota, que contiene colores planos acompañado de unas formas simples, accesible para todas personas.

[Wellenwanne, Carsten Nicolai](https://vimeo.com/48454665?su_via=got&signup=true) en 2001/2003/2008, son frecuencias que generan ondas visibles proyectadas en el agua, en una instalación, con luz y agua, con una estética minimalista y milimétrica.

[Patatap, Jono Brandel](https://patatap.com/) en 2012, cada tecla es un sonido y una animación, la cual tiene sonidos predeterminados que van generando una visualización web.

## bibliografía

- Computer Arts Society. (2009). *Ben Laposky’s Oscillons* (obra original de 1950). https://computer-arts-society.com/casarchive/computerartsthesis/index115.html

- Folland, T. (2020, 12 de octubre). *Jean Tinguely, Homage to New York*. Smarthistory. https://smarthistory.org/tinguely-homage-new-york/

- LABoral Centro de Arte y Creación Industrial. (s. f.). *SAM (Sound-Activated Mobile)* (1968). https://laboralcentrodearte.org/es/obras-y-proyectos/sam-sound-activated-mobile-1968/

- Nicolai, C. (s. f.). *Wellenwanne* (2001–2008) [Instalación]. Vimeo. https://vimeo.com/48454665

- Brandel, J., & Lullatone. (2014). *Patatap: A portable animation and sound kit* [Instrumento audiovisual interactivo]. https://patatap.com/

- Rosen, M. (s. f.). *The Colloquy of Mobiles* (1967–1968). ZKM | Center for Art and Media. https://zkm.de/en/artworks/the-colloquy-of-mobiles

- Trilnick, C. (2005, 23 de mayo). *Tenori-on*. IDIS. https://proyectoidis.org/tenori-on/



