// =============================================================
//  Lucecitas.h  -  los 2 leds rgb del pod (seccion luces del readme)
// =============================================================
//    led 1 -> sobre botonReproducir (sw1, izquierda)
//    led 2 -> sobre botonGrabar (sw2, derecha, junto a las perillas)
//  abajo, "led de grabar" y "led de reproducir" se refieren a esos dos
//
//  presentacion -> los dos en verde, suben y bajan lento una sola vez
//  neutro       -> los dos parpadean en verde (botones disponibles).
//                  el de grabar se apaga si la mezcla esta llena (60/60) y
//                  el de reproducir si todavia no hay audios. mientras
//                  suena la mezcla, el de reproducir queda fijo
//  grabando     -> el de grabar rojo fijo hasta que termina la grabacion
//  editando     -> el de grabar del color del efecto. al presionar
//                  guardarEdicion se apaga un instante (parpadea una vez)
//  guardando    -> el de grabar alterna los colores de los efectos usados,
//                  igual que la pantalla
//  borrando     -> los dos rojos, parpadeando rapido
//
//  se llama desde el audio (cada 1 ms), porque los leds del pod se
//  encienden con pwm por software y necesitan actualizarse muy seguido
// =============================================================
#pragma once
#include "daisy_pod.h"
#include "ajustes.h"
#include "Mezcla.h"
#include "ModoEditar.h"

class Lucecitas
{
  public:
    daisy::DaisyPod* pod;
    uint32_t         inicio; // cuando se encendio, en milisegundos
    int              guardadosVistos;
    uint32_t         momentoConfirmacion;

    void Iniciar(daisy::DaisyPod* podNuevo);
    void Actualizar(int estado, Mezcla& mezcla, ModoEditar& modoEditar);
    void Encender(daisy::RgbLed& led, const ColorEfecto& color, float brillo);
};
