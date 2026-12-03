#include "audio.h"

#include <allegro5/allegro.h>
#include <allegro5/allegro_audio.h>
#include <math.h>
#include <stdint.h>
#include <stdlib.h>

#define AMOSTRAS_POR_SEGUNDO 22050
#define PI_AUDIO 3.14159265358979323846

static ALLEGRO_SAMPLE* efeitos[SOM_TOTAL];
static ALLEGRO_SAMPLE* musica;
static ALLEGRO_SAMPLE_INSTANCE* musica_instancia;
static bool audio_disponivel;
static bool audio_instalado_aqui;
static float volume_geral = 0.5f;

/* Tons originais gerados em memoria; nao dependem de arquivos externos. */
static ALLEGRO_SAMPLE* criar_tom(float frequencia, float duracao, float queda)
{
    unsigned int total = (unsigned int)(AMOSTRAS_POR_SEGUNDO * duracao);
    int16_t* dados = (int16_t*)malloc(total * sizeof(*dados));
    if (!dados) return NULL;

    for (unsigned int i = 0; i < total; ++i)
    {
        double t = (double)i / AMOSTRAS_POR_SEGUNDO;
        double progresso = (double)i / total;
        double envelope = (1.0 - progresso) * (progresso < 0.03 ? progresso / 0.03 : 1.0);
        double fase = 2.0 * PI_AUDIO * frequencia * (t - queda * t * t / (2.0 * duracao));
        dados[i] = (int16_t)(7000.0 * envelope * sin(fase));
    }
    ALLEGRO_SAMPLE* amostra = al_create_sample(dados, total, AMOSTRAS_POR_SEGUNDO,
        ALLEGRO_AUDIO_DEPTH_INT16, ALLEGRO_CHANNEL_CONF_1, true);
    if (!amostra) free(dados);
    return amostra;
}

static ALLEGRO_SAMPLE* criar_musica(void)
{
    static const float notas[] = {
        261.63f, 329.63f, 392.00f, 329.63f,
        293.66f, 349.23f, 440.00f, 349.23f,
        329.63f, 392.00f, 493.88f, 392.00f,
        293.66f, 349.23f, 392.00f, 261.63f
    };
    const unsigned int por_nota = AMOSTRAS_POR_SEGUNDO / 4;
    const unsigned int total = por_nota * (sizeof(notas) / sizeof(notas[0]));
    int16_t* dados = (int16_t*)malloc(total * sizeof(*dados));
    if (!dados) return NULL;
    for (unsigned int i = 0; i < total; ++i)
    {
        unsigned int indice = i / por_nota;
        double t = (double)(i % por_nota) / AMOSTRAS_POR_SEGUNDO;
        double proporcao = (double)(i % por_nota) / por_nota;
        double envelope = sin(PI_AUDIO * proporcao);
        double melodia = sin(2.0 * PI_AUDIO * notas[indice] * t);
        double baixo = sin(2.0 * PI_AUDIO * notas[indice] * 0.5 * t);
        dados[i] = (int16_t)(envelope * (2300.0 * melodia + 1000.0 * baixo));
    }
    ALLEGRO_SAMPLE* amostra = al_create_sample(dados, total, AMOSTRAS_POR_SEGUNDO,
        ALLEGRO_AUDIO_DEPTH_INT16, ALLEGRO_CHANNEL_CONF_1, true);
    if (!amostra) free(dados);
    return amostra;
}

bool audio_iniciar(void)
{
    if (audio_disponivel) return true;
    if (!al_is_audio_installed())
    {
        if (!al_install_audio()) return false;
        audio_instalado_aqui = true;
    }
    if (!al_reserve_samples(12))
    {
        audio_encerrar();
        return false;
    }
    audio_disponivel = true;
    efeitos[SOM_TIRO] = criar_tom(850.0f, 0.10f, 0.65f);
    efeitos[SOM_ACERTO] = criar_tom(660.0f, 0.25f, -0.30f);
    efeitos[SOM_ERRO] = criar_tom(230.0f, 0.30f, 0.40f);
    efeitos[SOM_IMPACTO] = criar_tom(120.0f, 0.20f, 0.70f);
    efeitos[SOM_VITORIA] = criar_tom(520.0f, 0.60f, -0.50f);
    musica = criar_musica();
    if (musica)
    {
        musica_instancia = al_create_sample_instance(musica);
        if (musica_instancia && al_attach_sample_instance_to_mixer(musica_instancia, al_get_default_mixer()))
        {
            al_set_sample_instance_playmode(musica_instancia, ALLEGRO_PLAYMODE_LOOP);
            al_set_sample_instance_gain(musica_instancia, volume_geral * 0.35f);
            al_play_sample_instance(musica_instancia);
        }
    }
    return true;
}

void audio_tocar(SomJogo som)
{
    if (audio_disponivel && som >= 0 && som < SOM_TOTAL && efeitos[som])
        al_play_sample(efeitos[som], volume_geral, 0.0f, 1.0f, ALLEGRO_PLAYMODE_ONCE, NULL);
}

void audio_definir_volume(float volume)
{
    if (volume < 0.0f) volume = 0.0f;
    if (volume > 1.0f) volume = 1.0f;
    volume_geral = volume;
    if (musica_instancia) al_set_sample_instance_gain(musica_instancia, volume * 0.35f);
}

float audio_obter_volume(void) { return volume_geral; }

void audio_encerrar(void)
{
    if (audio_disponivel) al_stop_samples();
    if (musica_instancia) al_destroy_sample_instance(musica_instancia);
    musica_instancia = NULL;
    if (musica) al_destroy_sample(musica);
    musica = NULL;
    for (int i = 0; i < SOM_TOTAL; ++i)
    {
        if (efeitos[i]) al_destroy_sample(efeitos[i]);
        efeitos[i] = NULL;
    }
    audio_disponivel = false;
    if (audio_instalado_aqui) al_uninstall_audio();
    audio_instalado_aqui = false;
}
