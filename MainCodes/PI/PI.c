#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#include <allegro5/allegro.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>

#define LARGURA 1920
#define ALTURA 1080

#define MENU 0
#define JOGO 1
#define CONFIGURACOES 2
#define RANKING 3

#define ENEMIES 4
#define SHOT_SPEED 26.0f
#define SHIP_NOSE_X 230.0f
#define ENEMY_X 1500.0f
#define FIRST_LANE_Y 330.0f
#define LANE_GAP 150.0f
#define ALIGNMENT_RANGE 45.0f
#define ALIGNMENT_BONUS 50
#define SHIP_RADIUS 50.0f
#define INVULNERABILITY_TIME 120
#define MAX_ASTEROIDES 3
#define MAX_PARTICULAS 150
#define MAX_PROJETEIS 30
#define VELOCIDADE_PROJETIL 15.0f
#define COOLDOWN_TIRO 12
#define CALOR_MAXIMO 100.0f
#define CALOR_POR_TIRO 12.0f
#define TAXA_RESFRIAMENTO 0.4f
#define LIMITE_RESFRIAMENTO 30.0f
#define MAX_NIVEL 5
#define PONTOS_POR_NIVEL 500
#define AUMENTO_VELOCIDADE 0.2f

typedef struct {
    int answer;
} Enemy;

typedef struct {
    float x, y;
    float vx, vy;
    int target;
    int bonus;
    bool active;
} Shot;

// Estrutura do asteroide
typedef struct {
    float x;
    float y;
    float raio;
    float velocidade;
} Asteroid;

typedef struct {
    float x;
    float y;
    float vx;
    float vy;
    float tamanho;
    float vida;
    bool ativa;
} Particula;

typedef struct {
    float x;
    float y;
    float velocidade;
    bool ativo;
} Projetil;

// Sorteia um numero inteiro dentro do intervalo informado.
static int random_between(int low, int high) {
    return low + rand() % (high - low + 1);
}

// Reiniciar todos os asteroides
static void reset_asteroides(Asteroid asteroides[])
{
    for (int i = 0; i < MAX_ASTEROIDES; i++)
    {
        asteroides[i].x = 1300.0f + i * 450.0f;
        asteroides[i].y = random_between(420, 850);
    }
}

// Calcula a posicao vertical de cada faixa de inimigo.
static void criar_explosao(Particula particulas[],
    float x, float y)
{
    int criadas = 0;

    for (int i = 0; i < MAX_PARTICULAS; i++)
    {
        if (!particulas[i].ativa)
        {
            particulas[i].x = x;
            particulas[i].y = y;

            particulas[i].vx = random_between(-6, 6);
            particulas[i].vy = random_between(-6, 6);

            particulas[i].tamanho = random_between(3, 8);
            particulas[i].vida = random_between(20, 45);

            particulas[i].ativa = true;

            criadas++;

            if (criadas >= 30)
                break;
        }
    }
}
static void atualizar_particulas(Particula particulas[])
{
    for (int i = 0; i < MAX_PARTICULAS; i++)
    {
        if (particulas[i].ativa)
        {
            particulas[i].x += particulas[i].vx;
            particulas[i].y += particulas[i].vy;

            particulas[i].vida -= 1.0f;

            particulas[i].tamanho *= 0.97f;

            if (particulas[i].vida <= 0)
            {
                particulas[i].ativa = false;
            }
        }
    }
}
static void desenhar_particulas(Particula particulas[])
{
    for (int i = 0; i < MAX_PARTICULAS; i++)
    {
        if (particulas[i].ativa)
        {
            float x = particulas[i].x;
            float y = particulas[i].y;
            float tamanho = particulas[i].tamanho;

            float alpha = fminf(particulas[i].vida / 15.0f, 1.0f);

            ALLEGRO_COLOR cor;

            if (particulas[i].vida > 30)
                cor = al_map_rgba_f(1.0f, 0.9f, 0.4f, alpha);
            else if (particulas[i].vida > 15)
                cor = al_map_rgba_f(1.0f, 0.55f, 0.12f, alpha);
            else
                cor = al_map_rgba_f(
                    0.78f * alpha,
                    0.20f * alpha,
                    0.08f * alpha,
                    alpha
                );

            al_draw_filled_rectangle(
                x - tamanho / 2.0f,
                y - tamanho / 2.0f,
                x + tamanho / 2.0f,
                y + tamanho / 2.0f,
                cor
            );
        }
    }
}
static void reset_particulas(Particula particulas[])
{
    for (int i = 0; i < MAX_PARTICULAS; i++)
    {
        particulas[i].ativa = false;
    }
}
static void disparar_projetil(Projetil projeteis[],
    float x, float y)
{
    for (int i = 0; i < MAX_PROJETEIS; i++)
    {
        if (!projeteis[i].ativo)
        {
            projeteis[i].x = x;
            projeteis[i].y = y;
            projeteis[i].velocidade = VELOCIDADE_PROJETIL;
            projeteis[i].ativo = true;

            break;
        }
    }
}

