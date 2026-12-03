#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_image.h>

static int fake_bitmap_storage, mode, fake_width, fake_height, destroyed;
static ALLEGRO_BITMAP* test_load(const char* path) {
    (void)path;
    return mode == 0 ? NULL : (ALLEGRO_BITMAP*)&fake_bitmap_storage;
}
static int test_width(ALLEGRO_BITMAP* p) { (void)p; return fake_width; }
static int test_height(ALLEGRO_BITMAP* p) { (void)p; return fake_height; }
static void test_destroy(ALLEGRO_BITMAP* p) { (void)p; destroyed++; }

#define al_load_bitmap test_load
#define al_get_bitmap_width test_width
#define al_get_bitmap_height test_height
#define al_destroy_bitmap test_destroy
#define main static astromath_inactive_main
#include "../../MainCodes/PI/PI.c"
#undef main

int main(void) {
    ALLEGRO_BITMAP *player, *asteroid, *enemy, *boss;
    mode = 0;
    assert(carregar_texturas_jogo(&player, &asteroid, &enemy));
    assert(!player && !asteroid && !enemy);
    assert(!carregar_sprite_boss(1));
    assert(!carregar_sprite_boss(0));

    mode = 1; fake_width = 3; fake_height = 8; destroyed = 0;
    assert(carregar_texturas_jogo(&player, &asteroid, &enemy));
    assert(!player && !asteroid && !enemy && destroyed == 3);
    boss = carregar_sprite_boss(2); assert(!boss && destroyed == 4);
    fake_width = 7;
    assert(carregar_texturas_jogo(&player, &asteroid, &enemy));
    assert(!player && !asteroid && !enemy && destroyed == 7);
    boss = carregar_sprite_boss(3); assert(!boss && destroyed == 8);
    fake_width = 8; fake_height = 0;
    assert(carregar_texturas_jogo(&player, &asteroid, &enemy));
    assert(!player && !asteroid && !enemy && destroyed == 11);
    boss = carregar_sprite_boss(4); assert(!boss && destroyed == 12);
    fake_width = 8; fake_height = 8;
    boss = carregar_sprite_boss(5); assert(boss && destroyed == 12);
    liberar_bitmap(&boss); assert(!boss && destroyed == 13);
    puts("image fallback: ok");
    return 0;
}
