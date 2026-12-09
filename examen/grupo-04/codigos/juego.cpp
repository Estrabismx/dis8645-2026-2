#include "juego.h"

Juego::Juego()
    : disparo_(PIN_DISPARO), inicio_(PIN_INICIO), interruptor_(PIN_INTERRUPTOR),
#if CONTROL_BOTONES_MANUALES
      izquierda_(PIN_BTN_IZQ), derecha_(PIN_BTN_DER),
#endif
      estado_(ESTADO_APAGADO), proxima_alerta_(0), pitidos_restantes_(0), t_proximo_pitido_(0) {}

void Juego::iniciar() {
    // Bus I2C compartido por MPU6050 y LCD
    i2c_init(I2C_PUERTO, I2C_VELOCIDAD_HZ);
    gpio_set_function(PIN_I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(PIN_I2C_SCL, GPIO_FUNC_I2C);
    gpio_pull_up(PIN_I2C_SDA);
    gpio_pull_up(PIN_I2C_SCL);

    disparo_.iniciar();
    inicio_.iniciar();
    interruptor_.iniciar();
#if CONTROL_BOTONES_MANUALES
    izquierda_.iniciar();
    derecha_.iniciar();
#endif
    perilla_.iniciar();
    inclinacion_.iniciar();
    pantalla_.iniciar();
    audio_.iniciar((uint8_t)(perilla_.porcentaje() * DF_VOLUMEN_MAX / 100));

    ir_a_apagado();
}

// ---------------- transiciones ----------------
void Juego::ir_a_apagado() {
    audio_.detener();
    estado_ = ESTADO_APAGADO;
    pantalla_.mostrar_apagado();
}

void Juego::ir_a_espera() {
    estado_ = ESTADO_ESPERA;
    pantalla_.mostrar_espera();
    audio_.reproducir(SND_LISTO);
}

void Juego::empezar_partida() {
    uint32_t ahora = ahora_ms();
    nave_.reiniciar();
    dificultad_.reiniciar(ahora);
    gestor_.reiniciar();
    pitidos_restantes_ = 0;
    proxima_alerta_ = 0;
    estado_ = ESTADO_JUGANDO;

    audio_.detener();                       // libera la prioridad de la derrota anterior
    audio_.reproducir(SND_INICIO);
    refrescar_pantalla();
    pantalla_.mostrar_animacion_inicio();
}

void Juego::pausar() {
    estado_ = ESTADO_PAUSA;
    audio_.reproducir(SND_PAUSA);
    pantalla_.mostrar_pausa();
}

void Juego::reanudar() {
    estado_ = ESTADO_JUGANDO;
    audio_.reproducir(SND_INICIO);          // al reanudar suena el motivo ascendente de inicio
    refrescar_pantalla();
}

void Juego::terminar_partida() {
    estado_ = ESTADO_GAME_OVER;
    audio_.reproducir(SND_DERROTA);
    pantalla_.mostrar_game_over(nave_.puntos());

    uint32_t pitidos = nave_.puntos() / 10;           // 1 pitido por cada 10 puntos
    if (pitidos > PITIDOS_MAX) pitidos = PITIDOS_MAX; // tope 30
    pitidos_restantes_ = (uint8_t)pitidos;
    t_proximo_pitido_ = ahora_ms() + DERROTA_DURACION_MS;
}

void Juego::refrescar_pantalla() {
    pantalla_.mostrar_juego(nave_.vidas(), dificultad_.nivel(), nave_.puntos());
}

// ---------------- acciones de juego ----------------
void Juego::disparar() {
    Sector s = nave_.sector();
    if (gestor_.disparar_a(s)) {
        bool extra = nave_.sumar_puntos(PUNTOS_POR_ENEMIGO);
        audio_.reproducir(SND_EXPLOSION, s);
        if (extra) audio_.reproducir(SND_RECOMPENSA);
        refrescar_pantalla();
    } else {
        audio_.reproducir(SND_DISPARO, s);
    }
}

void Juego::recibir_dano() {
    bool viva = nave_.recibir_dano();
    if (!viva) {
        terminar_partida();
        return;
    }
    audio_.reproducir(SND_IMPACTO);
    proxima_alerta_ = dificultad_.tiempo_juego_ms() + ALERTA_ULTIMA_VIDA_MS;   // reinicia la alerta
    refrescar_pantalla();
}

void Juego::procesar_evento(const Evento& ev) {
    switch (ev.tipo) {
    case EV_ENEMIGO_PRESENTE:
        audio_.reproducir(SND_ENEMIGO_PRESENTE, ev.sector);
        break;
    case EV_ENEMIGO_SE_ACERCA:
        audio_.reproducir(SND_ENEMIGO_SE_ACERCA, ev.sector);
        break;
    case EV_ENEMIGO_ATACA:
        if (nave_.sector() == ev.sector) recibir_dano();
        else audio_.reproducir(SND_ATAQUE, ev.sector);        // esquivado: se oye pasar
        break;
    default:
        break;
    }
}

void Juego::actualizar_jugando() {
    // Sector de la nave
    nave_.establecer_sector(inclinacion_.sector());
#if CONTROL_BOTONES_MANUALES
    if (izquierda_.recien_presionado()) nave_.establecer_sector(SECTOR_IZQ);
    if (derecha_.recien_presionado())   nave_.establecer_sector(SECTOR_DER);
#endif

    if (inicio_.recien_presionado()) { pausar(); return; }
    if (disparo_.recien_presionado()) disparar();

    // Nivel
    if (dificultad_.subio_nivel()) {
        audio_.reproducir(SND_LEVEL_UP);
        refrescar_pantalla();
        pantalla_.mostrar_level_up(dificultad_.nivel());
    }

    // Amenazas
    uint32_t t = dificultad_.tiempo_juego_ms();
    Evento eventos[8];
    int n = gestor_.actualizar(t, dificultad_.aparicion_ms(), dificultad_.acercamiento_ms(), eventos, 8);
    for (int i = 0; i < n && estado_ == ESTADO_JUGANDO; i++) procesar_evento(eventos[i]);
    if (estado_ != ESTADO_JUGANDO) return;

    // Alerta de ultima vida: 3 pitidos cada 3 s
    if (nave_.vidas() == 1 && (int32_t)(t - proxima_alerta_) >= 0) {
        audio_.reproducir(SND_ULTIMA_VIDA);
        proxima_alerta_ = t + ALERTA_ULTIMA_VIDA_MS;
    }
}

void Juego::actualizar_game_over(uint32_t ahora) {
    if (pitidos_restantes_ > 0 && (int32_t)(ahora - t_proximo_pitido_) >= 0) {
        if (audio_.reproducir(SND_PITIDO_PUNTAJE)) {
            pitidos_restantes_--;
            t_proximo_pitido_ = ahora + PITIDO_PERIODO_MS;
        }
    }
}

// ---------------- bucle principal ----------------
void Juego::actualizar() {
    uint32_t ahora = ahora_ms();

    disparo_.actualizar();
    inicio_.actualizar();
    interruptor_.actualizar();
#if CONTROL_BOTONES_MANUALES
    izquierda_.actualizar();
    derecha_.actualizar();
#endif
    perilla_.actualizar();
    inclinacion_.actualizar();
    audio_.establecer_volumen((uint8_t)(perilla_.porcentaje() * DF_VOLUMEN_MAX / 100));
    dificultad_.actualizar(ahora, estado_ == ESTADO_JUGANDO);

    // GP4 a GND = encendido. Si se abre, todo se apaga.
    if (!interruptor_.esta_presionado() && estado_ != ESTADO_APAGADO) ir_a_apagado();

    switch (estado_) {
    case ESTADO_APAGADO:
        disparo_.recien_presionado();
        inicio_.recien_presionado();
        if (interruptor_.esta_presionado()) ir_a_espera();
        break;

    case ESTADO_ESPERA:
        disparo_.recien_presionado();        // se descarta fuera de JUGANDO
        if (inicio_.recien_presionado()) empezar_partida();
        break;

    case ESTADO_JUGANDO:
        actualizar_jugando();
        break;

    case ESTADO_PAUSA:
        disparo_.recien_presionado();        // se descarta
        if (inicio_.recien_presionado()) reanudar();
        break;

    case ESTADO_GAME_OVER:
        disparo_.recien_presionado();        // se descarta
        if (inicio_.recien_presionado()) empezar_partida();
        else actualizar_game_over(ahora);
        break;
    }

    audio_.actualizar();
    pantalla_.actualizar();
}
