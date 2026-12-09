#include "gestor_amenazas.h"
#include "pico/rand.h"

GestorAmenazas::GestorAmenazas() : proxima_aparicion_(PRIMERA_APARICION_MS) {}

void GestorAmenazas::reiniciar() {
    for (auto& a : amenazas_) a.destruir();
    proxima_aparicion_ = PRIMERA_APARICION_MS;
}

int GestorAmenazas::actualizar(uint32_t t, uint16_t aparicion_ms, uint16_t acercamiento_ms,
                               Evento* salida, int max_eventos) {
    int n = 0;

    // 1) avanzar las existentes
    for (auto& a : amenazas_) {
        if (!a.activa()) continue;
        TipoEvento ev = a.actualizar(t);
        if (ev == EV_NINGUNO) continue;
        if (n < max_eventos) salida[n++] = Evento{ev, a.sector()};
        if (ev == EV_ENEMIGO_ATACA || ev == EV_OBSTACULO_LLEGA) a.destruir();
    }

    // 2) crear una nueva si toca
    if ((int32_t)(t - proxima_aparicion_) >= 0) {
        for (auto& a : amenazas_) {
            if (a.activa()) continue;
          Sector sector = (get_rand_32() & 1) ? SECTOR_DER : SECTOR_IZQ;
            a.crear(TIPO_ENEMIGO, sector, t, acercamiento_ms);
            if (n < max_eventos) {
                salida[n++] = Evento{EV_ENEMIGO_PRESENTE, sector};
            }
            break;
        }
        proxima_aparicion_ = t + aparicion_ms;
    }
    return n;
}

bool GestorAmenazas::disparar_a(Sector sector) {
    Amenaza* objetivo = nullptr;
    for (auto& a : amenazas_) {
        if (!a.activa() || !a.disparable() || a.sector() != sector) continue;
        if (objetivo == nullptr || a.t_inicio() < objetivo->t_inicio()) objetivo = &a;
    }
    if (objetivo == nullptr) return false;
    objetivo->destruir();
    return true;
}
