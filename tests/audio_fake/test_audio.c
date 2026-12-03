#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <allegro5/allegro_audio.h>
#include "../../MainCodes/PI/audio.h"

static bool installed, install_ok, reserve_ok;
static int uninstall_count, plays;

bool al_is_audio_installed(void) { return installed; }
bool al_install_audio(void) { installed = install_ok; return install_ok; }
bool al_reserve_samples(int n) { (void)n; return reserve_ok; }
void al_uninstall_audio(void) { installed = false; uninstall_count++; }
ALLEGRO_SAMPLE* al_create_sample(void* data, unsigned int a, unsigned int b, int c, int d, bool e) { (void)data;(void)a;(void)b;(void)c;(void)d;(void)e; return NULL; }
ALLEGRO_SAMPLE_INSTANCE* al_create_sample_instance(ALLEGRO_SAMPLE* x) { (void)x; return NULL; }
bool al_attach_sample_instance_to_mixer(ALLEGRO_SAMPLE_INSTANCE* x, ALLEGRO_MIXER* y) { (void)x;(void)y;return false; }
ALLEGRO_MIXER* al_get_default_mixer(void) { return NULL; }
bool al_set_sample_instance_playmode(ALLEGRO_SAMPLE_INSTANCE* x, int y) { (void)x;(void)y;return true; }
bool al_set_sample_instance_gain(ALLEGRO_SAMPLE_INSTANCE* x, float y) { (void)x;(void)y;return true; }
bool al_play_sample_instance(ALLEGRO_SAMPLE_INSTANCE* x) { (void)x;return true; }
bool al_play_sample(ALLEGRO_SAMPLE* x,float a,float b,float c,int d,void* e) { (void)x;(void)a;(void)b;(void)c;(void)d;(void)e;plays++;return true; }
void al_stop_samples(void) {}
void al_destroy_sample_instance(ALLEGRO_SAMPLE_INSTANCE* x) { (void)x; }
void al_destroy_sample(ALLEGRO_SAMPLE* x) { (void)x; }

int main(void) {
    /* No device: continue quietly and allow volume operations. */
    installed = false; install_ok = false;
    assert(!audio_iniciar());
    audio_tocar(SOM_TIRO);
    audio_definir_volume(2.0f); assert(audio_obter_volume() == 1.0f);
    audio_definir_volume(-1.0f); assert(audio_obter_volume() == 0.0f);
    audio_encerrar(); assert(plays == 0 && uninstall_count == 0);

    /* Device opened, reservation failed: release it exactly once. */
    install_ok = true; reserve_ok = false;
    assert(!audio_iniciar());
    assert(!installed && uninstall_count == 1);
    audio_tocar(SOM_ERRO); audio_encerrar();
    assert(plays == 0 && uninstall_count == 1);

    /* All sample allocations fail: subsystem remains safe and silent. */
    reserve_ok = true;
    assert(audio_iniciar());
    audio_tocar(SOM_VITORIA);
    assert(plays == 0);
    audio_encerrar(); assert(!installed && uninstall_count == 2);
    puts("audio fallback: ok");
    return 0;
}
