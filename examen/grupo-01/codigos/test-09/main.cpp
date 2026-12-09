// =============================================================
//  main.cpp  -  test-09: dispositivo completo en el daisy pod rev 5
// =============================================================
//  controles (seccion interfaz del readme, adaptada al pod):
//    sw1 (botonReproducir)    -> a la izquierda.
//                                neutro: reproduce la mezcla en bucle desde
//                                el segundo 0. otra vez: la detiene
//    sw2 (botonGrabar)        -> a la derecha, junto a las perillas que se
//                                usan al editar.
//                                neutro: empieza a grabar (6 s maximo)
//                                grabando: corta antes (minimo 0,5 s)
//                                editando: guarda el audio en la mezcla
//    boton en d9 (botonBorrar)-> neutro: mantenido 1,5 s borra todos los
//                                audios de la mezcla y de la tarjeta sd
//    interruptor en a1        -> true: audifonos (apaga el amplificador
//                                del parlante). false: solo parlante
//    giro del encoder         -> editando: elige el efecto (9 posiciones)
//    boton del encoder        -> editando: guardarEdicion (aplica el efecto)
//    perilla 1 y perilla 2    -> editando: los 2 parametros del efecto
//    potenciometro en d22     -> volumenGeneral (adc7, agregado al pod)
//    entrada de audio del pod -> lo que se graba
//    salida de audio del pod  -> mezcla o audio en edicion
//
//  quien hace que:
//    el audio (AudioCallback) lee los controles y produce el sonido. se
//    ejecuta cada 1 ms y no puede demorarse, por eso todo lo lento (sumar
//    a la mezcla, aplicar efectos, tarjeta sd, pantalla) lo hace el programa
//    principal (el while de main), que el audio le "pide" con variables
// =============================================================
#include "daisy_pod.h"
#include "daisysp.h"
#include "ajustes.h"
#include "Grabar.h"
#include "ModoEditar.h"
#include "Mezcla.h"
#include "SDCard.h"
#include "Pantalla.h"
#include "Lucecitas.h"

using namespace daisy;

DaisyPod      hw;
AnalogControl volumenGeneral;
Switch        botonBorrar;      // agregado al pod, en d9
GPIO          interruptorSalida; // agregado al pod, en a1 (d16)

Grabar     grabar;
ModoEditar modoEditar;
Mezcla     mezcla;
SDCard     sdCard;
Pantalla   pantalla;
Lucecitas  lucecitas;

// la imagen de la pantalla: un numero de color por pixel (75 kb). cabe
// en la memoria interna, que es mas rapida que la sdram para dibujar
uint8_t memoriaImagen[PANTALLA_ANCHO * PANTALLA_ALTO];

// volatile: las cambia el audio y las lee el programa principal (o al
// reves). sin volatile el compilador podria no volver a leerlas
volatile int  estado               = ESTADO_PRESENTACION;
volatile bool pedirGuardarEnMezcla = false;
volatile bool pedirBorrar          = false;

// el borrado se cuenta solo si el boton se empezo a presionar en neutro,
// y se hace una sola vez por cada vez que se presiona
bool borrarArmado = false;
// ms seguidos que el boton borrar lleva suelto, y cuantos llevaba suelto
// justo antes de la ultima vez que se presiono. sirven para no tomar como
// "presionar" el ruido de un pin mal conectado o que queda en el aire
uint32_t msBorrarSuelto        = 0;
uint32_t msSueltoAntesDeBorrar = 0;

// =============================================================
//  perillas
// =============================================================
void IniciarPerillas()
{
    // el pod ya configuro sus 2 perillas. se configuran de nuevo las 3
    // juntas porque el conversor (adc) se inicia una sola vez con todos
    // sus canales. el orden 0 y 1 se mantiene para que knob1 y knob2 del
    // pod sigan leyendo el mismo lugar
    AdcChannelConfig canales[3];
    canales[0].InitSingle(seed::D21); // perilla 1 del pod
    canales[1].InitSingle(seed::D15); // perilla 2 del pod
    canales[2].InitSingle(seed::D22); // volumenGeneral (adc7)
    hw.seed.adc.Init(canales, 3);

    // AnalogControl suaviza la lectura para que el volumen no tiemble
    volumenGeneral.Init(hw.seed.adc.GetPtr(2), hw.AudioCallbackRate());
}

