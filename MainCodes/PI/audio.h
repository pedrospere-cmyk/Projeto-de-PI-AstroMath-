#ifndef ASTROMATH_AUDIO_H
#define ASTROMATH_AUDIO_H

#include <stdbool.h>

typedef enum {
    SOM_TIRO,
    SOM_ACERTO,
    SOM_ERRO,
    SOM_IMPACTO,
    SOM_VITORIA,
    SOM_TOTAL
} SomJogo;

/* Chamadas permanecem seguras mesmo se o dispositivo de audio nao existir. */
bool audio_iniciar(void);
void audio_tocar(SomJogo som);
void audio_definir_volume(float volume);
float audio_obter_volume(void);
void audio_encerrar(void);

#endif
