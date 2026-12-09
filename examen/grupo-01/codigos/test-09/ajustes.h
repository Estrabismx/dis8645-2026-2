// =============================================================
//  ajustes.h  -  valores generales del dispositivo
// =============================================================
//  se juntan aqui para que cualquier cambio de diseno (duracion de la
//  grabacion, cantidad de audios, colores) se haga en un solo lugar y
//  no haya que buscarlo dentro de cada archivo
// =============================================================
#pragma once
#include <cstddef>
#include <cstdint>

// 32.000 muestras por segundo en vez de 48.000: todos los audios ocupan
// un tercio menos de memoria. el sonido llega hasta 16 khz, que alcanza
// para la voz y calza con el caracter lo-fi del proyecto
constexpr float SAMPLE_RATE = 32000.0f;

// ---------- grabacion ----------
// el readme (coreografia y audio) dice que cada sonido dura 6 segundos
constexpr int SEGUNDOS_GRABACION = 6;
// se exige medio segundo minimo para que un doble click no grabe
// un sonido casi vacio (modo grabar del readme)
constexpr float SEGUNDOS_MINIMOS_GRABACION = 0.5f;

// ---------- mezcla ----------
// el ciclo de reproduccion dura 60 segundos (seccion audio del readme)
constexpr int SEGUNDOS_MEZCLA = 60;
// los audios pueden empezar en 60 segmentos, uno por segundo
constexpr int CANTIDAD_SEGMENTOS = 60;
// el contador de la pantalla es x/60: cada segmento recibe un solo audio
constexpr int MAXIMO_AUDIOS = 60;
// al editar, un audio puede durar como maximo 24 s: es lo que dura un
// audio de 6 s a velocidad 0,25x. el bucle general sigue durando 60 s
constexpr int SEGUNDOS_MAXIMOS_AUDIO = 24;

constexpr size_t MUESTRAS_GRABACION = (size_t)SAMPLE_RATE * SEGUNDOS_GRABACION;
constexpr size_t MUESTRAS_MEZCLA    = (size_t)SAMPLE_RATE * SEGUNDOS_MEZCLA;
constexpr size_t MUESTRAS_MAXIMAS_AUDIO
    = (size_t)SAMPLE_RATE * SEGUNDOS_MAXIMOS_AUDIO;
constexpr size_t MUESTRAS_POR_SEGMENTO = MUESTRAS_MEZCLA / CANTIDAD_SEGMENTOS;

// ---------- formato de las muestras guardadas ----------
// los audios se guardan como numeros enteros de 16 bits (int16_t, de
// -32768 a 32767) en vez de float (32 bits): ocupan la mitad de memoria.
// para trabajar con los efectos se pasan a float (-1 a 1) y de vuelta

inline int16_t MuestraAEntero(float muestra)
{
    // lo que pasa de -1 o 1 se recorta: es lo mismo que haria la salida
    // de audio del pod, asi lo guardado suena igual a lo escuchado
    if(muestra > 1.0f)
        muestra = 1.0f;
    if(muestra < -1.0f)
        muestra = -1.0f;
    return (int16_t)(muestra * 32767.0f);
}

inline float EnteroAMuestra(int16_t entero)
{
    return (float)entero / 32768.0f;
}

// ---------- pantalla ----------
// tres lineas, una por canal de reproduccion (seccion pantalla del readme)
constexpr int CANTIDAD_LINEAS = 3;

// ---------- estados de la maquina ----------
// siguen la "secuencia general de funcionamiento" del readme
enum Estado
{
    ESTADO_PRESENTACION = 0, // nombre del proyecto y animacion inicial
    ESTADO_NEUTRO,           // espera. aqui se reproduce la mezcla
    ESTADO_GRABANDO,
    ESTADO_EDITANDO,
    ESTADO_GUARDANDO, // sumando el audio a la mezcla y a la tarjeta sd
    ESTADO_BORRANDO,  // borrando la mezcla de la memoria y de la tarjeta sd
};

// ---------- boton borrar ----------
// se mantiene presionado unos 2 s para borrar todos los audios. se borra
// apenas se cumple el minimo de 1,5 s, asi no se borra por un toque
// accidental pero tampoco hay que contar exacto
constexpr uint32_t MS_MINIMO_BORRAR = 1500;
// antes de presionar, el boton tiene que haber estado suelto al menos este
// tiempo. el ruido de un pin mal conectado sube y baja muy rapido, y no
// alcanza a cumplirlo, asi que no puede empezar un borrado
constexpr uint32_t MS_SUELTO_PARA_BORRAR = 300;

// ---------- interruptor de salida ----------
// true = audifonos, false = solo parlante. el switch apaga el parlante
// por hardware (pin sd del pam8302, ver readme). aqui solo se ajusta el
// volumen de cada salida, de 0 a 1
constexpr float GANANCIA_AUDIFONOS = 1.0f;
constexpr float GANANCIA_PARLANTE  = 1.0f;

// ---------- efectos ----------
// neutro + 8 efectos = 9 posiciones del encoder (coreografia del readme)
constexpr int CANTIDAD_POSICIONES = 9;

// posicion de cada efecto en el encoder. el orden sigue la tabla
// "identificacion de efectos" del readme, y filtro va al final porque
// se agrego despues
enum PosicionEfecto
{
    POSICION_NEUTRO = 0,
    POSICION_ASCENSO,
    POSICION_REBOTE,
    POSICION_TONO,
    POSICION_PULSACION,
    POSICION_TRITURADOR,
    POSICION_ROBOTO,
    POSICION_VELOCIDAD,
    POSICION_FILTRO,
};

// color de cada efecto (rojo, verde, azul de 0 a 255). lo usan la
// pantalla y las lucecitas, asi los dos siempre muestran lo mismo.
// son los colores de funcionamiento_pantalla_sampler.json, mas saturados
// para que se vean fuertes en la pantalla
struct ColorEfecto
{
    uint8_t rojo, verde, azul;
};

constexpr ColorEfecto COLORES_EFECTOS[CANTIDAD_POSICIONES] = {
    {255, 20, 50},   // neutro     -> rojo     #ff1432
    {70, 235, 20},   // ascenso    -> verde    #46eb14
    {150, 20, 240},  // rebote     -> morado   #9614f0
    {20, 50, 255},   // tono       -> azul     #1432ff
    {255, 220, 0},   // pulsacion  -> amarillo #ffdc00
    {0, 215, 255},   // triturador -> celeste  #00d7ff
    {255, 130, 0},   // roboto     -> naranjo  #ff8200
    {255, 255, 255}, // velocidad  -> blanco   #ffffff
    {255, 50, 170},  // filtro     -> rosado (no esta en el json)
};
