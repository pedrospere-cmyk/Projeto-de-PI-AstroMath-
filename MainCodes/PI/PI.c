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
#define SHIP_NOSE_X 230.0f
#define SHIP_RADIUS 50.0f
#define INVULNERABILITY_TIME 120
#define MAX_ASTEROIDES 3
#define MAX_PARTICULAS 150
#define MAX_ESTRELAS 200
#define MAX_PROJETEIS 15
#define MAX_INIMIGOS 4
#define MAX_PROJETEIS_INIMIGOS 40
#define VELOCIDADE_PROJETIL_INIMIGO 3.0f
#define VELOCIDADE_INIMIGO 1.0f
#define RAIO_INIMIGO 35.0f
#define VIDA_INIMIGO 3
#define INTERVALO_SPAWN 300
#define VELOCIDADE_PROJETIL 15.0f
#define COOLDOWN_TIRO 8
#define CALOR_MAXIMO 100.0f
#define CALOR_POR_TIRO 12.0f
#define TAXA_RESFRIAMENTO 0.4f
#define LIMITE_RESFRIAMENTO 30.0f
#define MAX_NIVEL 5
#define PONTOS_POR_NIVEL 500
#define PENALIDADE_ERRO 25
#define AUMENTO_VELOCIDADE 0.2f

typedef struct {
    int answer;
} Enemy;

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
    float tamanho;
    float comprimento;
} Estrela;

typedef struct {
    float x;
    float y;
    float velocidade;
    bool ativo;
} Projetil;

typedef struct {
    float x;
    float y;
    float velocidade;
    float raio;
    int vida;
    int cooldown;
    int resposta;
    bool resposta_correta;
    bool ativo;
} Inimigo;


typedef struct {
    float x;
    float y;
    float vx;
    float vy;
    bool ativo;
} ProjetilInimigo;

// Sorteia um numero inteiro dentro do intervalo informado.
static int random_between(int low, int high) {
    return low + rand() % (high - low + 1);
}

static void inicializar_estrelas(Estrela estrelas[])
{
    for (int i = 0; i < MAX_ESTRELAS; i++)
    {
        estrelas[i].x = random_between(0, LARGURA - 1);
        estrelas[i].y = random_between(0, ALTURA - 1);

        int camada = i % 3;

        if (camada == 0)
        {
            // Estrelas distantes
            estrelas[i].velocidade = 0.5f;
            estrelas[i].tamanho = 1.0f;
            estrelas[i].comprimento = 2.0f;
        }
        else if (camada == 1)
        {
            // Estrelas intermediarias
            estrelas[i].velocidade = 1.5f;
            estrelas[i].tamanho = 1.5f;
            estrelas[i].comprimento = 8.0f;
        }
        else
        {
            // Estrelas proximas
            estrelas[i].velocidade = 3.5f;
            estrelas[i].tamanho = 2.0f;
            estrelas[i].comprimento = 25.0f;
        }
    }
}

static void atualizar_estrelas(
    Estrela estrelas[],
    float multiplicador_velocidade)
{
    for (int i = 0; i < MAX_ESTRELAS; i++)
    {
        estrelas[i].x -= estrelas[i].velocidade *
            multiplicador_velocidade;

        // Reaparecer do outro lado da tela
        if (estrelas[i].x + estrelas[i].comprimento < 0)
        {
            estrelas[i].x = LARGURA;
        }
    }
}

