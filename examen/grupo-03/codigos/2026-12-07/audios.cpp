#include "audios.h"
#include "audios_pcm.h"

namespace {
constexpr uint32_t FRECUENCIA_AUDIO = 22050;
const Audio audios[4][3][2] = {
    { // ANFIBIOS
        {{audio_sapo_de_atacama_1, sizeof(audio_sapo_de_atacama_1) / sizeof(int16_t), FRECUENCIA_AUDIO},
         {audio_sapo_de_atacama_2, sizeof(audio_sapo_de_atacama_2) / sizeof(int16_t), FRECUENCIA_AUDIO}},
        {{audio_ranita_de_los_queules_1, sizeof(audio_ranita_de_los_queules_1) / sizeof(int16_t), FRECUENCIA_AUDIO},
         {audio_ranita_de_los_queules_2, sizeof(audio_ranita_de_los_queules_2) / sizeof(int16_t), FRECUENCIA_AUDIO}},
        {{audio_ranita_de_darwin_1, sizeof(audio_ranita_de_darwin_1) / sizeof(int16_t), FRECUENCIA_AUDIO},
         {audio_ranita_de_darwin_2, sizeof(audio_ranita_de_darwin_2) / sizeof(int16_t), FRECUENCIA_AUDIO}},
    },
    { // AVES
        {{audio_picaflor_de_arica_1, sizeof(audio_picaflor_de_arica_1) / sizeof(int16_t), FRECUENCIA_AUDIO},
         {audio_picaflor_de_arica_2, sizeof(audio_picaflor_de_arica_2) / sizeof(int16_t), FRECUENCIA_AUDIO}},
        {{audio_becacina_pintada_1, sizeof(audio_becacina_pintada_1) / sizeof(int16_t), FRECUENCIA_AUDIO},
         {audio_becacina_pintada_2, sizeof(audio_becacina_pintada_2) / sizeof(int16_t), FRECUENCIA_AUDIO}},
        {{audio_perdiz_austral_1, sizeof(audio_perdiz_austral_1) / sizeof(int16_t), FRECUENCIA_AUDIO},
         {audio_perdiz_austral_2, sizeof(audio_perdiz_austral_2) / sizeof(int16_t), FRECUENCIA_AUDIO}},
    },
    { // INSECTOS
        {{audio_abejorro_nativo_1, sizeof(audio_abejorro_nativo_1) / sizeof(int16_t), FRECUENCIA_AUDIO},
         {audio_abejorro_nativo_2, sizeof(audio_abejorro_nativo_2) / sizeof(int16_t), FRECUENCIA_AUDIO}},
        {{audio_madre_de_culebra_1, sizeof(audio_madre_de_culebra_1) / sizeof(int16_t), FRECUENCIA_AUDIO},
         {audio_madre_de_culebra_2, sizeof(audio_madre_de_culebra_2) / sizeof(int16_t), FRECUENCIA_AUDIO}},
        {{audio_abeja_negra_1, sizeof(audio_abeja_negra_1) / sizeof(int16_t), FRECUENCIA_AUDIO},
         {audio_abeja_negra_2, sizeof(audio_abeja_negra_2) / sizeof(int16_t), FRECUENCIA_AUDIO}},
    },
    { // MAMIFEROS
        {{audio_chinchilla_1, sizeof(audio_chinchilla_1) / sizeof(int16_t), FRECUENCIA_AUDIO},
         {audio_chinchilla_2, sizeof(audio_chinchilla_2) / sizeof(int16_t), FRECUENCIA_AUDIO}},
        {{audio_chungungo_1, sizeof(audio_chungungo_1) / sizeof(int16_t), FRECUENCIA_AUDIO},
         {audio_chungungo_2, sizeof(audio_chungungo_2) / sizeof(int16_t), FRECUENCIA_AUDIO}},
        {{audio_zorro_chilote_1, sizeof(audio_zorro_chilote_1) / sizeof(int16_t), FRECUENCIA_AUDIO},
         {audio_zorro_chilote_2, sizeof(audio_zorro_chilote_2) / sizeof(int16_t), FRECUENCIA_AUDIO}},
    },
};

const char* const nombres[4][3] = {
    {"Sapo de Atacama", "Ranita de los Queules", "Ranita de Darwin"},
    {"Picaflor de Arica", "Becacina pintada", "Perdiz austral"},
    {"Abejorro nativo", "Madre de la culebra", "Abeja negra"},
    {"Chinchilla", "Chungungo", "Zorro chilote"}
};
}

const Audio* obtenerAudio(uint8_t categoria, uint8_t especie, uint8_t variante) {
    if (categoria >= 4 || especie >= 3 || variante >= 2) return nullptr;
    return &audios[categoria][especie][variante];
}

bool audioDisponible(const Audio* audio) {
    return audio && audio->muestras && audio->cantidadMuestras > 0 && audio->frecuenciaMuestreo > 0;
}

uint32_t duracionAudio(const Audio* audio) {
    if (!audioDisponible(audio)) return 0;
    return static_cast<uint32_t>((static_cast<uint64_t>(audio->cantidadMuestras) * 1000) / audio->frecuenciaMuestreo);
}

const char* nombreEspecie(uint8_t categoria, uint8_t especie) {
    if (categoria >= 4 || especie >= 3) return "Especie desconocida";
    return nombres[categoria][especie];
}
