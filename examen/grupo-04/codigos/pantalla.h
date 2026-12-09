#pragma once
#include "config.h"

// LCD 2004 (20x4) con modulo I2C (PCF8574). No bloquea: envia hasta 8 caracteres por vuelta.
class Pantalla {
public:
    Pantalla();
    bool iniciar();        // false si no encuentra la LCD (0x27 o 0x3F)
    void actualizar();     // llamar en cada vuelta

    void mostrar_apagado();
    void mostrar_espera();
    void mostrar_juego(uint8_t vidas, uint8_t nivel, uint32_t puntos);
    void mostrar_pausa();
    void mostrar_game_over(uint32_t puntos);
    void mostrar_animacion_inicio();
    void mostrar_level_up(uint8_t nivel);

private:
    enum Modo : uint8_t { M_APAGADO, M_ESPERA, M_JUEGO, M_PAUSA, M_GAME_OVER };

    // bajo nivel
    size_t agregar_byte(uint8_t* buf, size_t n, uint8_t valor, bool rs);
    void   escribir_nibble(uint8_t nibble);
    void   comando(uint8_t valor);

    // texto
    void poner_fila(uint8_t fila, const char* texto);
    void poner_fila_centrada(uint8_t fila, const char* texto);
    void limpiar_deseado();
    void redibujar();
    void mostrar_temporal(const char* f0, const char* f1, const char* f2, const char* f3, uint32_t ms);

    uint8_t  direccion_;
    bool     lista_;
    char     deseado_[4][21];
    char     mostrado_[4][21];
    uint8_t  cursor_;

    Modo     modo_;
    uint8_t  vidas_;
    uint8_t  nivel_;
    uint32_t puntos_;

    bool     overlay_activo_;
    uint32_t overlay_hasta_;
};
