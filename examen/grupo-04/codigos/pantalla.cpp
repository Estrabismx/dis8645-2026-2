#include "pantalla.h"
#include <cstdio>
#include <cstring>

static constexpr uint8_t BIT_RS = 0x01;
static constexpr uint8_t BIT_EN = 0x04;
static constexpr uint8_t BIT_BL = 0x08;   // luz de fondo
static constexpr uint8_t DIR_FILA[4] = {0x00, 0x40, 0x14, 0x54};
static constexpr char    CHAR_CORAZON = 8; // alias del caracter personalizado 0
static const uint8_t CORAZON[8] = {0x00, 0x0A, 0x1F, 0x1F, 0x1F, 0x0E, 0x04, 0x00};

Pantalla::Pantalla()
    : direccion_(0), lista_(false), cursor_(0),
      modo_(M_APAGADO), vidas_(0), nivel_(1), puntos_(0),
      overlay_activo_(false), overlay_hasta_(0) {
    for (int f = 0; f < 4; f++) {
        for (int c = 0; c < 20; c++) { deseado_[f][c] = ' '; mostrado_[f][c] = ' '; }
        deseado_[f][20] = 0; mostrado_[f][20] = 0;
    }
}

// ---------------- bajo nivel ----------------
size_t Pantalla::agregar_byte(uint8_t* buf, size_t n, uint8_t valor, bool rs) {
    uint8_t base = BIT_BL | (rs ? BIT_RS : 0);
    uint8_t hi = (valor & 0xF0) | base;
    uint8_t lo = ((valor << 4) & 0xF0) | base;
    buf[n++] = hi | BIT_EN;
    buf[n++] = hi;
    buf[n++] = lo | BIT_EN;
    buf[n++] = lo;
    return n;
}

void Pantalla::escribir_nibble(uint8_t nibble) {
    uint8_t d[2];
    d[0] = (nibble & 0xF0) | BIT_BL | BIT_EN;
    d[1] = (nibble & 0xF0) | BIT_BL;
    i2c_write_timeout_us(I2C_PUERTO, direccion_, d, 2, false, 20000);
}

void Pantalla::comando(uint8_t valor) {
    uint8_t buf[4];
    size_t n = agregar_byte(buf, 0, valor, false);
    i2c_write_timeout_us(I2C_PUERTO, direccion_, buf, n, false, 20000);
    sleep_ms(2);
}

bool Pantalla::iniciar() {
    const uint8_t candidatas[2] = {LCD_DIRECCION_A, LCD_DIRECCION_B};
    uint8_t prueba = BIT_BL;
    for (uint8_t d : candidatas) {
        if (i2c_write_timeout_us(I2C_PUERTO, d, &prueba, 1, false, 10000) == 1) {
            direccion_ = d;
            break;
        }
    }
    if (direccion_ == 0) return false;

    sleep_ms(50);
    escribir_nibble(0x30); sleep_ms(5);
    escribir_nibble(0x30); sleep_ms(1);
    escribir_nibble(0x30); sleep_ms(1);
    escribir_nibble(0x20); sleep_ms(1);   // modo de 4 bits
    comando(0x28);   // 4 bits, 2 lineas logicas (sirve para 20x4)
    comando(0x0C);   // pantalla encendida, sin cursor
    comando(0x06);   // cursor avanza a la derecha
    comando(0x01);   // borrar
    sleep_ms(3);

    // caracter personalizado 0: corazon
    comando(0x40);
    uint8_t buf[4];
    for (int i = 0; i < 8; i++) {
        size_t n = agregar_byte(buf, 0, CORAZON[i], true);
        i2c_write_timeout_us(I2C_PUERTO, direccion_, buf, n, false, 20000);
        sleep_ms(1);
    }
    comando(0x80);   // vuelve a DDRAM

    lista_ = true;
    redibujar();
    return true;
}

// ---------------- texto ----------------
void Pantalla::poner_fila(uint8_t fila, const char* texto) {
    size_t i = 0;
    for (; texto[i] && i < 20; i++) deseado_[fila][i] = texto[i];
    for (; i < 20; i++) deseado_[fila][i] = ' ';
    deseado_[fila][20] = 0;
}

void Pantalla::poner_fila_centrada(uint8_t fila, const char* texto) {
    size_t largo = strlen(texto);
    if (largo > 20) largo = 20;
    size_t margen = (20 - largo) / 2;
    for (size_t i = 0; i < 20; i++) deseado_[fila][i] = ' ';
    for (size_t i = 0; i < largo; i++) deseado_[fila][margen + i] = texto[i];
    deseado_[fila][20] = 0;
}

