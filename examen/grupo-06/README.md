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
## Diagramas de flujo

<details>
<summary><b>Flujo general</b></summary>

```mermaid
%%{init: {'theme':'base','themeVariables':{'fontFamily':'Arial','lineColor':'#888780','primaryTextColor':'#222222'}}}%%
flowchart TD
    A([Inicio]) --> B["<b>Encender el sistema</b><br/>Botón 1 mantenido 2 segundos"]
    B --> C["<b>Menú de personajes</b><br/>Pantalla: «Elige tu vida»<br/>Encoder elige entre cuatro"]
    C --> D{"<b>¿Botón 2 presionado?</b><br/>Selección de personaje"}
    D -- No --> C
    D -- Sí --> E["<b>Iniciar reproducción</b><br/>Primera infancia (0–5 años)<br/>Audio base de 20 s en bucle"]

    E --> F["<b>Navegar por las etapas</b><br/>Encoder: adelante o atrás<br/>Anita, Sofía y Nicolás se detienen<br/>en su última etapa"]
    F --> X{"<b>¿Giliano sigue avanzando<br/>después de su vejez?</b>"}
    X -- Sí --> W["<b>Vuelve a la primera etapa</b><br/>Primera infancia (0–5 años)<br/>El encoder se posiciona ahí"]
    W --> G
    X -- No --> G["<b>Reproducir paisaje sonoro</b><br/>Audio base de la etapa en bucle<br/>Volumen con Perilla 1"]

    G --> H{"<b>¿Presionó un botón<br/>de capa (3, 4 o 5)?</b>"}
    H -- Sí --> I["<b>Reproducir capa</b><br/>Casa, Escuela/Trabajo o País<br/>10 a 20 s · reemplaza la capa anterior"]
    I --> J
    H -- No --> J{"<b>¿Giliano en<br/>su vejez?</b>"}

    J -- Sí --> K["<b>Audio distorsionado</b><br/>Recuerdo borroso"]
    K --> L["<b>Presionar Recordar</b><br/>Pulsador del encoder: la vejez<br/>se repite con audio nítido"]
    L --> O
    J -- No --> O{"<b>¿Botón 1 con<br/>presión corta?</b>"}

    O -- Sí --> P["<b>Pausar o reanudar</b><br/>El sistema sigue encendido"]
    P --> F
    O -- No --> Q{"<b>¿Botón 1 mantenido<br/>por 2 segundos?</b>"}

    Q -- Sí --> R["<b>Apagar el sistema</b><br/>Detiene todo el audio"]
    R --> S([Fin])
    Q -- No --> T{"<b>¿Botón 2 mantenido<br/>por 2 segundos?</b>"}

    T -- Sí --> U["<b>Reiniciar</b><br/>Regresa al menú de personajes"]
    U --> C
    T -- No --> F

    subgraph LEY ["Leyenda"]
        direction TB
        L1["Acción con perilla o encoder"]:::perilla
        L2["Acción con botón"]:::boton
        L3["Proceso del sistema"]:::proceso
    end

    classDef inicio fill:#EEEBE3,stroke:#B4B2A9,stroke-width:1px,color:#2C2C2A;
    classDef perilla fill:#E1F5EE,stroke:#5DCAA5,stroke-width:1.5px,color:#085041;
    classDef boton fill:#FAECE7,stroke:#F0997B,stroke-width:1.5px,color:#712B13;
    classDef proceso fill:#FAFAF8,stroke:#D3D1C7,stroke-width:1.5px,color:#2C2C2A;

    class A,S inicio;
    class B,L,P,R,U boton;
    class C,F perilla;
    class D,E,G,H,I,J,K,O,Q,T,W,X proceso;

    linkStyle default stroke:#888780,stroke-width:1.5px;
```

</details>

<details>
<summary><b>Flujo de botones</b></summary>

