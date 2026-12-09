#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#include "pico/stdlib.h"
#include "hardware/timer.h"

#include "multiplexor.h"
#include "potenciometros.h"
#include "boton.h"
#include "temporalidad.h"
#include "audios.h"
#include "amplificador.h"

// ================================================================
// MODO CALIBRACION
// ================================================================
// 1 = la maquina NO suena: solo imprime en consola el valor (0-4095)
//     de cada perilla que se mueve, para medir los umbrales.
// 0 = funcionamiento normal.
#define MODO_CALIBRACION 0

namespace {

constexpr uint32_t FRECUENCIA_AUDIO = 22050;
constexpr size_t MUESTRAS_POR_BLOQUE = 256;
constexpr uint32_t INTERVALO_CONTROL_MS = 100;
constexpr uint32_t INTERVALO_BLOQUE_US =
    static_cast<uint32_t>((MUESTRAS_POR_BLOQUE * 1000000ULL) / FRECUENCIA_AUDIO);

// Los controles analogicos pueden fluctuar algunos puntos aunque la perilla no se mueva.
// Estos umbrales evitan reiniciar sorteos o llenar la consola por pequenas variaciones.
constexpr int UMBRAL_MOSTRAR_PROBABILIDAD = 3;
constexpr int UMBRAL_MOSTRAR_VOLUMEN = 5;

const Categoria categorias[4] = {ANFIBIOS, AVES, INSECTOS, MAMIFEROS};
const char* nombresCategorias[4] = {
    "Anfibios", "Aves", "Insectos", "Mamiferos"
};

struct Voz {
    const Audio* audio = nullptr;
    size_t posicion = 0;
    bool reproduciendo = false;
    uint32_t siguienteSorteo = 0;
    ResultadoTemporal temporal{};
};

// Convierte la temporalidad discreta (0, 25, 50, 75, 100) en el anio de la carcasa:
// 0 = 2005, 25 = 2010, 50 = 2015, 75 = 2020, 100 = 2025.
int anioTemporalidad(int tiempo) {
    return 2005 + tiempo / 5;
}

int diferenciaAbsoluta(int a, int b) {
    return (a > b) ? (a - b) : (b - a);
}

int16_t limitarMuestra(int32_t valor) {
    if (valor > 32767) valor = 32767;
    if (valor < -32768) valor = -32768;
    return static_cast<int16_t>(valor);
}

// Mezcla las cuatro voces independientes en un unico flujo I2S.
// Se usa una atenuacion proporcional a la raiz del numero de voces activas:
// conserva mas presencia que dividir siempre por la cantidad total de voces.
// El limitador evita que la suma produzca saturacion digital.
bool producirMezcla(
    Amplificador& amplificador,
    Voz voces[4],
    int volumen,
    bool maquinaEncendida
) {
    int16_t mezcla[MUESTRAS_POR_BLOQUE] = {};
    size_t posicionesNuevas[4];
    bool sigueSonando[4];

    for (int c = 0; c < 4; ++c) {
        posicionesNuevas[c] = voces[c].posicion;
        sigueSonando[c] = maquinaEncendida && voces[c].reproduciendo;
    }

    for (size_t i = 0; i < MUESTRAS_POR_BLOQUE; ++i) {
        int32_t suma = 0;
        int vocesActivas = 0;

        for (int c = 0; c < 4; ++c) {
            if (!sigueSonando[c] || voces[c].audio == nullptr) {
                continue;
            }

            if (posicionesNuevas[c] < voces[c].audio->cantidadMuestras) {
                suma += voces[c].audio->muestras[posicionesNuevas[c]++];
                ++vocesActivas;
            } else {
                sigueSonando[c] = false;
            }
        }

        // Factores aproximados para 1, 2, 3 o 4 voces simultaneas:
        // 1.00, 0.71, 0.58 y 0.50.
        // Asi las voces se superponen sin que cada una caiga a una cuarta parte
        // del volumen cuando coinciden las cuatro.
        int32_t mezclaNormalizada = suma;
        if (vocesActivas == 2) mezclaNormalizada = (suma * 707) / 1000;
        else if (vocesActivas == 3) mezclaNormalizada = (suma * 577) / 1000;
        else if (vocesActivas >= 4) mezclaNormalizada = suma / 2;

        if (!maquinaEncendida) {
            mezclaNormalizada = 0;
        } else {
            mezclaNormalizada = (mezclaNormalizada * volumen) / 100;
        }

        mezcla[i] = limitarMuestra(mezclaNormalizada);
    }

    // Solo avanzamos las posiciones cuando el bloque fue aceptado por el buffer I2S.
    // Si no hay buffer libre, se vuelve a intentar sin perder muestras.
    if (!amplificador.enviarBloque(mezcla, MUESTRAS_POR_BLOQUE)) {
        return false;
    }

    for (int c = 0; c < 4; ++c) {
        voces[c].posicion = posicionesNuevas[c];
        voces[c].reproduciendo =
            sigueSonando[c] &&
            voces[c].audio != nullptr &&
            posicionesNuevas[c] < voces[c].audio->cantidadMuestras;

        if (!voces[c].reproduciendo) {
            voces[c].audio = nullptr;
            voces[c].posicion = 0;
        }
    }

    return true;
}

void imprimirEstadoInicial(
    int tiempo,
    int volumen,
    const int especies[4],
    const int probabilidades[4],
    const Voz voces[4]
) {
    printf("\n--- CONFIGURACION INICIAL ---\n");
    printf("Anio: %d\n", anioTemporalidad(tiempo));
    printf("Volumen general: %d%%\n", volumen);

    for (int c = 0; c < 4; ++c) {
        const uint8_t especie = static_cast<uint8_t>(especies[c] - 1);
        printf("%s | %s | probabilidad %d%% | indice %.1f | BPM %.1f\n",
            nombresCategorias[c],
            nombreEspecie(static_cast<uint8_t>(categorias[c]), especie),
            probabilidades[c],
            voces[c].temporal.indice,
            voces[c].temporal.bpm);
    }

    printf("-----------------------------\n\n");
}

} // namespace