// =============================================================
//  boton borrar e interruptor de salida (agregados al pod)
// =============================================================
void IniciarBotonesAgregados()
{
    // boton entre d9 y 3v3, con una resistencia fisica (pull down) entre
    // d9 y tierra: suelto lee bajo y presionado lee alto. por eso la
    // polaridad es normal (alto = presionado).
    // ademas se activa la resistencia interna hacia tierra (pull down):
    // va en el mismo sentido que la fisica, asi que no pelean, y si la
    // fisica falta o hace mal contacto el pin no queda "en el aire".
    // un pin en el aire lee ruido como si el boton se presionara solo,
    // y eso hacia que se borrara la mezcla una y otra vez
    botonBorrar.Init(seed::D9,
                     0.0f,
                     Switch::TYPE_MOMENTARY,
                     Switch::POLARITY_NORMAL,
                     GPIO::Pull::PULLDOWN);

    // switch spdt: el comun va a a1 y tambien al pin sd del pam8302.
    //   posicion audifonos -> tierra: sd en bajo apaga el amplificador
    //   posicion parlante  -> 3v3:    sd en alto lo enciende
    // asi el mismo switch apaga el parlante (por hardware) y le avisa al
    // seed. la resistencia interna (pull up) deja el pin en alto en el
    // instante en que el switch esta entre una posicion y la otra
    interruptorSalida.Init(seed::A1, GPIO::Mode::INPUT, GPIO::Pull::PULLUP);
}

// true = audifonos. el pin esta en bajo en esa posicion (amplificador
// apagado), por eso se invierte la lectura
bool SalidaAudifonos()
{
    return !interruptorSalida.Read();
}

// cuanto suena la salida elegida con el interruptor
float GananciaSalida()
{
    return SalidaAudifonos() ? GANANCIA_AUDIFONOS : GANANCIA_PARLANTE;
}

// =============================================================
//  audio (callback)
// =============================================================

// al terminar de grabar se pasa directo a editar (coreografia, punto 03)
void TerminarGrabacion()
{
    // el sonido ya esta en la memoria del modo editar: no hay que copiarlo,
    // asi que se puede entrar a editar de inmediato
    modoEditar.Entrar(grabar.largo);
    estado = ESTADO_EDITANDO;
}

