#include "amenaza.h"

Amenaza::Amenaza()
    : tipo_(TIPO_ENEMIGO), sector_(SECTOR_IZQ), estado_(AM_INACTIVA), t_inicio_(0), duracion_ms_(0) {}

void Amenaza::crear(TipoAmenaza tipo, Sector sector, uint32_t t_juego, uint16_t duracion_ms) {
    tipo_ = tipo;
    sector_ = sector;
    estado_ = AM_APARECE;
    t_inicio_ = t_juego;
    duracion_ms_ = duracion_ms;
}

TipoEvento Amenaza::actualizar(uint32_t t_juego) {
    uint32_t transcurrido = t_juego - t_inicio_;
    bool enemigo = (tipo_ == TIPO_ENEMIGO);

    if (estado_ == AM_APARECE) {
        if (transcurrido >= (uint32_t)duracion_ms_ * PORC_FASE_APARECE / 100) {
            estado_ = AM_SE_ACERCA;
            return enemigo ? EV_ENEMIGO_SE_ACERCA : EV_NINGUNO;   // el obstaculo no tiene sonido aqui
        }
    } else if (estado_ == AM_SE_ACERCA) {
        if (transcurrido >= duracion_ms_) {
            estado_ = AM_LLEGA;
            return enemigo ? EV_ENEMIGO_ATACA : EV_OBSTACULO_LLEGA;
        }
    }
    return EV_NINGUNO;
}

void Amenaza::destruir() { estado_ = AM_INACTIVA; }

bool Amenaza::activa() const { return estado_ != AM_INACTIVA; }

bool Amenaza::disparable() const {
    return tipo_ == TIPO_ENEMIGO && (estado_ == AM_APARECE || estado_ == AM_SE_ACERCA);
}

TipoAmenaza Amenaza::tipo() const { return tipo_; }
Sector Amenaza::sector() const { return sector_; }
EstadoAmenaza Amenaza::estado() const { return estado_; }
uint32_t Amenaza::t_inicio() const { return t_inicio_; }