```mermaid
%%{init: {'theme':'base','themeVariables':{'fontFamily':'Arial','lineColor':'#888780','primaryTextColor':'#222222'}}}%%
flowchart TD
    A([Inicio]) --> B["<b>Esperar pulsación</b><br/>Botones 1 a 5 y pulsador del encoder"]

    B --> C{"<b>¿Botón 1?</b>"}
    C -- Sí --> C1{"<b>¿Mantenido 2 s?</b>"}
    C1 -- Sí --> C2["<b>Encender o apagar</b><br/>Botón 1 mantenido 2 s"]
    C1 -- No --> C3["<b>Pausar o reanudar</b><br/>Presión corta de Botón 1"]
    C -- No --> D{"<b>¿Botón 2?</b>"}

    D -- Sí --> D1{"<b>¿Mantenido 2 s?</b>"}
    D1 -- Sí --> D2["<b>Reiniciar</b><br/>Cambia de personaje<br/>y regresa al menú"]
    D1 -- No --> D4{"<b>¿Está en el menú<br/>de personajes?</b>"}
    D4 -- Sí --> D3["<b>Seleccionar personaje</b><br/>Confirma lo elegido"]
    D4 -- No --> D5["<b>Sin cambios</b><br/>Se mantiene en la misma pantalla"]
    D -- No --> E{"<b>¿Botón 3, 4 o 5?</b>"}

    E -- Sí --> E1{"<b>¿Hay otra capa<br/>sonando?</b>"}
    E1 -- Sí --> E2["<b>Detener la capa anterior</b>"]
    E2 --> E3
    E1 -- No --> E3["<b>Reproducir la capa</b><br/>Botón 3: Casa · Botón 4: Escuela/Trabajo<br/>Botón 5: País · dura 10 a 20 s"]
    E -- No --> F{"<b>¿Pulsador<br/>del encoder?</b>"}

    F -- Sí --> F1{"<b>¿Vejez de Giliano<br/>con audio distorsionado?</b>"}
    F1 -- Sí --> F2["<b>Recordar</b><br/>La vejez se repite sin distorsión"]
    F1 -- No --> F3["<b>Sin cambios</b><br/>El audio ya es nítido"]
    F -- No --> B

    C2 --> B
    C3 --> B
    D2 --> B
    D3 --> B
    D5 --> B
    E3 --> B
    F2 --> B
    F3 --> B

    subgraph LEY ["Leyenda"]
        direction TB
        L1["Función del botón"]:::boton
        L2["Decisión o espera"]:::proceso
    end

    classDef inicio fill:#EEEBE3,stroke:#B4B2A9,stroke-width:1px,color:#2C2C2A;
    classDef boton fill:#FAECE7,stroke:#F0997B,stroke-width:1.5px,color:#712B13;
    classDef proceso fill:#FAFAF8,stroke:#D3D1C7,stroke-width:1.5px,color:#2C2C2A;

    class A inicio;
    class C2,C3,D2,D3,E2,E3,F2 boton;
    class B,C,C1,D,D1,D4,D5,E,E1,F,F1,F3 proceso;

    linkStyle default stroke:#888780,stroke-width:1.5px;
```

</details>

<details>
<summary><b>Flujo de perillas</b></summary>

