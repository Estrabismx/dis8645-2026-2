# EXAMEN grupo-06 

## integrantes

- Belén Castillo / [bombobby](https://github.com/bombobby) 


- Martina Fernandez / [pumpkinguurl](https://github.com/pumpkinguurl) 

- Maite Villarroel / [maiteev](https://github.com/maiteev) 


- Nacha Zamudio / [nachazamudio](https://github.com/nachazamudio)

## Roles en el proyecto
Como grupo todos aportamos en los distintos procesos de diseño del proyecto, pero para tener un trabajo más ameno, se destacaron estas tareas para cada integrante. 
| Integrante | Rol principal | 
|---|---|
| **Belen castillo** | Carcasa, modelado , contenido sonoro |
| **Martina Fernández** | Investigación, contenido sonoro | 
| **Maite Villarroel** | Documentación,  electrónica, | 
| **Nacha Zamudio** |Pseudocódigo, Esquematico, modelado|


## Descripción sobre el proyecto 
“Una vida en sonidos” es un proyecto de máquina interactiva que recorre, a través del sonido, la vida de cuatro personas chilenas de generaciones y vidas distintas (Giliano, Anita, Sofía y Nicolás). Explorando diferentes etapas, desde el llanto de una guagua hasta la vejez, se plantea así el por qué los sonidos cotidianos despiertan recuerdos, nostalgia, y como cada generación recuerda el país de una manera distinta. Para lograrlo, un microcontrolador Raspberry Pi Pico controla un reproductor de audio con los sonidos de cada etapa de vida, y sobre ellos se suman tres capas que construyen el paisaje sonoro de cada personaje: la casa, la escuela o el trabajo y el país. El usuario se mueve por la vida de cada personaje con perillas y botones, y una pantalla le muestra en qué etapa se encuentra. Además, en la vejez de uno de los personajes el audio se corrompe para imitar el proceso natural de ir perdiendo la noción del tiempo y olvidar ciertos aspectos de su vida, y con un botón que permite "recordar", recuperar la nitidez.

La máquina se ubica sobre una mesa en diseño abierto e imita una radio antigua. El usuario la enciende con un botón y con una de las perillas, elige a uno de los cuatro personajes, cuyo nombre aparece en la pantalla. Luego gira la otra perilla, que funciona como una línea de tiempo, para avanzar o retroceder por las etapas de su vida, desde la primera infancia hasta la vejez, y la pantalla muestra la edad y el nombre de la etapa. En cada etapa suena un audio de unos 20 segundos, y el usuario puede activar o apagar con tres botones las 


# Una vida en sonidos – Lista de materiales (BOM)

| # | Componente | Cant. | Precio unidad | Subtotal | Dónde comprar |
|:-:|------------|:-----:|--------------:|---------:|---------------|
| 1 | Raspberry Pi Pico W | 1 | $14.990 | $14.990 | [raspberrypi.cl](https://raspberrypi.cl/products/raspberry-pi-pico-2-w-con-headers?variant=47160238244018) |
| 2 | Módulo reproductor MP3-TF-16P V3.0 (tipo DFPlayer Mini) | 2 | $2.990 | $5.980 | [AFEL](https://afel.cl/products/modulo-reproductor-mp3-tf-16p-v3-0) |
| 3 | Tarjeta microSD 2–32 GB (FAT32) | 1 | $12.000 | $12.000 | Buscar nombre de local en repu |
| 4 | Mini parlante 3 W, 8 Ω | 2 | $3.000 | $6.000 | [AFEL](https://afel.cl/products/mini-parlante-altavoz-de-3w) |
| 5 | Potenciómetro rotatorio 10 kΩ lineal | 1 | $500 | $500 | [AFEL](https://afel.cl/products/potenciometro-10k-ohm) |
| 6 | Pulsador (botón) | 5 | $100 | $500 | [AFEL](https://afel.cl/products/boton-tactil-tapa-12x12x7-3-interruptor) |
| 7 | Pantalla TFT LCD de 2.0″ | 1 | $20.990 | $20.990 | [MechatronicStore](https://www.mechatronicstore.cl/pantalla-tft-lcd-de-2-0/) |
| 8 | Encoder rotatorio EC11 KY-040 360 | 1 | $2.100 | $2.100 | [MechatronicStore](https://www.mechatronicstore.cl/encoder-rotatorio-brick-ky-040/) |
| 9 | Amplificador PAM8403 3 W x 2 con potenciómetro | 1 | $2.500 | $2.500 | [AFEL](https://afel.cl/products/amplificador-pam8403-3w-x-2-con-potenciometro) |
| 10 | Pack 60 cables de conexión | 1 | $2.500 | $2.500 | [AFEL](https://afel.cl/products/pack-60-cables-de-conexion) |
| 11 | Cable micro USB para cargar y transferir datos | 1 | $2.190 | $2.190 | [MechatronicStore](https://www.mechatronicstore.cl/cable-micro-usb-de-datos/) |
| 12 |Pino Certificado Seco Cepillado 1x5 3,2 m | 1 | $3.450 | $3.450 | [MechatronicStore](https://www.sodimac.cl/sodimac-cl/articulo/110284602/Pino-Certificado-Seco-Cepillado-1x5-3,2-m/110284604?kid=kid=dis_goomkt_401927&gad_source=1&gad_campaignid=24343166842&gbraid=0AAAAADwvWM9LiKS1NnT2G7f4169q9w3S7&gclid=CjwKCAiA8t7YBhB2EiwAzCSaBOTNOk13nGK8ZTqB_OuXDfkb4VgOu1TQrCfOOE5VDtABV_wl9pFr7hoCw2wQAvD_BwE/) |
| 13 | Filamento PLA Blanco 1kg Creality | 1 | $13.890 | $13.890 | [MechatronicStore](https://www.todotoner.cl/impresoras/impresoras-3d/filamentos/pla-1kg-blanco?gad_source=1&gad_campaignid=1059548761&gbraid=0AAAAADmvC_NiGS-4wmaRPTE6IQk8vLeht&gclid=CjwKCAiA8t7YBhB2EiwAzCSaBNThxGNLRJLCIDT1JFzLHFWWFr80cEuV70bh056HrMyHhV7vuzap5RoCy3sQAvD_BwE/) |
| 13 | Filamento PLA Beige 1kg Creality | 1 | $13.890 | $13.890 | [MechatronicStore](buscar un link) |


| | **Total** | | | **$88.090** | |

# Detalle de los componentes del proyecto 
 
- **Perilla 1 (potenciómetro B10k):**
Control de volumen 

- **Perilla 2 (encoder):**
Navegador de etapas / Elección personaje / Botón Recordar

- **Botones(5):**

Botón 1: Encendido y apagado / play y pausa 

Botón 2: Selección / Reinicio

Botón 3: Capa Casa

Botón 4: Capa Escuela / Trabajo

Botón 5: Capa País

**1.Inicio del sistema**

Al presionar el Botón 1, por dos segundos o más, se inicia el sistema, se prende la pantalla mostrando el Título del  en la parte superior “Una vida en sonidos”, junto con el menú de selección de personajes y con un mensaje “elige tu vida”. Rango de 1 a 4.

De izquierda a derecha, ordenados por año de nacimiento, los personajes son: Giliano(1956), Anita(1991), Sofía(2004) y Nicolás(2013). 

**2.  Seleccionar personaje**
Para elegir personaje, el usuario debe usar el Encoder cambiando entre las cuatro opciones disponibles, para luego seleccionar el personaje presionando el Botón 2. 

**3. Inicio interacción**
Al seleccionar el personaje, el sistema cambia el menú a el navegador de etapas (vida), El encoder cambia su función para recorrer las distintas etapas de vida del personaje elegido y cada vida termina en una etapa distinta, entonces recorrido termina dependiendo de cada personaje y cuánto ha durado su vida hasta hoy.   

La pantalla muestra el rango de edad y el nombre de la etapa en la que se encuentra (primera infancia, infancia, adolescencia, juventud, adultez, vejez). Así el usuario puede avanzar o retroceder entre las distintas etapas y saber cuantas etapas faltan.

**División de las etapas**

Le puse encabezados a las columnas. Si tu tabla tenía otros nombres, cámbialos en la primera fila.

| Etapa | Edad | Características |
|-------|:----:|-----------------|
| Primera infancia | 0–5 | Entrada al jardín; primeros pares |
| Infancia | 6–11 | Colegio; muchos más niños y adultos alrededor |
| Adolescencia | 12–18 | Grupos de pares; círculos más allá de la familia |
| Juventud | 19–29 | Universidad, trabajo, autonomía |
| Adultez | 30–59 | Trabajo estable, familia, hijos |
| Vejez | 60–80 | Jubilación, cuerpo, memoria |

Según esto:

Giliano. Tiene todas las etapas (1956)

Anita. 5 etapas (1991)

Sofía. 4 etapas (2004)

Nicolás. 3 etapas (2013):

Cada etapa tiene un audio base propio que dura 20 segundos. Si el audio de las etapas se termina, este vuelve a reproducirse, no avanza a la siguiente.

**4. Botones (3,4 y 5) y capas de sonido**

Respecto a los siguientes botones: botón 3 (capa casa), botón 4 (capa escuela/trabajo y botón 5 (capa país), estos son capas de recuerdos del personaje que fue elegido, cada personaje tiene sus 3 capas de vida personales, el usuario al apretar una vez uno de esos botones, se reproduce la capa sobre el audio de etapa de vida que se esté presente en ese momento. La capa dura entre 10 y 20 segundos y no se puede superponer con las otras capas. Si se está reproduciendo una capa y el usuario presiona otro botón de capa distinto, se deja de reproducir la capa anterior y empieza a sonar el audio de la última capa presionada. 

**5.Botón Encoder (Recordar y linea de tiempo)**

Durante la etapa de vejez de Giliano existe una intervención en el audio, el cual representa la nitidez de los recuerdos por el paso de los años, es decir, en esta etapa es posible que el audio se corrompa, imitando la desorientación generada por el paso de los años o “perder el hilo”.

Para recuperar la “nitidez” de la etapa se puede presionar el botón de “recordar” del encoder una vez y se empieza repetir la vejez pero ahora sin sonido distorsionado.

**6. El final (sólo con Giliano)**

En la última etapa de Giliano,  se reproduce el audio de su vejez, al terminar este audio automáticamente el sistema vuelve a la primera etapa reproduciendo el audio de la etapa primera infancia. El encoder se posiciona en el valor de esa nueva etapa aunque el usuario no haya alterado la posición. 

**7. Pausa-play y Apagado**

El usuario puede pausar la interacción presionando el Botón 1 por menos de dos segundos (presión rápida). De esta manera el audio se pausa pero el sistema sigue encendido. Si vuelve a presionar el botón de la misma manera se ejecuta la función de Play y se reproduce nuevamente el audio. 

En el caso de querer apagar el sistema, el usuario también presiona el Botón 1 pero esta vez por dos segundos o más. 

**8. Volumen**

Para subir y bajar el volumen se usa el potenciómetro teniendo valores de 0 a 100. 

**9. Reinicio / cambiar de personaje**

Si el usuario desea cambiar de personaje puede presionar el Botón 2 durante dos segundos o más. En caso de ser menos tiempo no sucede nada y se mantiene en la misma pantalla. 

# Antecedentes y fundamentos:

1- La Fonoteca Nacional, institución de la Secretaría de Cultura del Gobierno de México, presenta Testimonium: una instalación sonora inmersiva y multicanal, del artista danés Jacob Kirkegaard, que propone una aproximación a los residuos de la sociedad contemporánea a través de la escucha. La obra permite percibir las vibraciones, pulsaciones y texturas de materiales de desecho que suelen quedar fuera de nuestra atención cotidiana, al tiempo de que plantea preguntas sobre el consumo excesivo y las consecuencias de aquello que tiramos a la basura. 
Que rescatamos: Escuchar lo que normalmente ignoramos.

https://www.gob.mx/cultura/prensa/la-fonoteca-nacional-presenta-testimonium-una-instalacion-sonora-inmersiva-del-artista-danes-jacob-kirkegaard?idiom=es 

![referente](./imagenes/referente-1.jpeg)

2- The Caretaker - Everywhere At The End Of Time
Proyecto musical que representa las distintas etapas de la demencia o alzheimer (deterioro de la memoria)
Que rescatamos: La degradación por etapas: el mismo material se va deshaciendo de a poco, no de golpe.

 https://www.youtube.com/watch?v=wJWksPWDKOc
 
![referente](./imagenes/referente-2.jpeg)

3- I am sitting in a room Alvin Lucier
Degradación sonora. 2 grabadoras en una habitación: Una reproduce una voz, el micrófono graba el sonido de la habitación, y la segunda grabadora lo vuelve a grabar en bucle. Con cada ciclo, las frecuencias de la habitación se comen la voz humana hasta convertirla en un zumbido borroso e irreconocible. 
Que rescatamos: El espacio y la repetición como método para degradar.

https://www.google.com/search?q=3-+I+am+sitting+in+a+room+Alvin+Lucier&oq=3-+I+am+sitting+in+a+room+Alvin+Lucier&gs_lcrp=EgZjaHJvbWUyBggAEEUYOTIHCAEQIRifBTIHCAIQIRifBdIBBzgyMGowajeoAgCwAgA&sourceid=chrome&source=chrome.ob&ie=UTF-8#fpstate=ive&vld=cid:dc1ec962,vid:DwPMv53k-a8,st:0

![referente](./imagenes/referente-3.jpeg)

4- The Disintegration Loops (de William Basinski)
Al intentar digitalizar antiguas grabaciones en cinta magnética de los años 80, el polvo magnético se iba desprendiendo al pasar por los cabezales, haciendo que las melodías se fueran borrando y deshaciendo en tiempo real. 
Que rescatamos:La pérdida como proceso físico visible.

https://www.youtube.com/watch?v=mjnAE5go9dI 


5- La fantasmología o Hauntology/Hauntología en general
Es el concepto de como en el presente aún hay indicios del pasado. El presente está embrujado por el pasado.
Que rescatamos: Sonidos del pasado que vuelven como fantasmas.

https://www.perlego.com/knowledge/study-guides/what-is-hauntology 


6- SONIDOS DE APIAO:¿como suena nuestra isla? 
Documental sonoro de la UC que busca capturar el ecosistema sonoro chilote y generar un archivo patrimonial. 
 la isla de Apiao desde los oídos de niños, niñas y adolescentes 
Que rescatamos: Archivo sonoro de un territorio chileno, hecho con niños y niñas de la isla. 

https://open.spotify.com/episode/6S1cDksKuc8zHf0zY7s3zA 

![referente](./imagenes/referente-6.jpeg)

7- The Forty Part Motet (2001), de la artista canadiense Janet Cardiff, es una instalación sonora que deconstruye la monumental obra coral renacentista Spem in alium (1570) de Thomas Tallis mediante 40 altavoces individuales dispuestos en un gran óvalo a la altura del oído humano, cada uno reproduciendo la grabación aislada de un cantante distinto. El verdadero poder del sonido en esta pieza radica en su capacidad para transformar la música en una escultura física y emocional: mientras que en el centro de la sala el espectador percibe la armonía envolvente y celestial de las cuarenta voces unidas, al acercarse a un altavoz específico la masa coral se disuelve en una experiencia profundamente íntima y humana donde se distinguen el timbre único, la respiración y hasta las conversaciones previas de cada intérprete, convirtiendo el desplazamiento del oyente en una mezcla musical personal y catártica.
Que rescatamos: Separar en capas individuales; el público elige a cuál se acerca.

https://www.youtube.com/watch?v=FwVf548Ix8I 

![referente](./imagenes/referente-7.jpeg) 

8- Chase bliss audio Generation Loss MKII 
pedal estéreo de degradación de audio y simulación de cinta magnética Recrea con precisión la coloración tonal, la saturación y las fallas mecánicas de videograbadoras VHS, casetes y dictáfonos envejecidos. 
Que rescatamos: Una referencia técnica concreta de qué suena “viejo”: saturación, vaivén de velocidad y fallas de cinta.

https://www.chasebliss.com/generation-loss-mkii 

![referente](./imagenes/referente-8.1.jpeg) 


9- Outerwilds | Signalscope (videojuego)
Herramienta con la que apuntas y sintonizas frecuencias de audio a la distancia; cuando estás fuera de sintonía o lejos, el sonido se escucha apagado, con eco y distorsionado, y al sintonizarlo se vuelve nítido 
Que rescatamos: Apagado y distorsionado cuando estás lejos, nítido cuando sintonizas.

![referente](./imagenes/referente-9.jpeg)

10- Critter & Guitari Pocket Piano (2010):  Se vendió desde 2010, con 16 teclas de arce reales, y trae un parlante incorporado de 3 W, referente fomar 
Que rescatamos: Objeto pequeño, de madera, con parlante incorporado de 3 W.

https://www.wired.com/2010/11/pocket-piano-a-beautiful-hand-made-circuit-bending-synth/ 

![referente](./imagenes/referente-10.jpeg)

# Proceso investigativo

El proyecto parte con la decisión de crear una máquina que permita visibilizar la historia de vida de distintos personajes que viven en Chile. Queríamos abarcar las distintas generaciones para poder representar las etapas que creemos más importantes dentro del desarrollo de cada persona: la adolescencia, los 20's, los 30’s y la vejez; así también definiendo donde se desarrollaba la historia de cada uno de acuerdo a las experiencias que cada une podría relatar inspirandonos en personas cercanas a nuestras vidas. 

Definimos distintas etapas de acuerdo a la interacción con el mundo: primera infancia, donde la mayor interacción es con los padres; infancia, entra al jardín y tiene contacto con más niños; adolescencia, tiene un poco más de libertad, se relaciona con gente de distintas edades gracias al colegio; Juventud, salida al mundo adulto, nuevas responsabilidades; adultez, forman familia, independencia, distintas relaciones interpersonales; y la vejez, el círculo social se vuelve a hacer más pequeño pero más leal.

Así nacieron nuestros 4 personajes: Giliano, un caballero que vive en valparaíso; Anita, una santiaguina millenial; Sofía, una joven osornina que llega a la capital con la intención de estudiar la carrera de sus sueños; y Nicolás, un adolescente que no ve la hora de salir del colegio para poder jugar play todo el día. 
Preguntamos a personas cercanas sobre los sonidos que componían sus rutinas en esas etapas y épocas. Buscamos eventos históricos que pudiesen ser importantes para nuestros personajes. Definimos gustos, personalidades, interacciones, entre otras cosas que componen la vida de una persona. 
--- 
# Registro sonoro
- ETAPAS - 20sg por etapa
**Giliano:**
  
primera infancia: latidos (todos), mamá hablando (confuso)

infancia: canicas, rebote de balón, campana iglesia, sonidos de barcos

adolescencia:  chinchineros, organillero, vinilos

juventud: chavo del 8, terminal pesquero, bote, caña 

adultez: hijos pequeños,matrimonio, juan gabriel 

vejez: pastillero, tele baja, sonido de olas lentas, latido lento.

**Anita:**
primera infancia: latidos (todos), canción de cuna

infancia: el señor del diario, organillero, tia del jardin cantando, jetix, cachureos

adolescencia: amango, reggaeton, checho del boom, wii, obedece a la morsa

juventud: queda poquito soprole, jugos livean, bottle flip challenge, el palo de pinilla, harlem shake 

adultez: reunión virtual, tacos(zapato), metro, alarma, cafetera moka, click del computador, tiktok, perrito

**Sofía:**

primera infancia:latidos (todos), sonido de lluvia contra el techo, mazapán

infancia: organillero, series disney del 2010, sonido de plei 2 cuando no te cargaba el juego,  heladeria kreisel supra, organillero, ayayayay i am your little butterfly

adolescencia:cartoon network, musically, minecraft, cod

juventud: micro, pañol, cafetería, notificaciones de celular, gato, canción de la época, aeropuerto
  
**Nicolás:**

primera infancia: latidos (todos), la gallina pintadita

infancia: minecraft, freefire, dragon ball, gritos de amigos/compañeros.

adolescencia:control de play, fútbol calle, ver streams, tiktok

- CAPAS - 10 - 20sg
**Casa:**
   
Giliano: sábado gigante,dingolondango, tetera hirviendo, cocina

Anita: cocina, intro rojo fama contra fama, último pasajero

Sofía: vacas, venta de huevos y otras cosas,tetera, sonido de los pájaros, olla presión

Nicolás: ventilador de pc, snacks, discord, sonido de play, “nicolás, a comer”

**Escuela/trabajo:**

Giliano: feria de valpo, afilando cuchillos

Anita: sonido de metro, tacones, ruidos de oficina, tiktok, conversaciones

Sofía: jovenes conversando, abriendo una lata de energética, sonido de una persona dibujando, pañol de herramientas, maquina de café, bicicleta, música 

Nicolás: batallas de rap, timbre de colegio, niños gritando/riendo, sillas arrastrándose, six seven,

**País:**

Giliano: terremoto de Valdivia 1962, golpe de estado 1973, incendio de Valparaíso 2014.

Anita: rev. pingüina, copa américa, pandemia

Sofía: copa américa, estallido social 2019, pandemia.

Nicolás: pandemia, muerte de Sebastían Piñera, Kast presidente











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
