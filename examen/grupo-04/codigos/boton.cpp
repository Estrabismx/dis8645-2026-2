#include "boton.h"

Boton::Boton(uint8_t pin)
    : pin_(pin), estable_(false), lectura_(false), t_cambio_(0), pendiente_(false) {}

void Boton::iniciar() {
    gpio_init(pin_);
    gpio_set_dir(pin_, GPIO_IN);
    gpio_pull_up(pin_);
    sleep_us(100);
    lectura_ = estable_ = !gpio_get(pin_);
    t_cambio_ = ahora_ms();
    pendiente_ = false;
}

void Boton::actualizar() {
    bool crudo = !gpio_get(pin_);   // presionado = nivel bajo
    uint32_t ahora = ahora_ms();
    if (crudo != lectura_) {
        lectura_ = crudo;
        t_cambio_ = ahora;
    } else if (crudo != estable_ && (ahora - t_cambio_) >= ANTIRREBOTE_MS) {
        estable_ = crudo;
        if (estable_) pendiente_ = true;
    }
}

bool Boton::esta_presionado() const { return estable_; }

bool Boton::recien_presionado() {
    if (pendiente_) {
        pendiente_ = false;
        return true;
    }
    return false;
}
