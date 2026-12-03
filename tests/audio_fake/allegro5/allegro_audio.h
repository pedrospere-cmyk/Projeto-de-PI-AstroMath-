#ifndef TEST_ALLEGRO_AUDIO_H
#define TEST_ALLEGRO_AUDIO_H
#include <stdbool.h>
typedef struct ALLEGRO_SAMPLE ALLEGRO_SAMPLE;
typedef struct ALLEGRO_SAMPLE_INSTANCE ALLEGRO_SAMPLE_INSTANCE;
typedef struct ALLEGRO_MIXER ALLEGRO_MIXER;
enum { ALLEGRO_AUDIO_DEPTH_INT16, ALLEGRO_CHANNEL_CONF_1, ALLEGRO_PLAYMODE_LOOP, ALLEGRO_PLAYMODE_ONCE };
ALLEGRO_SAMPLE* al_create_sample(void*, unsigned int, unsigned int, int, int, bool);
bool al_is_audio_installed(void);
bool al_install_audio(void);
bool al_reserve_samples(int);
ALLEGRO_SAMPLE_INSTANCE* al_create_sample_instance(ALLEGRO_SAMPLE*);
bool al_attach_sample_instance_to_mixer(ALLEGRO_SAMPLE_INSTANCE*, ALLEGRO_MIXER*);
ALLEGRO_MIXER* al_get_default_mixer(void);
bool al_set_sample_instance_playmode(ALLEGRO_SAMPLE_INSTANCE*, int);
bool al_set_sample_instance_gain(ALLEGRO_SAMPLE_INSTANCE*, float);
bool al_play_sample_instance(ALLEGRO_SAMPLE_INSTANCE*);
bool al_play_sample(ALLEGRO_SAMPLE*, float, float, float, int, void*);
void al_stop_samples(void);
void al_destroy_sample_instance(ALLEGRO_SAMPLE_INSTANCE*);
void al_destroy_sample(ALLEGRO_SAMPLE*);
void al_uninstall_audio(void);
#endif