void LeerControles()
{
    hw.ProcessAllControls();
    volumenGeneral.Process();
    botonBorrar.Debounce();

    // se leen siempre, aunque no se usen, para descartar lo que se
    // presione en un estado donde ese boton no hace nada.
    // reproducir va a la izquierda (sw1) y grabar a la derecha (sw2), cerca
    // de las perillas y del encoder, que tambien son del modo grabar/editar
    bool botonReproducir = hw.button1.RisingEdge();
    bool botonGrabar     = hw.button2.RisingEdge();
    bool guardarEdicion  = hw.encoder.RisingEdge();
    int  giroEncoder     = hw.encoder.Increment();

    // se cuenta cuanto lleva suelto el boton borrar (este codigo corre
    // cada 1 ms). al presionarlo se guarda cuanto llevaba suelto antes
    if(botonBorrar.RawState())
    {
        if(msBorrarSuelto > 0)
            msSueltoAntesDeBorrar = msBorrarSuelto;
        msBorrarSuelto = 0;
    }
    else if(msBorrarSuelto < MS_SUELTO_PARA_BORRAR)
    {
        msBorrarSuelto++;
    }

    // al soltar el boton borrar se desarma, para que no se vuelva a borrar
    // mientras se sigue manteniendo
    if(!botonBorrar.Pressed())
        borrarArmado = false;

    switch(estado)
    {
        case ESTADO_NEUTRO:
            // solo cuenta si antes estuvo suelto un rato: un toque real.
            // asi el ruido (que sube y baja muy rapido) no arma el borrado
            if(botonBorrar.RisingEdge()
               && msSueltoAntesDeBorrar >= MS_SUELTO_PARA_BORRAR)
                borrarArmado = true;
            // borrar: mantener presionado. se borra al llegar a 1,5 s
            if(borrarArmado && botonBorrar.TimeHeldMs() >= MS_MINIMO_BORRAR)
            {
                borrarArmado = false;
                mezcla.Detener();
                pedirBorrar = true;
                estado      = ESTADO_BORRANDO;
            }
            // grabar detiene la mezcla y vuelve al inicio (decision 11 de
            // v02). con 60 audios la grabacion queda bloqueada
            else if(botonGrabar && !mezcla.EstaLlena())
            {
                mezcla.Detener();
                // se graba directo en la memoria del modo editar. ocupado
                // evita que el modo editar la lea mientras se escribe
                modoEditar.ocupado = true;
                grabar.Empezar(modoEditar.audioBase);
                estado = ESTADO_GRABANDO;
            }
            // sin audios no hay nada que reproducir
            else if(botonReproducir && mezcla.cantidadAudios > 0)
            {
                if(mezcla.reproduciendo)
                    mezcla.Detener();
                else
                    mezcla.Reproducir();
            }
            break;

        case ESTADO_GRABANDO:
            if(botonGrabar && grabar.PuedeTerminar())
                TerminarGrabacion();
            break;

        case ESTADO_EDITANDO:
            modoEditar.LeerControles(
                giroEncoder, guardarEdicion, hw.knob1.Value(), hw.knob2.Value());
            // el mismo boton de grabar guarda el audio en la mezcla (modo
            // editar del readme). lo que no se confirmo con guardarEdicion
            // se pierde
            if(botonGrabar && !modoEditar.ocupado)
            {
                pedirGuardarEnMezcla = true;
                estado               = ESTADO_GUARDANDO;
            }
            break;

        default: break; // presentacion, guardando y borrando: bloqueados
    }
}

void AudioCallback(AudioHandle::InputBuffer  in,
                   AudioHandle::OutputBuffer out,
                   size_t                    size)
{
    LeerControles();
    float volumen = volumenGeneral.Value() * GananciaSalida();

    for(size_t i = 0; i < size; i++)
    {
        // la entrada del pod es estereo: se juntan los dos lados en mono
        float entrada = (in[0][i] + in[1][i]) * 0.5f;
        float salida  = 0.0f;

        switch(estado)
        {
            case ESTADO_GRABANDO:
                // mientras se graba no suena nada, para que el parlante
                // no se vuelva a grabar (acople)
                if(grabar.AgregarMuestra(entrada))
                    TerminarGrabacion(); // se llego a los 6 s
                break;

            case ESTADO_EDITANDO:
                salida = modoEditar.SiguienteMuestra();
                break;

            case ESTADO_NEUTRO:
                salida = mezcla.SiguienteMuestra();
                break;

            default: break; // presentacion, guardando y borrando: silencio
        }

        out[0][i] = salida * volumen;
        out[1][i] = salida * volumen;
    }

    lucecitas.Actualizar(estado, mezcla, modoEditar);
}

// =============================================================
//  programa principal
// =============================================================

// la tarjeta sd llama a esta funcion mientras lee o escribe, para que la
// pantalla siga moviendose
void MostrarAvance(float avance)
{
    if(pantalla.vistaActual == VISTA_PRESENTACION
       || pantalla.vistaActual == VISTA_BORRADO)
        pantalla.avanceCarga = avance;
    pantalla.Actualizar();
}

int VistaSegunEstado(int estadoActual)
{
    switch(estadoActual)
    {
        case ESTADO_NEUTRO: return VISTA_NEUTRO;
        case ESTADO_GRABANDO: return VISTA_GRABACION;
        case ESTADO_EDITANDO: return VISTA_EDICION;
        case ESTADO_GUARDANDO: return VISTA_GUARDADO;
        case ESTADO_BORRANDO: return VISTA_BORRADO;
        default: return VISTA_PRESENTACION;
    }
}

// espera sin dejar de actualizar la pantalla
void EsperarHasta(uint32_t momento)
{
    while((int32_t)(System::GetNow() - momento) < 0)
        pantalla.Actualizar();
}

