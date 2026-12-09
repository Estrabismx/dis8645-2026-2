# EXAMEN grupo-06 · Una vida en sonidos

## Integrantes y roles

Como grupo todos aportamos en los distintos procesos de diseño del proyecto, pero para tener un trabajo más ameno, se destacaron estas tareas para cada integrante.

| Integrante | GitHub | Rol principal |
|------------|--------|---------------|
| **Belén Castillo** | [bombobby](https://github.com/bombobby) | Carcasa, modelado, contenido sonoro |
| **Martina Fernández** | [pumpkinguurl](https://github.com/pumpkinguurl) | Investigación, contenido sonoro |
| **Maite Villarroel** | [maiteev](https://github.com/maiteev) | Documentación, electrónica |
| **Nacha Zamudio** | [nachazamudio](https://github.com/nachazamudio) | Pseudocódigo, esquemático, modelado |

---

## Descripción del proyecto

**"Una vida en sonidos"** es un proyecto de máquina interactiva que recorre, a través del sonido, la vida de cuatro personas chilenas de generaciones y vidas distintas (**Giliano, Anita, Sofía y Nicolás**). Explorando diferentes etapas, desde el llanto de una guagua hasta la vejez, se plantea así por qué los sonidos cotidianos despiertan recuerdos y nostalgia, y cómo cada generación recuerda el país de una manera distinta.

Para lograrlo, un microcontrolador **Raspberry Pi Pico** controla un reproductor de audio con los sonidos de cada etapa de vida, y sobre ellos se suman tres capas que construyen el paisaje sonoro de cada personaje: **la casa**, **la escuela o el trabajo** y **el país**. El usuario se mueve por la vida de cada personaje con perillas y botones, y una pantalla le muestra en qué etapa se encuentra. Además, en la vejez de uno de los personajes el audio se corrompe para imitar el proceso natural de ir perdiendo la noción del tiempo y olvidar ciertos aspectos de su vida, y un botón permite "recordar" y recuperar la nitidez.

La máquina se ubica sobre una mesa en diseño abierto e imita una **radio antigua**. El usuario la enciende con un botón y, con una de las perillas, elige a uno de los cuatro personajes, cuyo nombre aparece en la pantalla. Luego gira la otra perilla, que funciona como una **línea de tiempo**, para avanzar o retroceder por las etapas de su vida, desde la primera infancia hasta la vejez, y la pantalla muestra la edad y el nombre de la etapa.

En cada etapa suena un audio de unos 20 segundos, y el usuario puede activar o apagar con tres botones las capas de sonido para armar su propia mezcla de recuerdos:

- **La casa:** los sonidos del hogar.
- **La calle:** el ruido del barrio y la ciudad.
- **La escuela o el trabajo:** los sonidos del patio, la oficina o la caleta.
- **El país:** los hitos que vivió toda una generación.

Una tercera perilla sube y baja el volumen. En la vejez de Giliano el sonido se corrompe y, al presionar el botón "recordar", recupera su nitidez.

---

## Lista de materiales (BOM)

| # | Componente | Cant. | Precio unidad | Subtotal | Dónde comprar |
|:-:|------------|:-----:|--------------:|---------:|---------------|
| 1 | Raspberry Pi Pico W | 1 | $14.990 | $14.990 | [raspberrypi.cl](https://raspberrypi.cl/products/raspberry-pi-pico-2-w-con-headers?variant=47160238244018) |
| 2 | Módulo reproductor MP3-TF-16P V3.0 (tipo DFPlayer Mini) | 2 | $2.990 | $5.980 | [AFEL](https://afel.cl/products/modulo-reproductor-mp3-tf-16p-v3-0) |
| 3 | Tarjeta microSD 2–32 GB (FAT32) | 1 | $12.000 | $12.000 | [Avenida republica 16] |
| 4 | Mini parlante 3 W, 8 Ω | 2 | $3.000 | $6.000 | [AFEL](https://afel.cl/products/mini-parlante-altavoz-de-3w) |
| 5 | Potenciómetro rotatorio 10 kΩ lineal | 1 | $500 | $500 | [AFEL](https://afel.cl/products/potenciometro-10k-ohm) |
| 6 | Pulsador (botón) | 5 | $100 | $500 | [AFEL](https://afel.cl/products/boton-tactil-tapa-12x12x7-3-interruptor) |
| 7 | Pantalla TFT LCD de 2.0″ | 1 | $20.990 | $20.990 | [MechatronicStore](https://www.mechatronicstore.cl/pantalla-tft-lcd-de-2-0/) |
| 8 | Encoder rotatorio EC11 KY-040 360 | 1 | $2.100 | $2.100 | [MechatronicStore](https://www.mechatronicstore.cl/encoder-rotatorio-brick-ky-040/) |
| 9 | Amplificador PAM8403 3 W x 2 con potenciómetro | 1 | $2.500 | $2.500 | [AFEL](https://afel.cl/products/amplificador-pam8403-3w-x-2-con-potenciometro) |
| 10 | Pack 60 cables de conexión | 1 | $2.500 | $2.500 | [AFEL](https://afel.cl/products/pack-60-cables-de-conexion) |
| 11 | Cable micro USB para cargar y transferir datos | 1 | $2.190 | $2.190 | [MechatronicStore](https://www.mechatronicstore.cl/cable-micro-usb-de-datos/) |
| 12 | Pino Certificado Seco Cepillado 1x5 3,2 m | 1 | $3.450 | $3.450 | [Sodimac](https://www.sodimac.cl/sodimac-cl/articulo/110284602/Pino-Certificado-Seco-Cepillado-1x5-3,2-m/110284604) |
| 13 | Filamento PLA Blanco 1 kg Creality | 1 | $13.890 | $13.890 | [Todotoner](https://www.todotoner.cl/impresoras/impresoras-3d/filamentos/pla-1kg-blanco) |
| 14 | Filamento PLA Beige 1 kg | 1 | $13.890 | $13.890 | [AFEL](https://afel.cl/products/filamento-pla-madera-artillery-1-75mm-1kg) |
| | **Total** | | | **$101.480** | |

---

## Componentes y controles

| Control | Componente | Función |
|---------|------------|---------|
| Perilla 1 | Potenciómetro B10k | Control de volumen |
| Perilla 2 | Encoder | Navegador de etapas / Elección de personaje / Botón Recordar |
| Botón 1 | Pulsador | Encendido y apagado / Play y pausa |
| Botón 2 | Pulsador | Selección / Reinicio |
| Botón 3 | Pulsador | Capa Casa |
| Botón 4 | Pulsador | Capa Escuela / Trabajo |
| Botón 5 | Pulsador | Capa País |

---

## Funcionamiento

### 1. Inicio del sistema

Al presionar el **Botón 1 por dos segundos o más**, se inicia el sistema y se prende la pantalla mostrando en la parte superior el título del proyecto, **"Una vida en sonidos"**, junto con el menú de selección de personajes y el mensaje **"elige tu vida"** (rango de 1 a 4).

De izquierda a derecha, ordenados por año de nacimiento, los personajes son:

| Personaje | Año de nacimiento |
|-----------|:-----------------:|
| Giliano | 1956 |
| Anita | 1991 |
| Sofía | 2004 |
| Nicolás | 2013 |

### 2. Seleccionar personaje

Para elegir personaje, el usuario usa el **encoder** para cambiar entre las cuatro opciones disponibles y luego selecciona el personaje presionando el **Botón 2**.

### 3. Inicio de la interacción

Al seleccionar el personaje, el sistema cambia el menú al **navegador de etapas (vida)**. El encoder cambia su función para recorrer las distintas etapas de vida del personaje elegido. Cada vida termina en una etapa distinta, así que el recorrido depende de cada personaje y de cuánto ha durado su vida hasta hoy.

La pantalla muestra el rango de edad y el nombre de la etapa en la que se encuentra. Así el usuario puede avanzar o retroceder entre las distintas etapas y saber cuántas etapas faltan.

#### División de las etapas

| Etapa | Edad | Características |
|-------|:----:|-----------------|
| Primera infancia | 0–5 | Entrada al jardín; primeros pares |
| Infancia | 6–11 | Colegio; muchos más niños y adultos alrededor |
| Adolescencia | 12–18 | Grupos de pares; círculos más allá de la familia |
| Juventud | 19–29 | Universidad, trabajo, autonomía |
| Adultez | 30–59 | Trabajo estable, familia, hijos |
| Vejez | 60–80 | Jubilación, cuerpo, memoria |

#### Etapas de cada personaje

| Persona | Nacimiento | N° de etapas | Primera infancia | Infancia | Adolescencia | Juventud | Adultez | Vejez |
|---------|:----------:|:------------:|:----------------:|:--------:|:------------:|:--------:|:-------:|:-----:|
| Giliano | 1956 | 6 | Sí | Sí | Sí | Sí | Sí | Sí |
| Anita | 1991 | 5 | Sí | Sí | Sí | Sí | Sí | No |
| Sofía | 2004 | 4 | Sí | Sí | Sí | Sí | No | No |
| Nicolás | 2013 | 3 | Sí | Sí | Sí | No | No | No |

> Cada etapa tiene un audio base propio que dura 20 segundos. Si el audio de una etapa se termina, vuelve a reproducirse; no avanza a la siguiente.

### 4. Botones 3, 4 y 5: capas de sonido

Los botones 3 (**capa casa**), 4 (**capa escuela / trabajo**) y 5 (**capa país**) son capas de recuerdos del personaje elegido. Cada personaje tiene sus 3 capas de vida personales.

- Al apretar una vez uno de esos botones, la capa se reproduce **sobre el audio de la etapa** que esté sonando en ese momento.
- Cada capa dura **entre 10 y 20 segundos**.
- Las capas **no se superponen** entre sí: si se está reproduciendo una capa y el usuario presiona otro botón de capa, se detiene la anterior y empieza a sonar la última capa presionada.

### 5. Botón del encoder (Recordar y línea de tiempo)

Durante la **vejez de Giliano** existe una intervención en el audio que representa la nitidez de los recuerdos con el paso de los años: en esta etapa el audio puede corromperse, imitando la desorientación que genera el paso del tiempo o "perder el hilo".

Para recuperar la "nitidez" de la etapa se presiona **una vez el botón "recordar"** del encoder, y la vejez empieza a repetirse, ahora sin sonido distorsionado.

### 6. El final (solo con Giliano)

En la última etapa de Giliano se reproduce el audio de su vejez. Al terminar este audio, el sistema vuelve automáticamente a la primera etapa y reproduce el audio de la primera infancia. El encoder se posiciona en el valor de esa nueva etapa, aunque el usuario no haya cambiado la posición.

### 7. Pausa, play y apagado

| Acción | Cómo se hace |
|--------|--------------|
| Pausa / Play | Presión rápida del **Botón 1** (menos de dos segundos). El audio se pausa, pero el sistema sigue encendido. Al volver a presionar igual, el audio sigue sonando. |
| Apagar | Presionar el **Botón 1** por **dos segundos o más**. |

### 8. Volumen

Para subir y bajar el volumen se usa el **potenciómetro**, con valores de 0 a 100.

### 9. Reinicio / cambiar de personaje

Para cambiar de personaje, el usuario presiona el **Botón 2 durante dos segundos o más**. Si lo presiona menos tiempo no sucede nada y se mantiene en la misma pantalla.

---

## Antecedentes y fundamentos

### 1. Testimonium — Jacob Kirkegaard

La Fonoteca Nacional, institución de la Secretaría de Cultura del Gobierno de México, presenta *Testimonium*: una instalación sonora inmersiva y multicanal del artista danés Jacob Kirkegaard, que propone una aproximación a los residuos de la sociedad contemporánea a través de la escucha. La obra permite percibir las vibraciones, pulsaciones y texturas de materiales de desecho que suelen quedar fuera de nuestra atención cotidiana, al tiempo que plantea preguntas sobre el consumo excesivo y las consecuencias de aquello que tiramos a la basura.

**Qué rescatamos:** escuchar lo que normalmente ignoramos.

[Más información](https://www.gob.mx/cultura/prensa/la-fonoteca-nacional-presenta-testimonium-una-instalacion-sonora-inmersiva-del-artista-danes-jacob-kirkegaard?idiom=es)

![referente](./imagenes/referente-1.jpeg)

### 2. The Caretaker — Everywhere At The End Of Time

Proyecto musical que representa las distintas etapas de la demencia o alzhéimer (deterioro de la memoria).

**Qué rescatamos:** la degradación por etapas: el mismo material se va deshaciendo de a poco, no de golpe.

[Ver video](https://www.youtube.com/watch?v=wJWksPWDKOc)

![referente](./imagenes/referente-2.jpeg)

### 3. I am sitting in a room — Alvin Lucier

Degradación sonora. Dos grabadoras en una habitación: una reproduce una voz, el micrófono graba el sonido de la habitación y la segunda grabadora lo vuelve a grabar en bucle. Con cada ciclo, las frecuencias de la habitación se comen la voz humana hasta convertirla en un zumbido borroso e irreconocible.

**Qué rescatamos:** el espacio y la repetición como método para degradar.

[Ver video](https://www.youtube.com/watch?v=DwPMv53k-a8)

![referente](./imagenes/referente-3.jpeg)

### 4. The Disintegration Loops — William Basinski

Al intentar digitalizar antiguas grabaciones en cinta magnética de los años 80, el polvo magnético se iba desprendiendo al pasar por los cabezales, haciendo que las melodías se fueran borrando y deshaciendo en tiempo real.

**Qué rescatamos:** la pérdida como proceso físico visible.

[Ver video](https://www.youtube.com/watch?v=mjnAE5go9dI)

### 5. La fantasmología (Hauntology / Hauntología)

Es el concepto de cómo en el presente aún hay indicios del pasado. El presente está embrujado por el pasado.

**Qué rescatamos:** sonidos del pasado que vuelven como fantasmas.

[Más información](https://www.perlego.com/knowledge/study-guides/what-is-hauntology)

### 6. Sonidos de Apiao: ¿cómo suena nuestra isla?

Documental sonoro de la UC que busca capturar el ecosistema sonoro chilote y generar un archivo patrimonial: la isla de Apiao desde los oídos de niños, niñas y adolescentes.

**Qué rescatamos:** archivo sonoro de un territorio chileno, hecho con niños y niñas de la isla.

[Escuchar en Spotify](https://open.spotify.com/episode/6S1cDksKuc8zHf0zY7s3zA)

![referente](./imagenes/referente-6.jpeg)

### 7. The Forty Part Motet (2001) — Janet Cardiff

Instalación sonora de la artista canadiense Janet Cardiff que deconstruye la monumental obra coral renacentista *Spem in alium* (1570) de Thomas Tallis mediante 40 altavoces individuales dispuestos en un gran óvalo a la altura del oído humano, cada uno reproduciendo la grabación aislada de un cantante distinto.

El verdadero poder del sonido en esta pieza radica en su capacidad para transformar la música en una escultura física y emocional: mientras que en el centro de la sala el espectador percibe la armonía envolvente y celestial de las cuarenta voces unidas, al acercarse a un altavoz específico la masa coral se disuelve en una experiencia profundamente íntima y humana donde se distinguen el timbre único, la respiración y hasta las conversaciones previas de cada intérprete, convirtiendo el desplazamiento del oyente en una mezcla musical personal y catártica.

**Qué rescatamos:** separar en capas individuales; el público elige a cuál se acerca.

[Ver video](https://www.youtube.com/watch?v=FwVf548Ix8I)

![referente](./imagenes/referente-7.jpeg)

### 8. Chase Bliss Audio — Generation Loss MKII

Pedal estéreo de degradación de audio y simulación de cinta magnética. Recrea con precisión la coloración tonal, la saturación y las fallas mecánicas de videograbadoras VHS, casetes y dictáfonos envejecidos.

**Qué rescatamos:** una referencia técnica concreta de qué suena "viejo": saturación, vaivén de velocidad y fallas de cinta.

[Más información](https://www.chasebliss.com/generation-loss-mkii)

![referente](./imagenes/referente-8.1.jpeg)

### 9. Outer Wilds — Signalscope (videojuego)

Herramienta con la que apuntas y sintonizas frecuencias de audio a la distancia. Cuando estás fuera de sintonía o lejos, el sonido se escucha apagado, con eco y distorsionado, y al sintonizarlo se vuelve nítido.

**Qué rescatamos:** apagado y distorsionado cuando estás lejos, nítido cuando sintonizas.

![referente](./imagenes/referente-9.jpeg)

### 10. Critter & Guitari — Pocket Piano (2010)

Se vendió desde 2010, con 16 teclas de arce reales, y trae un parlante incorporado de 3 W. Referente fomar.

**Qué rescatamos:** objeto pequeño, de madera, con parlante incorporado de 3 W.

[Más información](https://www.wired.com/2010/11/pocket-piano-a-beautiful-hand-made-circuit-bending-synth/)

![referente](./imagenes/referente-10.jpeg)

---

## Proceso investigativo

El proyecto parte con la decisión de crear una máquina que permita visibilizar la historia de vida de distintos personajes que viven en Chile. Queríamos abarcar las distintas generaciones para poder representar las etapas que creemos más importantes dentro del desarrollo de cada persona: la adolescencia, los 20, los 30 y la vejez; definiendo también dónde se desarrollaba la historia de cada uno de acuerdo con las experiencias que cada une podría relatar, inspirándonos en personas cercanas a nuestras vidas.

Definimos distintas etapas de acuerdo con la interacción con el mundo:

- **Primera infancia:** la mayor interacción es con los padres.
- **Infancia:** entra al jardín y tiene contacto con más niños.
- **Adolescencia:** tiene un poco más de libertad y se relaciona con gente de distintas edades gracias al colegio.
- **Juventud:** salida al mundo adulto, nuevas responsabilidades.
- **Adultez:** forman familia, independencia, distintas relaciones interpersonales.
- **Vejez:** el círculo social se vuelve a hacer más pequeño, pero más leal.

Así nacieron nuestros 4 personajes:

- **Giliano:** un caballero que vive en Valparaíso.
- **Anita:** una santiaguina millennial.
- **Sofía:** una joven osornina que llega a la capital con la intención de estudiar la carrera de sus sueños.
- **Nicolás:** un adolescente que no ve la hora de salir del colegio para poder jugar Play todo el día.

Preguntamos a personas cercanas sobre los sonidos que componían sus rutinas en esas etapas y épocas. Buscamos eventos históricos que pudiesen ser importantes para nuestros personajes. Definimos gustos, personalidades, interacciones, entre otras cosas que componen la vida de una persona.

---

## Registro sonoro

### Etapas (20 s por etapa)

#### Giliano

| Etapa | Sonidos |
|-------|---------|
| Primera infancia | Latidos (todos), mamá hablando (confuso) |
| Infancia | Canicas, rebote de balón, campana de iglesia, sonidos de barcos |
| Adolescencia | Chinchineros, organillero, vinilos |
| Juventud | Chavo del 8, terminal pesquero, bote, caña |
| Adultez | Hijos pequeños, matrimonio, Juan Gabriel |
| Vejez | Pastillero, tele baja, sonido de olas lentas, latido lento |

#### Anita

| Etapa | Sonidos |
|-------|---------|
| Primera infancia | Latidos (todos), canción de cuna |
| Infancia | El señor del diario, organillero, tía del jardín cantando, Jetix, Cachureos |
| Adolescencia | Amango, reggaetón, Checho del Boom, Wii, obedece a la morsa |
| Juventud | Queda poquito Soprole, jugos Livean, bottle flip challenge, el palo de Pinilla, Harlem Shake |
| Adultez | Reunión virtual, tacos (zapato), metro, alarma, cafetera moka, click del computador, TikTok, perrito |

#### Sofía

| Etapa | Sonidos |
|-------|---------|
| Primera infancia | Latidos (todos), sonido de lluvia contra el techo, mazapán |
| Infancia | Organillero, series Disney del 2010, sonido de la Play 2 cuando no cargaba el juego, heladería Kreisel Supra, "ayayayay I am your little butterfly" |
| Adolescencia | Cartoon Network, Musical.ly, Minecraft, COD |
| Juventud | Micro, pañol, cafetería, notificaciones de celular, gato, canción de la época, aeropuerto |

#### Nicolás

| Etapa | Sonidos |
|-------|---------|
| Primera infancia | Latidos (todos), La Gallina Pintadita |
| Infancia | Minecraft, Free Fire, Dragon Ball, gritos de amigos/compañeros |
| Adolescencia | Control de Play, fútbol en la calle, ver streams, TikTok |

### Capas (10 a 20 s)

| Personaje | Casa | Escuela / Trabajo | País |
|-----------|------|-------------------|------|
| **Giliano** | Sábado Gigante, Dingolondango, tetera hirviendo, cocina | Feria de Valpo, afilando cuchillos | Terremoto de Valdivia 1962, golpe de Estado 1973, incendio de Valparaíso 2014 |
| **Anita** | Cocina, intro de Rojo Fama Contra Fama, Último Pasajero | Sonido de metro, tacones, ruidos de oficina, TikTok, conversaciones | Revolución pingüina, Copa América, pandemia |
| **Sofía** | Vacas, venta de huevos y otras cosas, tetera, sonido de los pájaros, olla a presión | Jóvenes conversando, abriendo una lata de energética, sonido de una persona dibujando, pañol de herramientas, máquina de café, bicicleta, música | Copa América, estallido social 2019, pandemia |
| **Nicolás** | Ventilador del PC, snacks, Discord, sonido de Play, "Nicolás, a comer" | Batallas de rap, timbre del colegio, niños gritando/riendo, sillas arrastrándose, six seven | Pandemia, muerte de Sebastián Piñera, Kast presidente |

# Carcasa 
Para el diseño de la carcasa queríamos algo retro, al ser un proyecto que alude a la nostalgia buscamos referentes de televisores y radios antiguas. Decidimos utilizar madera e impresión 3D para representar lo viejo y lo actual. Se hicieron bocetos con las principales ideas que teníamos en mente con la finalidad de ordenar los botones, perillas, parlantes y pantalla. Así finalmente llegamos a la creación de una carcasa que representa una radio antigua. 

Lo primero que hicimos fue hacer el marco de esta, el lugar en el que descansan los componentes de nuestro proyecto. Necesitábamos que fuera lo suficientemente ancho para que no se complicara el orden de los cables y las demás piezas.Por lo que se hizo con un listón de pino cepillado de 1x5, un marco rectangular de 30 x 18 cm unido por tarugos. Este marco fue posteriormente lijado y se redondearon los bordes con fresadora para que su diseño no se vea tan tosco.

Teniendo las medidas finales de nuestro marco se hizo un modelo 3D de las tapas que cubrirían el interior de la radio y que servirían de soporte para los componentes principales. Para poder unirlas al marco se les agregaron unas pestañas en las que aterrizarían los pernos que sujetan estas tapas; 4 pestañas por tapa.Aparte se hizo el modelado de los botones y perillas, pues queríamos que estos también tuvieran una identidad que se relacionara con nuestro proyecto. Se ocuparon distintos referentes de estas piezas en máquinas antiguas para crear las piezas finales.

Finalmente midiendo de manera precisa la distancia de los pernos en cada pestaña, se perforó la carcasa de tal manera que los pernos entraran sin mayor problema y la cabeza de estos no sobresaliera de la madera. Quedando así una carcasa cerrada y lista.

![referente](./imagenes/croquis-carcasa.png)

## Esquemático

[![esquemático del proyecto](./imagenes/esquematico.png)](./imagenes/esquematico-examen-grupo6.pdf)

[Descargar esquemático en PDF](./imagenes/esquematico-examen-grupo6.pdf)

# Proceso
|   |   |   |   |
| --- | --- | --- | --- |
| <img src="/examen/grupo-06/imagenes/03.JPG" alt="03" width="100%"> | <img src="/examen/grupo-06/imagenes/05.JPG" alt="05" width="100%"> | <img src="/examen/grupo-06/imagenes/07.JPG" alt="07" width="100%"> | <img src="/examen/grupo-06/imagenes/09.JPG" alt="09" width="100%"> |
| <img src="/examen/grupo-06/imagenes/18.JPG" alt="18" width="100%"> | <img src="/examen/grupo-06/imagenes/21.JPG" alt="21" width="100%"> | <img src="/examen/grupo-06/imagenes/23.JPG" alt="23" width="100%"> | <img src="/examen/grupo-06/imagenes/24.JPG" alt="24" width="100%"> |

## Bibliografía referentes


- Allen, P. (2023, 15 de marzo). *What is hauntology?* Perlego. https://www.perlego.com/knowledge/study-guides/what-is-hauntology
- Basinski, W. (2002–2003). *The disintegration loops* [Álbum]. 2062. Escuchar en YouTube: https://www.youtube.com/watch?v=mjnAE5go9dI
- Cardiff, J. (2001). *The forty part motet* [Instalación sonora]. Registro en video: https://www.youtube.com/watch?v=FwVf548Ix8I
- The Caretaker. (2016–2019). *Everywhere at the end of time* [Álbum]. History Always Favours the Winners. Escuchar en YouTube: https://www.youtube.com/watch?v=wJWksPWDKOc
- Chase Bliss. (2022). *Generation Loss MKII* [Pedal de efectos]. https://www.chasebliss.com/generation-loss-mkii
- Critter & Guitari. (2010). *Pocket Piano* [Sintetizador portátil]. https://www.critterandguitari.com/pocket-piano
- Laboratorio de Antropología y Arqueología Visual UC. (2023, 12 de diciembre). Sonidos de Apiao [Episodio de pódcast]. En *¿Cómo suena nuestra isla?* Spotify. https://open.spotify.com/episode/6S1cDksKuc8zHf0zY7s3zA
- Lucier, A. (1969). *I am sitting in a room* [Composición]. Registro en YouTube: https://www.youtube.com/watch?v=DwPMv53k-a8
- Mobius Digital. (2019). *Outer Wilds* [Videojuego]. Annapurna Interactive. Sobre el signalscope: https://www.mobiusdigitalgames.com/news/separating-the-signal-from-the-noise
- *Pocket piano, a beautiful, hand-made circuit-bending synth*. (2010, noviembre). Wired. https://www.wired.com/2010/11/pocket-piano-a-beautiful-hand-made-circuit-bending-synth/
- Secretaría de Cultura. (2026, 9 de noviembre). *La Fonoteca Nacional presenta Testimonium, una instalación sonora inmersiva del artista danés Jacob Kirkegaard* [Comunicado de prensa]. Gobierno de México. https://www.gob.mx/cultura/prensa/la-fonoteca-nacional-presenta-testimonium-una-instalacion-sonora-inmersiva-del-artista-danes-jacob-kirkegaard

Todo el proceso de busqueda de audios y los audios utilizados se encuentran en esta carpeta:
https://drive.google.com/drive/folders/1CSFLYid-asKM9mMamOAYelx1ns08cNVO?usp=sharing 
