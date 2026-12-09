#include "temporalidad.h"
#include <stddef.h>

// Orden de especies por categoria: anfibios, aves, insectos, mamiferos.
static const uint8_t trayectorias[4][3][5] = {
    {{52,52,51,51,50}, {50,50,50,50,50}, {100,88,72,50,32}},
    {{100,90,70,38,25}, {92,86,75,62,50}, {64,64,63,63,62}},
    {{100,82,58,32,18}, {50,50,50,50,50}, {50,50,50,50,50}},
    {{50,50,50,50,50}, {24,38,56,76,92}, {50,50,50,50,50}}
};

float obtenerIndiceTemporal(Categoria categoria, uint8_t especie, uint8_t tiempo) {
    // La perilla no genera valores intermedios: solo puede seleccionar
    // uno de los cinco puntos investigados (0, 25, 50, 75 o 100).
    // convertirATempo() ya entrega uno de esos cinco valores.
    const uint8_t c = static_cast<uint8_t>(categoria);
    if (c >= 4 || especie >= 3) return 0.0f;

    uint8_t punto = 0;
    if (tiempo <= 12) punto = 0;
    else if (tiempo <= 37) punto = 1;
    else if (tiempo <= 62) punto = 2;
    else if (tiempo <= 87) punto = 3;
    else punto = 4;

    return static_cast<float>(trayectorias[c][especie][punto]);
}

ResultadoTemporal calcularTemporalidad(Categoria categoria, uint8_t especie, uint8_t tiempo) {
    ResultadoTemporal r{};
    r.indice = obtenerIndiceTemporal(categoria, especie, tiempo);
    r.bpm = r.indice * 0.6f;
    r.intervaloMs = (r.bpm <= 0.0f) ? 0 : static_cast<uint32_t>(60000.0f / r.bpm + 0.5f);
    return r;
}