```mermaid
%%{init: {'theme':'base','themeVariables':{'fontFamily':'Arial','lineColor':'#888780','primaryTextColor':'#222222'}}}%%
flowchart TD
    A([Inicio]) --> B["<b>Menú de personajes</b><br/>Encoder: cuatro opciones"]
    B --> P1["<b>Giliano</b><br/>1956"]
    B --> P2["<b>Anita</b><br/>1991"]
    B --> P3["<b>Sofía</b><br/>2004"]
    B --> P4["<b>Nicolás</b><br/>2013"]

    P1 --> C
    P2 --> C
    P3 --> C
    P4 --> C
    C{"<b>¿Botón 2 presionado?</b><br/>Confirma personaje"}
    C -- No --> B
    C -- Sí --> D["<b>Reproducir primera etapa</b><br/>Primera infancia (0–5 años)"]

    D --> E["<b>Encoder: línea de tiempo</b><br/>Hasta seis rangos de edad"]
    E --> T1["<b>Primera infancia</b><br/>0–5"]
    E --> T2["<b>Infancia</b><br/>6–11"]
    E --> T3["<b>Adolescencia</b><br/>12–18"]
    E --> T4["<b>Juventud</b><br/>19–29"]
    E --> T5["<b>Adultez</b><br/>30–59"]
    E --> T6["<b>Vejez</b><br/>60–80"]

    T1 --> F
    T2 --> F
    T3 --> F
    T4 --> F
    T5 --> F
    T6 --> F
    F{"<b>¿El encoder avanza más allá de<br/>la última etapa del personaje?</b><br/>Giliano 6 · Anita 5<br/>Sofía 4 · Nicolás 3"}
    F -- No --> H["<b>Reproducir etapa</b><br/>Audio base de 20 s en bucle"]
    F -- Sí --> G{"<b>¿El personaje<br/>es Giliano?</b>"}
    G -- Sí --> M["<b>Vuelve a la primera etapa</b><br/>Primera infancia (0–5 años)<br/>El encoder se posiciona ahí"]
    M --> D
    G -- No --> N["<b>Fin del recorrido</b><br/>No hay más etapas<br/>El encoder no avanza"]
    N -- Encoder retrocede --> E

    H --> I{"<b>¿Giliano en<br/>su vejez?</b>"}
    I -- Sí --> J["<b>Audio borroso</b><br/>Recuerdo difuso"]
    J --> K["<b>Recordar</b><br/>Pulsador del encoder: nitidez"]
    K --> E
    I -- No --> E

    V1([Perilla 1: volumen]) --> V2["<b>Leer potenciómetro</b><br/>Valor de 0 a 100"]
    V2 --> V3{"<b>¿El volumen cambió?</b>"}
    V3 -- Sí --> V4["<b>Ajustar volumen</b><br/>Izquierda: 0 · Derecha: 100"]
    V3 -- No --> V5["<b>Sin cambios</b>"]
    V4 --> V2
    V5 --> V2

    subgraph LEY ["Leyenda"]
        direction TB
        L1["Acción con perilla o encoder"]:::perilla
        L2["Acción con botón"]:::boton
        L3["Proceso del sistema"]:::proceso
    end

    classDef inicio fill:#EEEBE3,stroke:#B4B2A9,stroke-width:1px,color:#2C2C2A;
    classDef perilla fill:#E1F5EE,stroke:#5DCAA5,stroke-width:1.5px,color:#085041;
    classDef boton fill:#FAECE7,stroke:#F0997B,stroke-width:1.5px,color:#712B13;
    classDef proceso fill:#FAFAF8,stroke:#D3D1C7,stroke-width:1.5px,color:#2C2C2A;

    class A,V1 inicio;
    class B,E,P1,P2,P3,P4,T1,T2,T3,T4,T5,T6,V2,V4 perilla;
    class K boton;
    class C,D,F,G,H,I,J,M,N,V3,V5 proceso;

    linkStyle default stroke:#888780,stroke-width:1.5px;
```
</details>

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

![referente](./imagenes/referente-4.jpeg)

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

# Pseudocódigo

```text
INICIO DEL PROGRAMA

- INICIAR el Pico (stdio_init_all)
- CONFIGURAR pantalla TFT 2.0"
- CONFIGURAR 5 botones como entrada con pull-up:
      B1  GP14  encendido / play y pausa
      B2  GP15  seleccionar personaje / volver al menú
      B3  GP16  capa casa
      B4  GP17  capa escuela/trabajo
      B5  GP18  capa país
- CONFIGURAR encoder KY-040 con interrupciones, y su pulsador ("Recordar")
- CONFIGURAR potenciómetro de volumen
- CONFIGURAR DFPlayer 1 (ETAPAS)
- CONFIGURAR DFPlayer 2 (CAPAS)
- ENVIAR "reset" a los dos DFPlayer y esperar que arranquen

- GUARDAR datos de los personajes:
      Giliano 1956 (6 etapas)
      Anita   1991 (5 etapas)
      Sofía   2004 (4 etapas)
      Nicolás 2013 (3 etapas)
- LEER volumen inicial del potenciómetro
- ESTADO = REPOSO (pantalla apagada)
```


