# Integrantes
- Magdalena Balart [_(magdalenabalart)_](https://github.com/disenoUDP/dis8645-2026-2-procesos-2/tree/main/02-magdalenabalart)
- Catalina Oyanedel [_(catalinaoyanedel-01)_](https://github.com/disenoUDP/dis8645-2026-2-procesos-2/tree/main/17-catalinaoyanedel-01)
- Yaira Ruiz [_(yairaruiz)_](https://github.com/disenoUDP/dis8645-2026-2-procesos-2/tree/main/26-yairaruiz)
- Marcela Zuñiga [_(marcezm)_](https://github.com/disenoUDP/dis8645-2026-2-procesos-2/tree/main/32-marcezm)

## Roles del equipo

| Integrante | Rol | 
|---|---|
| **Magdalena Balart** | Programación y sistema |
| **Catalina Oyanedel** | Investigación, contenido sonoro y documentación | 
| **Yaira Ruiz** | Electrónica y hardware | 
| **Marcela Zuñiga** | Diseño físico y pseudocódigo |

# Planteamiento conceptual
El proyecto surge desde el interés de trabajar con la biodiversidad de nuestro país, planteándonos el desafío de cómo abordar esta temática desde una mirada sensible y actual. 

Tenemos como principal influencia teórica el libro _Seguir con el Problema_ de Donna Haraway (bióloga, filósofa y académica estadounidense) quien plantea nuestra situación actual, a nivel mundial, definiéndola como tiempos confusos, turbios y problemáticos. A pesar de esto, invita a, de alguna manera, _"seguir con el problema"_, sin posicionarnos ante la posibilidad de futuros apocalípticos ni de salvación, sino entender la gran cantidad de posibilidades que existen a través de distintos lugares, tiempos, materias y significados. O en sus palabras,

> de hecho, seguir con el problema requiere aprender a estar verdaderamente presentes, no como un eje que se esfuma entre pasados horribles o edénicos y futuros apocalípticos o de salvación, sino como bichos mortales entrelazados en miríadas de configuraciones inacabadas de lugares, tiempos, materias, significados (Donna Haraway, 2019).

Desde este marco teórico entendemos que no tenemos certeza del futuro de los ecosistemas, especialmente de los más sensibles y de las especies amenazadas que los habitan, por lo que nosotras abordamos este problema desde las posibilidades disponibles en nuestro contexto, a través de distintos medios (máquinas programadas, electrónicas y sonoras, y piezas gráficas), para replantear la relación que establecemos con las especies a través de la escucha atenta y una experiencia que nos permitirá contemplar su presencia y ausencia, y por sobre todo, visibilizar las relaciones que inevitablemente transforman el entorno.

## Estado del arte
Desde este planteamiento podemos abordar el estado del arte desde distintas áreas que aportan al desarrollo del proyecto.

### 1. Paisaje sonoro y biodiversidad

**Bernie Krause**

Es músico y ecologista. Ha dedicado 53 años a grabar sonidos de la naturaleza, fundando en 1968 la organización _Wild Sanctuary_, donde se dedican a la grabación y el archivo de paisajes sonoros naturales.

Su trabajo permite evidenciar los cambios ecosistémicos que se producen en distintos hábitats, planteando que la crisis climática sí puede ser escuchada. Así, acuñó tres expresiones para definir sus contenidos: la geofonía, la antropofonía y la biofonía.

- Geofonía: “sonidos naturales no biológicos como el sonido del agua en un arroyo, una tormenta, el viento que sopla de un árbol o la hierba en un prado, el movimiento de la tierra.”
- Antropofonía: “la tercera fuente de sonido es producida por humanos y se llama antropofonía (antropo = humano)”
- Biofonía: “el sonido colectivo producido por estos organismos en un hábitat determinado en un momento determinado se llama biofonía (bio = vida… los sonidos de los organismos vivos).”

Este último concepto es el que trabajamos, enfocándonos principalmente en sonidos y vocalizaciones emitidos por especies amenazadas.

Bernie Krause cuenta con un proyecto, _This Is What Extinction Sounds Like_, en el que a través de grabaciones tomadas en lugares específicos, bajo las mismas condiciones, demuestra cómo a través del tiempo va bajando la presencia de especies.

### 2. Codificar naturaleza

**The Nature of Code**

Creado por Shiffman, es un ”recurso en línea y un libro impreso que explora las propiedades evolutivas y emergentes impredecibles de la naturaleza en el software a través del marco de codificación creativa Processing”, a través de algoritmos, números y distribuciones aleatorias.

**Tortugas, termitas y atascos de tráfico: exploraciones sobre micromundos masivamente paralelos.**

Este libro escrito por Mitchel Resnick explora los sistemas descentralizados que se encuentran en el día a día y en la naturaleza, y cómo poder codificar este tipo de fenómenos con el lenguaje StarLogo, definiendo la aleatoriedad como un papel importante en los procesos autoorganizados para la exploración de distintas opciones.

### 3. Instalaciones y máquinas sonoras

**Nature Manifesto**

La artista Björk junto a Aleph Molinari presentan _Nature Manifesto_, una instalación sonora en el Centre Pompidou de París que combina arte y tecnología para recrear los sonidos de animales extintos y en peligro de extinción, buscando sensibilizar al público sobre la pérdida de biodiversidad. El proyecto también marcó un hito en el uso de inteligencia artificial en el arte contemporáneo. IRCAM ha descrito el proceso como una "simbiosis entre lo humano y lo tecnológico", permitiendo que las voces de las especies extintas resuenen nuevamente.

**Percy-Synth - GC Lab**

PercuSynth es un laboratorio portátil de experimentación con electrónica, programación y síntesis de audio, desarrollado por GC Lab Chile. A este sintetizador se le pueden agregar distintas funciones/librerías de audio, contando con paisajes sonoros y de animales:

`paisajes_relax_leds` — Paisajes sonoros para relajar

- 10 capas sintetizadas en tiempo real (sin samples) que se combinan libremente: viento, olas, campanitas, gotas de agua, grillos, fogata, lluvia, cuenco tibetano, arroyo y pájaros
- Cada botón enciende una capa (toque = principal, mantener >0.6 s = alterna). Todo seco y natural, sin delay ni reverb
- Dos anillos WS2812 de 30 LEDs (afuera = eventos, adentro = ambiente). Arranca en silencio. Requiere FastLED

`sinfonia_natural` — Bosque + música en una escala celestial
- Agua, aves, campanitas y una música que acompaña, todo en E · F# · G# · A · B · D# (Mi mayor sin el 6º grado). Hasta las aves cantan en la escala
- POT3 = densidad como en industrial_matriz: abajo sólo el bosque, al subir entran los instrumentos en orden y sus notas por prioridad. POT2 = música ↔ naturaleza, POT4 = una vertiente grabada que suena continua
- BTN2 = escena nueva con otros instrumentos (5 paletas: bosque, cristal, nocturno, amanecer, agua) · BTN3 un ave · BTN4 cascada de campanitas · BTN5 uno de 9 animales grabados (CC0, dentro del firmware, sin microSD). Partición Huge APP. Requiere FastLED

### 4. Educación ambiental sonora

**Museo bioacústico**

Es una organización sin fines de lucro que busca conectar a la gente con la vida silvestre a través de la puesta en valor del patrimonio natural sonoro.

https://museobioacustico.org/nosotros 

**Escucha atenta - Sonidos de aves**

Incorporando herramientas de inteligencia artificial y grabaciones de paisajes sonoros, detectan de manera fidedigna a las aves de chile y generan un repositorio para escuchar aves, con herramientas que vinculan la imagen del ave con su sonido y una descripción breve.

sonidosdeaves.cl 

## Referentes de diseño

`01. ARTISTAS Y OBRAS`

### Carlos Cabezas

Carlos Cabezas es un músico, productor y artista sonoro chileno con más de 40 años de trayectoria. Su trabajo destaca por la experimentación electrónica, el autodidactismo y el cruce entre la música, las artes visuales, el cine y el teatro. Sobre su recorrido artístico, Arteaga (2025) señala: “Desde los días fundacionales de Electrodomésticos, pasando por su carrera solista, proyectos como La Banda del Dolor, Cordillera y sus incursiones en el bolero y la experimentación sonora, su obra se ha transformado en un mapa sonoro que refleja tanto la historia personal del artista como la evolución cultural del país.” (párr. 1)

Como referentes para este proyecto, consideramos una obra de su autoría y otra en la que participó como compositor:

#### Cordillera: álbum realizado en conjunto a Ángelo Pierattini

Respecto al enfoque conceptual de este disco, Carlos Cabezas explica:

> “Cordillera plantea un paisaje sonoro, por ejemplo, como lo dice el nombre, plantea un espacio, una sensación, un territorio. Y las sensaciones y reflexiones que pueden venir de ahí, de lo que puede ser la experiencia de vida en ese espacio.” (Arteaga, 2025, párr. 12)

Por su parte, Ángelo Pierattini complementa esta visión señalando que el álbum contiene “composiciones muy sensibles, mínimas en su vestidura, mucha atmósfera, una que lograra llevarnos a un espacio tan enigmático como la cordillera” (La Tercera, 2024, párr. 3).

De este álbum rescatamos su propuesta conceptual en torno al paisaje sonoro, ya que nos permite abordar la idea del espacio y las sensaciones propias de los distintos territorios que estamos abordando.

[Escuchar álbum](https://www.youtube.com/watch?v=GS2s04lrvJQ&list=OLAK5uy_kAeUhNzJDxWLnzSldMlwBvJNGEk6lieLc)

#### Blanco

Blanco es una obra de danza contemporánea sobre la vastedad de la naturaleza y la forma en que nos afecta y conecta, cocreada por tres figuras de las artes escénicas: Rodrigo Pérez, Andrés Poirot y Claudia Vicuña. La puesta en escena indaga en la sensación de inmensidad de un paisaje y en el silencio interior que se alcanza al contemplarlo (Centro Cultural Gabriela Mistral, s. f.).

La composición musical estuvo a cargo de Carlos Cabezas, quien construye un ambiente envolvente, cristalino y natural. Según explicó Claudia Vicuña, la obra se concibe como un paisaje en el que los elementos coexisten sin jerarquías, permitiendo que sea el propio espectador quien vincule sus componentes (Radio Universidad de Chile, 2019).

De esta propuesta rescatamos tanto la composición musical, que evoca al entorno natural, como la noción de un paisaje abierto, donde cada cada elemento pueda existir individualmente y que el usuario sea quien le da sentido a lo que escucha.

[Blanco](https://www.youtube.com/watch?v=KTKLvBF6utY)

### Felipe Otondo

Felipe Otondo es ingeniero acústico, con una maestría en Acústica en la Universidad de Aalborg (Dinamarca), y compositor: estudió composición en la Carl Nielsen Academy of Music y realizó un doctorado en composición musical en la Universidad de York. Actualmente dirige el Instituto de Acústica de la Universidad Austral de Chile y, desde 2019, lidera el proyecto Soundlapse, vinculado a un proyecto Fondecyt sobre una herramienta espacio-temporal para aplicaciones creativas y educativas de grabaciones de paisaje sonoro de humedales.

Soundlapse se organiza en tres líneas de investigación: detección de fauna, creación artística y educación ambiental. En la primera, usan inteligencia artificial para detectar de manera fidedigna las aves de Chile y generar un repositorio para escucharlas, que vincula la imagen del ave con su sonido y una breve descripción.

[Repositorio de Aves](https://www.sonidosdeaves.cl)

----

`02. CARCASA E INTERFAZ`
### Fieldtone – Weaver Handheld

Weaver Handheld es un instrumento electrónico portátil desarrollado por Fieldtone, una marca británica dedicada a la creación de dispositivos de experimentación sonora. El instrumento permite capturar, manipular y transformar sonidos mediante un micrófono incorporado, controles físicos y una interfaz que facilita la exploración de distintas posibilidades sonoras. Su diseño destaca por una carcasa compacta, una distribución sencilla de sus controles y una estética que integra elementos funcionales y visuales.

Queremos rescatar de este referente la carcasa e interfaz, para realizar gráficas en vinilo o grabado láser. Por ejemplo, con la perilla, utilizando las siluetas de las especies para indicar donde se encuentra el usuario, hacer que la interacción sea más fácil de entender y permita la exploración autónoma.

![Fieldtone – Weaver Handheld](./imagenes/referente-carcasa.png)

### Ledges EARTHQUAKER DEVICES

Ledges es un pedal de efectos electrónico desarrollado por la marca estadounidense EarthQuaker Devices. Se trata de un dispositivo de reverberación que permite modificar las características espaciales de un sonido mediante tres modos: Room, Hall y Plate, que generan distintos tipos de resonancia y profundidad. Cuenta con controles físicos mediante perillas para ajustar parámetros como la duración de la reverberación (Length), la intensidad del efecto (Mix) y la atenuación de frecuencias agudas (Damping). Además, incorpora un selector de modos y una perilla para guardar y recuperar hasta seis configuraciones de sonido. 

De esta propuesta rescatamos la organización de su interfaz física y la manera en que distribuye los controles para facilitar la manipulación sonora. Nos interesa especialmente la incorporación de indicadores gráficos alrededor de las perillas y selectores, que permiten comprender visualmente las distintas opciones de configuración. 

![Ledges EARTHQUAKER DEVICES](./imagenes/referente4.png)

----

`03. PROYECTOS DE DISEÑO`

### Bird Sounds (2017)

Bird Sounds es un proyecto interactivo desarrollado por Manny Tan, Kyle McDonald y el equipo de Google Creative Lab, que utiliza inteligencia artificial y aprendizaje automático para organizar y visualizar miles de grabaciones de sonidos de aves. A través de una técnica llamada t-SNE, el sistema identifica similitudes entre los registros sonoros y los representa en un mapa visual, agrupando aquellos que presentan características similares. Para realizar este proceso, el sistema analiza únicamente los audios, sin recibir información previa sobre los nombres o las especies de las aves. 

Rescatamos la posibilidad de transformar una colección de registros sonoros en una experiencia interactiva. Buscamos utilizar los registros sonoros de distintas especies chilenas en peligro de extinción como una forma de acercar al usuario a la biodiversidad. 

![Bird Sounds](./imagenes/referente5.png)

--- 

`04. REFERENTES SONOROS`

### PercuSynth – GC Lab Chile

PercuSynth es un instrumento electrónico desarrollado por GC Lab Chile, que combina funciones de caja de ritmos, controlador MIDI y sintetizador polifónico. Su diseño permite experimentar con la creación y manipulación de sonidos mediante controles físicos y componentes electrónicos, explorando distintas posibilidades de composición sonora.

De este referente rescatamos las posibilidades de experimentación rítmica y creación de composiciones a partir de sonidos. Nos interesa explorar cómo estas herramientas pueden utilizarse para complementar los registros bioacústicos de las especies de nuestro proyecto, incorporando elementos rítmicos y sonoros que permitan enriquecer la experiencia de escucha.

[Escuchar sintetizador](https://youtube.com/shorts/DbD2s_9ED9s)

### Proto-Synth V2.0 – GC Lab Chile

Proto-Synth V2.0 es un instrumento electrónico experimental desarrollado por GC Lab Chile, orientado a la exploración y creación de sonidos mediante síntesis digital. A través de sus controles físicos, permite modificar y experimentar con diferentes parámetros sonoros, generando texturas y composiciones electrónicas.

De este referente rescatamos la experimentación con la síntesis y la manipulación de sonidos para construir ambientes y paisajes sonoros. Nos interesa explorar cómo complementar los registros originales de las especies con recursos de síntesis sonora, creando atmósferas que evoquen sus hábitats y permitan generar una experiencia de escucha más envolvente.

[Escuchar sintetizador](https://youtube.com/shorts/6owidjx-n7g)

### 4300 km – Grabaciones de campo de artistas chilenos (2017)

4300 km es una compilación sonora publicada en 2017 por Tsonami Records, sello dedicado al paisaje sonoro, la música experimental y el arte sonoro. El álbum reúne trabajos de trece artistas chilenos que utilizan grabaciones de campo realizadas en distintos territorios del país, desde el desierto de Atacama hasta la Patagonia. Entre sus registros se encuentran sonidos de humedales, ambientes naturales, agua y distintos espacios del territorio nacional. La compilación busca presentar una radiografía del paisajismo sonoro en Chile a través de grabaciones que documentan las características acústicas de cada lugar.

Rescatamos el uso de grabaciones de campo como una herramienta para registrar y dar a conocer los sonidos de los distintos territorios. Nos interesa especialmente cómo estos registros permiten acercarnos a los ambientes naturales a través de la escucha.

[4300 km: Grabaciones de campo de artistas chilenos](https://tsonamirecords.bandcamp.com/album/4300-km-grabaciones-de-campo-de-artistas-chilenos)


----------

# Bio-Synth
El proyecto consta de dos aristas: una máquina sonora y un pieza gráfica informativa.

1. La máquina sonora que permite escuchar, silenciar y superponer los sonidos de distintas especies mediante perillas, generando composiciones sonoras que surgen de la combinación de sus voces. Así, el instrumento funciona tanto como un pequeño archivo de biodiversidad sonora como una herramienta de exploración y composición de un imaginario de paisaje sonoro. 

2. Un folleto-afiche impreso en ambas caras, que nos permite profundizar en el conocimiento de las especies que construyen el paisaje sonoro y cómo estas se relacionan las unas con las otras.

## Selección de especies y metodología
Para la selección de especies, se utilizó la base de datos del [Listado de Especies Clasificadas desde el 1º al 20º Proceso de Clasificación RCE (actualizado a octubre de 2026)](https://clasificacionespecies.mma.gob.cl/procesos-de-clasificacion/) del Ministerio del Medio Ambiente.

A partir de esta base con 1600 especies, se realizó el filtrado de datos con Claude con los siguientes criterios:

> **1. Columnas a conservar (en este orden):**   
>
>   - Nombre común
>   - Nombre científico
>   - Endémica
>   - Distribución regiones
>   - Categoría vigente
>   - Categoría anterior
>   - Categoría ante anterior
> 
> **2. Filtros de filas (deben cumplirse los tres a la vez):**   
>
>   - Reino: solo "Animalia"
>   - Clase: Amphibia, Mammalia, Insecta y Aves
>   - Categoría vigente: solo CR, EN y VU

Desde este filtrado que llegó a 197 especies se fue analizando y seleccionando a partir de la disponibilidad de sonidos que se encontraban principalmente en estas fuentes:

- [Museo Bioacústico](https://museobioacustico.org)
- [iNaturalist](https://www.inaturalist.org)
- [Xeno-canto](https://xeno-canto.org/explore)

La información se organizó en cuatro categorías: mamíferos, aves, anfibios e insectos. Cada categoría contiene tres especies, una que representa principalmente a cada zona del país (norte, centro y sur). Desde la selección se realizó realizó una tabla con la información necesaria para la máquina y el folleto. 

## Anfibios

| Imagen | Zona | Regiones | Clase | Nombre común | Nombre científico | Endémica | Categoría vigente | Categoría anterior | Categoría ante anterior | Sonido y créditos | Créditos imagen |
|---|---|---|---|---|---|---|---|---|---|---|---|
| ![sapo de Atacama](./imagenes/sapo-de-atacama.png) | Norte | II, III, IV | Amphibia | sapo de Atacama | *Rhinella atacamensis* | SI | VU | EN(XV-III), IC(IV) | VU [Bufo atacamensis] | [Ariel Cabrera Foix - iNaturalist](https://www.inaturalist.org/observations/410073416) | [Javier Navarro Mendez - iNaturalist](https://www.inaturalist.org/observations/416766489) |
| ![ranita de Los Queules](./imagenes/ranita-de-los-queules.png) | Centro | VII | Amphibia | ranita de Los Queules | *Eupsophus septentrionalis* | SI | EN | | | [Omar Bravo Rodríguez - iNaturalist](https://www.inaturalist.org/observations/317662910) | [Eduardo Muñoz Orellana - iNaturalist](https://www.inaturalist.org/observations/191808611) |
| ![ranita de Darwin](./imagenes/ranita-de-darwin.png) | Centro-Sur | VIII, IX, XIV, X, XI | Amphibia | ranita de Darwin | *Rhinoderma darwinii* | NO | EN | EN(VIII-IX) IC(X-XI) | EN | [Marc Anderson - iNaturalist](https://www.inaturalist.org/observations/402378915) | [Juani Andrea Huerañanco - iNaturalist](https://www.inaturalist.org/observations/267774107) |

### Descripción y conexiones: anfibios

| Nombre común | Descripción y conexiones |
|---|---|
| sapo de Atacama | Oasis y esteros del desierto costero. Sus huevos son depredados por la rana africana invasora. Amenaza: sequía y extracción de agua. |
| ranita de Los Queules | Bosque maulino costero del Maule, entre hojarasca y quebradas. Convive con *Nothofagus*, queule y ruil. Amenaza: pérdida del bosque. |
| ranita de Darwin | Bosque templado húmedo del sur, entre musgos y helechos. Indicadora de la salud del bosque. Amenaza: hongo quitridio. |

## Aves

| Imagen | Zona | Regiones | Clase | Nombre común | Nombre científico | Endémica | Categoría vigente | Categoría anterior | Categoría ante anterior | Sonido y créditos | Créditos imagen |
|---|---|---|---|---|---|---|---|---|---|---|---|
| ![picaflor de Arica](./imagenes/picaflor-de-arica.png) | Norte | XV, I | Aves | picaflor de Arica, estrellita chilena | *Eulidia yarrellii* | SI | CR | EN-R | VU; VU | [Ignacio Escobar - Xeno-canto](https://xeno-canto.org/species/Eulidia-yarrellii) | [Esteban Villanueva Ortiz - iNaturalist](https://www.inaturalist.org/observations/328857237) |
| ![becacina pintada](./imagenes/becacina-pintada.png) | Norte-Centro | IV, V, RM, VI, VII, XVI | Aves | becacina pintada | *Nycticryphes semicollaris* | NO | EN | EN | | [Marcelo Juani - Xeno-canto](https://xeno-canto.org/species/Nycticryphes-semicollaris) | [Ezequiel Racker - iNaturalist](https://www.inaturalist.org/observations/403265475) |
| ![perdiz austral](./imagenes/perdiz-austral.png) | Sur | XII | Aves | perdiz austral | *Tinamotis ingoufi* | NO | VU | R | | [Bernabe Lopez-Lanus - Xeno-canto](https://xeno-canto.org/species/Tinamotis-ingoufi) | [Quentin Vandemoortele - iNaturalist](https://www.inaturalist.org/observations/326251499) |

### Descripción y conexiones: aves

| Nombre común | Descripción y conexiones |
|---|---|
| picaflor de Arica, estrellita chilena | Valles desérticos de Arica (~200–720 m). Poliniza flores nativas y compite con el picaflor de Cora. Amenaza: agricultura y pesticidas. |
| becacina pintada | Humedales de agua dulce con juncos y totoras. Come invertebrados acuáticos y se oculta en la vegetación densa. Amenaza: pérdida de humedales. |
| perdiz austral | Estepa patagónica seca. Come brotes y frutos de chaura y calafate. Sin amenazas documentadas; baja tras inviernos severos. |

## Insectos

| Imagen | Zona | Regiones | Clase | Nombre común | Nombre científico | Endémica | Categoría vigente | Categoría anterior | Categoría ante anterior | Sonido y créditos | Créditos imagen |
|---|---|---|---|---|---|---|---|---|---|---|---|
| ![Moscardón o abejorro nativo](./imagenes/abejorro-nativo.png) | Norte-Centro-Sur | IV, V, RM, VI, VII, XVI, VIII, IX, XIV, X, XI, XII | Insecta | Moscardón o Abejorro nativo | *Bombus dahlbomii* | NO | EN | | | [Fundación Planificable Educación Ambiental - YouTube](https://www.youtube.com/watch?v=9bTr3HQUSP4) | [Francisca Kutral - iNaturalist](https://www.inaturalist.org/observations/412527176) |
| ![Madre de la culebra](./imagenes/madre-de-la-culebra.png) | Norte-Centro | IV, V, RM, VI, VII, XVI, VIII, IX | Insecta | Madre de la culebra | *Acanthinodera cumingii* | SI | VU | | | [Benjamin Silva Ahumada - iNaturalist](https://www.inaturalist.org/observations/66860221) | [Felipe I. Torres - iNaturalist](https://www.inaturalist.org/observations/415516649) |
| ![Abeja negra](./imagenes/abeja-negra.png) | Norte-Centro-Sur | II, III, IV, V, RM, VI, VII, XVI, VIII, IX | Insecta | Abeja Negra | *Centris nigerrima* | NO | VU | | | [Museo Bioacustico - museobioacustico.org](https://museobioacustico.org/especie/2c219b00-b16d-4a85-bee8-a56df40cd652) | [Matías Frey - iNaturalist](https://www.inaturalist.org/observations/413393996) |

### Descripción y conexiones: insectos

| Nombre común | Descripción y conexiones |
|---|---|
| Moscardón o Abejorro nativo | Bosque templado del centro-sur y Patagonia; nidifica en madrigueras de roedores. Poliniza *Fuchsia* y *Embothrium*. Desplazado por el abejorro europeo invasor. |
| Madre de la culebra | Bosque esclerófilo andino y costero. Sus larvas descomponen madera muerta y es presa de carnívoros. Amenaza: pérdida de hábitat. |
| Abeja Negra | Lugares abiertos, de la costa a la alta montaña. Poliniza *Alstroemeria*, *Calceolaria* y *Chuquiraga*. Amenaza: plantaciones y zonas urbanas. |

## Mamíferos

| Imagen | Zona | Regiones | Clase | Nombre común | Nombre científico | Endémica | Categoría vigente | Categoría anterior | Categoría ante anterior | Sonido y créditos | Créditos imagen |
|---|---|---|---|---|---|---|---|---|---|---|---|
| ![chinchilla cordillerana](./imagenes/chinchilla.png) | Norte | XV, I, II, III | Mammalia | chinchilla cordillerana | *Chinchilla chinchilla* | NO | CR | EN [Chinchilla brevicaudata] | | [Wilds Animals - YouTube](https://www.youtube.com/watch?v=crdKYK0Co9Q)) | [Go Chile (sin autor) - gochile.cl](https://www.gochile.cl/es/flora-fauna/chinchilla.htm) |
| ![chungungo](./imagenes/chungungo.png) | Norte-Centro-Sur | XV, I, II, III, IV, V, VI, VII, XVI, VIII, IX, XIV, X, XI, XII | Mammalia | chungungo, nutria marina, gato de mar, chinchimén | *Lontra felina* | NO | EN | VU | IC; EN | [Ladera Sur - Dalila Parraguez - Instagram](https://www.instagram.com/reels/DQDQBYfEf5e/) | [Gonzalo Giribet - iNaturalist](https://www.inaturalist.org/observations/381635718) |
| ![zorro de Chiloé](./imagenes/zorro-chilote.png) | Centro-Sur | VIII, IX, XIV, X | Mammalia | zorro de Chiloé | *Lycalopex fulvipes* | SI | EN | VU | VU (X), R (IX) [Canis fulvipes] | [Marc Anderson - Xeno-canto](https://xeno-canto.org/species/Lycalopex-fulvipes) | [Vicente Valdes Guzman - iNaturalist](https://www.inaturalist.org/observations/42104328) |

### Descripción y conexiones: mamíferos

| Nombre común | Descripción y conexiones |
|---|---|
| chinchilla cordillerana | Laderas rocosas de la puna (3.500–5.000 m). Come *Pappostipa frigida*; presa de tucúquere, lechuza y culpeo. Amenaza: minería, perros y caza histórica. |
| chungungo, nutria marina, gato de mar, chinchimén | Litoral rocoso con oleaje y cuevas. Come crustáceos y peces; depende de los bosques de huiros. Amenaza: perros asilvestrados y extracción de algas. |
| zorro de Chiloé | Bosque valdiviano y templado de Chiloé y la cordillera de la Costa. Dispersa semillas y controla roedores e insectos. Amenaza: perros asilvestrados y fragmentación del bosque. |

## Desarrollo técnico
### Funcionamiento
La máquina tiene un botón de encendido y apagado, cuatro potenciómetros, uno por cada categoría: mamíferos, aves, insectos y anfibios. Cada uno tendrá la posibilidad de seleccionar uno de tres especies mediante rangos predefinidos. Cada uno de estos potenciómetros estará acompañado de otro potenciómetro que controlará la probabilidad de aparición del sonido. Además, cuenta con 2 potenciómetros generales: uno que controla el volumen de la máquina, y otro que maneja el paso del tiempo a través de las variables cada especie.

Realizamos una página para explicar el funcionamiento de las probabilidades:

![captura pagina web](./imagenes/funcionamiento-web.png)

[Ver aquí](https://biosynth-probabilidades-catalinaoyanedel.bopbee.app/?v=1796698086)

### Diseño carcasa
Proceso de diseño de carcasa:

1. Partimos diseñando a mano lo que queríamos lograr con la carcasa:

![Boceto](./imagenes/boceto.png)

2. Luego, renderizamos este boceto con Chat GPT con este prompt:

> "Genera un render realista del diseño que adjunto, respetando su distribución y proporciones. Los materiales y elementos deben interpretarse de la siguiente manera: las superficies de color café claro corresponden a madera clara; las piezas burdeos, a filamento de impresión 3D; y las perillas verdes, también a filamento 3D. Los pequeños puntos burdeos corresponden a potenciómetros de menor tamaño, destinados a controlar el volumen de cada especie. Las líneas grabadas en la superficie representan las siluetas de distintas especies. En la parte superior se encuentran los orificios de salida del sonido. El botón ubicado en la esquina superior izquierda corresponde al encendido y apagado del dispositivo, mientras que en la zona inferior izquierda se incorpora una pequeña leyenda explicativa. Es importante mantener la estética, la distribución de los controles y la estructura del diseño original, sin agregar elementos que no estén contemplados."

![Render con IA](./imagenes/render-ia.png)

3. Al ya tener los materiales, diseñamos lo que queríamos grabar y cortar en corte láser:

![vistas ortogonales](./imagenes/vistas-finales.png)

4. Generamos estos modelados para realizar nuestras perillas, un módulo para sostener el folleto y poder cerrar y abrir la caja de mejor manera, y bordes que sostuvieran la estructura.

![perillas](./imagenes/perillas.png)
![modulo](./imagenes/modulo.png)
![bordes](./imagenes/bordes.png)

5. Render final:
![render carcasa](./imagenes/carcasa-render.png)

### Experiencia de usuario

```mermaid
flowchart TB
subgraph FAUNA["SELECCIÓN DE ESPECIES"]
  direction TB
      AN["ANFIBIOS<br>1. Sapo de Atacama · Norte<br>2. Ranita de Los Queules · Centro<br>3. Ranita de Darwin · Sur"]
      AV["AVES<br>1. Picaflor de Arica · Norte<br>2. Becacina pintada · Centro<br>3. Perdiz austral · Sur"]
      IN["INSECTOS<br>1. Abejorro nativo · Norte<br>2. Madre de la culebra · Centro<br>3. Abeja negra · Sur"]
      MA["MAMÍFEROS<br>1. Chinchilla · Norte<br>2. Chungungo · Centro<br>3. Zorro chilote · Sur"]
end
subgraph PROB["PROBABILIDAD DE APARICIÓN"]
  direction TB
      P1["Anfibios<br>Menor ↔ Mayor"]
      P2["Aves<br>Menor ↔ Mayor"]
      P3["Insectos<br>Menor ↔ Mayor"]
      P4["Mamíferos<br>Menor ↔ Mayor"]
end
subgraph GENERAL["AJUSTES GENERALES"]
  direction LR
      T[Maneja el paso del tiempo a través de las variables de cada especie]
      V["VOLUMEN<br>Menor ↔ Mayor"]
end
  A(["Inicio"]) --> B["Encender máquina"]
  B --> C["Comienza el paisaje sonoro"]
  C --> D["Manipulación libre de los controles"] & F{"¿Apagar máquina?"}
  D --> AN & AV & IN & MA & P1 & P2 & P3 & P4 & T & V
  AN --> E["La máquina reproduce los sonidos según los controles seleccionados"]
  AV --> E
  IN --> E
  MA --> E
  P1 --> E
  P2 --> E
  P3 --> E
  P4 --> E
  T --> E
  V --> E
  E --> C
  F -- No --> D
  F -- Sí --> G["Presionar botón de apagado"]
  G --> H(["Fin"])




  style A fill:#C8E6C9
  style B fill:#f8ffe6
  style C fill:#f8ffe6
  style D fill:#FFF9C4
  style F fill:#FFF9C4
  style E fill:#f8ffe6
  style G fill:#f8ffe6
  style H fill:#C8E6C9
  style FAUNA fill:#C8E6C9,stroke:#28253D
  style GENERAL fill:#f8ffe6,stroke:#000000
  style PROB stroke:#000000
```

### BOM: Lista de materiales

| Ítem | Material / componente | Proveedor | Cantidad | Precio unitario | Precio total | Estado | Link de compra |
| :---: | :--- | :--- | :---: | :---: | :---: | :---: | :---: |
| 1 | Raspberry Pi Pico 2W | MCI Electronics | 1 | $14.990 | $14.990 | Prestada | [Comprar](https://mcielectronics.cl/shop/product/raspberry-pi-pico-2-w-con-headers/) |
| 2 | Cable micro USB | Mechatronic Store | 1 | $2.190 | $2.190 | Propia | [Comprar](https://www.mechatronicstore.cl/cable-micro-usb-de-datos/) |
| 3 | Protoboard | Mechatronic Store | 1 | $3.790 | $3.790 | Propia | [Comprar](https://www.mechatronicstore.cl/breadboard-830-puntos-mb102/) |
| 4 | Potenciómetro B100K | Afel | 10 | $500 | $4.500 | Comprado | [Comprar](https://afel.cl/products/potenciometro-100k-ohm) |
| 5 | Parlante | Afel | 1 | $3.000 | $3.000 | Propia | [Comprar](https://afel.cl/products/mini-parlante-altavoz-de-3w) |
| 6 | Botón pulsador | Afel | 1 | $100 | $100 | Comprado | [Comprar](https://afel.cl/products/boton-tactil-tapa-12x12x7-3-interruptor) |
| 7 | Multiplexor CD74HC4067 | Afel | 1 | $2.000 | $2.000 | Comprado | [Comprar](https://afel.cl/products/modulo-multiplexor-cd74hc4067) |
| 8 | Cables Dupont macho-macho | Afel | 1 pack | $1.000 | $1.000 | Comprado | [Comprar](https://afel.cl/products/pack-20-cables-de-conexion-macho-macho) |
| 9 | Cables Dupont macho-hembra | Afel | 1 pack | $1.000 | $1.000 | Comprado | [Comprar](https://afel.cl/products/pack-20-cables-de-conexion-macho-hembra) |
| 10 | Cables Dupont hembra-hembra | Afel | 1 pack | $1.000 | $1.000 | Comprado | [Comprar](https://afel.cl/products/pack-20-cables-de-conexion-hembra-hembra) |
| 11 | Amplificador MAX98357A (I2S) | Mercado Libre | 1 | $1.114 | $1.114 | Comprado | [Comprar](https://listado.mercadolibre.cl/max98357a) |
| 12 | Filamento PLA Cherry | Todotoner | 1 | $10.990 | $10.990 | Comprado | [Comprar](https://www.todotoner.cl/) |
| 13 | Filamento PLA Verde | Todotoner | 1 | $13.890 | $13.890 | Comprado | [Comprar](https://www.todotoner.cl/impresoras/impresoras-3d/filamentos/pla-mate-esun-verde-1kg?source_impresee=9xt5tay9hwe7zu2ey8anu25ieu) |
| 14 | Resistencia 10 kΩ | Mechatronic Store | 1 | $100 | $100 | Propia | [Comprar](https://www.mechatronicstore.cl/resistencia/) |
| 15 | Plancha terciado 3 mm | Imperial | 1 | $9.310 | $9.310 | Comprado | [Comprar](https://www.imperial.cl/terciados/terciado-eucaliptus-rosado-3mm-144x220mt/product/104758) |
| 16 | Tornillo M3 con tuerca | Sodimac | 4 packs | $1.290 | $5.160 | Comprado | [Comprar](https://www.sodimac.cl/sodimac-cl/articulo/112740533/Perno-cabeza-boton-M3-x-8-mm-c-tuerca-pavonado-negro-4u/112740535) |



### Esquemático

![esquemático](./imagenes/esquematico.png)

```mermaid
flowchart TB
subgraph ENTRADAS["1. ENTRADAS Y CONTROLES"]
      A1["Potenciómetro de especies<br>Anfibios"]
      A2["Potenciómetro de especies<br>Aves"]
      A3["Potenciómetro de especies<br>Insectos"]
      A4["Potenciómetro de especies<br>Mamíferos"]
      B1["Potenciómetro de probabilidad<br>Anfibios"]
      B2["Potenciómetro de probabilidad<br>Aves"]
      B3["Potenciómetro de probabilidad<br>Insectos"]
      B4["Potenciómetro de probabilidad<br>Mamíferos"]
      C1["Potenciómetro de tempo/tiempo"]
      C2["Potenciómetro de volumen"]
      D["Botón de encendido y apagado"]
end
subgraph CONTROL["2. UNIDAD DE CONTROL"]
      E["Multiplexor CD74HC4067<br>Canales C0–C9"]
      F["Raspberry Pi Pico 2 W<br>Procesamiento del código"]
end
subgraph AUDIO["3. SALIDA DE AUDIO"]
      G["Amplificador MAX98357A"]
      H["Parlante 8 Ω"]
end
  A1 -- Señal analógica --> E
  A2 -- Señal analógica --> E
  A3 -- Señal analógica --> E
  A4 -- Señal analógica --> E
  B1 -- Señal analógica --> E
  B2 -- Señal analógica --> E
  B3 -- Señal analógica --> E
  B4 -- Señal analógica --> E
  C1 -- Señal analógica --> E
  C2 -- Señal analógica --> E
  E -- SIG: señal analógica --> F
  F -- S0, S1, S2 y S3:<br>selección de canales --> E
  D -- Señal digital --> F
  F -- Audio digital I2S<br>BCLK, LRC y DIN --> G
  G -- Señal de audio amplificada --> H




   A1:::input
   A2:::input
   A3:::input
   A4:::input
   B1:::input
   B2:::input
   B3:::input
   B4:::input
   C1:::input
   C2:::input
   D:::input
   E:::control
   F:::control
   G:::output
   H:::output
  classDef input fill:#F8FFE6,stroke:#A2B77A,color:#333
  classDef control fill:#DCEBFA,stroke:#719AC4,color:#243B55
  classDef output fill:#FCE4EC,stroke:#C8879D,color:#49303A
  style G fill:#F8FFE6,stroke:#A2B77A
  style H fill:#F8FFE6,stroke:#A2B77A
  style ENTRADAS fill:#DCEBFA,stroke:#719AC4
  style AUDIO fill:#FFF9C4,stroke:#A2B77A
```

### Funcionamiento código
#### Pseudocógido
```cpp
//////////////////////////////////////////
// DATOS
//////////////////////////////////////////

categorias = [mamiferos, aves, anfibios, insectos]
especiesPorCategoria = 3
audiosPorEspecie = 2

especies[mamiferos] = [chinchilla, chungungo, zorroChilote]
especies[aves] = [picaflorArica, becacinaPintada, perdizAustral]
especies[anfibios] = [sapoAtacama, ranitaQueules, ranitaDarwin]
especies[insectos] = [abejorroNativo, madreCulebra, abejaNegra]

// Cada especie cuenta con dos grabaciones diferentes.
audios[categoria][especie][grabacion]

// Matrices de presencia según las tendencias poblacionales.
// Cada especie tiene cinco valores propios.
matrizTemporal[categoria][especie] = [indice0, indice25,
                                      indice50, indice75, indice100]

posicionesTemporales = [0, 25, 50, 75, 100]


//////////////////////////////////////////
// ESTADO GENERAL
//////////////////////////////////////////

maquinaEncendida = verdadero
temporalidadActual = 0
volumenActual = 0

// Estado independiente de cada categoría.

para cada categoria en categorias:

    especieActual[categoria] = ninguna
    probabilidadActual[categoria] = 0
    indicePresencia[categoria] = 0
    tempoActual[categoria] = 0
    tiempoProximoPaso[categoria] = 0
    sonidoActivo[categoria] = ninguno


//////////////////////////////////////////
// PROGRAMA PRINCIPAL
//////////////////////////////////////////

inicio:

    iniciarMultiplexor()
    iniciarPotenciometros()
    iniciarBoton()
    iniciarAmplificador()
    cargarAudios()

    revisarControles()

    repetir siempre:

        si botonEncendidoPresionado():

            si maquinaEncendida:
                apagarMaquina()

            sino:
                encenderMaquina()

        si maquinaEncendida:

            revisarTemporalidad()
            revisarVolumen()

            para cada categoria en categorias:

                revisarEspecie(categoria)
                revisarProbabilidad(categoria)
                actualizarSonido(categoria)

                si tiempoActual() >= tiempoProximoPaso[categoria]:

                    darPaso(categoria)

                    tiempoProximoPaso[categoria] =
                        tiempoActual() +
                        duracionDePaso(tempoActual[categoria])

            mezclarSonidos()
            aplicarVolumen()
            enviarAudioAlAmplificador()

        sino:

            enviarSilencioAlAmplificador()


//////////////////////////////////////////
// ENCENDIDO Y APAGADO
//////////////////////////////////////////

funcion encenderMaquina():

    maquinaEncendida = verdadero

    revisarControles()

    para cada categoria en categorias:

        tiempoProximoPaso[categoria] = tiempoActual()

    mostrarEnConsola("Maquina encendida")


funcion apagarMaquina():

    maquinaEncendida = falso
    quedarEnReposo()

    mostrarEnConsola("Maquina apagada")


funcion quedarEnReposo():

    para cada categoria en categorias:

        detenerSonido(categoria)

    enviarSilencioAlAmplificador()


//////////////////////////////////////////
// PULSOS INDEPENDIENTES
//////////////////////////////////////////

// Cada categoría tiene su propio reloj.
// El tempo depende de la tendencia poblacional
// de la especie seleccionada.

funcion darPaso(categoria):

    si especieActual[categoria] es ninguna:

        retornar

    // Evito que una especie se superponga consigo misma.

    si estaSonando(categoria):

        retornar

    // Realizo un sorteo según la probabilidad
    // definida por el usuario para esa categoría.

    si probabilidadActual[categoria] > 0:

        azar = numeroAleatorio(0, 99)

        si azar < probabilidadActual[categoria]:

            lanzarSonido(categoria)


//////////////////////////////////////////
// REPRODUCCION DE AUDIOS
//////////////////////////////////////////

funcion lanzarSonido(categoria):

    si no estaSonando(categoria):

        especie = especieActual[categoria]

        // Elijo al azar una de las dos grabaciones.
        // No existe una alternancia obligatoria.

        grabacion = numeroAleatorio(1, 2)

        reproducir(audios[categoria][especie][grabacion])


funcion actualizarSonido(categoria):

    si terminoElAudio(categoria):

        sonidoActivo[categoria] = ninguno


//////////////////////////////////////////
// LECTURA DE CONTROLES
//////////////////////////////////////////

funcion revisarControles():

    revisarTemporalidad()
    revisarVolumen()

    para cada categoria en categorias:

        revisarEspecie(categoria)
        revisarProbabilidad(categoria)
        calcularTempo(categoria)


//////////////////////////////////////////
// SELECCION DE ESPECIES
//////////////////////////////////////////

funcion revisarEspecie(categoria):

    posicion = leerPerillaEspecie(categoria)

    // Invierto la lectura para que coincida
    // con el sentido visual de la carcasa.

    posicion = 4095 - posicion

    nuevaEspecie = convertirAEspecie(posicion)

    si nuevaEspecie es distinta de especieActual[categoria]:

        detenerSonido(categoria)

        especieActual[categoria] = nuevaEspecie

        calcularTempo(categoria)

        mostrarEnConsola(categoria, nuevaEspecie)


//////////////////////////////////////////
// CALIBRACION DE ESPECIES
//////////////////////////////////////////

funcion convertirAEspecie(posicion):

    // EDITAR ESTOS VALORES PARA CALZAR LAS ESPECIES
    // CON LAS MARCAS VISUALES DE LA CARCASA.

    limiteEspecie1 = 1366
    limiteEspecie2 = 2731

    si posicion < limiteEspecie1:

        retornar especie1

    sino si posicion < limiteEspecie2:

        retornar especie2

    sino:

        retornar especie3


//////////////////////////////////////////
// PROBABILIDAD
//////////////////////////////////////////

// Cada categoría tiene una perilla independiente.
// La probabilidad determina si ocurre un evento
// sonoro en cada oportunidad de reproducción.

funcion revisarProbabilidad(categoria):

    posicion = leerPerillaProbabilidad(categoria)

    posicion = 4095 - posicion

    nuevaProbabilidad = convertirRango(posicion,
                                      0, 4095, 0, 100)

    probabilidadActual[categoria] = nuevaProbabilidad

    si existeCambioRelevante(nuevaProbabilidad):

        mostrarEnConsola(categoria, nuevaProbabilidad)


//////////////////////////////////////////
// TEMPORALIDAD GLOBAL
//////////////////////////////////////////

// La temporalidad representa el recorrido
// desde el pasado hasta el presente.

// Cada especie responde de manera diferente
// según su propia tendencia poblacional.

funcion revisarTemporalidad():

    posicion = leerPerillaTemporalidad()

    posicion = 4095 - posicion

    porcentaje = convertirRango(posicion,
                                0, 4095, 0, 100)

    nuevaTemporalidad = obtenerPosicionTemporal(porcentaje)

    si nuevaTemporalidad es distinta de temporalidadActual:

        temporalidadActual = nuevaTemporalidad

        para cada categoria en categorias:

            calcularTempo(categoria)

        mostrarEnConsola(temporalidadActual)


//////////////////////////////////////////
// POSICIONES TEMPORALES
//////////////////////////////////////////

// Divido el recorrido de la perilla en cinco zonas.
// Cada posición física tiene una respuesta temporal.
// No existen interpolaciones entre los valores
// de las matrices.

funcion obtenerPosicionTemporal(porcentaje):

    si porcentaje <= 12:

        retornar 0

    sino si porcentaje <= 37:

        retornar 25

    sino si porcentaje <= 62:

        retornar 50

    sino si porcentaje <= 87:

        retornar 75

    sino:

        retornar 100


//////////////////////////////////////////
// CALCULO DEL TEMPO
//////////////////////////////////////////

funcion calcularTempo(categoria):

    especie = especieActual[categoria]

    si especie es ninguna:

        retornar

    // Consulto la matriz de tendencia poblacional
    // de la especie en la posición temporal actual.

    indicePresencia[categoria] =
        consultarMatriz(categoria, especie, temporalidadActual)

    // Convierto el índice de presencia en BPM.

    tempoActual[categoria] =
        indicePresencia[categoria] * 0.6

    actualizarIntervaloSinReiniciarReloj(categoria)

    mostrarEnConsola(especie,
                     indicePresencia[categoria],
                     tempoActual[categoria])


funcion duracionDePaso(tempo):

    si tempo <= 0:

        retornar infinito

    retornar 60000 / tempo


//////////////////////////////////////////
// MEZCLA DE AUDIO
//////////////////////////////////////////

// Las cuatro categorías pueden sonar simultáneamente.
// Una especie no puede superponerse consigo misma.

// Mezclo las muestras de los audios que se
// encuentran reproduciéndose en ese momento.

funcion mezclarSonidos():

    mezcla = silencio

    para cada categoria en categorias:

        si estaSonando(categoria):

            muestra = obtenerMuestraAudio(categoria)

            mezcla = mezcla + muestra

    controlarSaturacion(mezcla)


//////////////////////////////////////////
// VOLUMEN GENERAL
//////////////////////////////////////////

// La escala visual del volumen ocupa solamente
// la segunda mitad del recorrido de la perilla.

// La primera mitad permanece en silencio.
// La segunda mitad aumenta progresivamente
// desde 0 hasta 100.

funcion revisarVolumen():

    posicion = leerPerillaVolumen()

    posicion = 4095 - posicion

    si posicion <= 2047:

        volumenActual = 0

    sino:

        volumenActual = convertirRango(posicion,
                                       2048, 4095, 0, 100)


funcion aplicarVolumen():

    mezclaFinal = mezcla * (volumenActual / 100)


//////////////////////////////////////////
// SALIDA DE AUDIO
//////////////////////////////////////////

// Envío la mezcla de los sonidos al amplificador
// MAX98357A mediante el protocolo I2S.

funcion enviarAudioAlAmplificador():

    enviarMezclaI2S(mezclaFinal)

    reproducirPorParlante()
```
#### Audios
El principal desafío fue definir una estandarización de los audios para no tener problemas con el almacenamiento de la Raspberry. Así, dejamos dos audios cortos por cada especie para que varíen entre ellos y no se escuche monótono, y con la IA se limpió los sonidos de fondo y se normalizaron en volumen entre ellos.

Todos mantienen las siguientes características técnicas:

| Característica | Especificación |
| :--- | :--- |
| Formato | `.wav` |
| Duración | Máximo 5 segundos por especie |
| Frecuencia de muestreo | 22.050 Hz |
| Profundidad de bits | 16 bits |
| Canales | Mono |
| Edición | Eliminar silencios innecesarios |
| Volumen | Normalizado, sin saturación |
| Nombre de archivo | Nombre del animal en minúsculas, sin espacios ni tildes |

#### Código

Estructura:

```
codigo/
├── main.cpp
  └── amplificador.h + amplificador.cpp
  └── boton.h + boton.cpp
  └── audios_pcm.h
  └── audios.h + audios.cpp
  └── categorias.h
  └── multiplexor.h + multiplexor.cpp        
  └── potenciometros.h + potenciometros.cpp
  └── temporalidad.h + temporalidad.cpp       
```

Funcionamiento:

| Archivo | Función |
|---|---|
| `multiplexor.h / .cpp` | Permite leer los diez potenciómetros utilizando una sola entrada analógica de la Raspberry Pi. Selecciona los canales del multiplexor y promedia las lecturas para reducir el ruido de la señal. |
| `potenciometros.h / .cpp` | Interpreta las lecturas analógicas y las convierte en valores de selección de especie, probabilidad, temporalidad y volumen. También establece los rangos de calibración y el sentido de giro de las perillas. |
| `boton.h / .cpp` | Detecta las pulsaciones del botón de encendido y apagado. Incorpora un sistema de antirrebote para evitar que una pulsación genere múltiples cambios de estado. |
| `temporalidad.h / .cpp` | Contiene las matrices temporales de las doce especies desarrolladas a partir de sus tendencias poblacionales. Convierte los índices de presencia en BPM y calcula los intervalos entre sorteos. |
| `audios.h / .cpp` | Organiza las 24 grabaciones según categoría, especie y variante. Permite acceder a las muestras, nombres y duraciones de los audios. |
| `audios_pcm.h` | Almacena las 24 grabaciones como datos digitales PCM de 16 bits a 22.050 Hz, permitiendo reproducirlas directamente desde la memoria de la Raspberry Pi. |
| `amplificador.h / .cpp` | Configura la comunicación I2S con el amplificador MAX98357A y administra el envío de las muestras de audio al parlante. |
| `categorias.h` | Define e identifica las cuatro categorías animales para mantener una organización común entre las distintas bibliotecas. |
| `main.cpp`| Integra todas las bibliotecas y coordina el funcionamiento de la máquina. Administra los sorteos de probabilidad, los tempos independientes, la elección aleatoria de las grabaciones, la superposición de sonidos y el monitor serial. |

```mermaid
flowchart TB
   A(["Inicio"]) --> B["Inicialización de bibliotecas y componentes"]
   B --> C["Configurar Raspberry Pi Pico 2 W"]
   C --> D["Configurar multiplexor, ADC, botón y audio"]
   D --> E["Iniciar sistema de reproducción"]
   E --> F["Seleccionar canal del multiplexor"]
   F --> G["Enviar código binario mediante S0, S1, S2 y S3"]
   G --> H["Leer señal analógica desde SIG"]
   H --> I["Obtener valor del potenciómetro"]
   I --> J["Interpretar y convertir el valor"]
   J --> K["Identificar especie seleccionada"] & L["Obtener probabilidad de aparición"] & M["Obtener valor de tempo/tiempo"] & N["Obtener valor de volumen"]
   K --> O["Actualizar parámetros de reproducción"]
   L --> O
   M --> O
   N --> O
   O --> P{"¿Botón encendido?"}
   P -- No --> Q["Mantener reproducción detenida"]
   Q --> F
   P -- Sí --> R["Evaluar probabilidad de aparición"]
   R --> S{"¿Se reproduce la especie?"}
   S -- No --> T["Continuar con el ciclo de reproducción"]
   S -- Sí --> U["Seleccionar archivo de audio de la especie"]
   U --> V["Procesar audio según tempo y volumen"]
   V --> W["Enviar señal digital mediante I2S"]
   W --> X["Amplificar señal de audio"]
   X --> Y["Reproducir sonido en el parlante"]
   T --> F
   Y --> F


    A:::start
    B:::process
    C:::process
    D:::process
    E:::process
    F:::process
    G:::process
    H:::process
    I:::process
    J:::process
    K:::process
    L:::process
    M:::process
    N:::process
    O:::process
    P:::decision
    Q:::process
    R:::process
    S:::decision
    U:::process
    V:::process
    W:::audio
    X:::audio
    Y:::audio
   classDef start fill:#C8E6C9,stroke:#638B67,color:#243B27
   classDef process fill:#F8FFE6,stroke:#A2B77A,color:#333
   classDef decision fill:#FFF2C6,stroke:#C5A64A,color:#333
   classDef audio fill:#DCEBFA,stroke:#719AC4,color:#243B55
   style T fill:#F8FFE6
   style W fill:#FFE0B2,stroke:#FF6D00
   style X fill:#FFE0B2,stroke:#FF6D00
   style Y fill:#FFE0B2,stroke:#FF6D00
```

#### Uso de IA

| Etapa | Uso de IA | Aporte al proyecto |
| :--- | :--- | :--- |
| **Investigación** | Filtrado y organización de datos de especies mediante Claude, aplicando criterios de clasificación y conservación. | Depuración de la base de datos del RCE: de aproximadamente 1.600 registros a 197 especies preseleccionadas. |
| **Conceptualización** | Elaboración de matrices temporales y exploración de la lógica sonora. | Relación entre datos poblacionales y presencia de sonidos. |
| **Programación** | Desarrollo de lógica y resolución de errores. | Control de probabilidad y reproducción de los sonidos. |
| **Electrónica** | Consulta sobre componentes, conexiones y funcionamiento del circuito. | Implementación del multiplexor y amplificador de audio. |
| **Procesamiento de audio** | Optimización, almacenamiento y mezcla de archivos de audio. | Reproducción simultánea de sonidos desde la Raspberry Pi Pico. |
| **Diseño y fabricación** | Exploración de propuestas visuales y constructivas. | Apoyo en visualización 3D |

**Prompts utilizados:**

- **Matrices temporales**: "Estaba pensando en trabajar con una matriz de 5 puntos (0, 25, 50, 75 y 100) donde 0 sea el pasado y 100 el presente. Genera las matrices de nuestras 12 especies en base a sus tendencias poblacionales y estados de conservación. Ojo que la información tiene que venir de fuentes oficiales."
- **Traducción de datos a sonido**: "Cómo podemos llevar esta información poblacional a variables sonoras? La idea es que mientras menos presencia tenga una especie menos se escuche dentro del paisaje sonoro."
- **Relación entre tempo y probabilidad**: "Tenemos dos variables que queremos trabajar por separado que son la temporalidad y la probabilidad. Estaba pensando en trabajar con pulsos donde en cada uno exista una probabilidad de que suene la especie. Como se relacionaría esto con el tempo?"
- **Visualización interactiva de variables**: "Genera un gráfico interactivo en HTML de las 12 especies donde pueda modificar la temporalidad y ver cómo se comportan las variables. Que aparezca la probabilidad aparte. Gráficamente utiliza solo verdes y burdeos."
- **Capacidad de almacenamiento**:"Pensando en los sonidos de las 12 especies y que quizás tengamos dos por especie me van a caber todos en la memoria de la Raspberry o necesitaremos una SD?"
- **Variabilidad de los sonidos**: "Se nos ocurrió agregar dos sonidos por especie para que suene más diverso todavía. Necesito que el código escoja aleatoriamente uno de los dos cada vez que le toque sonar."
- **Validación del código y esquemático**: "Te adjunto el esquemático de KiCad y los códigos. Revisa que los pines de todas las bibliotecas coincidan con el esquemático. Ojo que este ya lo revisamos nosotras así que hay que corregir el código en base a él."

La IA facilitó la investigación, el aprendizaje técnico y la exploración de soluciones. Las decisiones y validaciones del proyecto fueron realizadas por el equipo.

### Resultados

![carcasa 1](./imagenes/resultado-1.png)
![carcasa 2](./imagenes/resultado-2.png)
![folleto](./imagenes/resultado-3.png)
[Sonido](https://youtu.be/7U6Kkt0DVa0)


# Conclusiones
## Aprendizajes
El mayor aprendizaje fue definir desde un inicio una división de tareas equitativa que pudiera gestionar distintas partes del proyecto, como lo fue el marco teórico e investigación necesaria, el desarrollo del código, el diseño de carcasa y armado de hardware, lo que nos permitió darle mayor energía a estas áreas y que todas funcionaran e hicieran sentido, manteniendo siempre la comunicación para entender cómo influía el trabajo de cada una en la otra, y ayudándonos cuando fue necesario.

También, definimos metas semanales con las cuales debíamos cumplir cada una según su rol, para poder alcanzar nuestros propósitos según el tiempo que teníamos disponible.

## Carta Gantt

| Actividad | 13–15 Nov | 16–22 Nov | 23–29 Nov | 30 Nov–6 Dic | 7–8 Dic |
|---|:---:|:---:|:---:|:---:|:---:|
| **Investigación y conceptualización** | | | | | |
| Investigación conceptual | ● | ● | | | |
| Búsqueda de referentes | ● | ● | | | |
| Conceptualización de la máquina | ● | ● | | | |
| Investigación y selección de especies | ● | ● | ● | | |
| Recopilación de audios | | ● | ● | | ● |
| Investigación de tendencias poblacionales | | ● | ● | | |
| Construcción de matrices temporales | | | ● | ● | |
| Definición de variables sonoras | | ● | ● | | |
| **Programación** | | | | | |
| Desarrollo de lógica computacional | | ● | ● | | |
| Creación de bibliotecas C/C++ | | ● | ● | ● | |
| Simulación en Wokwi | | ● | ● | | |
| Migración a Visual Studio Code | | | ● | | |
| Integración de audios | | | ● | ● | ● |
| Desarrollo de módulo interactivo HTML | | | ● | ● | |
| Correcciones y optimización del código | | | ● | ● | ● |
| **Electrónica** | | | | | |
| Selección de componentes | | ● | | | |
| Desarrollo esquemático en KiCad | | ● | ● | | |
| Compra de componentes | | ● | ● | | |
| Montaje y conexiones | | | ● | ● | |
| Pruebas en Raspberry Pi | | | ● | ● | ● |
| Integración del amplificador | | | ● | ● | |
| Ajustes y pruebas de funcionamiento | | | | ● | ● |
| **Diseño y fabricación** | | | | | |
| Exploración formal de la máquina | | ● | ● | | |
| Distribución de componentes | | ● | ● | | |
| Diseño de iconografía | | | ● | ● | |
| Desarrollo del sistema gráfico | | | ● | ● | |
| Prototipado en cartón | | | ● | ● | |
| Modelado 3D | | | ● | ● | |
| Desarrollo de planos y archivos | | | ● | ● | |
| Compra de materiales | | | ● | ● | |
| Corte y grabado láser | | | | ● | |
| Impresión 3D | | | | ● | ● |
| Armado y terminaciones | | | | ● | ● |
| Diseño del folleto | | | | ● | ● |
| **Documentación y entrega** | | | | | |
| Marco teórico | ● | ● | ● | ● | |
| Estado del arte | |  |  | ● | ●| 
| Documentación del proceso | | ● | ● | ● | ● |
| Documentación técnica | | | | ● | ● |
| Registro del uso de IA | | | | ● | ● |
| Referencias bibliográficas | | | ● | ● | ● |
| Preparación de presentación final | | | | ● | ● |

**●** Periodo de desarrollo de la actividad.

*Distribución semanal aproximada del proceso de desarrollo.*

## Dificultades
Nuestra mayor dificultad fue el armado de la carcasa, pero que pensamos que podrían haber sido mucho más problemas si es que antes no hubieramos hecho prototipos del corte láser e impresiones. Tuvimos que ajustar detalles de diseño y volver a grabar en láser la madera porque no consideramos los tamaños de la estructura de los bordes, también arreglar tamaños de la perilla para que calzara bien con el potenciómetro. Nos sorprendimos que en cuanto a hardware no tuvimos ninguna dificultad, y con el código solo fuimos ajustando detalles, de los cuales ninguno nos presentó un gran problema.

## Bibliografía

- Arteaga, M. (28 de noviembre de 2025). Carlos Cabezas: 40 años en una sola voz. Rockaxis. https://www.rockaxis.com/chile/entrevista/48812/carlos-cabezas-40-anos-en-una-sola-voz/  
- Centro Cultural Gabriela Mistral. (2 de agosto de 2019). Danza: Blanco [Video]. YouTube. http://www.youtube.com/watch?v=KTKLvBF6utY 
- Centro Cultural Gabriela Mistral. (2019). Blanco. https://gam.cl/es/que-hacer-en-gam/danza/blanco-2019/ 
- Centro Cultural Gabriela Mistral. (13 de agosto de 2019). Entrevista a Claudia Vicuña en Radio Universidad de Chile. https://gam.cl/es/sala-de-prensa/prensa/entrevista-claudia-vicuna-en-radio-universidad-de-/ 
- La Tercera. (24 de mayo de 2024). Cordillera, el proyecto de Carlos Cabezas y Ángelo Pierattini, estrena su primer disco. https://www.latercera.com/culto/2024/05/24/cordillera-el-proyecto-de-carlos-cabezas-y-angelo-pierattini-estrena-su-primer-disco/ 
- Bustos Vaccia, V. (2024, 23 de diciembre). Sonidos de biodiversidad en ecosistemas del sur [Entrevista a Felipe Otondo]. Fundación Mar Adentro. https://fundacionmaradentro.cl/articulo/sonidos-de-biodiversidad-en-ecosistemas-del-sur/
- Fieldtone. (s. f.). Weaver – handheld. https://www.fieldtone.uk/products/weaver-forest-green
- EarthQuaker Devices. (s. f.). Ledges: Tri-Dimensional Reverberation Machine. https://www.earthquakerdevices.com/ledges
- McDonald, K., & Tan, M. (2017, mayo). Bird Sounds [Experimento interactivo]. Google Creative Lab. https://experiments.withgoogle.com/ai/bird-sounds/view/
- GC Lab Chile. (s. f.). GC Lab Chile: Crea tecnología con tu propia identidad. https://gclabchile.com/index.html
- Tsonami Records. (2017, 7 de junio). 4300 km: Grabaciones de campo de artistas chilenos [Álbum]. Bandcamp. https://tsonamirecords.bandcamp.com/album/4300-km-grabaciones-de-campo-de-artistas-chilenos
  
----

- Haraway, D. J. (2019). Seguir con el problema. Generar parentesco en el Chthuluceno (H. Torres, Trad.). Consonni. (Obra original publicada en 2016).
- Ladera Sur. (2022, 14 de julio). Entrevista a Bernie Krause, artista y uno de los pioneros de la ecología sonora. https://laderasur.com/articulo/entrevista-bernie-krause-artista-y-uno-de-los-pioneros-de-la-ecologia-sonora/
- Nuwer, R. (2013, 18 de julio). This is what extinction sounds like. Smithsonian Magazine. https://www.smithsonianmag.com/smart-news/this-is-what-extinction-sounds-like-25252908/
- TED. (2013, 12 de junio). The voice of the natural world | Bernie Krause [Video]. YouTube. https://www.youtube.com/watch?v=uTbA-mxo858
- Shiffman, D. (2024). The Nature of Code: Simulating natural systems with JavaScript (Introducción). https://natureofcode.com/introduction/
- Resnick, M. (2001). Tortugas, termitas y atascos de tráfico: exploraciones sobre micromundos masivamente paralelos. Gedisa.
- Kolapse. (2024). Björk revive a los animales con AI. https://www.kolapse.com/contenido/76648-bjork-revive-a-los-animales-con-ai
- GC Lab Chile. (s. f.). Percu-Synth [Repositorio de software]. GitHub. https://github.com/GC-Lab-Gonzalo/Percu-Synth
- Ministerio del Medio Ambiente. (2026). Listado de especies clasificadas desde el 1° al 20° Proceso de Clasificación RCE (actualizado a octubre de 2026) [Conjunto de datos]. Gobierno de Chile. 

