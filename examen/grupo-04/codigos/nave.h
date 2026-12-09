#pragma once
#include "config.h"

class Nave {
public:
    Nave();
    void reiniciar();
    void establecer_sector(Sector s);
    Sector sector() const;
    uint8_t vidas() const;
    uint32_t puntos() const;

    bool recibir_dano();                  // true si sigue viva
    bool sumar_puntos(uint16_t puntos);   // true si gano vida extra (cada 100 puntos)

private:
    Sector   sector_;
    uint8_t  vidas_;
    uint32_t puntos_;
    uint32_t proxima_vida_extra_;
};
