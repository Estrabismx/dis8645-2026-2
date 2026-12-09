#include "potenciometros.h"
#include "multiplexor.h"
#include <stdio.h>

// se incluye la biblioteca del multiplexor porque los diez potenciometros se encuentran conectados a este
// con la funcion leerCanal se obtienen las lecturas analogicas que posteriormente se convierten en especies, densidad o tempo

//////////////////////////////////////////
// CANALES DEL MULTIPLEXOR
//////////////////////////////////////////

// la maquina utiliza diez potenciometros
// cuatro para seleccionar especies
// cuatro para modificar la densidad
// uno para modificar el temporalidad global discreta
// uno para modificar el volumen general
// cada potenciometro se encuentra conectado a un canal distinto del multiplexor

//////////////////////////////////////////
// POTENCIOMETROS DE ESPECIE
//////////////////////////////////////////

// las cuatro perillas superiores se encuentran conectadas a los canales pares
// con este arreglo se guarda el numero del canal correspondiente a cada categoria
// las posiciones del arreglo coinciden con los valores definidos en enum Categoria
// por ejemplo anfibios corresponde a la posicion 0 del arreglo y se encuentra conectado al canal 0

const uint8_t canalesEspecie[4] = {
    0,  // anfibios - pot1
    2,  // aves - pot2
    4,  // insectos - pot3
    6   // mamiferos - pot4
};

//////////////////////////////////////////
// POTENCIOMETROS DE DENSIDAD
//////////////////////////////////////////

// las cuatro perillas inferiores se encuentran conectadas a los canales impares del multiplexor
// cada una modifica la densidad de la categoria que tiene directamente arriba
// se utiliza el mismo orden de las categorias para relacionar cada potenciometro de especie con su respectivo potenciometro de densidad

const uint8_t canalesDensidad[4] = {
    1,  // anfibios - pot5
    3,  // aves - pot6
    5,  // insectos - pot7
    7   // mamiferos - pot8
};

//////////////////////////////////////////
// POTENCIOMETRO DE TEMPO Y VOLUMEN
//////////////////////////////////////////

// el tempo afecta a las cuatro categorias de manera simultanea
// por esta razon solamente se utiliza un potenciometro conectado al canal 8 del multiplexor

const uint8_t canalTempo = 8;

// El potenciometro de volumen esta conectado al canal I9 del multiplexor.
const uint8_t canalVolumen = 9;

//////////////////////////////////////////
// RANGOS GENERALES
//////////////////////////////////////////

// el conversor analogico digital de la raspberry pi pico 2w tiene una resolucion de 12 bits
// esto significa que existen 4096 valores posibles desde 0 hasta 4095

const int valorMaximoADC = 4095;

// La carcasa se lee en sentido contrario al valor ADC que entregan los potenciometros.
// Invertimos la lectura en la entrada de cada control.
static uint16_t invertirLectura(uint16_t posicion) {
    if (posicion > valorMaximoADC) posicion = valorMaximoADC;
    return static_cast<uint16_t>(valorMaximoADC - posicion);
}

// Perillas de especie que NO se invierten (I0 e I6).
// IMPORTANTE: todos los numeros de calibracion de abajo se midieron con
// esta configuracion. Si cambias esto, hay que volver a medir.
static bool especieInvertida(uint8_t canal) {
    return canal == 0 || canal == 6;
}

// ================================================================
// CALIBRACION (valores medidos en la carcasa el 07-12-2026)
// ================================================================
// Todos los numeros estan en las mismas unidades que muestra el
// MODO_CALIBRACION del main (0-4095, ya con la inversion de cada perilla).
// Para recalibrar: activa MODO_CALIBRACION, mide y reemplaza aqui.

//////////////////////////////////////////
// LIMITES DE LAS ESPECIES (uno por perilla)
//////////////////////////////////////////

// Cada perilla tiene sus propios dos limites:
// limite1 = frontera entre especie 1 y 2
// limite2 = frontera entre especie 2 y 3
// Cada limite es el punto medio entre el final del rango de una especie
// y el comienzo del rango de la siguiente.
// En las cuatro perillas la lectura sube de especie 1 a especie 3,
// que coincide con el orden de audios.cpp.

struct LimitesEspecie {
    int limite1;
    int limite2;
};

const LimitesEspecie limitesEspecie[4] = {
    // I0 anfibios:
    //   1 Sapo de Atacama        2129-2650
    //   2 Ranita de los Queules  2932-3788
    //   3 Ranita de Darwin       4050-4092
    {2791, 3919},

    // I2 aves:
    //   1 Picaflor de Arica         0- 350
    //   2 Becacina pintada        610-1150
    //   3 Perdiz austral         1420-2040
    {480, 1285},

    // I4 insectos:
    //   1 Abejorro nativo        2020-2595
    //   2 Madre de la culebra    2788-3320
    //   3 Abeja negra            3610-4095
    {2691, 3465},

    // I6 mamiferos:
    //   1 Chinchilla              290- 830
    //   2 Chungungo              1305-1810
    //   3 Zorro chilote          2220-2575
    {1067, 2015}
};

