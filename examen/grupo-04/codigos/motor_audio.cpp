#include "motor_audio.h"

struct InfoSonido {
    uint8_t prioridad;
    uint16_t duracion_ms;
    uint8_t pista_izq;
    uint8_t pista_der;
};

static const InfoSonido TABLA[] = {
    {0,      0,  0,  0},   // Sin uso
    {70,   350,  1,  1},   // Inicio
    {20,   260,  9, 10},   // Enemigo presente
    {30,   200, 11, 12},   // Enemigo se acerca
    {50,   500, 13, 14},   // Ataque esquivado
    {30,   120, 15, 16},   // Disparo sin acierto
    {40,   480, 17, 18},   // Disparo con explosion
    {90,   250,  2,  2},   // Impacto
    {90,   600,  3,  3},   // Ultima vida
    {70,   460,  4,  4},   // Recompensa
    {100, 1700,  5,  5},   // Derrota
    {50,   250,  6,  6},   // Puntaje final
    {70,   300,  7,  7},   // Pausa
    {10,   520,  8,  8},   // Subida de nivel
    {60,  2460, 19, 19},   // Bienvenida al encender
};

static_assert(sizeof(TABLA) / sizeof(TABLA[0]) == SND_LISTO + 1);

MotorAudio::MotorAudio()
    : prioridad_actual_(0), fin_actual_ms_(0), pista_pendiente_(0), stop_pendiente_(false),
      volumen_deseado_(15), volumen_enviado_(255), t_ultimo_volumen_ms_(0), t_ultimo_tx_us_(0) {}

void MotorAudio::iniciar(uint8_t volumen_inicial) {
    uart_init(UART_PUERTO, DF_BAUDIOS);
    gpio_set_function(PIN_UART_TX, GPIO_FUNC_UART);
    gpio_set_function(PIN_UART_RX, GPIO_FUNC_UART);
    uart_set_format(UART_PUERTO, 8, 1, UART_PARITY_NONE);
    uart_set_fifo_enabled(UART_PUERTO, true);

    sleep_ms(DF_ESPERA_ARRANQUE_MS);   // el DFPlayer necesita arrancar antes de aceptar comandos

    if (volumen_inicial > DF_VOLUMEN_MAX) volumen_inicial = DF_VOLUMEN_MAX;
    volumen_deseado_ = volumen_inicial;
    enviar(0x06, volumen_inicial);
    volumen_enviado_ = volumen_inicial;
    t_ultimo_volumen_ms_ = ahora_ms();
}

void MotorAudio::enviar(uint8_t comando, uint16_t parametro) {
    uint8_t t[10];
    t[0] = 0x7E; t[1] = 0xFF; t[2] = 0x06; t[3] = comando; t[4] = 0x00;   // 0x00 = sin respuesta
    t[5] = (uint8_t)(parametro >> 8);
    t[6] = (uint8_t)(parametro & 0xFF);
    uint16_t suma = t[1] + t[2] + t[3] + t[4] + t[5] + t[6];
    uint16_t chk = (uint16_t)(0 - suma);
    t[7] = (uint8_t)(chk >> 8);
    t[8] = (uint8_t)(chk & 0xFF);
    t[9] = 0xEF;
    uart_write_blocking(UART_PUERTO, t, 10);   // cabe en el FIFO de 32 bytes, vuelve enseguida
    t_ultimo_tx_us_ = time_us_32();
}

void MotorAudio::vaciar_recepcion() {
    while (uart_is_readable(UART_PUERTO)) (void)uart_getc(UART_PUERTO);
}

bool MotorAudio::reproducir(Sonido s, Sector lado) {
   if (s < SND_INICIO || s > SND_LISTO) return false;
    const InfoSonido& info = TABLA[s];
    uint32_t ahora = ahora_ms();

    bool suena = (int32_t)(fin_actual_ms_ - ahora) > 0;
    if (suena && info.prioridad < prioridad_actual_) return false;   // no corta algo mas importante

    pista_pendiente_ = (lado == SECTOR_DER) ? info.pista_der : info.pista_izq;
    stop_pendiente_ = false;
    prioridad_actual_ = info.prioridad;
    fin_actual_ms_ = ahora + info.duracion_ms + DF_LATENCIA_ESTIMADA_MS;
    return true;
}

void MotorAudio::establecer_volumen(uint8_t nivel) {
    if (nivel > DF_VOLUMEN_MAX) nivel = DF_VOLUMEN_MAX;
    volumen_deseado_ = nivel;
}

void MotorAudio::detener() {
    pista_pendiente_ = 0;
    stop_pendiente_ = true;
    prioridad_actual_ = 0;
    fin_actual_ms_ = 0;
}

bool MotorAudio::ocupado() const {
    return (int32_t)(fin_actual_ms_ - ahora_ms()) > 0;
}

void MotorAudio::actualizar() {
    vaciar_recepcion();
    if ((uint32_t)(time_us_32() - t_ultimo_tx_us_) < DF_SEPARACION_US) return;

    if (pista_pendiente_ != 0) {
#if DF_USAR_CARPETA_MP3
        enviar(0x12, pista_pendiente_);
#else
        enviar(0x03, pista_pendiente_);
#endif
        pista_pendiente_ = 0;
        return;
    }
    if (stop_pendiente_) {
        enviar(0x16, 0);
        stop_pendiente_ = false;
        return;
    }
    if (volumen_deseado_ != volumen_enviado_ &&
        (ahora_ms() - t_ultimo_volumen_ms_) >= DF_VOLUMEN_PERIODO_MS) {
        enviar(0x06, volumen_deseado_);
        volumen_enviado_ = volumen_deseado_;
        t_ultimo_volumen_ms_ = ahora_ms();
    }
}
