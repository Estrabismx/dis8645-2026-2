// =============================================================
//  Pantalla.h  -  lo que se ve en cada momento
// =============================================================
//  sigue funcionamiento_pantalla_sampler.json (y pdfs/visuales.pdf
//  para proporciones y colores). fondo negro, texto blanco:
//    presentacion -> nombre del proyecto (YARETA, en rosado) y debajo la
//                    barra de carga de la tarjeta sd, que queda llena
//                    hasta que termina la presentacion
//    neutro       -> 3 lineas de circulos que van de derecha a izquierda.
//                    cada circulo es un audio: su tamano es la duracion y
//                    su color el del ultimo efecto. contador x/60 arriba a
//                    la derecha. no dice "neutro": esa palabra es solo la
//                    posicion neutro de los efectos en modo editar
//                    reproduciendo: sin los puntos de las lineas, circulos
//                    mas grandes, mas rapidos y pulsando
//    grabacion    -> esfera desordenada de circulos que alternan colores,
//                    se expande y contrae, cuenta regresiva 00:06 -> 00:00
//                    y el texto grabando
//    edicion      -> la esfera de circulos, toda del color del efecto,
//                    creciendo y achicandose. nombre del efecto (en su
//                    color) arriba y "editar..." o "guardado" abajo
//    guardado     -> lineas congeladas que alternan los colores de los
//                    efectos usados
//    borrado      -> "borrando" y una barra con el avance de la tarjeta
//  entre una vista y otra hay una transicion de desvanecer
//
//  donde se llama:
//    al encender               -> Iniciar()
//    en el programa principal  -> Actualizar() lo mas seguido posible
// =============================================================
#pragma once
#include "PantallaILI9341.h"
#include "ajustes.h"
#include "Mezcla.h"
#include "Grabar.h"
#include "ModoEditar.h"
#include "SDCard.h"

enum Vista
{
    VISTA_PRESENTACION = 0,
    VISTA_NEUTRO,
    VISTA_GRABACION,
    VISTA_EDICION,
    VISTA_GUARDADO,
    VISTA_BORRADO,
};

// numeros de la paleta de colores (ver PantallaILI9341.h)
enum ColorPaleta
{
    COLOR_NEGRO = 0,
    COLOR_BLANCO,
    COLOR_GRIS,
    COLOR_EFECTO,                                  // 9 colores, uno por efecto
    COLOR_ESFERA = COLOR_EFECTO + CANTIDAD_POSICIONES, // 5 colores de la esfera
    COLOR_PULSO  = COLOR_ESFERA + 5, // 9: los de los efectos, con mas o menos
                                     // luz segun el pulso de reproduccion
    COLOR_ROSADO = COLOR_PULSO + CANTIDAD_POSICIONES, // nombre del proyecto
};

// nombre del proyecto en la presentacion
constexpr const char* NOMBRE_PROYECTO = "YARETA";

class Pantalla
{
  public:
    PantallaILI9341 tft;
    bool            hayPantalla;

    // de donde saca la informacion que dibuja
    Mezcla*     mezcla;
    Grabar*     grabar;
    ModoEditar* modoEditar;
    SDCard*     sdCard;

    // la vista que pide el programa principal y la que se ve ahora. son
    // distintas mientras dura el desvanecer
    int   vistaPedida;
    int   vistaActual;
    float brillo; // 0 = negro, 1 = colores completos

    uint32_t ultimoCuadro;    // en milisegundos
    uint32_t inicioVista;     // cuando empezo la vista actual
    float    desplazamiento;  // cuanto se han movido las lineas, en pixeles
    int      audiosVisibles;  // circulos que se dibujan en las lineas
    int      guardadosVistos; // para notar un guardarEdicion nuevo
    uint32_t momentoGuardado; // cuando se mostro "guardado"
    float    avanceCarga;     // barra al encender y al borrar (0 a 1)

    void Iniciar(uint8_t* memoriaImagen);
    void Actualizar();

    // ---- cada vista ----
    void DibujarPresentacion();
    void DibujarNeutro();
    void DibujarGrabacion();
    void DibujarEdicion();
    void DibujarGuardado();
    void DibujarBorrado();

    // ---- ayudantes ----
    // dibuja las 3 lineas. colorFijo = -1: cada audio con su color y los
    // puntos vacios en blanco. si no, todo del color de ese efecto.
    // conPuntos = false no dibuja los puntos de las lineas, aumento
    // agranda los circulos y primerColor elige la paleta de los circulos
    void DibujarLineas(float   corrimiento,
                       int     colorFijo,
                       bool    conPuntos   = true,
                       float   aumento     = 1.0f,
                       uint8_t primerColor = COLOR_EFECTO);
    // esfera desordenada de circulos. colorFijo = -1: alterna los colores
    // de la esfera. si no, todo del color de ese efecto
    void DibujarEsfera(float radio, int colorFijo);
    void DibujarCirculoRepetido(float x, int y, int radio, uint8_t color);
    void DibujarContador();
    void DibujarBarra(int y, float avance);
    int  RadioSegunDuracion(uint32_t largo);
    int  LineaY(int linea);
    float RadioEsfera(float segundosGrabados);
    void TextoArribaDerecha(const char* texto, uint8_t color);
    void TextoAbajoDerecha(const char* texto);
};