static void atualizar_projeteis(Projetil projeteis[])
{
    for (int i = 0; i < MAX_PROJETEIS; i++)
    {
        if (projeteis[i].ativo)
        {
            projeteis[i].x += projeteis[i].velocidade;

            if (projeteis[i].x > LARGURA)
            {
                projeteis[i].ativo = false;
            }
        }
    }
}

static void desenhar_projeteis(Projetil projeteis[])
{
    for (int i = 0; i < MAX_PROJETEIS; i++)
    {
        if (projeteis[i].ativo)
        {
            float x = projeteis[i].x;
            float y = projeteis[i].y;

            al_draw_filled_rounded_rectangle(
                x - 20, y - 5,
                x + 20, y + 5,
                5, 5,
                al_map_rgb(0, 100, 200)
            );

            al_draw_filled_rounded_rectangle(
                x - 16, y - 2,
                x + 16, y + 2,
                2, 2,
                al_map_rgb(150, 240, 255)
            );
        }
    }
}
static void reset_projeteis(Projetil projeteis[])
{
    for (int i = 0; i < MAX_PROJETEIS; i++)
    {
        projeteis[i].ativo = false;
    }
}

static float lane_y(int lane) {
    return FIRST_LANE_Y + lane * LANE_GAP;
}

// Desenha texto e texto formatado com um valor numerico.
static void draw_text(ALLEGRO_FONT* font, ALLEGRO_COLOR color,
    float x, float y, int flags, const char* text) {
    al_draw_text(font, color, x, y, flags, text);
}

static void draw_textf(ALLEGRO_FONT* font, ALLEGRO_COLOR color,
    float x, float y, int flags, const char* format, int value) {
    char text[128];
    snprintf(text, sizeof(text), format, value);
    draw_text(font, color, x, y, flags, text);
}

// Cria um tiro na direcao do inimigo escolhido, se nao houver outro ativo.
static void fire_at(int target, float ship_x,
    float ship_y, Shot* shot) {

    if (shot->active) return;

    float target_y = lane_y(target);

    float dx = ENEMY_X - ship_x;
    float dy = target_y - ship_y;

    float distance = sqrtf(dx * dx + dy * dy);

    shot->x = ship_x;
    shot->y = ship_y;

    shot->vx = SHOT_SPEED * dx / distance;
    shot->vy = SHOT_SPEED * dy / distance;

    shot->target = target;

    shot->bonus = fabsf(dy) <= ALIGNMENT_RANGE
        ? ALIGNMENT_BONUS : 0;

    shot->active = true;
}
// Sorteia uma conta e retorna o resultado correto.
static int question_result(char question[128]) {
    int result;
    switch (random_between(0, 3)) {
    case 0: { // Equacao do primeiro grau: ax + b = c
        int coefficient = random_between(2, 9);
        int x = random_between(-5, 12);
        int constant = random_between(-12, 18);
        int right_side = coefficient * x + constant;
        snprintf(question, 128, "Resolva: %dx %+d = %d (x = ?)", coefficient, constant, right_side);
        result = x;
        break;
    }
    case 1: { // Equacao do segundo grau com duas raizes inteiras; pede a maior.
        int root1 = random_between(-5, 8);
        int root2 = random_between(-5, 8);
        while (root2 == root1) root2 = random_between(-5, 8);
        int sum = root1 + root2;
        int product = root1 * root2;
        snprintf(question, 128, "Resolva: x^2 %+d x %+d = 0 (maior raiz)", -sum, product);
        result = root1 > root2 ? root1 : root2;
        break;
    }
    case 2: { // Potencia e raiz quadrada exata.
        int root = random_between(2, 15);
        snprintf(question, 128, "Se x^2 = %d e x > 0, quanto vale x?", root * root);
        result = root;
        break;
    }
    default: { // Porcentagem com resultado inteiro.
        int percentages[] = { 10, 20, 25, 50 };
        int percent = percentages[random_between(0, 3)];
        int base;
        if (percent == 10) base = random_between(4, 20) * 10;
        else if (percent == 20) base = random_between(4, 20) * 5;
        else if (percent == 25) base = random_between(4, 20) * 4;
        else base = random_between(4, 20) * 2;
        snprintf(question, 128, "Quanto e %d%% de %d?", percent, base);
        result = percent * base / 100;
        break;
    }
    }
    return result;
}

// Sorteia qual inimigo tem a resposta certa e preenche as outras alternativas.
static void new_question(char question[128], int* correct, Enemy enemies[ENEMIES]) {
    int result = question_result(question);
    *correct = random_between(0, ENEMIES - 1);
    for (int i = 0; i < ENEMIES; ++i) {
        if (i == *correct) {
            enemies[i].answer = result;
        }
        else {
            int candidate;
            bool duplicate;
            do {
                int offset = random_between(1, 12);
                candidate = result + (rand() % 2 ? offset : -offset);
                duplicate = candidate == result;
                for (int j = 0; j < i; ++j) {
                    if (enemies[j].answer == candidate) duplicate = true;
                }
            } while (duplicate);
            enemies[i].answer = candidate;
        }
    }
}