int main() {
    stdio_init_all();
    sleep_ms(1800);

    printf("\n========================================\n");
    printf("ECOS EN EXTINCION - SINTETIZADOR SONORO\n");
    printf("Pico 2W | PCM mono 16 bits | 22050 Hz\n");
    printf("========================================\n");
    printf("Multiplexor: S0=GP2 S1=GP3 S2=GP4 S3=GP5 COM=GP26/ADC0\n");
    printf("Controles: I0/I1 Anfibios | I2/I3 Aves | I4/I5 Insectos | I6/I7 Mamiferos\n");
    printf("I8 temporalidad discreta | I9 volumen semicircular\n");
    printf("Boton: GP14 | MAX98357A: DIN=GP20 BCLK=GP18 LRC=GP19\n");

    iniciarMultiplexor();
    iniciarBoton();

#if MODO_CALIBRACION
    // En calibracion no se inicia el audio: solo se leen e imprimen las perillas.
    printf("\n*** MODO CALIBRACION ***\n");
    printf("Mueve cada perilla a sus marcas y anota el numero (0-4095).\n");
    printf("Para volver al modo normal: MODO_CALIBRACION 0 en main.cpp\n\n");

    while (true) {
        imprimirLecturasCalibracion();
        sleep_ms(1000);   // una linea por segundo
    }
#endif

    Amplificador amplificador(20, 18, 19);
    if (!amplificador.iniciar(FRECUENCIA_AUDIO)) {
        printf("ERROR: no se pudo iniciar I2S. Revisar pico-extras y MAX98357A.\n");
        while (true) {
            sleep_ms(1000);
        }
    }

    printf("Audio I2S iniciado correctamente.\n");

    Voz voces[4];
    int especieSeleccionada[4] = {-1, -1, -1, -1};
    int probabilidad[4] = {-1, -1, -1, -1};
    int probabilidadAnterior[4] = {-1, -1, -1, -1};

    int tiempoAnterior = -1;
    int volumen = -1;
    int volumenImpreso = -1;
    bool encendida = true;
    bool configuracionInicialImpresa = false;

    uint32_t ultimaLecturaControl = 0;
    uint32_t ultimoBloqueAudio = 0;
    uint32_t ahora = to_ms_since_boot(get_absolute_time());

    // Semilla distinta en cada arranque para variar la eleccion entre las dos grabaciones.
    srand(time_us_32());

    while (true) {
        ahora = to_ms_since_boot(get_absolute_time());

        // El boton solo cambia el estado de la maquina una vez por pulsacion validada.
        if (botonEncendidoPresionado()) {
            encendida = !encendida;

            printf("\nMAQUINA %s\n", encendida ? "ENCENDIDA" : "APAGADA");

            for (int c = 0; c < 4; ++c) {
                // Al apagar se cortan inmediatamente las voces activas.
                voces[c].reproduciendo = false;
                voces[c].audio = nullptr;
                voces[c].posicion = 0;

                // Al volver a encender, el siguiente sorteo se programa desde ese momento.
                if (encendida && voces[c].temporal.intervaloMs > 0) {
                    voces[c].siguienteSorteo = ahora + voces[c].temporal.intervaloMs;
                }
            }
        }

        // Lectura de controles a una frecuencia independiente de la salida de audio.
        if (ahora - ultimaLecturaControl >= INTERVALO_CONTROL_MS) {
            ultimaLecturaControl = ahora;

            // La lectura se convierte inmediatamente en una de cinco posiciones:
            // 0, 25, 50, 75 o 100. Solo al cambiar de zona se actualizan las matrices.
            const uint16_t lecturaTiempo = leerPerillaTempo();
            const int tiempoLeido = convertirATempo(lecturaTiempo);
            const int tiempoAnteriorLeido = tiempoAnterior;
            const bool cambioTiempo = tiempoAnterior < 0 || tiempoLeido != tiempoAnterior;

            if (cambioTiempo) {
                tiempoAnterior = tiempoLeido;

                for (int c = 0; c < 4; ++c) {
                    if (especieSeleccionada[c] >= 1) {
                        voces[c].temporal = calcularTemporalidad(
                            categorias[c],
                            static_cast<uint8_t>(especieSeleccionada[c] - 1),
                            static_cast<uint8_t>(tiempoAnterior));
                        // Un cambio real de zona temporal programa el próximo pulso
                        // con el nuevo intervalo. Las pequeñas variaciones ADC no lo reinician.
                        voces[c].siguienteSorteo = voces[c].temporal.intervaloMs > 0
                            ? ahora + voces[c].temporal.intervaloMs
                            : 0;
                    }
                }

                if (configuracionInicialImpresa && tiempoAnteriorLeido >= 0) {
                    // Se muestra tambien la lectura de la perilla para poder calibrar las marcas.
                    printf("Anio: %d  (lectura %u)\n",
                        anioTemporalidad(tiempoAnterior),
                        static_cast<unsigned>(lecturaTiempo));
                    for (int c = 0; c < 4; ++c) {
                        if (especieSeleccionada[c] >= 1) {
                            printf("  %s | %s | indice %.1f | BPM %.1f\n",
                                nombresCategorias[c],
                                nombreEspecie(static_cast<uint8_t>(categorias[c]),
                                    static_cast<uint8_t>(especieSeleccionada[c] - 1)),
                                voces[c].temporal.indice,
                                voces[c].temporal.bpm);
                        }
                    }
                }
            }

            // El volumen efectivo se actualiza en cada lectura, sin umbral muerto.
            // El umbral solo controla la frecuencia de los mensajes de consola.
            volumen = convertirAVolumen(leerPerillaVolumen());
            if (configuracionInicialImpresa &&
                (volumenImpreso < 0 ||
                 diferenciaAbsoluta(volumen, volumenImpreso) >= UMBRAL_MOSTRAR_VOLUMEN)) {
                printf("Volumen general: %d%%\n", volumen);
                volumenImpreso = volumen;
            }

            for (int c = 0; c < 4; ++c) {
                int especieLeida = convertirAEspecie(
                    categorias[c],
                    leerPerillaEspecie(categorias[c]),
                    especieSeleccionada[c]);

                int probabilidadLeida = convertirADensidad(
                    categorias[c],
                    leerPerillaDensidad(categorias[c]));

                bool cambioEspecie = especieLeida != especieSeleccionada[c];

                if (cambioEspecie) {
                    especieSeleccionada[c] = especieLeida;

                    // Cambiar la especie corta solamente la voz de esa categoria.
                    voces[c].audio = nullptr;
                    voces[c].posicion = 0;
                    voces[c].reproduciendo = false;

                    voces[c].temporal = calcularTemporalidad(
                        categorias[c],
                        static_cast<uint8_t>(especieSeleccionada[c] - 1),
                        static_cast<uint8_t>(tiempoAnterior < 0 ? 0 : tiempoAnterior));

                    voces[c].siguienteSorteo = voces[c].temporal.intervaloMs > 0
                        ? ahora + voces[c].temporal.intervaloMs
                        : 0;

                    if (configuracionInicialImpresa) {
                        printf("Seleccion | %s | %s\n",
                            nombresCategorias[c],
                            nombreEspecie(
                                static_cast<uint8_t>(categorias[c]),
                                static_cast<uint8_t>(especieSeleccionada[c] - 1)));
                    }
                }

                // La probabilidad SIEMPRE se actualiza y sigue participando
                // en el sorteo de cada pulso. Solo imprimo cambios notorios
                // para confirmar que cada potenciometro esta siendo leido.
                probabilidad[c] = probabilidadLeida;

                if (probabilidadAnterior[c] < 0 ||
                    diferenciaAbsoluta(probabilidadLeida, probabilidadAnterior[c]) >= UMBRAL_MOSTRAR_PROBABILIDAD) {
                    if (configuracionInicialImpresa && probabilidadAnterior[c] >= 0) {
                        printf("Probabilidad | %s | %d%%\n",
                            nombresCategorias[c], probabilidadLeida);
                    }
                    probabilidadAnterior[c] = probabilidadLeida;
                }
            }

            if (!configuracionInicialImpresa &&
                tiempoAnterior >= 0 && volumen >= 0 &&
                especieSeleccionada[0] >= 1 &&
                especieSeleccionada[1] >= 1 &&
                especieSeleccionada[2] >= 1 &&
                especieSeleccionada[3] >= 1) {

                // Recalcular las cuatro trayectorias con la temporalidad inicial.
                for (int c = 0; c < 4; ++c) {
                    voces[c].temporal = calcularTemporalidad(
                        categorias[c],
                        static_cast<uint8_t>(especieSeleccionada[c] - 1),
                        static_cast<uint8_t>(tiempoAnterior));
                    voces[c].siguienteSorteo = ahora + voces[c].temporal.intervaloMs;
                }

                imprimirEstadoInicial(
                    tiempoAnterior, volumen, especieSeleccionada, probabilidad, voces);
                volumenImpreso = volumen;
                for (int c = 0; c < 4; ++c) {
                    probabilidadAnterior[c] = probabilidad[c];
                }
                configuracionInicialImpresa = true;
            }
        }

        // Cada categoria tiene su propio reloj y su propia voz.
        // Una voz no bloquea la reproduccion de las otras tres categorias.
        if (encendida && configuracionInicialImpresa) {
            for (int c = 0; c < 4; ++c) {
                const uint32_t intervalo = voces[c].temporal.intervaloMs;

                if (intervalo == 0) {
                    continue;
                }

                if (static_cast<int32_t>(ahora - voces[c].siguienteSorteo) >= 0) {
                    voces[c].siguienteSorteo = ahora + intervalo;

                    // No se superponen dos audios de la misma categoria,
                    // pero si pueden sonar simultaneamente categorias diferentes.
                    if (!voces[c].reproduciendo &&
                        (rand() % 100) < probabilidad[c]) {

                        // Cada evento sortea al azar la grabacion 1 o 2 de esa especie.
                        const uint8_t variante = static_cast<uint8_t>(rand() % 2);

                        const Audio* seleccionado = obtenerAudio(
                            static_cast<uint8_t>(categorias[c]),
                            static_cast<uint8_t>(especieSeleccionada[c] - 1),
                            variante);

                        if (audioDisponible(seleccionado)) {
                            voces[c].audio = seleccionado;
                            voces[c].posicion = 0;
                            voces[c].reproduciendo = true;

                            printf("Sonido | %s | %s | grabacion %u\n",
                                nombresCategorias[c],
                                nombreEspecie(
                                    static_cast<uint8_t>(categorias[c]),
                                    static_cast<uint8_t>(especieSeleccionada[c] - 1)),
                                static_cast<unsigned>(variante + 1));
                        }
                    }
                }
            }
        }

        // Se mantiene una salida I2S continua, incluso cuando no hay sonidos:
        // en ese caso se envian bloques de silencio, sin detener el reloj de audio.
        const uint32_t ahoraUs = time_us_32();
        if (ahoraUs - ultimoBloqueAudio >= INTERVALO_BLOQUE_US) {
            if (producirMezcla(
                    amplificador,
                    voces,
                    (encendida && volumen >= 0) ? volumen : 0,
                    encendida)) {
                ultimoBloqueAudio = ahoraUs;
            }
        }

        sleep_ms(1);
    }
}