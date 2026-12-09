#include "dificultad.h"

Dificultad::Dificultad() : acumulado_ms_(0), ultimo_ms_(0), nivel_(1), subio_(false) {}

void Dificultad::reiniciar(uint32_t ahora) {
    acumulado_ms_ = 0;
    ultimo_ms_ = ahora;
    nivel_ = 1;
    subio_ = false;
}

void Dificultad::actualizar(uint32_t ahora, bool corriendo) {
    if (corriendo) acumulado_ms_ += (ahora - ultimo_ms_);
    ultimo_ms_ = ahora;

    uint32_t nuevo = 1 + acumulado_ms_ / NIVEL_CADA_MS;
    if (nuevo > NIVEL_MAX) nuevo = NIVEL_MAX;
    if (nuevo > nivel_) {
        nivel_ = (uint8_t)nuevo;
        subio_ = true;
    }
}

uint32_t Dificultad::tiempo_juego_ms() const { return acumulado_ms_; }
uint8_t Dificultad::nivel() const { return nivel_; }

bool Dificultad::subio_nivel() {
    bool r = subio_;
    subio_ = false;
    return r;
}

uint16_t Dificultad::aparicion_ms() const {
    int32_t v = APARICION_BASE_MS - APARICION_BAJA_MS * (int32_t)(nivel_ - 1);
    if (v < APARICION_MIN_MS) v = APARICION_MIN_MS;
    return (uint16_t)v;
}

uint16_t Dificultad::acercamiento_ms() const {
    int32_t v = ACERCAMIENTO_BASE_MS - ACERCAMIENTO_BAJA_MS * (int32_t)(nivel_ - 1);
    if (v < ACERCAMIENTO_MIN_MS) v = ACERCAMIENTO_MIN_MS;
    return (uint16_t)v;
}
