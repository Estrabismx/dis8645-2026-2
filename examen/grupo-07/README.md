# grupo-07

![Ilustraciones de los personajes](./animaciones/personajes.gif)

## En un ratito — Para cuando me extrañes

Dispositivo sonoro para acompañar a infancias de 3 a 4 años · Grupo 07 · Proyecto 03

## Integrantes y roles

- **Isidora Díaz** [@isiidoraadiiaz](https://github.com/isiidoraadiiaz) (documentación, investigación, planteamiento de la idea del dispositivo, selección de audios y licencias, y diseño gráfico)
- **Natalia Gutiérrez** [@blosssom-n](https://github.com/blosssom-n) (documentación, planteamiento de la idea y del funcionamiento del dispositivo, codificación, pruebas y diseño gráfico)
- **Carlo Martínez** [@zaaaiko](https://github.com/zaaaiko) (carcasa, armado físico, circuito, Wokwi)
- **Natalia Pilar** [@sz-mada](https://github.com/sz-mada) (planteamiento de la idea del dispositivo, diagramas de flujo, codificación, KiCad, armado físico, circuito y apoyo en documentación)

[Propuesta](#propuesta) · [Fundamentos](#antecedentes-y-fundamentos) · [Cuentos](#selección-de-cuentos) · [Interfaz](#interfaz-y-contenidos) · [Proceso](#proceso-de-desarrollo-y-armado) · [Documentación técnica](#documentación-técnica) · [Materiales y acabado](#materiales-y-acabado) · [Resultados](#resultados-y-futuras-versiones) · [Referencias](#referencias)

## Descripción conceptual del proyecto

### Propuesta

### Narración

Diseñamos **En un ratito** para acompañar a infancias de 3 a 4 años durante la espera entre una despedida cotidiana y el reencuentro con una persona cuidadora. El nombre nace de una frase que puede escucharse justo antes de separarse, y la bajada habla desde la voz familiar que queda disponible durante ese rato. Queremos que las infancias puedan elegir escuchar un cuento breve, una melodía o un mensaje personal cuando extrañen a alguien que participa en su cuidado. Para hacerlo construimos un objeto de velador con tres botones físicos, personajes que confirman cada elección en pantalla y un sistema local de reproducción y grabación.

### Qué hace la máquina

El dispositivo queda sobre el velador, al alcance de las infancias. Al presionar un botón aparece el personaje de la categoría elegida y comienza a sonar el cuento, la música o el mensaje disponible. Una nueva pulsación válida durante un cuento o una pista musical permite pasar a la siguiente. Para dejar un mensaje, la persona cuidadora mantiene presionado el botón del módulo de grabación, observa el LED y el contador, y suelta para terminar. La máquina guarda un mensaje de hasta un minuto y lo deja disponible en el botón Mensaje.

## Referentes con análisis

### Antecedentes y fundamentos

### Estado del arte y referentes de diseño

| Referente | Qué observamos | Decisión para En un ratito |
| --- | --- | --- |
| **Yoto Player**, reproductor infantil actual | Las tarjetas y sus controles físicos permiten iniciar la escucha. Su pantalla usa imágenes para identificar contenidos. Las tarjetas personalizables permiten escuchar grabaciones familiares (Yoto, s. f.-a, s. f.-b). | Dedicamos un botón a cada categoría y usamos un personaje en pantalla para confirmar la selección. La voz familiar queda accesible desde su propio botón. |
| **Reproductor mural de CD de Naoto Fukasawa para MUJI**, diseño de 1999 | Las esquinas redondeadas, la cara perforada y el cordón visible integran el reproductor a un espacio doméstico. Tirar del cordón enciende la máquina e inicia la escucha (Cooper Hewitt, Smithsonian Design Museum, s. f.). | Trasladamos esa relación directa entre gesto y sonido a pulsadores visibles sobre un objeto que permanece en un lugar reconocible de la habitación. |

![Yoto Player de cuarta generación con una tarjeta insertada](./imagenes/yotoplayer-4thgen.png)

*Figura 1. Yoto Player de cuarta generación. Fotografía de producto de Yoto (s. f.-b).*

![Reproductor mural de CD para MUJI diseñado por Naoto Fukasawa](./imagenes/wall-mounted-cd-player.jpg)

*Figura 2. Reproductor mural de CD diseñado por Naoto Fukasawa para MUJI en 1999. Fotografía de Ellen McDermott, colección de Cooper Hewitt, Smithsonian Design Museum (Cooper Hewitt, Smithsonian Design Museum, s. f.).*

### Investigación y preguntas que guiaron el diseño

**¿Qué pueden tener a mano las infancias de 3 a 4 años cuando extrañan a una persona cuidadora?** Imaginamos una tarde de juego o de descanso en la habitación. Una persona cuidadora se despide y otra acompaña durante la espera. La Organización Mundial de la Salud (OMS, 2025, p. 4) describe la soledad como una experiencia que surge cuando la conexión que sentimos queda por debajo de la que deseamos o necesitamos. De esta pregunta salió la decisión de ubicar la máquina en un lugar cotidiano y reconocible, el velador, donde el audio queda disponible para que las infancias decidan cuándo escucharlo.

**¿De qué tipo de soledad estamos hablando?** Al comienzo revisamos el abandono y la negligencia infantil. Arriagada y Valdebenito (2011, p. 47) sitúan el abandono como una forma extrema de negligencia. El Center on the Developing Child at Harvard University (s. f.) destaca el papel de los cuidados estables y receptivos. Esa revisión nos permitió delimitar el asunto del proyecto a una separación temporal dentro de un vínculo de cuidado que ya existe.

**¿Qué aporta escuchar una voz conocida?** Sesame Workshop (s. f.) propone disponer de una fotografía de una persona cercana durante una separación. Encontramos un paralelo sonoro en un caso de Easterseals Vermont (2024), donde una grabación de lectura acompañó el trayecto a la guardería después de una visita familiar. Tomamos de ambos casos la posibilidad de dejar algo personal para encontrarlo más tarde. Por eso, el mensaje tiene un botón propio y puede contener un saludo, una frase habitual o parte de una canción. La sensación de compañía es la hipótesis que orientó el diseño.

**¿Cómo pueden elegir las infancias sin depender de la lectura?** A los 3 años, muchas infancias pueden reconocer la acción en una imagen. A los 4, pueden empezar a anticipar lo que viene en un cuento conocido e inventar situaciones durante el juego (Centers for Disease Control and Prevention, 2026a, 2026b). Usamos estos hitos como orientación, considerando que el desarrollo tiene ritmos distintos. Dedicamos un pulsador a cada categoría y combinamos posición, silueta, color y sonido para reconocer y confirmar la elección (World Wide Web Consortium, 2025).

**¿Qué hace que un cuento se pueda seguir solo con el oído?** Nos preguntamos si la narración permite reconocer quién aparece, qué ocurre, qué hacen los personajes y cómo termina, sin depender de una ilustración. Elegimos cuentos breves en castellano y melodías que se pueden escuchar de forma independiente. La voz familiar cumple otra función dentro de la biblioteca, pues permite reconocer a una persona concreta.

## Descripción técnica del proyecto

### Interfaz y contenidos

| Control | Respuesta | Decisión |
| --- | --- | --- |
| **Cuentos · Leo** | Muestra a Leo y reproduce uno de tres cuentos. | La categoría tiene una posición propia y recuerda el último índice. |
| **Música · Pío** | Muestra a Pío y reproduce una de cuatro pistas. | Las pistas forman una secuencia circular que se recorre con nuevas pulsaciones válidas. |
| **Mensaje** | Muestra el personaje asociado y reproduce el mensaje. Si falta la grabación, muestra una ilustración específica. | Una pulsación repetida durante el mensaje lo deja continuar. Elegir cuentos o música permite cambiar de categoría. |
| **Grabar · módulo de la persona cuidadora** | Mantener presionado inicia la captura si la SD está disponible. El LED indica que está grabando. Soltar o llegar a 60 segundos finaliza la captura. | El control de grabación queda en un módulo dedicado. La grabación anterior se conserva si falla la nueva. |

La pantalla de inicio reúne a Leo, Pío y Mensaje. La selección se hace con los pulsadores y la pantalla confirma cada acción. Cada botón de escucha aplica un filtro de rebote y espera tres segundos entre pulsaciones aceptadas. Si coinciden varios botones de escucha, el programa ignora esa combinación. Tras tres minutos de inactividad, el programa apaga la pantalla. La primera pulsación la despierta y la siguiente selecciona una acción.

![Interfaz de los personajes](./imagenes/amiguitos-en-pantalla.jpg)

### Selección de cuentos

**La selección se diseñó específicamente para infancias de 3 a 4 años.** Elegimos tres audiocuentos en castellano de menos de cinco minutos para acompañar una espera breve, el descanso o la preparación para dormir. La selección combina una fábula y relatos de tradición latinoamericana. Leo permite llegar a esta categoría con una sola pulsación.

| Audiocuento y duración | Por qué lo elegimos | Crédito de la versión sonora |
| --- | --- | --- |
| **La liebre y la tortuga · 3:00** | La carrera plantea una meta fácil de identificar y permite seguir la historia a través de dos personajes con acciones distintas. | Cuenta Peregrino (2011). |
| **De lagarto a lagartija · 4:49** | Incorpora una narración de tradición ecuatoriana dentro de una serie pensada para antes de dormir. El relato gira en torno a una transformación. | Radio Asamblea Nacional del Ecuador (2012). |
| **La casa del sol y la luna · 3:43** | Aporta una leyenda breve con figuras reconocibles desde el título, el Sol y la Luna, que sirven como punto de partida para imaginar el relato. | Universidad Católica Santo Toribio de Mogrovejo (2017). Producción realizada por estudiantes de la USAT, Chiclayo. |

Las tres fichas de Radioteca publican sus grabaciones bajo la licencia [CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/deed.es). Las duraciones corresponden a la selección documentada por el grupo.

### Música y voz familiar

| Leo · Cuentos | Pío · Música | Mensaje · Voz familiar |
| :---: | :---: | :---: |
| ![Leo, personaje de cuentos](imagenes/personajes_leo_v2.png) | ![Pío, personaje de música](imagenes/personajes_pio_v2.png) | ![Mensaje, personaje de la voz familiar](imagenes/personajes_mensaje_v2.png) |

Seleccionamos cuatro piezas instrumentales breves para que Pío acompañe el descanso de infancias de 3 a 4 años. La tabla identifica la versión sonora y la condición de uso publicada para cada pieza.

| Pieza | Crédito de la versión | Derechos indicados en la fuente |
| --- | --- | --- |
| *Twinkle Twinkle Little Star plain* | CambridgeBayWeather (2009) | Wikimedia Commons la identifica con la [Marca de Dominio Público 1.0](https://creativecommons.org/publicdomain/mark/1.0/deed.es). |
| *Ladybird, Ladybird* | Melodía tradicional. Arreglo y archivo MIDI de Peter Gerloff (2024). | [CC0 1.0](https://creativecommons.org/publicdomain/zero/1.0/deed.es) |
| *Sleep and Then* | Kevin MacLeod (2006), Incompetech | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/deed.es) |
| *Somewhere Sunny* | Kevin MacLeod (2008), Incompetech | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/deed.es) |

La atribución identifica la versión utilizada. Si se edita o adapta una pista, el crédito debe indicar el cambio correspondiente.

Mensaje da acceso a una grabación propia de hasta 60 segundos. Las pruebas iniciales de microSD se hicieron con audios de prueba. El catálogo presenta las piezas seleccionadas para la experiencia.

## Descripción del proceso de desarrollo

### Proceso de desarrollo y armado

### Línea de tiempo de los códigos

| Versión | Fecha | Qué cambió |
| --- | --- | --- |
| **Código 1** | 13 nov. | Escribimos las declaraciones preliminares. Definimos las entradas, las salidas y los estados de la máquina. |
| **Código 2** | 19 nov. | Definimos tres cuentos, cuatro piezas musicales y un mensaje de hasta un minuto. Establecimos que una nueva grabación sustituye a la anterior cuando se guarda correctamente. |
| **Código 3** | 19 nov. | Hicimos la primera prueba ejecutable en Wokwi. Probamos los pulsadores, el LED y la grabación simulada con mensajes en el monitor serial. |
| **Código 4** | 19 nov. | Integramos la pantalla en Wokwi. Agregamos símbolos provisorios, contador de grabación, bloqueo de pulsaciones simultáneas y reposo por software. |
| **Código 5** | 2 dic. | Pasamos de la simulación al trabajo con la Pico 2 W. En esta etapa probamos la pantalla ILI9488 física y comenzamos a probar la salida de audio por I²S. |
| **Código 6** | 3 dic. | Cambiamos los símbolos provisorios por ilustraciones. En paralelo, probamos la lectura de audios desde la microSD y usamos tonos de prueba cuando faltaban archivos WAV. |
| **Códigos 7 y 7.5** | 4 dic. | Trabajamos la captura de voz y el guardado en WAV. Revisamos cómo se detecta que el botón sigue presionado, porque el contador se detenía al primer segundo en una de las pruebas. |
| **Código 8** | 4 dic. | Incorporamos la vista de inicio con Leo, Pío y Mensaje juntos, flechas para orientar la selección y cambios en la pantalla de grabación. |
| **Código 9** | 5 dic. | Ajustamos los búferes, el volumen y el límite de las muestras de salida por I²S después de detectar ruido en el parlante durante las pruebas. |
| **Código 10** | 7 dic. | Actualizamos cinco ilustraciones rasterizadas para el inicio y los estados de escucha. La lógica de grabación y reproducción se mantuvo a partir del código 9. |

### De las primeras declaraciones a Wokwi

En los primeros códigos definimos las entradas, salidas y estados. Decidimos qué hace cada botón, cómo se recorren los cuentos y las pistas, y cuándo una grabación reemplaza el mensaje anterior.

En **Wokwi** probamos la interfaz antes de integrar el audio real. Simulamos los cuatro pulsadores, el LED y una pantalla ILI9341. Observamos cómo se seleccionaban las categorías, cómo se bloqueaban las pulsaciones simultáneas y cómo respondían el contador de grabación y el reposo. Los estados visuales y los mensajes del monitor serial representaban la escucha y la captura. Las pruebas ayudaron a definir que otro toque durante el mensaje deja continuar la voz y que el primer toque en reposo solo despierta la pantalla. [Simulación del Grupo 07 en Wokwi](https://wokwi.com/projects/481143276644147201)

![Circuito en Wokwi](./animaciones/wokwi-sim.gif)

### Paso al circuito físico

Adaptamos el programa a la pantalla ILI9488 y probamos los pulsadores y el LED. Después conectamos el lector microSD y el MAX98357A, comprobamos la reproducción de archivos de prueba y obtuvimos una grabación en WAV con el micrófono MAX4466.

Durante el armado **quemamos un amplificador por una conexión incorrecta** y retomamos las pruebas con otro. También tuvimos problemas de conexión y ruido en el micrófono. Revisamos la alimentación y la referencia de tierra y probamos condensadores. Al agregar uno junto al lector microSD, el ruido bajó en uno de los ensayos. El esquemático de revisión 4 documenta dos condensadores de 100 µF, uno junto al lector y otro junto al micrófono. La causa eléctrica exacta del ruido no se confirmó.

En otro ensayo, el WAV sonó bien en el computador y presentó ruido al pasar por el parlante. La comparación orientó los ajustes de búfer, volumen y límite de muestras de la versión 9. La versión 10 conservó esa lógica y actualizó las ilustraciones de Leo, Pío y Mensaje.

![Montaje de la Raspberry, microSD, amplificador y parlante](./imagenes/montaje-circuito.jpg)

### Documentación técnica

La **Raspberry Pi Pico 2 W** coordina los botones, la pantalla, el LED y los estados del programa. La voz entra por el **MAX4466** y el **ADC** convierte la señal analógica en muestras. La **FIFO** encola las muestras y **DMA** las transfiere a un búfer en memoria mientras el programa atiende la interfaz y escribe bloques en la microSD. El formato compartido es **WAV PCM mono de 16 bits a 22 050 Hz**. **SPI** comunica la Pico con la pantalla y el lector en buses separados. Para escuchar, la Pico lee el WAV y envía audio digital por **I²S** al MAX98357A, que mueve el parlante. Cuando falta un WAV de cuentos o música, el firmware contempla un tono de prueba.

| Archivo o biblioteca | Función y créditos |
| --- | --- |
| `main.cpp` y Pico SDK | Coordinación de entradas, estados y tiempos en C++. SDK de Raspberry Pi. |
| `BotonGrupo1` | Filtrado de rebote y espera entre pulsaciones. Camila Ramírez, Bianka Vilchez y Dayana Pañitrur, Grupo 1 del Proyecto 2. |
| `Lucecita` | Control del LED. Material docente de la sesión 08a. |
| `Pantallita` e `Ilustraciones.h` | Vistas y personajes rasterizados desde SVG. Biblioteca ILI934X de Darren Horrocks (BSD de tres cláusulas), con fuentes FreeMono. |
| `Sonidito` y `pico_audio_i2s` | Reproducción WAV, tonos de prueba y salida I²S. Biblioteca de Raspberry Pi incluida en pico-extras. |
| `Grabadora`, `hw_config.c` y FatFs | Captura WAV y lectura/escritura en microSD por SPI. no-OS-FatFS-SD-SPI-RPi-Pico de Carl John Kugler III sobre FatFs de ChaN. |

Para compilar se requiere Pico SDK, pico-extras y FatFs SPI. Usar el conjunto de archivos del código 9 con los cambios del código 10 y ajustar en `CMakeLists.txt` las rutas locales de pico-extras y FatFs. Seleccionar la placa `pico2_w` y cargar el UF2 resultante por BOOTSEL. Gracias a Camila del Grupo 1 por el tutorial de carga y al Grupo 1 por facilitar el amplificador.

### Pseudocódigo

```text
Inicializar pantalla, botones, LED, audio y grabadora
Montar microSD y comprobar si contiene mensajito.wav
Mostrar inicio

Repetir:
    Actualizar reproducción, captura y pantalla
    Si está en reposo:
        Con un toque, volver a inicio
        Esperar una nueva pulsación para actuar
    Si está despierto:
        Atender primero el botón de grabación
        Si empieza la grabación:
            Detener el audio y abrir mensaje.tmp
            Si se inicia la captura, encender el LED y mostrar el contador
        Durante la grabación:
            Escribir muestras en el temporal e ignorar botones de escucha
            Al soltar o llegar a 60 segundos:
                Apagar el LED y finalizar el WAV
                Si se guarda con éxito, reemplazar el mensaje y confirmar
                Si falla, conservar el mensaje anterior
        Fuera de la grabación:
            Ignorar pulsaciones simultáneas de escucha
            Cuentos o música: iniciar la pista recordada o avanzar dentro
            de la categoría activa si se vuelve a elegir
            Mensaje: reproducir si está disponible y no está activo
            Si no existe el mensaje, mostrar la ilustración correspondiente
        Si pasan tres minutos sin actividad y sin una categoría activa:
            Apagar la pantalla y entrar en reposo
```

## Diagramas de flujo

```mermaid
flowchart TD
    A@{shape: circ, label: "Encender y mostrar inicio"}-->B(Alguien presiona un botón);
    B-->C(Elegir un cuento);
    B-->D(Elegir música);
    B-->E(Escuchar la grabación);
    B-->F(Grabar mensaje);
    C-->G(Aparece Leo y suena un cuento);
    G--presionado de nuevo -->K(Pasa al siguiente)-->O;
    D-->H(Aparece Pío y suena música);
    H--presionado de nuevo -->K(Pasa al siguiente);
    E-->I{¿Hay una grabación?};
    I--no -->M(Aparece NoMensaje en pantalla)-->O;
    I--sí -->N(Aparece Mensaje y suena la grabación)-->O;
    F-->J(Graba la voz);
    J--deja de presionar o excede el tiempo -->L(Termina de grabar)-->O;
    O(3 minutos sin uso)-->P(Pantalla se apaga);
    P-->B;
```

### Esquemático

**Esquemático de la entrega · revisión 4 · 7 de diciembre de 2026.** El plano muestra la Pico 2 W, los cuatro pulsadores, el LED con resistencia de 220 Ω, el lector microSD, la ILI9488, el amplificador MAX98357A y el micrófono MAX4466. Incluye un condensador de 100 µF junto al lector y otro de 100 µF junto al micrófono.

![Esquemático de En un ratito, revisión 4](pdfs/esquematico.pdf)

*Figura 5. Esquemático elaborado por el Grupo 07 en KiCad para el Proyecto 03.*

El mapa siguiente resume las señales del plano y del firmware.

| Bloque | Señales en la Pico 2 W |
| --- | --- |
| Botones | GP2 cuentos, GP3 música, GP4 mensaje, GP5 grabación |
| LED de grabación | GP6 |
| Pantalla SPI0 | GP17 CS, GP18 SCK, GP19 MOSI, GP20 DC y GP21 RESET. GP16 corresponde a SDO/MISO en el plano. |
| MicroSD SPI1 | GP10 SCK, GP11 MOSI, GP12 MISO y GP13 CS |
| Audio I²S | GP14 BCLK, GP15 LRC y GP22 DATA hacia el MAX98357A. El parlante se conecta a la salida del amplificador. |
| Micrófono MAX4466 | Salida analógica a GP26 / ADC0 |

```mermaid
flowchart LR
    B["Botones · GP2–GP5"] --> P["Raspberry Pi Pico 2 W"]
    M["MAX4466"] -->|GP26 / ADC0| P
    P -->|GP6| L["LED"]
    P -->|SPI0| T["TFT ILI9488"]
    P <-->|SPI1| S["microSD"]
    P -->|I²S| A["MAX98357A"]
    A --> S1["Parlante"]
```

## Lista de materiales

### Materiales y acabado

### Lista de materiales (BOM)

| Componente | Cantidad | Precio unitario registrado | Procedencia o nota |
| --- | ---: | ---: | --- |
| Raspberry Pi Pico 2 W | 1 | $14.990 | Facilitada por la universidad |
| Pantalla TFT ILI9488 SPI de 3,5″, 480 × 320 | 1 | $14.000 | Afel, uso como pantalla |
| Parlante 3 W / 4 Ω | 1 | $3.000 | Afel |
| Amplificador I²S MAX98357A | 1 | Por confirmar | Facilitado por el Grupo 1 |
| Pulsador 12 × 12 × 7,3 mm | 5 | $100 | Afel, cuatro de uso y uno de repuesto |
| Módulo de micrófono MAX4466 | 1 | $2.990 | Afel |
| Lector microSD SPI | 1 | $2.900 | Mechatronic Store |
| Tarjeta microSD | 1 | $10.990 | Precio de referencia, varía según capacidad |
| Kit JST XH 2,54 mm | 1 | $3.190 | Mechatronic Store |
| Resistencias | 5 de 10 kΩ, 3 de 220 Ω y 2 de 100 kΩ | $100 | Cantidades registradas en la planilla |
| PCB perforada 5 × 7 cm | 1 | $990 | Mechatronic Store |
| LED | 2 | $0 | Propios, uno de uso y uno de repuesto |
| Cable micro USB | 1 | $0 | Propio |
| Filamento PETG café té y PETG mate lila | 2 colores | $13.990 | Todo Toner, cotización de referencia |
| Pernos y tuercas | Según montaje | Por confirmar | Fijación de pantalla |
| Condensador de 100 µF | 2 | — | Uno en el lector microSD y uno en el módulo del micrófono, según el esquemático |

### Carcasa y acabado

La carcasa está pensada para permanecer estable en un velador y permitir que una pulsación se haga con una mano. Elegimos **PETG café té y PETG mate lila** para llevar los colores del proyecto a un objeto doméstico. El frente reúne controles de escucha y pantalla, y el módulo de grabación reúne el micrófono y su botón para dar un lugar propio a la acción de la persona cuidadora. La propuesta usa alimentación por USB y conexión JST para el módulo.

En el ensayo de montaje, la pantalla quedaba levantada y algunas tuercas se despegaban. Esa prueba mostró el efecto del asiento de la pantalla y de las fijaciones sobre la alineación del frente y la firmeza al pulsar.

<!-- Para publicar esta imagen, copiar el archivo a recursos/ y quitar los delimitadores de este comentario.
![Carcasa de PETG y módulo de grabación](recursos/carcasa-y-modulo.jpg)
*Ensayo de montaje de la carcasa y el módulo. Fotografía del Grupo 07.*
-->



### Boletas

En esta sección se registran las compras realizadas para el proyecto. Cada compra debe incluir una fotografía legible de su boleta.

#### Compra Afel

<!-- Agregar aquí la fotografía de la boleta de Afel. -->

#### Compra Mechatronic Store

<!-- Agregar aquí la fotografía de la boleta de Mechatronic Store. -->

#### Compra de filamentos

<!-- Agregar aquí la fotografía de la boleta correspondiente a la compra de filamentos. -->

#### Otra compra

<!-- Agregar aquí el nombre de la tienda, una breve descripción de la compra y la fotografía de la boleta. Esta sección queda disponible para que otro integrante agregue una compra pendiente. -->
## Resultados y futuras versiones

El prototipo pasó de una interacción simulada en Wokwi a pruebas en hardware de lectura desde microSD, reproducción por I²S y grabación de voz en WAV. El 7 de diciembre comprobamos la respuesta de los pulsadores con cables caimán y preparamos el circuito principal para la carcasa. Las pruebas de micrófono y grabación se hicieron en banco.

La experiencia de montaje y las pruebas de banco orientan cuatro mejoras para futuras iteraciones:

1. **Cerrar el montaje:** fijar pantalla, botones y parlante, comprobar la alimentación USB y probar el módulo de grabación con JST.
2. **Validar el sonido:** montar con el MAX98357A, comparar el WAV leído en computador con lo que sale por el parlante y ajustar ruido y nivel de reproducción.
3. **Completar las pruebas de grabación:** verificar el minuto completo, la conservación del mensaje anterior ante fallos y el comportamiento si el módulo se desconecta durante la captura.
4. **Refinar la interacción:** comprobar el fin de reproducción y el regreso al reposo en la Pico, y observar si las infancias identifican las categorías por los personajes y la posición de los botones. Probar con personas cuidadoras la facilidad para grabar y volver a encontrar el mensaje.



## Horas de trabajo

A partir del registro de tareas y de las distintas etapas de investigación, diseño, codificación, pruebas, armado y documentación, estimamos un total de aproximadamente **40 horas de trabajo grupal**, equivalente a unas 10 horas por integrante. Esta cifra es una estimación general, ya que el registro se organizó por fechas y tareas, no por horas exactas.


## Tres aprendizajes importantes

1. Aprendimos a pasar de una idea general a un sistema concreto, separando categorías, controles, estados y respuestas del dispositivo.
2. Aprendimos que probar por etapas permite detectar problemas que no aparecen en la simulación, como el ruido del audio, las fallas de conexión y el comportamiento de la pantalla.
3. Aprendimos a documentar versiones, errores, créditos y decisiones técnicas para poder retomar el proyecto sin perder el proceso.

### Aplicación después del taller

Estos aprendizajes se pueden aplicar en futuros proyectos al dividir problemas grandes en pruebas pequeñas, registrar los cambios mientras ocurren y distinguir entre lo que está funcionando y lo que todavía debe comprobarse.


## Tres dificultades encontradas y cómo se resolvieron

1. El contador de grabación se detenía después del primer segundo. Se revisó la lectura directa del pin durante la grabación para que el programa pudiera reconocer cuándo el botón seguía presionado.
2. El audio presentaba ruido o interferencia al salir por el parlante. Se probaron conexiones, tierra, condensadores, volumen y búferes, aunque la causa exacta no quedó completamente confirmada.
3. La carcasa y la pantalla no quedaban firmes durante el montaje. Se revisaron las fijaciones, las tuercas y el asiento de la pantalla para mejorar la alineación y la estabilidad del frente.
## Declaración de uso de IA

El registro del grupo documenta apoyo de **Claude** en adaptaciones del código, como la lectura de botones, el bloqueo de pulsaciones simultáneas, la integración inicial de la pantalla y la adaptación hacia la ILI9488. También se usó para revisar un borrador del README. **ChatGPT** se utilizó para generar imágenes conceptuales de alternativas de carcasa. **Codex** ayudó a sintetizar el registro de trabajo y redactar este README. Los resultados de pruebas citados corresponden a las verificaciones registradas por el equipo en Wokwi y en hardware.

### Registro general de solicitudes

- **Claude:** se le pidió adaptar el código de los botones, integrar la pantalla, revisar la lectura del botón de grabación y corregir la compatibilidad con la ILI9488. El resultado fue una base de código que después se probó y ajustó en Wokwi y en la Pico 2 W. [Conversaciones de apoyo](ayudita_ia/).
- **ChatGPT:** se solicitaron propuestas visuales para la carcasa y alternativas de ilustración del dispositivo. Estas imágenes se usaron como referencias para discutir forma, botones, módulo de grabación y distribución de la interfaz.
- **Codex:** se solicitó apoyo para ordenar el registro de versiones, revisar errores de funcionamiento, sintetizar aprendizajes y estructurar la documentación del proyecto. El contenido final se contrastó con el Excel, los códigos y las pruebas realizadas por el grupo.

Las herramientas se usaron como apoyo para explorar, revisar y ordenar información. Las decisiones finales, la selección de materiales, el armado y las pruebas fueron realizadas y verificadas por el grupo.


## Bibliografía en APA

### Investigación y diseño

- Arriagada, P., & Valdebenito, L. (2011). *Para reconstruir la vida de los niños y niñas. Guía para apoyar intervenciones psicosociales en emergencias y desastres*. UNICEF Chile. [Publicación](https://www.unicef.org/chile/media/1666/file)
- Center on the Developing Child at Harvard University. (s. f.). *A guide to neglect*. [Guía](https://developingchild.harvard.edu/resource-guides/guide-neglect/)
- Centers for Disease Control and Prevention. (2026a, 15 de mayo). *Milestones by 3 years*. [Ficha](https://www.cdc.gov/act-early/milestones/3-years.html)
- Centers for Disease Control and Prevention. (2026b, 15 de mayo). *Milestones by 4 years*. [Ficha](https://www.cdc.gov/act-early/milestones/4-years.html)
- Cooper Hewitt, Smithsonian Design Museum. (s. f.). *Wall-mounted CD player*. Diseño de Naoto Fukasawa para MUJI, 1999. [Ficha](https://collection.cooperhewitt.org/objects/35520927/)
- Easterseals Vermont. (2024, 31 de mayo). *A sound that soothes*. [Caso documentado](https://eastersealsvt.org/news-and-stories/a-sound-that-soothes/)
- Organización Mundial de la Salud. (2025). *De la soledad a la conexión social. El camino hacia sociedades más saludables*. [Informe](https://www.who.int/es/publications/m/item/from-loneliness-to-social-connection-summary)
- Sesame Workshop. (s. f.). *Cuando los niños extrañan al otro padre*. [Recurso](https://sesameworkshop.org/resources/cuando-los-ninos-extranan-al-otro-padre/)
- World Wide Web Consortium. (2025). *Understanding SC 1.4.1: Use of color*. [WCAG 2.2](https://www.w3.org/WAI/WCAG22/Understanding/use-of-color)
- Yoto. (s. f.-a). *Make Your Own*. [Grabaciones personalizadas](https://us.yotoplay.com/make-your-own)
- Yoto. (s. f.-b). *Yoto Player 4th Gen*. [Ficha del reproductor](https://us.yotoplay.com/players/yoto-player-4)

### Grabaciones

- CambridgeBayWeather. (2009, 27 de octubre). *Twinkle twinkle little star plain* [Grabación musical]. Wikimedia Commons. [Archivo](https://commons.wikimedia.org/wiki/File:Twinkle_Twinkle_Little_Star_plain.ogg)
- Cuenta Peregrino. (2011, 1 de julio). *Cuento liebre y tortuga* [Audiocuento]. Radioteca. [Grabación y licencia](https://radioteca.net/audio/cuento-liebre-y-tortuga/)
- Gerloff, P. (2024, 19 de abril). *Ladybird, Ladybird* [Archivo MIDI]. Wikimedia Commons. [Archivo](https://commons.wikimedia.org/wiki/File:Ladybird,_Ladybird.mid)
- MacLeod, K. (2006). *Sleep and Then* [Grabación musical]. Incompetech. [Audio](https://incompetech.com/music/royalty-free/index.html?isrc=USUAN1100070)
- MacLeod, K. (2008). *Somewhere Sunny* [Grabación musical]. Incompetech. [Audio](https://www.incompetech.com/music/royalty-free/index.html?isrc=USUAN1100493)
- Radio Asamblea Nacional del Ecuador. (2012, 1 de septiembre). *De lagarto a lagartija* [Audiocuento]. Radioteca. [Grabación y licencia](https://radioteca.net/audio/de-lagarto-a-lagartija/)
- Universidad Católica Santo Toribio de Mogrovejo. (2017, 23 de septiembre). *Leyenda: La casa del Sol y la Luna* [Audiocuento]. Radioteca. [Grabación y licencia](https://radioteca.net/audio/leyenda-la-casa-del-sol-y-la-luna/)
