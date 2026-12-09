#pragma once
#include "config.h"
#include "amenaza.h"

class GestorAmenazas {
public:
    static constexpr int MAX_AMENAZAS = 6;

    GestorAmenazas();
    void reiniciar();

    // Avanza las amenazas y crea nuevas. Escribe los eventos en 'salida' y devuelve cuantos hay.
    int actualizar(uint32_t t_juego, uint16_t aparicion_ms, uint16_t acercamiento_ms,
                   Evento* salida, int max_eventos);

    // Dispara al sector: destruye el enemigo mas antiguo de ese lado. true si acerto.
    bool disparar_a(Sector sector);

private:
    Amenaza  amenazas_[MAX_AMENAZAS];
    uint32_t proxima_aparicion_;
};