```text
LOOP PRINCIPAL (while true)

- LEER botones, encoder, potenciómetro y avisos de los DFPlayer ("terminó el audio")

- SI el potenciómetro cambió:
      - convertir 0-100 % a volumen 0-30 del DFPlayer
      - ajustar volumen de la etapa (más bajo si hay una capa sonando) y de la capa

- SI ESTADO es REPOSO:
      - SI B1 mantenido 2 s:
            - encender luz de pantalla
            - ir al MENÚ

- SI ESTADO es MENÚ:
      - MOSTRAR "UNA VIDA EN SONIDOS" y "ELIGE TU VIDA"
      - SI se gira el encoder:
            - mover la selección entre 1956, 1991, 2004 y 2013
            - mostrar el nombre del personaje
      - SI B2 es presionado:
            - guardar personaje elegido
            - etapa = PRIMERA INFANCIA, encoder en posición 0
            - reproducir audio de la etapa (DFPlayer 1, carpeta del personaje, archivo 001)
            - ESTADO = REPRODUCIENDO
      - SI B1 mantenido 2 s:
            - apagar (ESTADO = REPOSO)

- SI ESTADO es REPRODUCIENDO:

      - SI B1 mantenido 2 s:
            - detener etapa y capa, apagar pantalla
            - ESTADO = REPOSO

      - SI B2 mantenido 2 s:
            - detener todo y volver al MENÚ (B2 corto no hace nada)

      - SI B1 presión corta:
            - SI está sonando: pausar etapa y capa
            - SI está en pausa: reanudar las dos

      - SI se gira el encoder:
            - cambiar de etapa (sin pasar de la última etapa del personaje)
            - quitar la capa si había una
            - mostrar nombre de la etapa, rango de edad y "ETAPA X DE N"
            - esperar que el encoder quede quieto 350 ms
            - reproducir audio de la nueva etapa

      - SI B3, B4 o B5 es presionado:
            - SI es la misma capa que está sonando: quitarla
            - SI NO:
                  - detener la capa anterior (solo suena una a la vez)
                  - reproducir capa (DFPlayer 2, carpeta del personaje,
                    archivo 001 casa / 002 escuela-trabajo / 003 país)
                  - bajar la etapa al 40 % del volumen para que la capa se escuche encima

      - SI la capa terminó:
            - quitar capa y devolver la etapa a su volumen

      - SI es Giliano en su VEJEZ:
            - suena la vejez distorsionada (archivo 006), pantalla "BORROSO - RECUERDA"
            - SI se presiona el pulsador del encoder (RECORDAR) y aún no se recordó:
                  - quitar capa
                  - reproducir vejez nítida (DFPlayer 1, carpeta 05, archivo 001)
                  - pantalla "NITIDO"

      - SI el audio de la etapa terminó (aviso del DFPlayer 1, o 30 s de respaldo):
            - SI es Giliano y la etapa es la VEJEZ:
                  - quitar capa
                  - etapa = PRIMERA INFANCIA, encoder a posición 0
                  - reproducir primera infancia (el ciclo de la vida vuelve a empezar)
            - SI NO:
                  - repetir el audio de la misma etapa (nunca avanza sola)

      - SI el RECUERDO BORROSO está activo:
            - subir y bajar el volumen de la capa, con pequeños "olvidos"
              (el sonido se cae y vuelve)
            - ecualizador en "bajos" para que suene opaco
```

