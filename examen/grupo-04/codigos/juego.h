#pragma once
#include "config.h"
#include "boton.h"
#include "perilla.h"
#include "inclinacion.h"
#include "pantalla.h"
#include "motor_audio.h"
#include "nave.h"
#include "dificultad.h"
#include "gestor_amenazas.h"

enum EstadoJuego : uint8_t {
    ESTADO_APAGADO, ESTADO_ESPERA, ESTADO_JUGANDO, ESTADO_PAUSA, ESTADO_GAME_OVER
};

class Juego {
public:
    Juego();
    void iniciar();
    void actualizar();   // llamar en bucle desde main

private:
    void ir_a_apagado();
    void ir_a_espera();
    void empezar_partida();
    void pausar();
    void reanudar();
    void terminar_partida();

    void actualizar_jugando();
    void actualizar_game_over(uint32_t ahora);
    void procesar_evento(const Evento& ev);
    void disparar();
    void recibir_dano();
    void refrescar_pantalla();

    Boton disparo_;
    Boton inicio_;
    Boton interruptor_;
#if CONTROL_BOTONES_MANUALES
    Boton izquierda_;
    Boton derecha_;
#endif
    Perilla       perilla_;
    Inclinacion   inclinacion_;
    Pantalla      pantalla_;
    MotorAudio    audio_;
    Nave          nave_;
    Dificultad    dificultad_;
    GestorAmenazas gestor_;

    EstadoJuego estado_;
    uint32_t proxima_alerta_;      // reloj de juego
    uint8_t  pitidos_restantes_;
    uint32_t t_proximo_pitido_;    // reloj real
};
