# grupo-04

Fecha de entrega: 2026-12-09

## integrantes

Emilia Contreras / [hazzaily](https://github.com/hazzaily) / Diagrama de flujo, esquemático, documentación, carcasa

Kristel Ladrón de Guevara / [kristelagj](https://github.com/kristelagj) / Diagrama de flujo, registro, documentación.

Monserrat Paredes / [Monserrat-Paredes](https://github.com/Monserrat-Paredes) / Código, registro, documentación.

Katalina Riquelme / [riyakatalinaa](https://github.com/riyakatalinaa) / Diagrama de flujo, documentación, carcasa.

---

## Importante 

Todos los gifs e imágenes se encuentran subidos en la carpeta de "imagenes".

Códigos subidos por fecha en la carpeta "codigos".

Conversaciones con Claude y chat gpt al final del ReadMe, en carpeta "codigos" y carpeta pdfs.

Visualizar proyecto: https://wokwi.com/projects/481081755198213121

---

## Idea principal

**Insano444** se un juego donde el usuario debe interactuar con el sistema mediante botones pulsadores y utilizar el sonido como principal medio de comunicación para comprender lo que sucede durante la partida.

El juego consiste en controlar una nave espacial que debe sobrevivir a diferentes ataques de enemigos y eliminándolos mediante disparos. A medida que transcurre el tiempo, la dificultad aumenta progresivamente, generando nuevos desafíos que exigen mayor atención y capacidad de reacción. A través de diferentes señales sonoras el jugador podrá identificar la ubicación de los enemigos, anticipar ataques, reconocer daños en su nave y recibir información sobre su desempeño.

El jugador deberá interpretar las señales auditivas para tomar decisiones, desplazarse entre diferentes posiciones y disparar contra los enemigos antes de recibir un ataque. La partida termina cuando la nave pierde todas sus vidas. El sistema comunica el resultado mediante una secuencia sonora y permite iniciar una nueva partida.

## Proceso

A partir de nuestro proyecto 2, una máquina de escribir a través de perillas y botones, nos interesó seguir trabajando en máquinas que interactúan con el usuario, además de minimizar el uso de pantallas reduciéndolas a 1 o menos. Por esta razón, nos guiamos por la línea de la audición, porque **¿Qué pasa cuando el ser humano solo debe seguir pasos a través de este sentido además del tacto?**

Es por esto que como grupo nos limitamos al uso de una sola pantalla, la cual entrega información relevante para el jugador (ya sea para saber cuando inicia el juego, cuando está en pausa, instrucciones, cuántas vidas tiene, en qué nivel va, y animaciones), mas no lo ayuda a visualizar de dónde viene el sonido, lo que hace el juego mucho más desafiante.

Esto nos llevó a reflexionar sobre la obra de Christine Sun Kim y cómo ella vive en un mundo donde solo le guía la visión y el tacto, pero no la audición, entonces **¿qué pasa si tu no logras ver que hay a tu alrededor pero debes esquivarlo de todas formas?** Es por eso que nació este juego, con el fin de llevar al humano a entender lo que implica depender de un solo sentido.

Con respecto al audio, utilizamos paneo estéreo, que es colocar o mover un sonido a cualquier punto del campo estéreo de un sistema de reproducción.

Algo importante a aclarar es que **Insano444** estaba inicialmente pensado para ser una consola inalámbrica y transportable, pero decidimos omitirlo para esta entrega para enfocarnos en una cosa a la vez y no sobrecargarnos.

---

## Clases y código del proyecto

| Clase | Archivos | Qué hace |
|---|---|---|
| Juego | juego.h, juego.cpp | Coordina la partida. Gestiona el estado de espera, el inicio, la pausa y la derrota, y decide cuándo mostrar mensajes o reproducir sonidos. |
| Boton | boton.h, boton.cpp | Lee los botones de disparo e inicio/pausa y el mini switch. Filtra el rebote de los contactos para evitar lecturas dobles. |
| Perilla | perilla.h, perilla.cpp | Lee el potenciómetro y convierte su posición en un valor para ajustar el volumen. |
| Giroscopio | inclinacion.h, inclinacion.cpp | Lee el sensor MPU6050 y determina si la nave está en el sector izquierdo o derecho según la inclinación. |
| Pantalla | pantalla.h, pantalla.cpp | Actualiza la LCD con los mensajes del juego, las vidas, el nivel y el puntaje. |
| MotorAudio | motor_audio.h, motor_audio.cpp | Controla el DFPlayer. Selecciona la pista según el evento y el lado, gestiona el volumen y aplica prioridades entre los efectos. |
| Nave | nave.h, nave.cpp | Guarda el sector de la nave, las vidas y el puntaje. Aplica el daño y las recompensas de vida extra. |
| Dificultad | dificultad.h, dificultad.cpp | Lleva el tiempo de partida y ajusta la frecuencia de aparición y la velocidad de acercamiento de los enemigos al subir de nivel. |
| Amenaza | amenaza.h, amenaza.cpp | Representa a un enemigo individual y controla sus fases de aparición, acercamiento y ataque. |
| GestorAmenazas | gestor_amenazas.h, gestor_amenazas.cpp | Genera enemigos a la izquierda o a la derecha, actualiza sus fases y comprueba si un disparo acierta a un enemigo en el sector de la nave. |

---

## Conexiones y colores del cableado

| Componente | Terminal | Conectar a | Color |
|---|---|---|---|
| **Pico 2 W** | VBUS (40) | Riel de 5 V | Rojo |
| Pico 2 W | 3V3 OUT (36) | Riel de 3,3 V | Naranjo |
| Pico 2 W | GND (38) | Riel GND de la protoboard | Negro |
| Pico 2 W | GP6 (9) | Fila compartida de SDA | Amarillo |
| Pico 2 W | GP7 (10) | Fila compartida de SCL | Azul |
| **Botón de disparo** | Un contacto | GP2 (4) | Verde |
| Botón de disparo | Otro contacto | Riel GND | Negro |
| **Botón de inicio/pausa** | Un contacto | GP3 (5) | Morado |
| Botón de inicio/pausa | Otro contacto | Riel GND | Negro |
| **Mini Switch Proto 3 P** | Centro | GP4 (6) | Blanco |
| Mini Switch Proto 3 P | Un extremo | Riel GND | Negro |
| Mini Switch Proto 3 P | Otro extremo | Libre | — |
| **Perilla de volumen, 100 kΩ** | Un extremo | Riel de 3,3 V | Naranjo |
| Perilla de volumen | Centro | GP26 (31) | Verde |
| Perilla de volumen | Otro extremo | Riel GND | Negro |
| **Sensor MPU6050 (GY-521)** | VCC | Riel de 3,3 V | Naranjo |
| Sensor MPU6050 | GND | GND de la Pico (23) | Negro |
| Sensor MPU6050 | SDA | Fila compartida de SDA | Amarillo |
| Sensor MPU6050 | SCL | Fila compartida de SCL | Azul |
| **Traductor HW-221** | VA y OE | Riel de 3,3 V | Naranjo |
| Traductor HW-221 | VB | Riel de 5 V | Rojo |
| Traductor HW-221 | GND | Riel GND | Negro |
| Traductor HW-221 | A1 | Fila compartida de SDA | Amarillo |
| Traductor HW-221 | A2 | Fila compartida de SCL | Azul |
| Traductor HW-221 | B1 | SDA de la LCD | Amarillo |
| Traductor HW-221 | B2 | SCL de la LCD | Azul |
| **Pantalla LCD 2004 I²C** | VCC | Riel de 5 V | Rojo |
| Pantalla LCD 2004 I²C | GND | Riel GND | Negro |
| **DFPlayer Mini** | VCC | Riel de 5 V | Rojo |
| DFPlayer Mini | GND | Riel GND | Negro |
| DFPlayer Mini | RX | GP8 (11), con una resistencia de 1 kΩ en serie | Morado |
| DFPlayer Mini | TX | GP9 (12), conexión opcional si TX entrega 3,3 V | Blanco |
| **Jack estéreo** | TIP | DAC_L del DFPlayer, canal izquierdo | Verde |
| Jack estéreo | RING1 | DAC_R del DFPlayer, canal derecho | Morado |
| Jack estéreo | RING2 | Riel GND para audífonos TRRS CTIA | Negro |
| Jack estéreo | SLEEVE | Libre con audífonos TRRS CTIA | — |

- **Alimentación:** mantener separados los rieles de 5 V y 3,3 V. El corte total de energía se hace con un interruptor de alimentación USB antes de la Pico.
- **Mini switch:** controla el estado del juego al unir GP4 con GND. Usar el switch en lugar de un puente directo.
- **Audio:** insertar en el DFPlayer la microSD con las 19 pistas.

---
## Clases del juego

| Pista | Qué significa en el juego | De dónde se oye |
|---|---|---|
| `0001` | Pulsas **Inicio** para comenzar o reanudar la partida. | Ambos oídos |
| `0002` | Recibes un impacto y pierdes una vida. La partida sigue. | Ambos oídos |
| `0003` | Te queda una sola vida. | Ambos oídos |
| `0004` | Recompensa de vida extra al alcanzar un múltiplo de 100 puntos. | Ambos oídos |
| `0005` | Derrota. Te quedaste sin vidas. | Ambos oídos |
| `0006` | Puntaje final. Un pitido por cada 10 puntos, hasta 30 pitidos. | Ambos oídos |
| `0007` | Pones la partida en pausa. | Ambos oídos |
| `0008` | Subes de nivel. | Ambos oídos |
| `0009` | Aparece un enemigo. Se oyen pulsos graves espaciados. | Izquierdo |
| `0010` | Aparece un enemigo. Se oyen pulsos graves espaciados. | Derecho |
| `0011` | El enemigo se acerca. Los mismos pulsos suenan más rápido. | Izquierdo |
| `0012` | El enemigo se acerca. Los mismos pulsos suenan más rápido. | Derecho |
| `0013` | Esquivas un ataque enemigo. | Izquierdo |
| `0014` | Esquivas un ataque enemigo. | Derecho |
| `0015` | Pista silenciosa reservada para conservar la numeración. | — |
| `0016` | Pista silenciosa reservada para conservar la numeración. | — |
| `0017` | Disparas el láser y fallas. | Izquierdo |
| `0018` | Disparas el láser y fallas. | Derecho |
| `0019` | Aciertas. Suena el láser, luego un estallido con una cola grave. | Izquierdo |
| `0020` | Aciertas. Suena el láser, luego un estallido con una cola grave. | Derecho |
| `0021` | **Enciendes el juego.** Suena la bienvenida al aparecer «NAVE DE SONIDO», antes de pulsar **Inicio**. | Ambos oídos |
---

## Registro Wokwi

Pantalla de inicio.

![gif pantalla de inicio](./imagenes/pantalla-inicio.gif)

Comenzar a jugar.

![gif pantalla de comienzo del juego](./imagenes/pantalla-start.gif)

Disparar suma puntos.

![gif disparar suma puntos](./imagenes/pantalla-disparo.gif)

Subir de nivel.

![gif pantalla level-up](./imagenes/pantalla-levelup.gif)

Perder una vida.

![gif perder una vida](./imagenes/pantalla-perder.gif)

Perder.

![gif pantalla game over](./imagenes/pantalla-gameover.gif)

## Diagramas de flujo

![diagrama de flujo](./imagenes/diagramaDeFlujo-examen-grupo04.jpg)

---

## Esquemático

![esquemático examen grupo 04](./imagenes/esquematico-examen.jpg)

---

## Bill of Materials (BOM)

| Material | Cantidad | Precio unitario | Proveedor | Enlace |
|---|---:|---:|---|---|
| Raspberry Pi Pico 2W | 1 | $14.990 | MCI Electronics | [Ver producto](https://mcielectronics.cl/shop/product/raspberry-pi-pico-2-w-con-headers/) |
| Cable micro USB | 1 | $2.190 | Mechatronic Store | [Ver producto](https://www.mechatronicstore.cl/cable-micro-usb-de-datos/) |
| Kit 25 Botones Pulsadores | 1 | $2.390 | Mechatronic Store | [Ver producto](https://www.mechatronicstore.cl/kit-25-botones-pulsadores-switch-4-pines-con-tapas-de-colores-12x12mm-para-arduino/) |
| Potenciómetro 100k | 4 | $490 | Mechatronic Store | [Ver producto](https://www.mechatronicstore.cl/potenciometro-rotacional-10k/?attribute_resistencia=100K) |
| Cables Dupont (pack 60) | 1 | $2.500 | Afel | [Ver producto](https://afel.cl/products/pack-60-cables-de-conexion) |
| Mini Switch Interruptor | 2 | $290 | Mechatronic Store | [Ver producto](https://www.mechatronicstore.cl/mini-switch-interruptor-proto-3-pin/) |
| LCD 2004 con módulo I2C | 1 | $7.500 | Afel | [Ver producto](https://afel.cl/products/pantalla-2004-azul-con-interfaz-i2c) |
| Conversor de nivel lógico I2C | 1 | $2.990 | Mechatronic Store | [Ver producto](https://www.mechatronicstore.cl/modulo-transductor-de-voltaje-bidireccional-8-bit-txs0108e-convertidor-de-nivel-logico/) |
| Giroscopio MPU6050 (GY-521) | 3 | $4.000 | Afel | [Ver producto](https://afel.cl/products/sensor-giroscopio-acelerometro-gy-521-mpu6050) |
| Regulador boost MT3608 | 1 | $1.490 | Mechatronic Store | [Ver producto](https://www.mechatronicstore.cl/convertidor-dc-dc-step-up-mt3608-2a-regulable-boost/) |
| Cable USB-C | 1 | $2.190 | Mechatronic Store | [Ver producto](https://www.mechatronicstore.cl/cable-usb-tipo-c-a-usb-tipo-a-1mt/) |
| Audífonos jack 3,5 mm | 2 | $1.500 | Afel | [Ver producto](https://afel.cl/products/modulo-interfaz-jack-audio) |
| Soldador, estaño y cables finos | 1 | $0 | UDP | - |
| Módulo DFPlayer - Mini MP3 Player | 2 | $0 | UDP | - |
| Tarjeta SD 2GB | 2 | $0 | - | - |
| Tabla perforada PCB | 2 | $0 | - | - |
| Filamento PLA Azul Transparente | 1 | $9.990 | Todotoner | [Ver producto](https://www.todotoner.cl/impresoras/impresoras-3d/filamentos/pla-1kg-azul-transparente-todotoner) |
| Resistencia 1k | 10 | $0 | - | - |
| Impresión 3D | 1 | - | UDP | - |

### Total

**$53.780**

---

## Proceso armado

Prueba de sonido.

![fotos prueba de sonido](./imagenes/prueba-sonido.jpg)

Soldadura.

![fotos soldando](./imagenes/soldado1.jpg)

![fotos soldando](./imagenes/soldado2.jpg)

Ensamblaje carcasa 1.

![fotos ensamblaje carcasa 1](./imagenes/ensamblaje-carcasa1.jpg)

Ensamblaje carcasa 2.

![fotos ensamblaje carcasa 2](./imagenes/ensamblaje-carcasa2.jpg)

---

## Modelado carcasa

Nos referenciamos de la consola nintendo switch ya que es es fácil de entender, cada lado cuenta con sus respectivos botones y joystick, además para el usuario le es más fácil de maniobrar y usar. 

También en la funcionalidad y estructura de las consolas antiguas como la "GameBoy Advance", las cuáles poseían la cantidad justa de botones y cada uno tenía un propósito definido.

El modelado fue realizado en Rhino.

![conexiones carcasa 1](./imagenes/conexiones.jpg)

![conexiones carcasa 2](./imagenes/conexiones-2.jpg)

![interior carcasa](./imagenes/interior-carcasa.jpg)

![grabado botones](./imagenes/grabado-boton.jpg)

![grabado nombre](./imagenes/grabado-nombre.jpg)

---

## Carcasa final 

![]()

---

## Referentes

Desglosamos nuestros referentes en distintas categorías.

### Referentes de juego:

 1. **Scanner Sombre:** En él exploras una cueva en completa oscuridad usando un escáner LIDAR portátil y un visor de realidad aumentada que iluminan el entorno con nubes de puntos de colores. Este cuenta con un escáner LIDAR, que dispara puntos que revelan la forma y distancia de los túneles y obstáculos en la oscuridad. En este trabajo nos referenciamos a este juego por el hecho de que físicamente te involucras en el juego, si tu no te mueves o exploras, no sucederá nada o simplemente serás eliminado.

 2. **Oregon trail:** Este juego cuenta con solo texto y así debes jugar seleccionando una opción. Este juego cuenta con solo texto y así debes jugar seleccionando una opción. Nos ayudó de punto de partida para entender juegos que no necesariamente tienen animaciones para ser jugados, si no que solo texto y ahí debes tomar decisiones.

 3. **Atari 2600 - Atari - 1981 Asteroids:** La idea de juego retro y la simplicidad de ellos, como por ejemplo aquí la meta es disparar y eliminar a la mayoría de enemigos posibles. Gracias a este juego nos basamos en que se tratara nuestro juego y lo simple que eran estos juegos.

 4. **Bop It:** Por el uso de sólo audio para realizar una acción; su formato pequeño y transportable.

### Referentes de carcasa:

 5. **Game Boy Advance:** Simplicidad de estructura mecánica del aparato. Tener los botones justos y necesarios para lograr un objetivo sin demasiada dificultad para comprenderlos.

 6. **Control de Wii:** Utiliza el mismo sensor (giroscopio) que utilizaremos; para los juegos que necesitan detectar la posición del control, como mario kart, club penguin, tenis, entre otros.

 7. **Nintendo Switch Lite:** Es un dispositivo fácil de entender, cada lado cuenta con sus respectivos botones y joystick, además para el usuario le es más fácil de maniobrar y usar. 

### Referentes de audio:

 8. **Echoes of Bats and Men:** Por el término La ecolocalización que en el libro se define como un sistema de orientación y detección por sonido que consiste en emitir ondas sonoras, escuchar su rebote en los objetos y analizar el eco para calcular distancia, tamaño, forma y posición. Este es el mantra/guía de nuestro juego, ya que deseamos que el usuario solo se guíe o en su mayoría se guíe por el sonido. 

 9. **Bohemian Rhapsody de Queen y Left and Right de Charlie Puth feat. Jungkook:** Elegimos estos dos referentes por el uso del paneo en ambas melodías, esto se refiere a que parte del audio se escucha como que el audio se moviera de izquierda a derecha o viceversa, que es lo que queremos lograr con el juego.

 10. **Super mario bros:** Lo utilizamos de referencia para los sonidos al subir de nivel o perder, esto debido a que es bastante reconocible a día de hoy.

---

## Bibliografía

[Wikipedia - Audio Binaural](https://es.wikipedia.org/wiki/Escucha_binaural)

[Atarimania - Juego Asteroids](https://www.atarimania.com/games/atari-2600-games-asteroids-7379)

[Wikipedia - Bop-It](https://en.wikipedia.org/wiki/Bop_It)

[Wikipedia - Game Boy Advance](https://es.wikipedia.org/wiki/Game_Boy_Advance)

[Wikipedia - Paneo](https://es.wikipedia.org/wiki/Panning)

[Wikipedia - Control Wii](https://es.wikipedia.org/wiki/Wii_Remote)

[YouTube - Cover Look What You Made Do](https://www.youtube.com/watch?v=fLNqEXoZjoA&list=PLVbVZVGxL53zdTQ6NXRoW-yRjW5VjaMDu)

[Brandenburg Labs - Introducción al audio Binaural](https://brandenburg-labs.com/knowledge-hub/introduction-to-binaural-audio-the-science-behind-immersive-sound/)

[Archives org - Echoes of Bat and Men](https://archive.org/details/echoesofbatsmen00grif)

[Wikipedia - Oregon Trail](https://es.wikipedia.org/wiki/Oregon_Trail_(videojuego))

[izotope - What is Panning in Music?](https://izotope.com/community/blog/what-is-panning-in-music) 

[ArtForum - El Arte de Christine Sun Kim](https://www.artforum.com/features/christine-sun-kim-mara-mills-whitney-museum-review-1234728306/)

[Nintendo - Nintendo Switch Lite](https://www.nintendo.com/es-cl/gaming-systems/switch/lite/)

---

## Prompts usados

[Chats con Claude](https://github.com/disenoUDP/dis8645-2026-2/tree/main/examen/grupo-04/pdf/spromt-claude.pdf)