## Esquemático

[![esquemático del proyecto](./imagenes/esquematico.png)](./imagenes/esquematico-examen-grupo6.pdf)

[Descargar esquemático en PDF](./imagenes/esquematico-examen-grupo6.pdf)

# Proceso
|   |   |   |   |
| --- | --- | --- | --- |
| <img src="/examen/grupo-06/imagenes/03.JPG" alt="03" width="100%"> | <img src="/examen/grupo-06/imagenes/05.JPG" alt="05" width="100%"> | <img src="/examen/grupo-06/imagenes/07.JPG" alt="07" width="100%"> | <img src="/examen/grupo-06/imagenes/09.JPG" alt="09" width="100%"> |
| <img src="/examen/grupo-06/imagenes/18.JPG" alt="18" width="100%"> | <img src="/examen/grupo-06/imagenes/21.JPG" alt="21" width="100%"> | <img src="/examen/grupo-06/imagenes/23.JPG" alt="23" width="100%"> | <img src="/examen/grupo-06/imagenes/24.JPG" alt="24" width="100%"> |
| <img src="/examen/grupo-06/imagenes/proceso-01.JPG" alt="proceso-01" width="100%"> | <img src="/examen/grupo-06/imagenes/proceso-02.JPG" alt="proceso-02" width="100%"> | <img src="/examen/grupo-06/imagenes/proceso-03.JPG" alt="proceso-03" width="100%"> | <img src="/examen/grupo-06/imagenes/proceso-04.JPG" alt="proceso-04" width="100%"> |

Agradecer eternamente a la mesa del casino al lado de los microondas por estar en todo este proceso, de confusiones, búsqueda de audios y delirio mental, para poder crear este proyecto. 

# Horas trabajadas

| Tarea | Horas dedicadas |
|---|:---:|
| Propuesta | 5 horas |
| Código | 30 horas |
| Selección de audio | 12 horas |
| Edición de audio | 10 horas |
| Carcasa | 8 horas |
| Esquemático | 15 horas |
| Compra de materiales| 3 horas |
| Armado| 8 horas |
| **Total** | **83 horas** |




# Resultado
![referente](./imagenes/resulta-02.JPG)
![referente](./imagenes/resulta-01.JPG)


## Uso de IA en el desarrollo

El proyecto se trabajó con Claude como apoyo, en la que se le fue explicando la idea y los avances del grupo. La idea, los personajes, los sonidos y el armado físico fueron decisiones del grupo. Claude ayudó a explorar opciones, ordenar la información, escribir y probar código y resolver dudas de electrónica.


<details>
<summary><b>Primeras pruebas: lenguaje y conexiones</b></summary>

> "si el lenguaje de todo este proyecto es C++"

> "¿podrías hacerme un esquema o dibujo de las conexiones?"

**Respuesta de Claude:** Orientó el trabajo hacia C++ con el SDK de la Raspberry Pi Pico 2 W en VS Code y dejó un proyecto de prueba listo para compilar. Explicó cómo funciona la protoboard y entregó tablas de conexión paso a paso entre la Pico, el DFPlayer, la pantalla, el encoder y los botones.

**Decisión del grupo:** Armamos y probamos el cableado físico en el taller. Las conexiones las fuimos corrigiendo con las pruebas reales.

</details>

<details>
<summary><b>Volumen, amplificador y energía</b></summary>

> "funcionó súper bien, ahora necesito que el parlante suene más fuerte y mi profe me recomendó esto para subirle el volumen y también ocupar una batería"

> "si tengo 2 dfplayer, ¿necesito 2 pam?"

**Respuesta de Claude:** Explicó cómo usar un amplificador PAM8403 y un regulador LM2596 para alimentar con una power bank, y cómo ajustarlo a 5 V antes de conectar nada. Ayudó a diagnosticar por qué no sonaba el parlante, probando el DFPlayer sin el amplificador.

