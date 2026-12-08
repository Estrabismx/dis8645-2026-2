#ifndef AUDIOS_H
#define AUDIOS_H

#include <stdint.h>
#include <stddef.h>
#include "categorias.h"

struct Audio {
    const int16_t* muestras;
    uint32_t cantidadMuestras;
    uint32_t frecuenciaMuestreo;
};

// variante: 0 o 1. Cada especie dispone de dos grabaciones.
const Audio* obtenerAudio(uint8_t categoria, uint8_t especie, uint8_t variante);
bool audioDisponible(const Audio* audio);
uint32_t duracionAudio(const Audio* audio);
const char* nombreEspecie(uint8_t categoria, uint8_t especie);

#endif