//////////////////////////////////////////
// HISTERESIS
//////////////////////////////////////////

// para evitar cambios constantes de especie cuando la perilla queda justo en un limite
// se usan dos limites distintos para cada frontera:
// para avanzar hacia la siguiente especie se debe superar el limite mas el margen
// para regresar a la especie anterior se debe bajar del limite menos el margen
// el margen debe ser menor que la mitad del espacio mas chico entre dos especies
// (el mas chico medido es 193, entre abejorro y madre de la culebra, asi que 60 es seguro)

const int margenEspecie = 60;

//////////////////////////////////////////
// RANGOS DE DENSIDAD (uno por perilla)
//////////////////////////////////////////

// valor de la perilla en la marca de 0% y en la marca de 100%
// si en 100% el numero es menor que en 0%, la conversion lo invierte sola

struct RangoDensidad {
    int enCero;
    int enCien;
};

const RangoDensidad rangosDensidad[4] = {
    {3181,  277},  // I1 anfibios
    {   0, 2865},  // I3 aves
    {4010,  820},  // I5 insectos
    {4092, 1665}   // I7 mamiferos
};

//////////////////////////////////////////
// TEMPORALIDAD (I8)
//////////////////////////////////////////

// la carcasa tiene cinco marcas: 2005 (0), 2010 (25), 2015 (50), 2020 (75) y 2025 (100)
// se midio 2005 = 1318 y 2025 = 4094; las tres marcas intermedias se suponen
// repartidas en partes iguales (cada 694 aprox.): 2012, 2706, 3400
// cada frontera es el punto medio entre dos marcas

const int fronteraTiempo25  = 1665;
const int fronteraTiempo50  = 2359;
const int fronteraTiempo75  = 3053;
const int fronteraTiempo100 = 3747;

//////////////////////////////////////////
// VOLUMEN (I9)
//////////////////////////////////////////

// marca de 0% = 1590, marca de 100% = 4095
const int volumenEnCero = 1590;
const int volumenEnCien = 4095;

// ================================================================
// FIN DE LA CALIBRACION
// ================================================================

//////////////////////////////////////////
// LEER POTENCIOMETRO DE ESPECIE
//////////////////////////////////////////

uint16_t leerPerillaEspecie(Categoria categoria) {

    // se busca dentro del arreglo canalesEspecie el canal asociado a la categoria
    uint8_t canal = canalesEspecie[categoria];

    // con leerCanal se obtiene el promedio de las lecturas analogicas del canal correspondiente
    uint16_t posicion = leerCanal(canal);

    // En I0 e I6 se deja la lectura original (sin invertir).
    if (especieInvertida(canal)) {
        if (posicion > valorMaximoADC) posicion = valorMaximoADC;
        return posicion;
    }

    // En el resto se invierte el sentido.
    return invertirLectura(posicion);
}

//////////////////////////////////////////
// LEER POTENCIOMETRO DE DENSIDAD
//////////////////////////////////////////

uint16_t leerPerillaDensidad(Categoria categoria) {

    // se obtiene el canal asociado al potenciometro de densidad de la categoria recibida
    uint8_t canal = canalesDensidad[categoria];

    // se realiza la lectura analogica mediante la biblioteca del multiplexor
    uint16_t posicion = leerCanal(canal);

    // Las densidades no se invierten aqui: el sentido de cada perilla
    // lo resuelve rangosDensidad en convertirADensidad.
    if (posicion > valorMaximoADC) posicion = valorMaximoADC;
    return posicion;
}

//////////////////////////////////////////
// LEER POTENCIOMETRO DE TEMPO Y VOLUMEN
//////////////////////////////////////////

uint16_t leerPerillaTempo() {
    return invertirLectura(leerCanal(canalTempo));
}

uint16_t leerPerillaVolumen() {
    return invertirLectura(leerCanal(canalVolumen));
}

//////////////////////////////////////////
// CONVERTIR A ESPECIE
//////////////////////////////////////////

// transforma la lectura de la perilla en una de las tres especies (1, 2 o 3)
// usando los limites propios de cada categoria
// especieAnterior es la ultima especie confirmada y se usa para la histeresis

int convertirAEspecie(
    Categoria categoria,
    uint16_t posicion,
    int especieAnterior
) {
    const int limite1 = limitesEspecie[categoria].limite1;
    const int limite2 = limitesEspecie[categoria].limite2;

    // primera lectura al encender: todavia no hay especie anterior,
    // asi que se compara directamente con los limites, sin histeresis

    if (especieAnterior < 1 || especieAnterior > 3) {
        if (posicion >= limite2) return 3;
        if (posicion >= limite1) return 2;
        return 1;
    }

    // ESPECIE 1: solo puede avanzar
    if (especieAnterior == 1) {
        // se revisa primero la especie 3 para permitir giros rapidos
        if (posicion >= limite2 + margenEspecie) return 3;
        if (posicion >= limite1 + margenEspecie) return 2;
        return 1;
    }

    // ESPECIE 2: puede bajar a la 1 o subir a la 3
    if (especieAnterior == 2) {
        if (posicion < limite1 - margenEspecie) return 1;
        if (posicion >= limite2 + margenEspecie) return 3;
        return 2;
    }

    // ESPECIE 3: solo puede retroceder
    // se revisa primero la especie 1 para permitir giros rapidos
    if (posicion < limite1 - margenEspecie) return 1;
    if (posicion < limite2 - margenEspecie) return 2;
    return 3;
}

