#pragma once
#include "config.h"

enum EstadoAmenaza : uint8_t { AM_INACTIVA = 0, AM_APARECE, AM_SE_ACERCA, AM_LLEGA };

// Enemigo (se puede disparar) u obstaculo (solo se esquiva).
// Ciclo: APARECE (40 % del tiempo) -> SE_ACERCA -> LLEGA.
// Todos los tiempos son del reloj de juego (no avanza en pausa).
class Amenaza {
public:
    Amenaza();
    void crear(TipoAmenaza tipo, Sector sector, uint32_t t_juego, uint16_t duracion_ms);
    TipoEvento actualizar(uint32_t t_juego);   // devuelve el evento si cambia de fase
    void destruir();

    bool activa() const;
    bool disparable() const;                   // enemigo en APARECE o SE_ACERCA
    TipoAmenaza tipo() const;
    Sector sector() const;
    EstadoAmenaza estado() const;
    uint32_t t_inicio() const;

private:
    TipoAmenaza   tipo_;
    Sector        sector_;
    EstadoAmenaza estado_;
    uint32_t      t_inicio_;
    uint16_t      duracion_ms_;
};
