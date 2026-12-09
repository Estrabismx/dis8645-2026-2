#pragma once
#include "config.h"

// Boton con pull-up interno (activo en bajo) y antirrebote de 30 ms.
class Boton {
public:
    explicit Boton(uint8_t pin);
    void iniciar();
    void actualizar();               // llamar en cada vuelta
    bool esta_presionado() const;    // estado estable actual
    bool recien_presionado();        // true UNA sola vez por pulsacion

private:
    uint8_t  pin_;
    bool     estable_;
    bool     lectura_;
    uint32_t t_cambio_;
    bool     pendiente_;
};
