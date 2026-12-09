#pragma once
#include "config.h"

// Salida de audio por DFPlayer Mini (UART1, 9600 baudios).
// Una sola pista a la vez: si coinciden dos sonidos, decide la prioridad.
class MotorAudio {
public:
    MotorAudio();
    void iniciar(uint8_t volumen_inicial);        // 0..30
    void actualizar();                            // llamar en cada vuelta (no bloquea)

    // Pide un sonido. 'lado' solo importa en los sonidos 2 a 7 (version izq/der).
    // Devuelve false si lo descarto por prioridad.
    bool reproducir(Sonido s, Sector lado = SECTOR_IZQ);
    void establecer_volumen(uint8_t nivel);       // 0..30, se envia solo si cambia
    void detener();
    bool ocupado() const;

private:
    void enviar(uint8_t comando, uint16_t parametro);
    void vaciar_recepcion();

    uint8_t  prioridad_actual_;
    uint32_t fin_actual_ms_;

    uint8_t  pista_pendiente_;     // 0 = ninguna
    bool     stop_pendiente_;

    uint8_t  volumen_deseado_;
    uint8_t  volumen_enviado_;
    uint32_t t_ultimo_volumen_ms_;

    uint32_t t_ultimo_tx_us_;
};