void GuardarEnMezcla()
{
    uint32_t inicio = System::GetNow();

    // primero se termina el desvanecer, para que se vea la grafica
    // congelada antes de que aparezca el circulo nuevo
    pantalla.vistaPedida = VISTA_GUARDADO;
    while(pantalla.vistaActual != VISTA_GUARDADO)
        pantalla.Actualizar();

    int indice = mezcla.Agregar(modoEditar.audioBase,
                                modoEditar.largo,
                                modoEditar.efectosUsados,
                                modoEditar.ultimoEfecto);
    if(indice >= 0)
        sdCard.GuardarAudio(mezcla, indice);

    // la animacion de guardado dura al menos 1,5 s para que se alcance a
    // ver, aunque la tarjeta haya sido mas rapida
    EsperarHasta(inicio + 1500);

    // recien ahora aparece el circulo nuevo y el contador sube en 1
    pantalla.audiosVisibles = mezcla.cantidadAudios;
    estado                  = ESTADO_NEUTRO; // sin reproducir (v02, 11)
}

void BorrarTodo()
{
    uint32_t inicio = System::GetNow();

    // primero se termina el desvanecer, con la barra vacia
    pantalla.avanceCarga = 0.0f;
    pantalla.vistaPedida = VISTA_BORRADO;
    while(pantalla.vistaActual != VISTA_BORRADO)
        pantalla.Actualizar();

    // el audio esta en silencio (estado borrando): se puede limpiar la
    // mezcla sin que la reproduccion la lea a medias
    mezcla.Vaciar();
    pantalla.audiosVisibles = 0;

    // en la tarjeta: se borran los archivos y se crea la mezcla vacia.
    // la barra avanza mientras se escribe
    sdCard.BorrarTodo(mezcla);
    pantalla.avanceCarga = 1.0f;

    // igual que al guardar, se ve al menos 1,5 s
    EsperarHasta(inicio + 1500);
    estado = ESTADO_NEUTRO;
}

int main(void)
{
    hw.Init();
    // 32 khz en vez de 48 khz: los audios ocupan un tercio menos (ver
    // ajustes.h)
    hw.SetAudioSampleRate(SaiHandle::Config::SampleRate::SAI_32KHZ);
    // bloques de 32 muestras = 1 ms. asi los botones y los leds se
    // revisan 1000 veces por segundo
    hw.SetAudioBlockSize(32);
    float sampleRate = hw.AudioSampleRate();

    IniciarPerillas();
    IniciarBotonesAgregados();
    grabar.Iniciar(sampleRate);
    modoEditar.Iniciar(sampleRate);
    mezcla.Iniciar();
    lucecitas.Iniciar(&hw);

    pantalla.mezcla     = &mezcla;
    pantalla.grabar     = &grabar;
    pantalla.modoEditar = &modoEditar;
    pantalla.sdCard     = &sdCard;
    pantalla.Iniciar(memoriaImagen);

    // el audio parte de inmediato para que las lucecitas funcionen durante
    // la presentacion. en ese estado no suena nada ni se leen botones
    hw.StartAdc();
    hw.StartAudio(AudioCallback);
    uint32_t encendido = System::GetNow();

    // ---- presentacion: mientras se ve, se carga la mezcla de la sd ----
    sdCard.mostrarAvance = MostrarAvance;
    pantalla.avanceCarga = 0.0f;
    sdCard.Cargar(mezcla);
    // la barra queda llena hasta que termina la presentacion
    pantalla.avanceCarga    = 1.0f;
    pantalla.audiosVisibles = mezcla.cantidadAudios;
    // el nombre se ve al menos 2 s, aunque la carga sea mas rapida
    EsperarHasta(encendido + 2000);

    estado = ESTADO_NEUTRO;

    while(1)
    {
        // trabajos pesados pedidos por el audio
        modoEditar.Actualizar(); // aplica el efecto si hubo guardarEdicion

        if(pedirGuardarEnMezcla)
        {
            pedirGuardarEnMezcla = false;
            GuardarEnMezcla();
        }

        if(pedirBorrar)
        {
            pedirBorrar = false;
            BorrarTodo();
        }

        pantalla.vistaPedida = VistaSegunEstado(estado);
        pantalla.Actualizar();
    }
}
