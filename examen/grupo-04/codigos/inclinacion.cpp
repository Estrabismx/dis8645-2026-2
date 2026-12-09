#include "inclinacion.h"

Inclinacion::Inclinacion()
    : disponible_(false), sector_(SECTOR_IZQ), ax_(0.0f), ultimo_ms_(0) {}

bool Inclinacion::iniciar() {
    uint8_t despertar[2] = {0x6B, 0x00};   // PWR_MGMT_1 = 0 (sale de reposo)
    int r = i2c_write_timeout_us(I2C_PUERTO, MPU_DIRECCION, despertar, 2, false, 10000);
    disponible_ = (r == 2);
    return disponible_;
}

void Inclinacion::actualizar() {
    if (!disponible_) return;
    uint32_t ahora = ahora_ms();
    if (ahora - ultimo_ms_ < 20) return;
    ultimo_ms_ = ahora;

    uint8_t reg = 0x3B;   // ACCEL_XOUT_H
    uint8_t d[2];
    if (i2c_write_timeout_us(I2C_PUERTO, MPU_DIRECCION, &reg, 1, true, 5000) != 1) return;
    if (i2c_read_timeout_us(I2C_PUERTO, MPU_DIRECCION, d, 2, false, 5000) != 2) return;

    int16_t crudo = (int16_t)((d[0] << 8) | d[1]);
    ax_ = crudo / 16384.0f;                  // +-2 g por defecto
    if (INVERTIR_INCLINACION) ax_ = -ax_;

    // Histeresis: entre -0,35 y +0,35 se mantiene el sector actual
    if (ax_ > UMBRAL_INCLINACION_G)       sector_ = SECTOR_DER;
    else if (ax_ < -UMBRAL_INCLINACION_G) sector_ = SECTOR_IZQ;
}

Sector Inclinacion::sector() const { return sector_; }
bool Inclinacion::disponible() const { return disponible_; }
float Inclinacion::aceleracion_x() const { return ax_; }
