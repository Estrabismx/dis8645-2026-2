#include "nave.h"

Nave::Nave() { reiniciar(); }

void Nave::reiniciar() {
    sector_ = SECTOR_IZQ;
    vidas_ = VIDAS_INICIALES;
    puntos_ = 0;
    proxima_vida_extra_ = PUNTOS_VIDA_EXTRA;
}

void Nave::establecer_sector(Sector s) { sector_ = s; }
Sector Nave::sector() const { return sector_; }
uint8_t Nave::vidas() const { return vidas_; }
uint32_t Nave::puntos() const { return puntos_; }

bool Nave::recibir_dano() {
    if (vidas_ > 0) vidas_--;
    return vidas_ > 0;
}

bool Nave::sumar_puntos(uint16_t puntos) {
    puntos_ += puntos;
    bool extra = false;
    while (puntos_ >= proxima_vida_extra_) {
        proxima_vida_extra_ += PUNTOS_VIDA_EXTRA;
        extra = true;                       // la melodia suena aunque ya tenga 3 vidas
        if (vidas_ < VIDAS_MAX) vidas_++;
    }
    return extra;
}
