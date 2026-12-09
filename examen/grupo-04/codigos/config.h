#pragma once
// ============================================================
// config.h - Proyecto 03: nave controlada por sonido
// Placa: Raspberry Pi Pico 2 W (PICO_BOARD = pico2_w), alimentada por USB
// ============================================================
#include <cstdint>
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "hardware/uart.h"

// ---------- Modos ----------
#define AUDIO_MODO_DFPLAYER       1
#define AUDIO_MODO                AUDIO_MODO_DFPLAYER   // solo este modo esta implementado
#define CONTROL_BOTONES_MANUALES  0                     // 1 = botones izq/der (solo para pruebas)

#if AUDIO_MODO != AUDIO_MODO_DFPLAYER
#error "Solo esta implementado AUDIO_MODO_DFPLAYER"
#endif

// ---------- Pines (GP = numero de GPIO, no de pin fisico) ----------
constexpr uint8_t PIN_DISPARO      = 2;   // boton disparo (a GND)
constexpr uint8_t PIN_INICIO       = 3;   // boton inicio/pausa (a GND)
constexpr uint8_t PIN_INTERRUPTOR  = 4;   // cable fijo a GND = "encendido"
constexpr uint8_t PIN_I2C_SDA      = 6;   // I2C1 SDA
constexpr uint8_t PIN_I2C_SCL      = 7;   // I2C1 SCL
constexpr uint8_t PIN_UART_TX      = 8;   // UART1 TX -> (1 kohm) -> DFPlayer RX
constexpr uint8_t PIN_UART_RX      = 9;   // UART1 RX <- DFPlayer TX
constexpr uint8_t PIN_PERILLA      = 26;  // ADC0
constexpr uint8_t PIN_BTN_IZQ      = 12;  // solo si CONTROL_BOTONES_MANUALES = 1
constexpr uint8_t PIN_BTN_DER      = 13;  // solo si CONTROL_BOTONES_MANUALES = 1

#define I2C_PUERTO   i2c1
#define UART_PUERTO  uart1

// ---------- I2C ----------
constexpr uint32_t I2C_VELOCIDAD_HZ = 100000;
constexpr uint8_t  MPU_DIRECCION    = 0x68;
constexpr uint8_t  LCD_DIRECCION_A  = 0x27;
constexpr uint8_t  LCD_DIRECCION_B  = 0x3F;

// ---------- Inclinacion ----------
constexpr float UMBRAL_INCLINACION_G = 0.35f;
constexpr bool  INVERTIR_INCLINACION = false;   // true si izquierda/derecha salen al reves

// ---------- Botones ----------
constexpr uint32_t ANTIRREBOTE_MS = 30;

// ---------- DFPlayer ----------
constexpr uint32_t DF_BAUDIOS            = 9600;
constexpr uint32_t DF_ESPERA_ARRANQUE_MS = 1500;  // el modulo tarda en arrancar
constexpr uint32_t DF_SEPARACION_US      = 30000; // minimo entre comandos
constexpr uint32_t DF_VOLUMEN_PERIODO_MS = 150;   // limite de frecuencia del comando de volumen
constexpr uint8_t  DF_VOLUMEN_MAX        = 30;
constexpr uint32_t DF_LATENCIA_ESTIMADA_MS = 40;  // latencia UART + inicio de pista (sin medir)
#define DF_USAR_CARPETA_MP3 0   // 0 = comando 0x03 (orden de copia), 1 = comando 0x12 (carpeta /MP3/0001.mp3)

// ---------- Reglas del juego ----------
constexpr uint8_t  VIDAS_INICIALES        = 3;
constexpr uint8_t  VIDAS_MAX              = 3;
constexpr uint16_t PUNTOS_POR_ENEMIGO     = 10;
constexpr uint16_t PUNTOS_VIDA_EXTRA      = 100;
constexpr uint32_t NIVEL_CADA_MS          = 15000;
constexpr uint8_t  NIVEL_MAX              = 99;
constexpr int32_t  APARICION_BASE_MS      = 3000;
constexpr int32_t  APARICION_BAJA_MS      = 300;
constexpr int32_t  APARICION_MIN_MS       = 800;
constexpr int32_t  ACERCAMIENTO_BASE_MS   = 2000;
constexpr int32_t  ACERCAMIENTO_BAJA_MS   = 150;
constexpr int32_t  ACERCAMIENTO_MIN_MS    = 600;
constexpr uint8_t  PORC_FASE_APARECE      = 40;   // % del tiempo en fase APARECE
constexpr uint8_t  PORC_OBSTACULOS        = 25;   // % de amenazas que son obstaculos
constexpr uint32_t PRIMERA_APARICION_MS   = 1500;
constexpr uint32_t ALERTA_ULTIMA_VIDA_MS  = 3000;
constexpr uint32_t DERROTA_DURACION_MS    = 1800; // espera antes de los pitidos de puntaje
constexpr uint32_t PITIDO_PERIODO_MS      = 300;
constexpr uint8_t  PITIDOS_MAX            = 30;

// ---------- Tipos comunes ----------
enum Sector : uint8_t { SECTOR_IZQ = 0, SECTOR_DER = 1 };

enum TipoAmenaza : uint8_t { TIPO_ENEMIGO = 0, TIPO_OBSTACULO = 1 };

enum TipoEvento : uint8_t {
    EV_NINGUNO = 0,
    EV_ENEMIGO_PRESENTE,
    EV_ENEMIGO_SE_ACERCA,
    EV_ENEMIGO_ATACA,
    EV_OBSTACULO_PRESENTE,
    EV_OBSTACULO_LLEGA
};

struct Evento {
    TipoEvento tipo;
    Sector     sector;
};

// Nota se conserva por compatibilidad con la version PWM (no se usa con DFPlayer)
struct Nota {
    uint16_t frecuencia_hz;
    uint16_t duracion_ms;
};

// Los 14 sonidos (el numero coincide con la lista del proyecto)
enum Sonido : uint8_t {
    SND_INICIO = 1,
    SND_ENEMIGO_PRESENTE,
    SND_ENEMIGO_SE_ACERCA,
    SND_ATAQUE,
    SND_DISPARO,
    SND_EXPLOSION,
    SND_IMPACTO,
    SND_ULTIMA_VIDA,
    SND_RECOMPENSA,
    SND_DERROTA,
    SND_PITIDO_PUNTAJE,
    SND_PAUSA,
    SND_LEVEL_UP,
    SND_LISTO
};

inline uint32_t ahora_ms() { return to_ms_since_boot(get_absolute_time()); }
