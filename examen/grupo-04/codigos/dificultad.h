#pragma once
#include "config.h"

// Reloj de juego (no avanza en pausa) y nivel (sube cada 15 s, parte en 1).
class Dificultad {
public:
    Dificultad();
    void reiniciar(uint32_t ahora);
    void actualizar(uint32_t ahora, bool corriendo);   // corriendo=false en pausa/espera

    uint32_t tiempo_juego_ms() const;
    uint8_t  nivel() const;
    bool     subio_nivel();            // true una sola vez por cambio de nivel
    uint16_t aparicion_ms() const;     // 3000 bajando 300/nivel (min 800)
    uint16_t acercamiento_ms() const;  // 2000 bajando 150/nivel (min 600)

private:
    uint32_t acumulado_ms_;
    uint32_t ultimo_ms_;
    uint8_t  nivel_;
    bool     subio_;
};