int main(void)
{
    // =================================
    // VARIAVEIS
    // =================================

    ALLEGRO_DISPLAY* janela = NULL;
    ALLEGRO_BITMAP* bitmap_Tela1 = NULL;
    ALLEGRO_BITMAP* bitmap_Fase = NULL;
    ALLEGRO_BITMAP* bitmap_Jogador = NULL; // <--- Spritesheet animada do jogador
    ALLEGRO_BITMAP* bitmap_Asteroide = NULL;
    ALLEGRO_FONT* font = NULL;

    ALLEGRO_EVENT_QUEUE* fila = NULL;
    ALLEGRO_TIMER* timer = NULL;

    bool executando = true;
    bool redesenhar = true;

    int telaAtual = MENU;

    float mouseX = 0;
    float mouseY = 0;

    // Variaveis da Animacao do Jogador
    int frameAtual = 0;
    int contadorAnimacao = 0;
    int totalFrames = 4; // A imagem possui 4 quadros na horizontal

    // Variaveis da animacao dos asteroides
    int frameAtualAst = 0;
    int contadorAnimacaoAst = 0;
    int totalFramesAst = 4;

    // Variaveis do Jogo (Fase)
    Enemy enemies[ENEMIES];
    Shot shot = { 0 };
    Particula particulas[MAX_PARTICULAS] = { 0 };
    Projetil projeteis[MAX_PROJETEIS] = { 0 };
    int cooldown_tiro = 0;
    float calor_arma = 0.0f;
    bool superaquecida = false;

    Asteroid asteroides[MAX_ASTEROIDES] = {
    { 1300.0f, 650.0f, 32.0f, 3.0f },
    { 1750.0f, 450.0f, 25.0f, 4.0f },
    { 2200.0f, 800.0f, 40.0f, 2.0f }
    };

    bool keys[ALLEGRO_KEY_MAX] = { false };
    char question[128];
    char scratchpad[16] = "";
    int scratch_length = 0;
    int correct = 0, score = 0, lives = 3;

    float ship_x = SHIP_NOSE_X;
    float ship_y = ALTURA / 2.0f;

	score = 0;
	lives = 3;

    bool game_over = false;
    int invulnerabilidade = 0;
    int nivel = 1;
    float multiplicador_velocidade = 1.0f;

    // =================================
    // INICIALIZACAO DO ALLEGRO
    // =================================

    if (!al_init())
    {
        printf("Erro ao inicializar Allegro!\n");
        return -1;
    }

    if (!al_init_image_addon())
    {
        printf("Erro no addon de imagem!\n");
        return -1;
    }

    if (!al_init_primitives_addon())
    {
        printf("Erro no addon de primitivas!\n");
        return -1;
    }

    if (!al_init_font_addon() || !al_init_ttf_addon())
    {
        printf("Erro nos addons de fontes!\n");
        return -1;
    }

    al_install_mouse();
    al_install_keyboard();

    srand((unsigned int)time(NULL));

    // =================================
    // CARREGAR RECURSOS
    // =================================

    bitmap_Tela1 = al_load_bitmap("menu.png");
    if (!bitmap_Tela1)
    {
        printf("ERRO: nao foi possivel carregar menu.png!\n");
        return -1;
    }

    bitmap_Fase = al_load_bitmap("fase.png");
    if (!bitmap_Fase)
    {
        printf("AVISO: nao foi possivel carregar fase.png! Usando cor solida.\n");
    }

    // CARREGAR SPRITESHEET DO JOGADOR
    bitmap_Jogador = al_load_bitmap("jogador.png");

    if (!bitmap_Jogador)
    {
        printf("ERRO: nao foi possivel carregar jogador.png!\n");
        return -1;
    }

    font = al_load_ttf_font("C:\\Windows\\Fonts\\arial.ttf", 36, 0);
    if (!font) {
        font = al_create_builtin_font();
    }

    // Carregar spritesheet do asteroide
    printf("Arquivo asteroide.png existe: %d\n",
        al_filename_exists("asteroide.png"));

    bitmap_Asteroide = al_load_bitmap("asteroide.png");

    if (!bitmap_Asteroide)
    {
        printf("ERRO: nao foi possivel carregar asteroide.png!\n");
    }
    else
    {
        printf("Sprite do asteroide carregado com sucesso!\n");
    }

    // =================================
    // CRIAR JANELA
    // =================================

    janela = al_create_display(LARGURA, ALTURA);

    if (!janela)
    {
        printf("Erro ao criar janela!\n");
        al_destroy_bitmap(bitmap_Tela1);
        if (bitmap_Fase) al_destroy_bitmap(bitmap_Fase);
        if (bitmap_Jogador) al_destroy_bitmap(bitmap_Jogador);
        if (bitmap_Asteroide) al_destroy_bitmap(bitmap_Asteroide);
        if (font) al_destroy_font(font);
        return -1;
    }

    al_set_window_title(janela, "ASTROMATH");

    al_set_new_bitmap_flags(ALLEGRO_VIDEO_BITMAP);

    al_convert_bitmap(bitmap_Tela1);

    if (bitmap_Fase)
        al_convert_bitmap(bitmap_Fase);

    if (bitmap_Jogador)
        al_convert_bitmap(bitmap_Jogador);

    if (bitmap_Asteroide)
        al_convert_bitmap(bitmap_Asteroide);

    printf("Menu na RAM: %d\n",
        (al_get_bitmap_flags(bitmap_Tela1)
            & ALLEGRO_MEMORY_BITMAP) != 0);

    printf("Nave na RAM: %d\n",
        (al_get_bitmap_flags(bitmap_Jogador)
            & ALLEGRO_MEMORY_BITMAP) != 0);

    if (bitmap_Asteroide)
    {
        printf("Asteroide na RAM: %d\n",
            (al_get_bitmap_flags(bitmap_Asteroide)
                & ALLEGRO_MEMORY_BITMAP) != 0);
    }

    // =================================
    // FILA DE EVENTOS E TIMER
    // =================================

    fila = al_create_event_queue();
    timer = al_create_timer(1.0 / 60.0);

    if (!fila || !timer)
    {
        printf("Erro ao criar fila ou timer!\n");

        if (timer) al_destroy_timer(timer);
        if (fila) al_destroy_event_queue(fila);
        al_destroy_bitmap(bitmap_Tela1);
        if (bitmap_Fase) al_destroy_bitmap(bitmap_Fase);
        if (bitmap_Jogador) al_destroy_bitmap(bitmap_Jogador);
        if (bitmap_Asteroide) al_destroy_bitmap(bitmap_Asteroide);
        if (font) al_destroy_font(font);
        al_destroy_display(janela);

        return -1;
    }

    al_register_event_source(fila, al_get_display_event_source(janela));
    al_register_event_source(fila, al_get_mouse_event_source());
    al_register_event_source(fila, al_get_keyboard_event_source());
    al_register_event_source(fila, al_get_timer_event_source(timer));

    new_question(question, &correct, enemies);
    al_start_timer(timer);

    // =================================
    // LOOP PRINCIPAL
    // =================================
    int frames = 0;
    double tempoAnterior = al_get_time();

    while (executando)
    {
        ALLEGRO_EVENT evento;
        al_wait_for_event(fila, &evento);

        if (evento.type == ALLEGRO_EVENT_DISPLAY_CLOSE)
        {
            executando = false;
        }

        if (evento.type == ALLEGRO_EVENT_MOUSE_AXES ||
            evento.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN)
        {
            mouseX = evento.mouse.x;
            mouseY = evento.mouse.y;
        }

        // =================================
        // EVENTOS DO MENU
        // =================================

        if (evento.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN &&
            evento.mouse.button == 1 &&
            telaAtual == MENU)
        {
            if (mouseX >= 650 && mouseX <= 1270 && mouseY >= 500 && mouseY <= 610)
            {
                telaAtual = JOGO;
                memset(keys, 0, sizeof(keys));

                score = 0;
                lives = 3;
                game_over = false;
                invulnerabilidade = 0;
                nivel = 1;
                multiplicador_velocidade = 1.0f;

                // Reiniciar a nave
                ship_x = SHIP_NOSE_X;
                ship_y = ALTURA / 2.0f;

                // Reiniciar o asteroide
                reset_asteroides(asteroides);
                reset_particulas(particulas);
                reset_projeteis(projeteis);

                cooldown_tiro = 0;
                calor_arma = 0.0f;
                superaquecida = false;

                shot.active = false;
                scratch_length = 0;
                scratchpad[0] = '\0';
                new_question(question, &correct, enemies);
            }
            else if (mouseX >= 600 && mouseX <= 1320 && mouseY >= 600 && mouseY <= 710)
            {
                telaAtual = CONFIGURACOES;
            }
            else if (mouseX >= 650 && mouseX <= 1270 && mouseY >= 700 && mouseY <= 810)
            {
                telaAtual = RANKING;
            }
            else if (mouseX >= 650 && mouseX <= 1270 && mouseY >= 800 && mouseY <= 910)
            {
                executando = false;
            }
        }

        if (evento.type == ALLEGRO_EVENT_DISPLAY_SWITCH_OUT)
        {
            memset(keys, 0, sizeof(keys));
        }

        // =================================
        // EVENTOS DA FASE (JOGO)
        // =================================

        if (telaAtual == JOGO) {
            if (evento.type == ALLEGRO_EVENT_KEY_DOWN) {
                int key = evento.keyboard.keycode;
                keys[key] = true;

                if (game_over && key == ALLEGRO_KEY_R) {

                    memset(keys, 0, sizeof(keys));

                    score = 0;
                    lives = 3;
                    game_over = false;
                    invulnerabilidade = 0;
                    nivel = 1;
                    multiplicador_velocidade = 1.0f;

                    // Reiniciar a nave
                    ship_x = SHIP_NOSE_X;
                    ship_y = ALTURA / 2.0f;

                    // Reiniciar o asteroide
                    reset_asteroides(asteroides);
                    reset_particulas(particulas);
                    reset_projeteis(projeteis);

                    cooldown_tiro = 0;
                    calor_arma = 0.0f;
                    superaquecida = false;
                    shot.active = false;
                    scratch_length = 0;
                    scratchpad[0] = '\0';

                    new_question(question, &correct, enemies);
                    redesenhar = true;
                }
            }

            if (evento.type == ALLEGRO_EVENT_KEY_UP) {
                keys[evento.keyboard.keycode] = false;
            }

            if (evento.type == ALLEGRO_EVENT_KEY_CHAR && !game_over) {
                int key = evento.keyboard.keycode;
                int character = evento.keyboard.unichar;

                if (key == ALLEGRO_KEY_BACKSPACE) {
                    if (scratch_length > 0) {
                        scratchpad[--scratch_length] = '\0';
                        redesenhar = true;
                    }
                }
                else if (key == ALLEGRO_KEY_C) {
                    scratch_length = 0;
                    scratchpad[0] = '\0';
                    redesenhar = true;
                }
                else if (((character >= '0' && character <= '9') ||
                    character == '+' || character == '=' || character == '-' ||
                    character == 'x' || character == 'X') &&
                    scratch_length < (int)sizeof(scratchpad) - 1) {
                    if (character == 'X') character = 'x';
                    scratchpad[scratch_length++] = (char)character;
                    scratchpad[scratch_length] = '\0';
                    redesenhar = true;
                }
            }

            if (evento.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && !game_over && evento.mouse.button == 1) {
                for (int i = 0; i < ENEMIES; ++i) {
                    float y = lane_y(i);
                    if (evento.mouse.x >= 1370 && evento.mouse.x <= 1810 &&
                        evento.mouse.y >= y - 55 && evento.mouse.y <= y + 55) {
                        fire_at(i, ship_x, ship_y, &shot);
                        redesenhar = true;
                        break;
                    }
                }
            }
        }

        // TECLA ESC
        if (evento.type == ALLEGRO_EVENT_KEY_DOWN)
        {
            if (evento.keyboard.keycode == ALLEGRO_KEY_ESCAPE)
            {
                if (telaAtual != MENU)
                {
                    memset(keys, 0, sizeof(keys));
                    telaAtual = MENU;
                }
                else
                {
                    executando = false;
                }
            }
        }

        // Atualizacao do timer
        if (evento.type == ALLEGRO_EVENT_TIMER)
        {
            redesenhar = true;

            // Atualizar animacao da nave (idle) a cada 8 ticks

            if (telaAtual == JOGO) {

                atualizar_particulas(particulas);
                atualizar_projeteis(projeteis);

                contadorAnimacaoAst++;

                if (contadorAnimacaoAst >= 6)
                {
                    frameAtualAst = (frameAtualAst + 1) % totalFramesAst;
                    contadorAnimacaoAst = 0;
                }

                contadorAnimacao++;
                if (contadorAnimacao >= 8) {
                    frameAtual = (frameAtual + 1) % totalFrames;
                    contadorAnimacao = 0;
                }
            }

            if (telaAtual == JOGO && !game_over) {
                if (cooldown_tiro > 0)
                {
                    cooldown_tiro--;
                }

                // Calcular o nivel atual
                nivel = 1 + score / PONTOS_POR_NIVEL;

                // Limitar o nivel maximo
                if (nivel > MAX_NIVEL)
                {
                    nivel = MAX_NIVEL;
                }

                // Calcular multiplicador de velocidade
                multiplicador_velocidade = 1.0f +
                    (nivel - 1) * AUMENTO_VELOCIDADE;

                // Atualizar tempo de invulnerabilidade
                if (invulnerabilidade > 0)
                {
                    invulnerabilidade--;
                }

                // Velocidade da nave
                float velocidade = 4.0f;

                // Vetor de direcao
                float dx = 0.0f;
                float dy = 0.0f;

                // Movimentacao vertical
                if (keys[ALLEGRO_KEY_UP] || keys[ALLEGRO_KEY_W])
                    dy -= 1.0f;

                if (keys[ALLEGRO_KEY_DOWN] || keys[ALLEGRO_KEY_S])
                    dy += 1.0f;

                // Movimentacao horizontal
                if (keys[ALLEGRO_KEY_LEFT] || keys[ALLEGRO_KEY_A])
                    dx -= 1.0f;

                if (keys[ALLEGRO_KEY_RIGHT] || keys[ALLEGRO_KEY_D])
                    dx += 1.0f;

                // Calcular o modulo do vetor
                float modulo = sqrtf(dx * dx + dy * dy);

                // Normalizar e atualizar a posicao
                if (modulo > 0.0f)
                {
                    ship_x += (dx / modulo) * velocidade;
                    ship_y += (dy / modulo) * velocidade;
                }

                // Limites verticais
                if (ship_y < 180.0f)
                    ship_y = 180.0f;

                if (ship_y > ALTURA - 150.0f)
                    ship_y = ALTURA - 150.0f;

                if (ship_x < 230.0f)
                    ship_x = 230.0f;

                if (ship_x > 1300.0f)
                    ship_x = 1300.0f;

                // Resfriamento da arma
                if (calor_arma > 0.0f)
                {
                    calor_arma -= TAXA_RESFRIAMENTO;

                    if (calor_arma < 0.0f)
                        calor_arma = 0.0f;
                }

                // Desbloquear a arma
                if (superaquecida && calor_arma <= LIMITE_RESFRIAMENTO)
                {
                    superaquecida = false;
                }

                // Disparar
                if (keys[ALLEGRO_KEY_SPACE] && cooldown_tiro == 0 && !superaquecida)
                {
                    disparar_projetil(projeteis, ship_x + 50.0f, ship_y);;

                    cooldown_tiro = COOLDOWN_TIRO;

                    calor_arma += CALOR_POR_TIRO;

                    if (calor_arma >= CALOR_MAXIMO)
                    {
                        calor_arma = CALOR_MAXIMO;
                        superaquecida = true;
                    }
                }

                // Movimentacao do asteroide
				for (int i = 0; i < MAX_ASTEROIDES; ++i)
				{
					asteroides[i].x -= asteroides[i].velocidade * multiplicador_velocidade;

					if (asteroides[i].x + asteroides[i].raio < 0)
					{
						asteroides[i].x = LARGURA + asteroides[i].raio;
						asteroides[i].y = random_between(420, 850);
					}
				}
                // Colisao com todos os asteroides

                for (int i = 0; i < MAX_PROJETEIS; i++)
                {
                    if (projeteis[i].ativo)
                    {
                        for (int j = 0; j < MAX_ASTEROIDES; j++)
                        {
                            float dx = projeteis[i].x - asteroides[j].x;
                            float dy = projeteis[i].y - asteroides[j].y;

                            float distancia = sqrtf(dx * dx + dy * dy);

                            if (distancia <= asteroides[j].raio)
                            {
                                projeteis[i].ativo = false;

                                criar_explosao(particulas,
                                    asteroides[j].x,
                                    asteroides[j].y);

                                asteroides[j].x = LARGURA + asteroides[j].raio;
                                asteroides[j].y = random_between(420, 850);

                                break;
                            }
                        }
                    }
                }

                for (int i = 0; i < MAX_ASTEROIDES; i++)
                {
                    float distanciaX = asteroides[i].x - ship_x;
                    float distanciaY = asteroides[i].y - ship_y;

                    float distancia = sqrtf(
                        distanciaX * distanciaX +
                        distanciaY * distanciaY
                    );

                    if (invulnerabilidade == 0 &&
                        distancia <= SHIP_RADIUS + asteroides[i].raio)
                    {
                        lives--;

                        invulnerabilidade = INVULNERABILITY_TIME;

                        criar_explosao(particulas, ship_x, ship_y);

                        printf("COLISAO! Asteroide: %d | Vidas: %d\n",
                            i, lives);

                        asteroides[i].x = LARGURA + asteroides[i].raio;
                        asteroides[i].y = random_between(420, 850);

                        if (lives <= 0)
                        {
                            game_over = true;
                            shot.active = false;
                        }

                        break;
                    }
                }
                // Atualizacao dos disparos
                if (shot.active) {
                    shot.x += shot.vx;
                    shot.y += shot.vy;

                    float target_y = lane_y(shot.target);
                    float dx = shot.x - ENEMY_X;
                    float dy = shot.y - target_y;

                    if (dx * dx + dy * dy <= 34.0f * 34.0f) {
                        int choice = shot.target;
                        shot.active = false;

                        if (choice == correct) {
                            score += 100 + shot.bonus;
                            scratch_length = 0;
                            scratchpad[0] = '\0';
                            new_question(question, &correct, enemies);
                        }
                        else {
                            --lives;
                            if (lives <= 0)
                                game_over = true;
                        }
                    }
                    else if (shot.x > LARGURA ||
                        shot.y < 0 ||
                        shot.y > ALTURA) {
                        shot.active = false;
                    }
                }
            }
        }


        // =================================
        // RENDERIZACAO
        // =================================

        if (redesenhar && al_is_event_queue_empty(fila))
        {
            redesenhar = false;

            al_clear_to_color(al_map_rgb(0, 0, 20));

            // =================================
            // MENU PRINCIPAL
            // =================================

            if (telaAtual == MENU)
            {
                al_draw_scaled_bitmap(
                    bitmap_Tela1,
                    0, 0,
                    al_get_bitmap_width(bitmap_Tela1),
                    al_get_bitmap_height(bitmap_Tela1),
                    0, 0,
                    LARGURA, ALTURA,
                    0
                );

                if (mouseX >= 650 && mouseX <= 1270 && mouseY >= 500 && mouseY <= 610)
                    al_draw_filled_rectangle(650, 500, 1270, 610, al_map_rgba(50, 120, 255, 45));
                else if (mouseX >= 600 && mouseX <= 1320 && mouseY >= 600 && mouseY <= 710)
                    al_draw_filled_rectangle(600, 600, 1320, 710, al_map_rgba(50, 120, 255, 45));
                else if (mouseX >= 650 && mouseX <= 1270 && mouseY >= 700 && mouseY <= 810)
                    al_draw_filled_rectangle(650, 700, 1270, 810, al_map_rgba(50, 120, 255, 45));
                else if (mouseX >= 650 && mouseX <= 1270 && mouseY >= 800 && mouseY <= 910)
                    al_draw_filled_rectangle(650, 800, 1270, 910, al_map_rgba(50, 120, 255, 45));
            }

            // =================================
            // TELA DO JOGO (FASE COM BACKGROUND E NAVE ANIMADA)
            // =================================

            else if (telaAtual == JOGO)
            {
                // Background da fase
                if (bitmap_Fase) {
                    al_draw_scaled_bitmap(
                        bitmap_Fase,
                        0, 0,
                        al_get_bitmap_width(bitmap_Fase),
                        al_get_bitmap_height(bitmap_Fase),
                        0, 0,
                        LARGURA, ALTURA,
                        0
                    );
                }
                else {
                    al_clear_to_color(al_map_rgb(8, 12, 35));
                }

                ALLEGRO_COLOR white = al_map_rgb(240, 245, 255);
                ALLEGRO_COLOR red = al_map_rgb(245, 65, 75);
                ALLEGRO_COLOR cyan = al_map_rgb(70, 220, 255);

                // Header HUD
                draw_textf(font, red, 55, 55, 0, "VIDAS: %d", lives);
                draw_textf(font, cyan, LARGURA - 55, 55, ALLEGRO_ALIGN_RIGHT, "PONTOS: %d", score);
                draw_text(font, white, LARGURA / 2, 65, ALLEGRO_ALIGN_CENTRE, "ASTROMATH");
                draw_text(font, white, LARGURA / 2, 190, ALLEGRO_ALIGN_CENTRE, question);
                draw_textf(font, cyan, LARGURA - 55, 100,
                    ALLEGRO_ALIGN_RIGHT, "NIVEL: %d", nivel);

                float largura_barra = 300.0f;

                float proporcao_calor = calor_arma / CALOR_MAXIMO;

                ALLEGRO_COLOR cor_calor;

                if (superaquecida || calor_arma >= 90.0f)
                    cor_calor = al_map_rgb(255, 60, 60);
                else if (calor_arma >= 60.0f)
                    cor_calor = al_map_rgb(255, 180, 30);
                else
                    cor_calor = al_map_rgb(50, 220, 120);

                draw_textf(font, cor_calor, 55, 105, 0,
                    "CALOR: %d%%", (int)calor_arma);

                al_draw_filled_rectangle(
                    55, 150,
                    55 + largura_barra, 168,
                    al_map_rgb(35, 45, 60)
                );

                al_draw_filled_rectangle(
                    55, 150,
                    55 + largura_barra * proporcao_calor, 168,
                    cor_calor
                );

                al_draw_rectangle(
                    55, 150,
                    55 + largura_barra, 168,
                    white, 2.0f
                );

                if (superaquecida)
                {
                    draw_text(font, cor_calor, 375, 105, 0,
                        "ARMA SUPERAQUECIDA!");
                }

                // Area de rascunho
                al_draw_rounded_rectangle(560, 270, 1360, 360, 18, 18, cyan, 3);
                char scratch_text[64];
                if (scratch_length == 0) {
                    snprintf(scratch_text, sizeof(scratch_text), "RASCUNHO:");
                }
                else {
                    snprintf(scratch_text, sizeof(scratch_text), "RASCUNHO: %s", scratchpad);
                }
                draw_text(font, white, LARGURA / 2, 295, ALLEGRO_ALIGN_CENTRE, scratch_text);

                // Desenhar asteroide
                for (int i = 0; i < MAX_ASTEROIDES; ++i)
                {
                    if (bitmap_Asteroide)
                    {
                        int larguraFrameAst =
                            al_get_bitmap_width(bitmap_Asteroide) / totalFramesAst;
                        int alturaFrameAst = al_get_bitmap_height(bitmap_Asteroide);

                        float escala = (asteroides[i].raio * 2.0f) /
                            (larguraFrameAst * 0.60f);

                        float largura = larguraFrameAst * escala;
                        float altura = alturaFrameAst * escala;
                        int frameIndividual = (frameAtualAst + i) % totalFramesAst;
                        al_draw_scaled_bitmap(
                            bitmap_Asteroide,
                            frameIndividual * larguraFrameAst, 0,
                            larguraFrameAst, alturaFrameAst,
                            asteroides[i].x - largura * 0.40f,
                            asteroides[i].y - altura / 2.0f,
                            largura, altura,
                            0
                        );
                    }
                    else
                    {
                        al_draw_filled_circle(
                            asteroides[i].x,
                            asteroides[i].y,
                            asteroides[i].raio,
                            al_map_rgb(110, 110, 130)
                        );
                    }
                }

                // DESENHAR O JOGADOR
                int larguraFrame = al_get_bitmap_width(bitmap_Jogador) / totalFrames;
                int alturaFrame = al_get_bitmap_height(bitmap_Jogador);

                if (game_over || invulnerabilidade == 0 ||
                    (invulnerabilidade / 10) % 2 == 0)
                {
                    al_draw_bitmap_region(
                        bitmap_Jogador,
                        frameAtual * larguraFrame, 0,
                        larguraFrame, alturaFrame,
                        ship_x - (larguraFrame / 2),
                        ship_y - (alturaFrame / 2),
                        0
                    );

                    draw_text(font, white, ship_x, ship_y + 72,
                        ALLEGRO_ALIGN_CENTRE, "NAVE");
                }

                // Inimigos e respostas
                for (int i = 0; i < ENEMIES; ++i) {
                    float y = lane_y(i);
                    al_draw_filled_rounded_rectangle(1370, y - 55, 1810, y + 55, 22, 22,
                        al_map_rgb(65, 20, 38));
                    al_draw_rounded_rectangle(1370, y - 55, 1810, y + 55, 22, 22, red, 4);
                    al_draw_filled_circle(ENEMY_X, y, 34, red);
                    al_draw_filled_circle(ENEMY_X - 12, y - 8, 7, al_map_rgb(255, 220, 220));
                    char answer[64];
                    snprintf(answer, sizeof(answer), "%d", enemies[i].answer);
                    draw_text(font, white, 1590, y - 18, ALLEGRO_ALIGN_CENTRE, answer);
                }

                // Tiro
                if (shot.active) {
                    al_draw_filled_circle(shot.x, shot.y, 8, al_map_rgb(255, 235, 90));
                    if (shot.bonus > 0) {
                        draw_text(font, cyan, LARGURA / 2, 850, ALLEGRO_ALIGN_CENTRE,
                            "TIRO ALINHADO: +50 SE ACERTAR");
                    }
                }

                // Desenhar efeitos de explosao
                desenhar_projeteis(projeteis);
                desenhar_particulas(particulas);

                // Game Over
                if (game_over) {
                    al_draw_filled_rounded_rectangle(560, 390, 1360, 650, 24, 24, al_map_rgb(16, 20, 48));
                    draw_text(font, red, LARGURA / 2, 425, ALLEGRO_ALIGN_CENTRE, "FIM DE JOGO");
                    draw_textf(font, white, LARGURA / 2, 500, ALLEGRO_ALIGN_CENTRE, "Pontuacao final: %d", score);
                    draw_text(font, white, LARGURA / 2, 570, ALLEGRO_ALIGN_CENTRE, "Pressione R para jogar novamente ou ESC para o Menu");
                }
            }

            // CONFIGURACOES
            else if (telaAtual == CONFIGURACOES)
            {
                al_clear_to_color(al_map_rgb(0, 0, 30));
                draw_text(font, al_map_rgb(255, 255, 255), LARGURA / 2, ALTURA / 2 - 30, ALLEGRO_ALIGN_CENTRE, "TELA DE CONFIGURACOES");
                draw_text(font, al_map_rgb(150, 150, 150), LARGURA / 2, ALTURA / 2 + 30, ALLEGRO_ALIGN_CENTRE, "Pressione ESC para voltar ao menu");
            }

            // RANKING
            else if (telaAtual == RANKING)
            {
                al_clear_to_color(al_map_rgb(0, 0, 30));
                draw_text(font, al_map_rgb(255, 255, 255), LARGURA / 2, ALTURA / 2 - 30, ALLEGRO_ALIGN_CENTRE, "TELA DE RANKING");
                draw_text(font, al_map_rgb(150, 150, 150), LARGURA / 2, ALTURA / 2 + 30, ALLEGRO_ALIGN_CENTRE, "Pressione ESC para voltar ao menu");
            }

            al_flip_display();

            // CONTADOR DE FPS
            frames++;

            double tempoAtual = al_get_time();

            if (tempoAtual - tempoAnterior >= 1.0)
            {
                printf("FPS: %.1f\n",
                    frames / (tempoAtual - tempoAnterior));

                frames = 0;
                tempoAnterior = tempoAtual;
            }
        }
    }

    // ============================
    // LIBERAR MEMORIA
    // ============================

    al_destroy_bitmap(bitmap_Tela1);
    if (bitmap_Fase) al_destroy_bitmap(bitmap_Fase);
    if (bitmap_Asteroide) al_destroy_bitmap(bitmap_Asteroide);
    if (bitmap_Jogador) al_destroy_bitmap(bitmap_Jogador);
    if (font) al_destroy_font(font);

    al_destroy_timer(timer);
    al_destroy_event_queue(fila);
    al_destroy_display(janela);

    return 0;
}