static void desenhar_estrelas(Estrela estrelas[])
{
    // Fundo completamente preto
    al_clear_to_color(al_map_rgb(0, 0, 0));

    for (int i = 0; i < MAX_ESTRELAS; i++)
    {
        ALLEGRO_COLOR cor;

        if (estrelas[i].tamanho == 1.0f)
            cor = al_map_rgb(100, 110, 130);

        else if (estrelas[i].tamanho == 1.5f)
            cor = al_map_rgb(170, 190, 220);

        else
            cor = al_map_rgb(240, 245, 255);

        al_draw_line(
            estrelas[i].x,
            estrelas[i].y,
            estrelas[i].x + estrelas[i].comprimento,
            estrelas[i].y,
            cor,
            estrelas[i].tamanho
        );
    }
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

static void spawn_formacao(Inimigo inimigos[])
{
    for (int i = 0; i < MAX_INIMIGOS; i++)
    {
        inimigos[i].x = LARGURA + RAIO_INIMIGO;

        inimigos[i].y = 420.0f + i * 140.0f;

        inimigos[i].velocidade = VELOCIDADE_INIMIGO;
        inimigos[i].raio = RAIO_INIMIGO;
        inimigos[i].vida = VIDA_INIMIGO;

        inimigos[i].cooldown = random_between(180, 300);

        inimigos[i].ativo = true;
    }
}

static bool existem_inimigos_ativos(Inimigo inimigos[])
{
    for (int i = 0; i < MAX_INIMIGOS; i++)
    {
        if (inimigos[i].ativo)
        {
            return true;
        }
    }

    return false;
}

static void atualizar_inimigos(Inimigo inimigos[], float multiplicador_velocidade)
{
    for (int i = 0; i < MAX_INIMIGOS; i++)
    {
        if (inimigos[i].ativo)
        {
            inimigos[i].x -= inimigos[i].velocidade * multiplicador_velocidade;

            if (inimigos[i].x + inimigos[i].raio < 0)
            {
                inimigos[i].ativo = false;
            }
        }
    }
}

static void desenhar_inimigos(Inimigo inimigos[],
    ALLEGRO_BITMAP* bitmap_Inimigo,
    int frameAtualIni, int totalFramesIni,
    ALLEGRO_FONT* font)
{
    for (int i = 0; i < MAX_INIMIGOS; i++)
    {
        if (inimigos[i].ativo)
        {
            float x = inimigos[i].x;
            float y = inimigos[i].y;

            // Desenhar resposta matematica
            al_draw_textf(
                font,
                al_map_rgb(255, 255, 255),
                x,
                y - 100.0f,
                ALLEGRO_ALIGN_CENTRE,
                "%d",
                inimigos[i].resposta
            );

            // Barra de vida do inimigo
            float largura_barra = 70.0f;
            float altura_barra = 8.0f;

            float proporcao_vida =
                (float)inimigos[i].vida / VIDA_INIMIGO;

            ALLEGRO_COLOR cor_vida;

            if (inimigos[i].vida == 3)
                cor_vida = al_map_rgb(50, 220, 120);
            else if (inimigos[i].vida == 2)
                cor_vida = al_map_rgb(255, 190, 30);
            else
                cor_vida = al_map_rgb(255, 60, 60);

            // Fundo da barra
            al_draw_filled_rectangle(
                x - largura_barra / 2,
                y - 60,
                x + largura_barra / 2,
                y - 60 + altura_barra,
                al_map_rgb(40, 45, 60)
            );

            // Vida atual
            al_draw_filled_rectangle(
                x - largura_barra / 2,
                y - 60,
                x - largura_barra / 2 +
                largura_barra * proporcao_vida,
                y - 60 + altura_barra,
                cor_vida
            );

            if (bitmap_Inimigo)
            {
                int larguraFrame =
                    al_get_bitmap_width(bitmap_Inimigo) / totalFramesIni;

                int alturaFrame =
                    al_get_bitmap_height(bitmap_Inimigo);

                float escala = 130.0f / larguraFrame;

                int frameIndividual = (frameAtualIni + i) % totalFramesIni;

                al_draw_tinted_scaled_rotated_bitmap_region(bitmap_Inimigo,
                    frameIndividual * larguraFrame, 0,
                    larguraFrame, alturaFrame,
                    al_map_rgb(255, 255, 255),
                    larguraFrame / 2.0f,
                    alturaFrame * 0.45f,
                    x, y,
                    escala, escala,
                    0.0f, //<--- epresenta um ângulo de rotação de 0° em radianos.
                    0
                );
            }
            else
            {
                al_draw_filled_triangle(
                    x - 35, y,
                    x + 30, y - 30,
                    x + 30, y + 30,
                    al_map_rgb(180, 40, 60)
                );

                al_draw_filled_circle(
                    x + 5, y, 10,
                    al_map_rgb(255, 150, 50)
                );
            }
        }
    }
}

static void disparar_projetil_inimigo(
    ProjetilInimigo projeteisInimigos[],
    float x, float y,
    float alvoX, float alvoY)
{
    float dx = alvoX - x;
    float dy = alvoY - y;

    float distancia = sqrtf(dx * dx + dy * dy);

    if (distancia == 0.0f)
        return;

    for (int i = 0; i < MAX_PROJETEIS_INIMIGOS; i++)
    {
        if (!projeteisInimigos[i].ativo)
        {
            projeteisInimigos[i].x = x;
            projeteisInimigos[i].y = y;

            projeteisInimigos[i].vx =
                (dx / distancia) * VELOCIDADE_PROJETIL_INIMIGO;

            projeteisInimigos[i].vy =
                (dy / distancia) * VELOCIDADE_PROJETIL_INIMIGO;

            projeteisInimigos[i].ativo = true;

            break;
        }
    }
}

static void atualizar_projeteis_inimigos(
    ProjetilInimigo projeteisInimigos[])
{
    for (int i = 0; i < MAX_PROJETEIS_INIMIGOS; i++)
    {
        if (projeteisInimigos[i].ativo)
        {
            projeteisInimigos[i].x += projeteisInimigos[i].vx;
            projeteisInimigos[i].y += projeteisInimigos[i].vy;

            if (projeteisInimigos[i].x < 0 ||
                projeteisInimigos[i].x > LARGURA ||
                projeteisInimigos[i].y < 0 ||
                projeteisInimigos[i].y > ALTURA)
            {
                projeteisInimigos[i].ativo = false;
            }
        }
    }
}

static void desenhar_projeteis_inimigos(
    ProjetilInimigo projeteisInimigos[])
{
    for (int i = 0; i < MAX_PROJETEIS_INIMIGOS; i++)
    {
        if (projeteisInimigos[i].ativo)
        {
            float x = projeteisInimigos[i].x;
            float y = projeteisInimigos[i].y;

            // Brilho externo
            al_draw_filled_circle(
                x, y, 13.0f,
                al_map_rgba(60, 8, 8, 60)
            );

            // Corpo do projetil
            al_draw_filled_circle(
                x, y, 8.0f,
                al_map_rgb(220, 40, 60)
            );

            // Nucleo luminoso
            al_draw_filled_circle(
                x, y, 4.0f,
                al_map_rgb(255, 180, 120)
            );
        }
    }
}

static void reset_projeteis_inimigos(
    ProjetilInimigo projeteisInimigos[])
{
    for (int i = 0; i < MAX_PROJETEIS_INIMIGOS; i++)
    {
        projeteisInimigos[i].ativo = false;
    }
}

static void reset_inimigos(Inimigo inimigos[])

{
    for (int i = 0; i < MAX_INIMIGOS; i++)
    {
        inimigos[i].ativo = false;
    }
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

static void distribuir_respostas(
    Inimigo inimigos[],
    const Enemy enemies[],
    int correct)
{
    for (int i = 0; i < MAX_INIMIGOS; i++)
    {
        inimigos[i].resposta = enemies[i].answer;

        inimigos[i].resposta_correta = (i == correct);
    }
}

static const char* obter_dica(const char* question)
{
    // Equacao do segundo grau
    if (strstr(question, "maior raiz") != NULL)
    {
        return "Calcule o delta e utilize Bhaskara.";
    }

    // Raiz quadrada
    if (strstr(question, "x^2") != NULL)
    {
        return "Calcule a raiz quadrada positiva.";
    }

    // Porcentagem
    if (strstr(question, "%") != NULL)
    {
        return "Multiplique pela porcentagem e divida por 100.";
    }

    // Equacao do primeiro grau
    return "Isole o termo com x e divida pelo coeficiente.";
}

static void desenhar_computador_bordo(
    ALLEGRO_FONT* font,
    const char* question,
    const char* scratchpad,
    int lives,
    int score,
    int nivel,
    float calor_arma,
    bool mostrar_dica)
{
    ALLEGRO_COLOR cyan = al_map_rgb(70, 220, 255);
    ALLEGRO_COLOR white = al_map_rgb(240, 245, 255);

    // Escurecer o fundo do jogo
    al_draw_filled_rectangle(
        0, 0, LARGURA, ALTURA,
        al_map_rgba(0, 0, 0, 190)
    );

    // Painel principal
    al_draw_filled_rounded_rectangle(
        310, 130, 1610, 950,
        25, 25,
        al_map_rgb(12, 25, 42)
    );

    // Borda do painel
    al_draw_rounded_rectangle(
        310, 130, 1610, 950,
        25, 25, cyan, 3.0f
    );

    // Titulo
    al_draw_text(
        font, cyan,
        LARGURA / 2, 165,
        ALLEGRO_ALIGN_CENTRE,
        "ASTROMATH - COMPUTADOR DE BORDO"
    );

    // Status do combate
    al_draw_text(
        font, al_map_rgb(255, 190, 60),
        LARGURA / 2, 225,
        ALLEGRO_ALIGN_CENTRE,
        "COMBATE PAUSADO"
    );

    // Linha divisoria
    al_draw_line(
        360, 285, 1560, 285,
        cyan, 2.0f
    );

    // Questao matematica atual
    al_draw_text(
        font, white,
        LARGURA / 2, 320,
        ALLEGRO_ALIGN_CENTRE,
        question
    );

    // Area do terminal
    al_draw_filled_rounded_rectangle(
        380, 400, 1540, 650,
        15, 15,
        al_map_rgb(6, 15, 28)
    );

    al_draw_rounded_rectangle(
        380, 400, 1540, 650,
        15, 15, cyan, 2.0f
    );

    al_draw_text(
        font, cyan,
        410, 425, 0,
        "TERMINAL DE CALCULOS"
    );

    // Mostrar os calculos digitados
    const char* texto_visivel = scratchpad;

    // Evitar que o texto ultrapasse o painel
    while (al_get_text_width(font, texto_visivel) > 1080)
    {
        texto_visivel++;
    }

    al_draw_text(
        font,
        al_map_rgb(80, 255, 150),
        410, 510, 0,
        texto_visivel
    );

    // Sistema de dicas matematicas
    if (mostrar_dica)
    {
        al_draw_text(
            font,
            al_map_rgb(255, 210, 80),
            LARGURA / 2,
            555,
            ALLEGRO_ALIGN_CENTRE,
            obter_dica(question)
        );
    }

    // Instrucoes do terminal
    al_draw_text(
        font, white,
        LARGURA / 2, 600,
        ALLEGRO_ALIGN_CENTRE,
        "BACKSPACE - APAGAR | C - LIMPAR | H - DICA"
    );

    // Informacoes da nave
    al_draw_line(
        380, 680, 1540, 680,
        cyan, 2.0f
    );

    // Vidas
    al_draw_textf(
        font,
        al_map_rgb(255, 80, 90),
        410, 710, 0,
        "VIDAS: %d / 3", lives
    );

    // Pontuacao
    al_draw_textf(
        font, cyan,
        410, 770, 0,
        "PONTOS: %d", score
    );

    // Nivel
    al_draw_textf(
        font, cyan,
        1050, 710, 0,
        "NIVEL: %d / %d", nivel, MAX_NIVEL
    );

    // Temperatura da arma
    al_draw_textf(
        font, white,
        1050, 770, 0,
        "CALOR: %d%%", (int)calor_arma
    );

    // Cor da barra de temperatura
    ALLEGRO_COLOR cor_temperatura;

    if (calor_arma >= 90.0f)
        cor_temperatura = al_map_rgb(255, 60, 60);
    else if (calor_arma >= 60.0f)
        cor_temperatura = al_map_rgb(255, 190, 30);
    else
        cor_temperatura = al_map_rgb(50, 220, 120);

    // Fundo da barra
    al_draw_filled_rectangle(
        1050, 820, 1450, 835,
        al_map_rgb(35, 45, 60)
    );

    // Preenchimento da barra
    al_draw_filled_rectangle(
        1050, 820,
        1050 + 400.0f * (calor_arma / CALOR_MAXIMO),
        835,
        cor_temperatura
    );

    // Instrucao para fechar
    al_draw_text(
        font, white,
        LARGURA / 2, 870,
        ALLEGRO_ALIGN_CENTRE,
        "TAB - RETORNAR AO COMBATE"
    );
}

static void verificar_memoria_bitmap(
    const char* nome,
    ALLEGRO_BITMAP* bitmap)
{
    if (bitmap == NULL)
        return;

    int largura = al_get_bitmap_width(bitmap);
    int altura = al_get_bitmap_height(bitmap);

    double memoria =
        (double)largura * altura * 4
        / (1024.0 * 1024.0);

    printf("%s | %dx%d | %.2f MiB\n",
        nome, largura, altura, memoria);
}

// Libera um bitmap e invalida o ponteiro, evitando destruicao duplicada.
static void liberar_bitmap(ALLEGRO_BITMAP** bitmap)
{
    if (*bitmap)
    {
        al_destroy_bitmap(*bitmap);
        *bitmap = NULL;
    }
}

// Carrega somente as texturas utilizadas durante a partida.
static bool carregar_texturas_jogo(
    ALLEGRO_BITMAP** jogador,
    ALLEGRO_BITMAP** asteroide,
    ALLEGRO_BITMAP** inimigo)
{
    *jogador = al_load_bitmap("jogador.png");
    if (!*jogador)
    {
        printf("ERRO: nao foi possivel carregar jogador.png!\n");
        return false;
    }

    *asteroide = al_load_bitmap("asteroide.png");
    *inimigo = al_load_bitmap("inimigo.png");

    // Os asteroides e inimigos tem formas alternativas se faltar a imagem.
    if (!*asteroide)
        printf("AVISO: asteroide.png nao carregado.\n");
    if (!*inimigo)
        printf("AVISO: inimigo.png nao carregado.\n");

    printf("\n=== TEXTURAS DA PARTIDA ===\n");
    verificar_memoria_bitmap("Jogador", *jogador);
    verificar_memoria_bitmap("Asteroides", *asteroide);
    verificar_memoria_bitmap("Inimigos", *inimigo);
    printf("============================\n\n");
    return true;
}

int main(void)
{

    // =================================
    // VARIAVEIS
    // =================================

    ALLEGRO_DISPLAY* janela = NULL;
    ALLEGRO_BITMAP* bitmap_Tela1 = NULL;
    ALLEGRO_BITMAP* bitmap_Jogador = NULL; // <--- Spritesheet animada do jogador
    ALLEGRO_BITMAP* bitmap_Asteroide = NULL;
    ALLEGRO_BITMAP* bitmap_Inimigo = NULL;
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

    // Variaveis da animacao dos inimigos 

    int frameAtualIni = 0;
    int contadorAnimacaoIni = 0;
    int totalFramesIni = 4;

    // Variaveis do Jogo (Fase)
    Enemy enemies[ENEMIES];
    Particula particulas[MAX_PARTICULAS] = { 0 };
    Estrela estrelas[MAX_ESTRELAS] = { 0 };
    Projetil projeteis[MAX_PROJETEIS] = { 0 };
    Inimigo inimigos[MAX_INIMIGOS] = { 0 };
    ProjetilInimigo projeteisInimigos[MAX_PROJETEIS_INIMIGOS] = { 0 };
    int contador_spawn = 0;
    int feedback_timer = 0;
    bool feedback_correto = false;
    bool computador_aberto = false;
    bool mostrar_dica = false;
    int cooldown_tiro = 0;
    float calor_arma = 0.0f;
    bool superaquecida = false;

    Asteroid asteroides[MAX_ASTEROIDES] = {
    { 1300.0f, 650.0f, 32.0f, 1.5f },
    { 1750.0f, 450.0f, 25.0f, 2.0f },
    { 2200.0f, 800.0f, 40.0f, 1.0f }
    };

    bool keys[ALLEGRO_KEY_MAX] = { false };
    char question[128];
    char scratchpad[64] = "";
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
    inicializar_estrelas(estrelas);

    // =================================
    // CRIAR JANELA ANTES DE CARREGAR TEXTURAS
    // =================================

    janela = al_create_display(LARGURA, ALTURA);
    if (!janela)
    {
        printf("Erro ao criar janela!\n");
        return -1;
    }

    al_set_window_title(janela, "ASTROMATH");
    al_set_new_bitmap_flags(ALLEGRO_VIDEO_BITMAP);

    // Carregamento direto como bitmap de video, sem conversao posterior.
    // Inicialmente apenas o menu e a fonte sao necessarios.
    bitmap_Tela1 = al_load_bitmap("menu.png");
    if (!bitmap_Tela1)
    {
        printf("ERRO: nao foi possivel carregar menu.png!\n");
        al_destroy_display(janela);
        return -1;
    }

    font = al_load_ttf_font("C:\\Windows\\Fonts\\arial.ttf", 36, 0);
    if (!font)
        font = al_create_builtin_font();
    if (!font)
    {
        printf("ERRO: nao foi possivel criar a fonte!\n");
        liberar_bitmap(&bitmap_Tela1);
        al_destroy_display(janela);
        return -1;
    }

    printf("\n=== TEXTURA DO MENU ===\n");
    verificar_memoria_bitmap("Menu", bitmap_Tela1);
    printf("=======================\n\n");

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
        liberar_bitmap(&bitmap_Tela1);
        liberar_bitmap(&bitmap_Jogador);
        liberar_bitmap(&bitmap_Asteroide);
        liberar_bitmap(&bitmap_Inimigo);
        if (font) al_destroy_font(font);
        al_destroy_display(janela);

        return -1;
    }

    al_register_event_source(fila, al_get_display_event_source(janela));
    al_register_event_source(fila, al_get_mouse_event_source());
    al_register_event_source(fila, al_get_keyboard_event_source());
    al_register_event_source(fila, al_get_timer_event_source(timer));

    new_question(question, &correct, enemies);
    distribuir_respostas(inimigos, enemies, correct);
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
                // Mantem o menu caso o carregamento obrigatorio falhe.
                al_stop_timer(timer);
                bool carregou = carregar_texturas_jogo(
                    &bitmap_Jogador, &bitmap_Asteroide, &bitmap_Inimigo);
                al_start_timer(timer);
                if (!carregou)
                {
                    liberar_bitmap(&bitmap_Jogador);
                    liberar_bitmap(&bitmap_Asteroide);
                    liberar_bitmap(&bitmap_Inimigo);
                    continue;
                }

                // O menu nao e utilizado durante a partida.
                liberar_bitmap(&bitmap_Tela1);
                telaAtual = JOGO;
                redesenhar = true;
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
                reset_inimigos(inimigos);
                reset_projeteis_inimigos(projeteisInimigos);

                feedback_timer = 0;
                feedback_correto = false;
                computador_aberto = false;
                mostrar_dica = false;
                contador_spawn = 0;
                cooldown_tiro = 0;
                calor_arma = 0.0f;
                superaquecida = false;

                scratch_length = 0;
                scratchpad[0] = '\0';
                new_question(question, &correct, enemies);
                distribuir_respostas(inimigos, enemies, correct);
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

                // Abrir ou fechar o computador de bordo
                if (key == ALLEGRO_KEY_TAB && !game_over)
                {
                    computador_aberto = !computador_aberto;
                    mostrar_dica = false;
                    memset(keys, 0, sizeof(keys));
                    redesenhar = true;

                    printf("Computador de bordo: %s\n",
                        computador_aberto ? "ABERTO" : "FECHADO");
                }

                // Mostrar ou ocultar dica matematica
                if (key == ALLEGRO_KEY_H &&
                    computador_aberto && !game_over)
                {
                    mostrar_dica = !mostrar_dica;

                    redesenhar = true;
                }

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
                    reset_inimigos(inimigos);
                    reset_projeteis_inimigos(projeteisInimigos);

                    feedback_timer = 0;
                    feedback_correto = false;
                    computador_aberto = false;
                    mostrar_dica = false;
                    contador_spawn = 0;
                    cooldown_tiro = 0;
                    calor_arma = 0.0f;
                    superaquecida = false;
                    scratch_length = 0;
                    scratchpad[0] = '\0';

                    new_question(question, &correct, enemies);
                    distribuir_respostas(inimigos, enemies, correct);
                    redesenhar = true;
                }
            }

            if (evento.type == ALLEGRO_EVENT_KEY_UP) {
                keys[evento.keyboard.keycode] = false;
            }

            if (evento.type == ALLEGRO_EVENT_KEY_CHAR &&
                !game_over && computador_aberto)
            {
                int key = evento.keyboard.keycode;
                int character = evento.keyboard.unichar;

                // Apagar o ultimo caractere
                if (key == ALLEGRO_KEY_BACKSPACE)
                {
                    if (scratch_length > 0)
                    {
                        scratch_length--;
                        scratchpad[scratch_length] = '\0';
                    }
                }

                // Limpar todo o terminal
                else if (key == ALLEGRO_KEY_C)
                {
                    scratch_length = 0;
                    scratchpad[0] = '\0';
                }

                // Inserir caracteres matematicos
                else if (
                    character > 0 &&
                    character < 128 &&
                    strchr("0123456789+-*/=xX().,^ ", character)
                    != NULL &&
                    scratch_length < (int)sizeof(scratchpad) - 1)
                {
                    if (character == 'X')
                        character = 'x';

                    scratchpad[scratch_length++] = (char)character;
                    scratchpad[scratch_length] = '\0';
                }

                redesenhar = true;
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
                    if (telaAtual == JOGO)
                    {
                        // Recarrega o menu antes de liberar as texturas do jogo.
                        al_stop_timer(timer);
                        bitmap_Tela1 = al_load_bitmap("menu.png");
                        al_start_timer(timer);
                        if (!bitmap_Tela1)
                        {
                            printf("ERRO: nao foi possivel recarregar menu.png!\n");
                            continue;
                        }

                        liberar_bitmap(&bitmap_Jogador);
                        liberar_bitmap(&bitmap_Asteroide);
                        liberar_bitmap(&bitmap_Inimigo);
                        computador_aberto = false;
                        mostrar_dica = false;
                    }
                    telaAtual = MENU;
                    redesenhar = true;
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

            if (telaAtual == JOGO && !computador_aberto) {

                atualizar_particulas(particulas);
                atualizar_estrelas(estrelas, multiplicador_velocidade);
                atualizar_projeteis(projeteis);
                atualizar_projeteis_inimigos(projeteisInimigos);

                contadorAnimacaoIni++;

                if (contadorAnimacaoIni >= 6)
                {
                    frameAtualIni = (frameAtualIni + 1) % totalFramesIni;
                    contadorAnimacaoIni = 0;
                }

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

            if (telaAtual == JOGO && !game_over && !computador_aberto) {

                if (!existem_inimigos_ativos(inimigos))
                {
                    contador_spawn++;

                    if (contador_spawn >= INTERVALO_SPAWN)
                    {
                        spawn_formacao(inimigos);
                        contador_spawn = 0;
                    }
                }
                else
                {
                    contador_spawn = 0;
                }

                atualizar_inimigos(inimigos, multiplicador_velocidade);

                // Sistema de disparos dos inimigos
                for (int i = 0; i < MAX_INIMIGOS; i++)
                {
                    if (inimigos[i].ativo &&
                        inimigos[i].x <= LARGURA &&
                        inimigos[i].x >= 0)
                    {
                        inimigos[i].cooldown--;

                        if (inimigos[i].cooldown <= 0)
                        {
                            disparar_projetil_inimigo(
                                projeteisInimigos,
                                inimigos[i].x,
                                inimigos[i].y,
                                ship_x,
                                ship_y
                            );

                            inimigos[i].cooldown =
                                random_between(240, 360);
                        }
                    }
                }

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

                // Atualizar tempo do feedback
                if (feedback_timer > 0)
                {
                    feedback_timer--;
                }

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
                    disparar_projetil(projeteis, ship_x + 50.0f, ship_y);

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

                // Colisao dos projeteis com os inimigos
                for (int i = 0; i < MAX_PROJETEIS; i++)
                {
                    if (projeteis[i].ativo)
                    {
                        for (int j = 0; j < MAX_INIMIGOS; j++)
                        {
                            if (inimigos[j].ativo)
                            {
                                float dx = projeteis[i].x - inimigos[j].x;
                                float dy = projeteis[i].y - inimigos[j].y;

                                float distancia = sqrtf(dx * dx + dy * dy);

                                if (distancia <= inimigos[j].raio)
                                {
                                    projeteis[i].ativo = false;

                                    inimigos[j].vida--;

                                    printf("Inimigo %d | Vida: %d\n",
                                        j, inimigos[j].vida);

                                    if (inimigos[j].vida <= 0)
                                    {
                                        criar_explosao(particulas,
                                            inimigos[j].x,
                                            inimigos[j].y);

                                        inimigos[j].ativo = false;

                                        // Verificar a resposta matematica
                                        if (inimigos[j].resposta_correta)
                                        {
                                            score += 100;

                                            feedback_timer = 180;
                                            feedback_correto = true;


                                            printf("RESPOSTA CORRETA! Pontos: %d\n",
                                                score);

                                            reset_inimigos(inimigos);

                                            contador_spawn = 0;
                                            scratch_length = 0;
                                            scratchpad[0] = '\0';

                                            new_question(question, &correct, enemies);

                                            distribuir_respostas(inimigos, enemies, correct);
                                        }
                                        else
                                        {
                                            score -= PENALIDADE_ERRO;
                                            feedback_timer = 180;
                                            feedback_correto = false;
                                            // Impedir pontuacao negativa
                                            if (score < 0)
                                            {
                                                score = 0;
                                            }

                                            printf("RESPOSTA INCORRETA! Pontos: %d\n",
                                                score);
                                        }
                                    }

                                    break;
                                }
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
                        }

                        break;
                    }
                }

                // Colisao dos projeteis inimigos com o jogador
                for (int i = 0; i < MAX_PROJETEIS_INIMIGOS; i++)
                {
                    if (projeteisInimigos[i].ativo)
                    {
                        float dx = projeteisInimigos[i].x - ship_x;
                        float dy = projeteisInimigos[i].y - ship_y;

                        float distancia = sqrtf(dx * dx + dy * dy);

                        if (distancia <= SHIP_RADIUS + 8.0f)
                        {
                            projeteisInimigos[i].ativo = false;

                            if (invulnerabilidade == 0 && !game_over)
                            {
                                lives--;

                                invulnerabilidade = INVULNERABILITY_TIME;

                                criar_explosao(particulas, ship_x, ship_y);

                                printf("TIRO INIMIGO! Vidas: %d\n", lives);

                                if (lives <= 0)
                                {
                                    game_over = true;
                                    break;
                                }
                            }
                        }
                    }
                }

                // Colisao entre o jogador e os inimigos
                for (int i = 0; i < MAX_INIMIGOS; i++)
                {
                    if (game_over)
                        break;

                    if (inimigos[i].ativo)
                    {
                        float dx = inimigos[i].x - ship_x;
                        float dy = inimigos[i].y - ship_y;

                        float distancia = sqrtf(dx * dx + dy * dy);

                        if (invulnerabilidade == 0 &&
                            distancia <= SHIP_RADIUS + inimigos[i].raio)
                        {
                            lives--;

                            invulnerabilidade = INVULNERABILITY_TIME;

                            criar_explosao(particulas,
                                inimigos[i].x,
                                inimigos[i].y);

                            inimigos[i].ativo = false;

                            printf("COLISAO COM INIMIGO! Vidas: %d\n",
                                lives);

                            if (lives <= 0)
                            {
                                game_over = true;
                            }

                            break;
                        }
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
                // Background procedural
                desenhar_estrelas(estrelas);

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

                // Feedback das respostas matematicas
                if (feedback_timer > 0)
                {
                    if (feedback_correto)
                    {
                        al_draw_text(
                            font,
                            al_map_rgb(50, 255, 120),
                            LARGURA / 2,
                            120,
                            ALLEGRO_ALIGN_CENTRE,
                            "RESPOSTA CORRETA! +100"
                        );
                    }
                    else
                    {
                        al_draw_text(
                            font,
                            al_map_rgb(255, 60, 60),
                            LARGURA / 2,
                            120,
                            ALLEGRO_ALIGN_CENTRE,
                            "RESPOSTA INCORRETA!"
                        );
                    }
                }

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

                // Indicador do computador de bordo
                al_draw_filled_rounded_rectangle(
                    650, 270, 1270, 330,
                    12, 12,
                    al_map_rgb(12, 25, 42)
                );

                al_draw_rounded_rectangle(
                    650, 270, 1270, 330,
                    12, 12, cyan, 2.0f
                );

                al_draw_text(
                    font, cyan,
                    LARGURA / 2, 280,
                    ALLEGRO_ALIGN_CENTRE,
                    "[ TAB ] COMPUTADOR DE BORDO"
                );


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

                // Desenhar efeitos de explosao
                desenhar_inimigos(inimigos, bitmap_Inimigo, frameAtualIni, totalFramesIni, font);
                desenhar_projeteis(projeteis);
                desenhar_projeteis_inimigos(projeteisInimigos);
                desenhar_particulas(particulas);

                if (computador_aberto && !game_over)
                {
                    desenhar_computador_bordo(
                        font,
                        question,
                        scratchpad,
                        lives,
                        score,
                        nivel,
                        calor_arma,
                        mostrar_dica
                    );
                }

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

    liberar_bitmap(&bitmap_Tela1);
    liberar_bitmap(&bitmap_Asteroide);
    liberar_bitmap(&bitmap_Inimigo);
    liberar_bitmap(&bitmap_Jogador);
    if (font) al_destroy_font(font);

    al_destroy_timer(timer);
    al_destroy_event_queue(fila);
    al_destroy_display(janela);

    return 0;
}