**Decisión del grupo:** Elegimos los componentes siguiendo también la recomendación de nuestro profesor, y las pruebas se hicieron con el hardware real.

</details>

<details>
<summary><b>Estructura del código y proceso de programación</b></summary>

> "dime todo el proceso para hacer el código de todo el proyecto, ya tenemos los audios y todos los materiales"

> "nosotras como grupo definimos estas clases para hacer el código: Main.cpp, Boton, Perilla, Pantalla, Parlante, SonidosCapas, SonidosBase, Personajes, CMakeLists.txt, Library"

**Respuesta de Claude:** Propuso programar por etapas, probando cada pieza sola antes de juntarlas: controles, audio con dos módulos, datos, lógica y pantalla. Con las clases que definió el grupo generó el proyecto, incluidas las clases Boton, Perilla, Pantalla, Parlante y Encoder, y fue entregando versiones en carpetas comprimidas.

**Decisión del grupo:** Definimos la estructura de clases y probamos y cargamos el código en la Pico.

</details>

<details>
<summary><b>Actualización del diseño y lógica del recorrido</b></summary>

> "hicimos una descripción con algunos cambios del proyecto, revisalo y dime si tienes dudas"

> "1. lactante no va, son 6 etapas 2. ya no existe la capa calle 3. tenemos 2 dfplayer 4. pasa a la siguiente etapa [...] 6. primero se reproduce borroso y al apretar recordar se reproduce de nuevo la vejez pero con sonido claro"

> "lo que nosotras queremos es que uno recorra la etapa de vida a su gusto, sin que la máquina guíe el recorrido"

**Respuesta de Claude:** Detectó contradicciones en la descripción (cantidad de etapas, función del botón 2, qué pasa al terminar una etapa) y las planteó como preguntas. Con nuestras respuestas armó el programa completo y lo probó en simulación en el computador, aclarando que no pudo probar el audio real.

**Decisión del grupo:** Resolvimos las contradicciones y fijamos las reglas finales de funcionamiento: 6 etapas, 3 capas, 2 DFPlayer y 5 botones.

</details>

<details>
<summary><b>Capas sobre las etapas</b></summary>

> "Como tengo 2 DFPlayer, si presiono una capa encima de una etapa, ¿la etapa se mantiene reproduciendo donde quedó o se reinicia?"

> "si quiero eso que la capa se superponga a la etapa, pero que solo una capa se reproduzca, no que varias se reproduzcan"

**Respuesta de Claude:** Explicó cómo se comportan los dos módulos al pausar y reanudar. Después modificó el código para que la capa suene encima de la etapa, bajando el volumen de la etapa al 40 %, con una sola capa a la vez.

**Decisión del grupo:** Elegimos el comportamiento de superposición. Claude avisó que lo probó solo en simulación y que había que verificarlo con los dos DFPlayer conectados.

</details>

<details>
<summary><b>Efecto de audio borroso y botón "Recordar"</b></summary>

> "necesito que en las capas de recuerdo haya una especie de 'distorsión' en los audios de Giliano. Estos efectos de sonido deben crearse con la misma raspberry, sin crear nuevos archivos de audio."

> "El botón que funciona como recordar no está funcionando [...] La corrupción del audio se genera con intervenciones con el código, que se suba y baje el volumen, que se corte por breves segundos, que se sature el audio, que se vuelva inaudible"

**Respuesta de Claude:** Explicó que la Pico no puede filtrar el audio real. Lo simuló con órdenes al DFPlayer (vaivén de volumen, cortes breves y cambio de ecualizador). Corrigió el botón Recordar suponiendo que fallaba por buscar un archivo que no existía, y actualizó la pantalla con los bocetos del grupo. Avisó que no compiló esas versiones con el SDK de la Pico ni las escuchó en hardware real.

**Decisión del grupo:** Ajustamos la intensidad del efecto escuchándolo, probamos las versiones en la radio y pedimos cambios de diseño en la pantalla.

</details>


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
