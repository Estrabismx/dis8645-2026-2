#pragma once
#include "config.h"

// MPU6050 por I2C (0x68). Eje X decide izquierda/derecha con histeresis.
class Inclinacion {
public:
    Inclinacion();
    bool iniciar();                 // false si el MPU6050 no responde
    void actualizar();
    Sector sector() const;
    bool disponible() const;
    float aceleracion_x() const;

private:
    bool     disponible_;
    Sector   sector_;
    float    ax_;
    uint32_t ultimo_ms_;
};