//////////////////////////////////////////
// CONVERTIR A DENSIDAD
//////////////////////////////////////////

// transforma la lectura en un porcentaje entre 0 y 100
// segun los valores medidos en las marcas de 0% y 100% de cada perilla
// la densidad es la probabilidad de aparicion, no el volumen

int convertirADensidad(Categoria categoria, uint16_t posicion) {
    const int enCero = rangosDensidad[categoria].enCero;
    const int enCien = rangosDensidad[categoria].enCien;

    // regla de tres entre las dos marcas
    // funciona en ambos sentidos: si enCien < enCero numerador y denominador son negativos
    int densidad = ((static_cast<int>(posicion) - enCero) * 100) / (enCien - enCero);

    // fuera de las marcas se queda en 0 o en 100
    if (densidad < 0) densidad = 0;
    if (densidad > 100) densidad = 100;
    return densidad;
}

//////////////////////////////////////////
// CONVERTIR A TEMPO
//////////////////////////////////////////

// la perilla tiene cinco posiciones temporales discretas: 0, 25, 50, 75 o 100
// el tempo no modifica la velocidad de reproduccion ni la duracion de los audios

int convertirATempo(uint16_t posicion) {
    if (posicion < fronteraTiempo25)  return 0;    // 2005
    if (posicion < fronteraTiempo50)  return 25;   // 2010
    if (posicion < fronteraTiempo75)  return 50;   // 2015
    if (posicion < fronteraTiempo100) return 75;   // 2020
    return 100;                                    // 2025
}

//////////////////////////////////////////
// DURACION DE CADA PASO
//////////////////////////////////////////

// calcula cuantos milisegundos pasan entre un pulso y el siguiente
// 60 bpm = 1000 ms, 120 bpm = 500 ms

uint32_t duracionDePaso(int tempo) {
    // se evita una division por cero; 1000 ms es el valor de respaldo
    if (tempo <= 0) {
        return 1000;
    }
    return 60000 / tempo;
}

//////////////////////////////////////////
// NOMBRES DE LAS CATEGORIAS
//////////////////////////////////////////

const char* nombreCategoria(Categoria categoria) {
    switch (categoria) {
        case MAMIFEROS: return "Mamiferos";
        case AVES:      return "Aves";
        case ANFIBIOS:  return "Anfibios";
        case INSECTOS:  return "Insectos";
        default:        return "Desconocida";
    }
}

//////////////////////////////////////////
// CONVERTIR A VOLUMEN
//////////////////////////////////////////

// convierte la lectura en volumen porcentual (0-100)
// antes de la marca de 0% queda en 0

int convertirAVolumen(uint16_t posicion) {
    if (posicion <= volumenEnCero) return 0;
    if (posicion >= volumenEnCien) return 100;

    return ((static_cast<int>(posicion) - volumenEnCero) * 100) /
           (volumenEnCien - volumenEnCero);
}

//////////////////////////////////////////
// MODO CALIBRACION
//////////////////////////////////////////

// devuelve el mismo valor que usan las funciones leerPerilla...
static uint16_t valorCalibracion(uint8_t canal) {
    uint16_t posicion = leerCanal(canal);
    if (posicion > valorMaximoADC) posicion = valorMaximoADC;

    // Especies (pares 0-6): invertidas salvo I0 e I6.
    if (canal <= 6 && canal % 2 == 0) {
        return especieInvertida(canal) ? posicion : invertirLectura(posicion);
    }
    // Densidades (impares 1-7): sin invertir.
    if (canal <= 7) {
        return posicion;
    }
    // Tempo (I8) y volumen (I9): invertidos.
    return invertirLectura(posicion);
}

void imprimirLecturasCalibracion() {
    // Imprime UNA linea con las diez perillas cada vez que se llama.
    // Cada valor es el promedio de 16 lecturas para calmar el ruido del ADC.
    static int lineas = 0;

    if (lineas % 20 == 0) {
        printf("\n  I0    I1    I2    I3    I4    I5    I6    I7    I8    I9\n");
        printf(" espA  denA  espB  denB  espI  denI  espM  denM  tempo  vol\n");
    }
    lineas++;

    for (uint8_t canal = 0; canal < 10; canal++) {
        uint32_t suma = 0;
        for (int i = 0; i < 16; i++) {
            suma += valorCalibracion(canal);
        }
        printf("%5u ", static_cast<unsigned>(suma / 16));
    }
    printf("\n");
}