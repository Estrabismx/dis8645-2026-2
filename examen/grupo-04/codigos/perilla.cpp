#include "perilla.h"
#include "hardware/adc.h"

Perilla::Perilla() : porcentaje_(0), ultimo_ms_(0) {}

void Perilla::iniciar() {
    adc_init();
    adc_gpio_init(PIN_PERILLA);
    adc_select_input(PIN_PERILLA - 26);
    porcentaje_ = leer_porcentaje();
    ultimo_ms_ = ahora_ms();
}

uint8_t Perilla::leer_porcentaje() {
    uint32_t suma = 0;
    for (int i = 0; i < 8; i++) suma += adc_read();   // promedio de 8 para reducir ruido
    return (uint8_t)(((suma / 8) * 100) / 4095);
}

void Perilla::actualizar() {
    uint32_t ahora = ahora_ms();
    if (ahora - ultimo_ms_ < 20) return;
    ultimo_ms_ = ahora;
    int p = leer_porcentaje();
    int dif = p - (int)porcentaje_;
    if (dif < 0) dif = -dif;
    // zona muerta de 2 % para que el ruido no cambie el volumen
    if (dif >= 2 || (p == 0 && porcentaje_ != 0) || (p == 100 && porcentaje_ != 100)) {
        porcentaje_ = (uint8_t)p;
    }
}

uint8_t Perilla::porcentaje() const { return porcentaje_; }