void Pantalla::limpiar_deseado() {
    for (uint8_t f = 0; f < 4; f++) poner_fila(f, "");
}

void Pantalla::redibujar() {
    char t[32];
    limpiar_deseado();
    switch (modo_) {
    case M_APAGADO:
        poner_fila_centrada(1, "SISTEMA APAGADO");
        break;
    case M_ESPERA:
        poner_fila_centrada(0, "NAVE DE SONIDO");
        poner_fila_centrada(2, "Presiona INICIO");
        poner_fila_centrada(3, "para jugar");
        break;
    case M_JUEGO:
        snprintf(t, sizeof t, "Vidas: %c%c%c",
                 vidas_ > 0 ? CHAR_CORAZON : ' ',
                 vidas_ > 1 ? CHAR_CORAZON : ' ',
                 vidas_ > 2 ? CHAR_CORAZON : ' ');
        poner_fila(0, t);
        snprintf(t, sizeof t, "Nivel: %u", (unsigned)nivel_);
        poner_fila(1, t);
        snprintf(t, sizeof t, "Puntos: %lu", (unsigned long)puntos_);
        poner_fila(2, t);
        break;
    case M_PAUSA:
        poner_fila_centrada(1, "PAUSA");
        poner_fila_centrada(3, "INICIO = seguir");
        break;
    case M_GAME_OVER:
        poner_fila_centrada(0, "GAME OVER");
        snprintf(t, sizeof t, "Puntos: %lu", (unsigned long)puntos_);
        poner_fila_centrada(2, t);
        poner_fila_centrada(3, "INICIO = reiniciar");
        break;
    }
}

void Pantalla::mostrar_temporal(const char* f0, const char* f1, const char* f2, const char* f3, uint32_t ms) {
    poner_fila_centrada(0, f0);
    poner_fila_centrada(1, f1);
    poner_fila_centrada(2, f2);
    poner_fila_centrada(3, f3);
    overlay_activo_ = true;
    overlay_hasta_ = ahora_ms() + ms;
}

// ---------------- API ----------------
void Pantalla::mostrar_apagado() {
    modo_ = M_APAGADO; overlay_activo_ = false; redibujar();
}

void Pantalla::mostrar_espera() {
    modo_ = M_ESPERA; overlay_activo_ = false; redibujar();
}

void Pantalla::mostrar_juego(uint8_t vidas, uint8_t nivel, uint32_t puntos) {
    modo_ = M_JUEGO; vidas_ = vidas; nivel_ = nivel; puntos_ = puntos;
    if (!overlay_activo_) redibujar();
}

void Pantalla::mostrar_pausa() {
    modo_ = M_PAUSA; overlay_activo_ = false; redibujar();
}

void Pantalla::mostrar_game_over(uint32_t puntos) {
    modo_ = M_GAME_OVER; puntos_ = puntos; overlay_activo_ = false; redibujar();
}

void Pantalla::mostrar_animacion_inicio() {
    mostrar_temporal("", "*** A JUGAR! ***", "Escucha y dispara", "", 1500);
}

void Pantalla::mostrar_level_up(uint8_t nivel) {
    char t[24];
    snprintf(t, sizeof t, "NIVEL %u", (unsigned)nivel);
    mostrar_temporal("", "SUBES DE NIVEL!", t, "", 1200);
}

// ---------------- envio sin bloqueo ----------------
void Pantalla::actualizar() {
    if (overlay_activo_ && (int32_t)(ahora_ms() - overlay_hasta_) >= 0) {
        overlay_activo_ = false;
        redibujar();
    }
    if (!lista_) return;

    for (int k = 0; k < 80; k++) {
        int idx = (cursor_ + k) % 80;
        uint8_t fila = idx / 20, col = idx % 20;
        if (deseado_[fila][col] == mostrado_[fila][col]) continue;

        uint8_t buf[4 + 8 * 4];
        size_t n = agregar_byte(buf, 0, 0x80 | (DIR_FILA[fila] + col), false);
        uint8_t cuenta = 0;
        while (col + cuenta < 20 && cuenta < 8 &&
               deseado_[fila][col + cuenta] != mostrado_[fila][col + cuenta]) {
            char c = deseado_[fila][col + cuenta];
            n = agregar_byte(buf, n, (uint8_t)c, true);
            mostrado_[fila][col + cuenta] = c;
            cuenta++;
        }
        i2c_write_timeout_us(I2C_PUERTO, direccion_, buf, n, false, 20000);
        cursor_ = (idx + cuenta) % 80;
        return;
    }
}
