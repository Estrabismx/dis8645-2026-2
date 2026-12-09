#pragma once
#include "config.h"

// Potenciometro en GP26 (ADC0). Entrega 0 a 100 %.
class Perilla {
public:
    Perilla();
    void iniciar();
    void actualizar();
    uint8_t porcentaje() const;

private:
    uint8_t  leer_porcentaje();
    uint8_t  porcentaje_;
    uint32_t ultimo_ms_;
};
