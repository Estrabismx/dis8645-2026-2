#include "pico/stdlib.h"
#include "juego.h"

int main() {
    stdio_init_all();

    Juego juego;
    juego.iniciar();

    while (true) {
        juego.actualizar();
        sleep_ms(1);
    }
}
