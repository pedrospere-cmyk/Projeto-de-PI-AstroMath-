#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <errno.h>
#include "audio.h"
#include "ranking.h"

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

#define SHIP_NOSE_X 230.0f
#define SHIP_RADIUS 50.0f
#define INVULNERABILITY_TIME 120
#define MAX_ASTEROIDES 3
#define MAX_ITENS 8
#define TEMPO_ITEM 600
#define VIDAS_MAXIMAS 3
#define MAX_PARTICULAS 150
#define MAX_ESTRELAS 200
#define FRAMES_SPRITE 4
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
#define MAX_FASES 5
#define VIDA_BOSS 100
#define RAIO_BOSS 100.0f
#define VELOCIDADE_BOSS 1.5f
#define TEMPO_VULNERAVEL 300
#define COOLDOWN_BOSS 180
#define ACERTOS_POR_FASE 5
#define TEMPO_TRANSICAO 180
#define PONTOS_POR_NIVEL 500
#define PENALIDADE_ERRO 25
#define AUMENTO_VELOCIDADE 0.2f

// Estrutura do asteroide
typedef struct {
    float x;
    float y;
    float raio;
    float velocidade;
    bool especial;
} Asteroid;

typedef enum { ITEM_VIDA, ITEM_RESFRIAMENTO, ITEM_PONTOS } TipoItem;

typedef struct {
    float x;
    float y;
    int tempo;
    TipoItem tipo;
    bool ativo;
} Item;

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
    float velocidade;
    float raio;

    int vida;
    int vida_maxima;
    int cooldown;
    int tempo_vulneravel;
    int resposta_correta;
    int fase;
    float direcao_y;
    char desafio[128];

    bool ativo;
    bool escudo_ativo;

} Boss;

typedef enum {
    COMBATE_NORMAL,
    ENTRADA_BOSS,
    COMBATE_BOSS

} EstadoCombate;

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

static void desenhar_estrelas(
    Estrela estrelas[],
    int fase_atual)
{
    // Paleta de cores das cinco fases
    static const unsigned char cores[5][3][3] = {
        // Fase 1 - Orbita terrestre
        {
            { 100, 110, 130 },
            { 170, 190, 220 },
            { 240, 245, 255 }
        },

        // Fase 2 - Cinturao de asteroides
        {
            { 130, 90, 50 },
            { 220, 160, 80 },
            { 255, 225, 160 }
        },

        // Fase 3 - Nebulosa
        {
            { 100, 60, 150 },
            { 180, 100, 230 },
            { 255, 190, 255 }
        },

        // Fase 4 - Galaxia desconhecida
        {
            { 40, 100, 150 },
            { 70, 190, 230 },
            { 160, 255, 255 }
        },

        // Fase 5 - Buraco negro
        {
            { 130, 30, 40 },
            { 230, 70, 50 },
            { 255, 210, 130 }
        }
    };

    // Evitar acesso fora dos limites do vetor
    if (fase_atual < 1 || fase_atual > MAX_FASES)
    {
        fase_atual = 1;
    }

    int indice = fase_atual - 1;

    ALLEGRO_COLOR paleta[3];

    // Preparar as tres cores da fase
    for (int i = 0; i < 3; i++)
    {
        paleta[i] = al_map_rgb(
            cores[indice][i][0],
            cores[indice][i][1],
            cores[indice][i][2]
        );
    }

    // Fundo preto
    al_clear_to_color(al_map_rgb(0, 0, 0));

    // Desenhar todas as estrelas
    for (int i = 0; i < MAX_ESTRELAS; i++)
    {
        int camada = i % 3;

        al_draw_line(
            estrelas[i].x,
            estrelas[i].y,
            estrelas[i].x + estrelas[i].comprimento,
            estrelas[i].y,
            paleta[camada],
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
        asteroides[i].especial = random_between(1, 5) == 1;
    }
}

// Itens sao limitados para manter o uso de memoria previsivel.
static void reset_itens(Item itens[])
{
    memset(itens, 0, sizeof(Item) * MAX_ITENS);
}

static void criar_item(Item itens[], float x, float y)
{
    for (int i = 0; i < MAX_ITENS; i++)
    {
        if (!itens[i].ativo)
        {
            itens[i].x = x;
            itens[i].y = y;
            itens[i].tempo = TEMPO_ITEM;
            itens[i].tipo = (TipoItem)random_between(0, 2);
            itens[i].ativo = true;
            break;
        }
    }
}

static const char* aplicar_item(TipoItem tipo, int* vidas, int* pontos,
    float* calor, bool* superaquecida)
{
    if (tipo == ITEM_VIDA)
    {
        if (*vidas < VIDAS_MAXIMAS)
        {
            (*vidas)++;
            return "ITEM: +1 VIDA";
        }
        *pontos += 100;
        return "VIDAS CHEIAS: +100 PONTOS";
    }
    if (tipo == ITEM_RESFRIAMENTO)
    {
        *calor = 0.0f;
        *superaquecida = false;
        return "ITEM: ARMA RESFRIADA";
    }
    *pontos += 150;
    return "ITEM: +150 PONTOS";
}

// Cria particulas de explosao.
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
            projeteis[i].x += VELOCIDADE_PROJETIL;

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
    int frameAtualIni,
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
                    al_get_bitmap_width(bitmap_Inimigo) / FRAMES_SPRITE;

                int alturaFrame =
                    al_get_bitmap_height(bitmap_Inimigo);

                float escala = 130.0f / larguraFrame;

                int frameIndividual = (frameAtualIni + i) % FRAMES_SPRITE;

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

// ============================
// CAMPANHA E QUESTOES
// ============================

static void inicializar_boss(Boss* boss, int fase)
{
    if (fase < 1 || fase > MAX_FASES)
        fase = 1;
    boss->x = LARGURA + RAIO_BOSS;
    boss->y = ALTURA / 2.0f;

    boss->velocidade = VELOCIDADE_BOSS;
    boss->raio = RAIO_BOSS;

    boss->fase = fase;
    boss->direcao_y = 1.0f;
    boss->vida_maxima = VIDA_BOSS + (fase - 1) * 20;
    boss->vida = boss->vida_maxima;

    boss->cooldown = COOLDOWN_BOSS;
    boss->tempo_vulneravel = 0;

    boss->escudo_ativo = true;
    boss->ativo = true;
}

// Move o chefe ate o destino e informa quando a entrada terminou.
static bool atualizar_boss(Boss* boss)
{
    if (!boss->ativo)
        return false;

    const float destino_x = LARGURA - 300.0f;
    if (boss->x > destino_x)
    {
        boss->x -= boss->velocidade;
        if (boss->x < destino_x)
            boss->x = destino_x;
    }

    return boss->x <= destino_x;
}

static void atacar_boss(
    Boss* boss,
    ProjetilInimigo projeteisInimigos[],
    float ship_x,
    float ship_y)
{
    if (!boss->ativo)
        return;

    // Alguns chefes patrulham na vertical durante a batalha.
    if (boss->fase == 2 || boss->fase >= 4)
    {
        float velocidade_y = boss->fase == 2 ? 0.8f : (boss->fase == 4 ? 1.0f : 1.3f);
        boss->y += boss->direcao_y * velocidade_y;
        if (boss->y >= 800.0f) { boss->y = 800.0f; boss->direcao_y = -1.0f; }
        if (boss->y <= 340.0f) { boss->y = 340.0f; boss->direcao_y = 1.0f; }
    }

    if (boss->cooldown > 0)
    {
        boss->cooldown--;
    }

    if (boss->cooldown <= 0)
    {
        disparar_projetil_inimigo(
            projeteisInimigos,
            boss->x - boss->raio,
            boss->y,
            ship_x,
            ship_y
        );

        // A partir da terceira fase, tiros adicionais formam um leque.
        if (boss->fase >= 3)
            disparar_projetil_inimigo(projeteisInimigos, boss->x - boss->raio,
                boss->y, ship_x, ship_y - 180.0f);
        if (boss->fase >= 4)
            disparar_projetil_inimigo(projeteisInimigos, boss->x - boss->raio,
                boss->y, ship_x, ship_y + 180.0f);

        boss->cooldown = COOLDOWN_BOSS - (boss->fase - 1) * 15;
    }
}

static void desenhar_boss(const Boss* boss, ALLEGRO_FONT* font,
    ALLEGRO_BITMAP* sprite, int frame)
{
    if (!boss->ativo)
        return;

    float x = boss->x;
    float y = boss->y;
    float raio = boss->raio;
    const char* nomes[MAX_FASES] = { "ORBITA", "COMETA", "NEBULOSA", "PULSAR", "SUPERNOVA" };
    ALLEGRO_COLOR cores[MAX_FASES] = {
        al_map_rgb(255, 80, 80), al_map_rgb(255, 180, 60),
        al_map_rgb(190, 100, 255), al_map_rgb(70, 220, 200),
        al_map_rgb(255, 100, 180)
    };
    int indice = boss->fase >= 1 && boss->fase <= MAX_FASES ? boss->fase - 1 : 0;

    if (sprite)
    {
        int largura = al_get_bitmap_width(sprite) / FRAMES_SPRITE;
        int altura = al_get_bitmap_height(sprite);
        al_draw_scaled_bitmap(sprite, frame * largura, 0, largura, altura,
            x - raio, y - raio, raio * 2.0f, raio * 2.0f, 0);
    }
    else
    {
        // Desenho alternativo quando a imagem nao estiver disponivel.
        al_draw_filled_circle(x, y, raio, al_map_rgb(45, 55, 80));
        al_draw_circle(x, y, raio, al_map_rgb(150, 170, 200), 4.0f);
        al_draw_filled_circle(x, y, 30.0f, cores[indice]);
    }

    // Escudo de protecao
    if (boss->escudo_ativo)
    {
        al_draw_circle(
            x, y, raio + 15.0f,
            al_map_rgb(70, 220, 255),
            5.0f
        );
    }

    // Proporcao da vida restante
    float proporcao_vida = 0.0f;

    if (boss->vida_maxima > 0)
    {
        proporcao_vida =
            (float)boss->vida / boss->vida_maxima;
    }

    // Fundo da barra de vida
    al_draw_filled_rectangle(
        560, 360, 1360, 380,
        al_map_rgb(60, 20, 30)
    );

    // Vida restante
    al_draw_filled_rectangle(
        560, 360,
        560 + 800.0f * proporcao_vida, 380,
        al_map_rgb(255, 60, 60)
    );

    // Texto da vida
    al_draw_textf(
        font,
        al_map_rgb(255, 255, 255),
        LARGURA / 2, 390,
        ALLEGRO_ALIGN_CENTRE,
        "%s: %d / %d",
        nomes[indice], boss->vida, boss->vida_maxima
    );
    // Barra de tempo de vulnerabilidade
    if (!boss->escudo_ativo)
    {
        float proporcao_tempo =
            (float)boss->tempo_vulneravel / TEMPO_VULNERAVEL;

        // Fundo da barra
        al_draw_filled_rectangle(
            660, 445, 1260, 460,
            al_map_rgb(45, 45, 60)
        );

        // Tempo restante
        al_draw_filled_rectangle(
            660, 445,
            660 + 600.0f * proporcao_tempo, 460,
            al_map_rgb(255, 190, 40)
        );

        // Contagem regressiva
        al_draw_textf(
            font,
            al_map_rgb(255, 190, 40),
            LARGURA / 2, 470,
            ALLEGRO_ALIGN_CENTRE,
            "VULNERAVEL: %.1f s",
            boss->tempo_vulneravel / 60.0f
        );
    }
}

static int quantidade_asteroides(int fase)
{
    switch (fase)
    {
    case 1: return 1;
    case 2: return 3;
    case 3: return 2;
    case 4: return 3;
    case 5: return 3;

    default: return 1;
    }
}

static const char* nome_fase(int fase)
{
    switch (fase)
    {
    case 1: return "ORBITA TERRESTRE";
    case 2: return "CINTURAO DE ASTEROIDES";
    case 3: return "NEBULOSA";
    case 4: return "GALAXIA DESCONHECIDA";
    case 5: return "BURACO NEGRO";
    default: return "";
    }
}

// Cada fase sorteia apenas questoes do seu conteudo.
static int question_result(char question[128], int fase)
{
    switch (fase)
    {
    case 1: {
        int a = random_between(2, 20);
        int b = random_between(2, 12);

        switch (random_between(0, 3))
        {
        case 0:
            snprintf(question, 128, "Calcule: %d + %d", a, b);
            return a + b;
        case 1:
            snprintf(question, 128, "Calcule: %d - %d", a, b);
            return a - b;
        case 2:
            snprintf(question, 128, "Calcule: %d * %d", a, b);
            return a * b;
        default:
            // Divisao com resultado inteiro.
            snprintf(question, 128, "Calcule: %d / %d", a * b, b);
            return a;
        }
    }
    case 2: {
        int a = random_between(2, 9);
        int x = random_between(-5, 12);
        int b = random_between(-12, 18);
        snprintf(question, 128, "Resolva: %dx %+d = %d (x = ?)",
            a, b, a * x + b);
        return x;
    }
    case 3: {
        const int porcentagens[] = { 10, 20, 25, 50 };
        int p = porcentagens[random_between(0, 3)];
        int base = random_between(4, 20) * (100 / p);
        snprintf(question, 128, "Quanto e %d%% de %d?", p, base);
        return p * base / 100;
    }
    case 4: {
        if (random_between(0, 1) == 0)
        {
            int raiz = random_between(2, 15);
            snprintf(question, 128,
                "Se x^2 = %d e x > 0, quanto vale x?", raiz * raiz);
            return raiz;
        }
        int base = random_between(2, 9);
        int expoente = random_between(2, 3);
        snprintf(question, 128, "Calcule: %d^%d", base, expoente);
        return expoente == 2 ? base * base : base * base * base;
    }
    case 5:
    default: {
        int r1 = random_between(-5, 8);
        int r2;
        do {
            r2 = random_between(-5, 8);
        } while (r2 == r1);

        snprintf(question, 128,
            "Resolva: x^2 %+d x %+d = 0 (maior raiz)",
            -(r1 + r2), r1 * r2);
        return r1 > r2 ? r1 : r2;
    }
    }
}

static void gerar_desafio_boss(Boss* boss, int fase)
{
    boss->resposta_correta =
        question_result(boss->desafio, fase);
}

static bool validar_resposta_boss(
    const Boss* boss,
    const char* resposta)
{
    char* fim;

    if (boss->desafio[0] == '\0')
        return false;

    errno = 0;
    long valor = strtol(resposta, &fim, 10);

    // Verificar se algum numero foi encontrado
    if (fim == resposta || errno == ERANGE)
        return false;

    // Ignorar espacos no final
    while (*fim == ' ')
        fim++;

    // Rejeitar caracteres invalidos
    if (*fim != '\0')
        return false;

    return valor == boss->resposta_correta;
}

static bool atualizar_escudo_boss(Boss* boss, int fase)
{
    if (!boss->ativo || boss->escudo_ativo)
        return false;

    if (boss->tempo_vulneravel > 0)
    {
        boss->tempo_vulneravel--;
    }

    if (boss->tempo_vulneravel == 0)
    {
        boss->escudo_ativo = true;

        gerar_desafio_boss(boss, fase);

        return true;
    }

    return false;
}

// As alternativas ficam diretamente nas naves; nao existe vetor duplicado.
static void new_question(char question[128], int fase, Inimigo inimigos[])
{
    int resultado = question_result(question, fase);
    int correta = random_between(0, MAX_INIMIGOS - 1);

    for (int i = 0; i < MAX_INIMIGOS; i++)
    {
        inimigos[i].resposta_correta = (i == correta);

        if (i == correta)
        {
            inimigos[i].resposta = resultado;
            continue;
        }

        int candidato;
        bool repetido;
        do {
            int offset = random_between(1, 12);
            candidato = resultado + (rand() % 2 ? offset : -offset);
            repetido = (candidato == resultado);
            for (int j = 0; j < i; j++)
            {
                if (inimigos[j].resposta == candidato)
                    repetido = true;
            }
        } while (repetido);

        inimigos[i].resposta = candidato;
    }
}

// Retorna true quando o objetivo de acertos da fase foi atingido.
static bool registrar_acerto(int* acertos)
{
    if (*acertos < ACERTOS_POR_FASE)
    {
        (*acertos)++;
    }

    return *acertos == ACERTOS_POR_FASE;
}
static const char* obter_dica(const char* question, int fase)
{
    switch (fase)
    {
    case 1:
        return "Observe a operacao e calcule os dois valores.";
    case 2:
        return "Isole o termo com x e divida pelo coeficiente.";
    case 3:
        return "Multiplique pela porcentagem e divida por 100.";
    case 4:
        if (strstr(question, "x^2") != NULL)
            return "Calcule a raiz quadrada positiva.";
        return "Multiplique a base por ela mesma, conforme o expoente.";
    case 5:
        return "Calcule o delta, use Bhaskara e escolha a maior raiz.";
    default:
        return "";
    }
}

static void desenhar_computador_bordo(
    ALLEGRO_FONT* font,
    const char* question,
    const char* scratchpad,
    int lives,
    int score,
    int nivel,
    float calor_arma,
    bool mostrar_dica,
    int fase_atual,
    bool desafio_boss,
    bool erro_resposta_boss)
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
        desafio_boss ? "DIGITE O RESULTADO FINAL" : "TERMINAL DE CALCULOS"
    );

    if (desafio_boss && erro_resposta_boss)
    {
        al_draw_text(font, al_map_rgb(255, 80, 90),
            LARGURA / 2, 465, ALLEGRO_ALIGN_CENTRE,
            "RESPOSTA INCORRETA. TENTE NOVAMENTE!");
    }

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
            obter_dica(question, fase_atual)
        );
    }

    // Instrucoes do terminal
    al_draw_text(
        font, white,
        LARGURA / 2, 600,
        ALLEGRO_ALIGN_CENTRE,
        desafio_boss ? "ENTER - RESPONDER | C - LIMPAR | H - DICA" :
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

static bool sprite_animado_valido(ALLEGRO_BITMAP* sprite)
{
    return sprite && al_get_bitmap_width(sprite) >= FRAMES_SPRITE &&
        al_get_bitmap_width(sprite) % FRAMES_SPRITE == 0 &&
        al_get_bitmap_height(sprite) > 0;
}

// Apenas o sprite do chefao atual fica carregado em memoria.
static ALLEGRO_BITMAP* carregar_sprite_boss(int fase)
{
    char caminho[32];
    ALLEGRO_BITMAP* sprite;
    if (fase < 1 || fase > MAX_FASES) return NULL;
    snprintf(caminho, sizeof(caminho), "boss%d.png", fase);
    sprite = al_load_bitmap(caminho);
    if (sprite && !sprite_animado_valido(sprite))
        liberar_bitmap(&sprite);
    if (!sprite)
        printf("AVISO: %s ausente ou invalido; usando chefao alternativo.\n", caminho);
    return sprite;
}

// Carrega somente as texturas utilizadas durante a partida.
static bool carregar_texturas_jogo(
    ALLEGRO_BITMAP** jogador,
    ALLEGRO_BITMAP** asteroide,
    ALLEGRO_BITMAP** inimigo)
{
    *jogador = al_load_bitmap("jogador.png");
    if (!*jogador)
        printf("AVISO: jogador.png ausente; usando desenho alternativo.\n");

    *asteroide = al_load_bitmap("asteroide.png");
    *inimigo = al_load_bitmap("inimigo.png");

    // A largura deve conter exatamente quatro quadros de mesmo tamanho.
    if (*jogador && !sprite_animado_valido(*jogador))
        liberar_bitmap(jogador);
    if (*asteroide && !sprite_animado_valido(*asteroide))
        liberar_bitmap(asteroide);
    if (*inimigo && !sprite_animado_valido(*inimigo))
        liberar_bitmap(inimigo);

    if (!*jogador)
        printf("AVISO: sprite do jogador indisponivel; usando forma alternativa.\n");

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
    ALLEGRO_BITMAP* bitmap_Boss = NULL;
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

    // Variaveis da animacao dos asteroides
    int frameAtualAst = 0;
    int contadorAnimacaoAst = 0;

    // Variaveis da animacao dos inimigos 

    int frameAtualIni = 0;
    int contadorAnimacaoIni = 0;
    int frameAtualBoss = 0;
    int contadorAnimacaoBoss = 0;

    // Variaveis do Jogo (Fase)
    Particula particulas[MAX_PARTICULAS] = { 0 };
    Estrela estrelas[MAX_ESTRELAS] = { 0 };
    Projetil projeteis[MAX_PROJETEIS] = { 0 };
    Item itens[MAX_ITENS] = { 0 };
    Inimigo inimigos[MAX_INIMIGOS] = { 0 };
    Boss boss = { 0 };
    EstadoCombate estado_combate = COMBATE_NORMAL;
    ProjetilInimigo projeteisInimigos[MAX_PROJETEIS_INIMIGOS] = { 0 };
    int contador_spawn = 0;

    int feedback_timer = 0;
    bool feedback_correto = false;
    int tempo_feedback_item = 0;
    const char* mensagem_item = "";
    bool computador_aberto = false;
    bool pausado = false;
    bool mostrar_dica = false;
    bool erro_resposta_boss = false;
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
    int score = 0, lives = 3;
    Ranking ranking = { 0 };
    ALLEGRO_PATH* caminho_ranking = NULL;
    bool ranking_disponivel = false;
    bool resultado_registrado = false;

    float ship_x = SHIP_NOSE_X;
    float ship_y = ALTURA / 2.0f;

    bool game_over = false;
    int invulnerabilidade = 0;
    int nivel = 1;

    // Sistema de campanha
    int fase_atual = 1;
    int acertos_fase = 0;
    bool campanha_concluida = false;
    int transicao_timer = 0;
    bool avancou_fase = false;

    float multiplicador_velocidade = 1.0f;

    // =================================
    // INICIALIZACAO DO ALLEGRO
    // =================================

    if (!al_init())
    {
        printf("Erro ao inicializar Allegro!\n");
        return -1;
    }

    if (!audio_iniciar())
        printf("AVISO: audio indisponivel; continuando sem som.\n");

    al_set_app_name("AstroMath");
    caminho_ranking = al_get_standard_path(ALLEGRO_USER_DATA_PATH);
    if (caminho_ranking && al_make_directory(al_path_cstr(caminho_ranking, ALLEGRO_NATIVE_PATH_SEP)))
    {
        al_set_path_filename(caminho_ranking, "ranking.txt");
        ranking_disponivel = ranking_carregar(&ranking, al_path_cstr(caminho_ranking, ALLEGRO_NATIVE_PATH_SEP));
    }
    if (!ranking_disponivel)
        printf("AVISO: ranking indisponivel ou invalido.\n");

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

    if (!al_install_mouse() || !al_install_keyboard())
    {
        printf("Erro ao inicializar mouse ou teclado!\n");
        return -1;
    }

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
        printf("AVISO: menu.png ausente; usando menu alternativo.\n");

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

    al_start_timer(timer);

    // =================================
    // LOOP PRINCIPAL
    // =================================
    int frames = 0;
    double tempoAnterior = al_get_time();

    while (executando)
    {
        bool reiniciar_partida = false;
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
                reiniciar_partida = true;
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
                if (key == ALLEGRO_KEY_P && !game_over && !campanha_concluida)
                {
                    pausado = !pausado;
                    memset(keys, 0, sizeof(keys));
                    redesenhar = true;
                }
                // Nao acumular comandos de combate durante a transicao.
                if (!pausado && transicao_timer == 0 && estado_combate != ENTRADA_BOSS)
                    keys[key] = true;

                // Abrir ou fechar o computador de bordo
                if (key == ALLEGRO_KEY_TAB && !game_over && !campanha_concluida &&
                    transicao_timer == 0 && estado_combate != ENTRADA_BOSS)
                {
                    computador_aberto = !computador_aberto;
                    mostrar_dica = false;
                    erro_resposta_boss = false;
                    memset(keys, 0, sizeof(keys));
                    redesenhar = true;

                }

                // Mostrar ou ocultar dica matematica
                if (key == ALLEGRO_KEY_H &&
                    computador_aberto && !game_over && !campanha_concluida)
                {
                    mostrar_dica = !mostrar_dica;

                    redesenhar = true;
                }

                if ((game_over || campanha_concluida) && key == ALLEGRO_KEY_R)
                    reiniciar_partida = true;
            }

            if (evento.type == ALLEGRO_EVENT_KEY_UP) {
                keys[evento.keyboard.keycode] = false;
            }

            if (evento.type == ALLEGRO_EVENT_KEY_CHAR &&
                !game_over && !campanha_concluida && computador_aberto)
            {
                int key = evento.keyboard.keycode;
                int character = evento.keyboard.unichar;

                // Validar resposta do desafio do chefao
                if ((key == ALLEGRO_KEY_ENTER || key == ALLEGRO_KEY_PAD_ENTER) &&
                    estado_combate == COMBATE_BOSS &&
                    boss.ativo &&
                    boss.escudo_ativo)
                {
                    if (validar_resposta_boss(&boss, scratchpad))
                    {
                        audio_tocar(SOM_ACERTO);
                        erro_resposta_boss = false;
                        boss.escudo_ativo = false;

                        boss.tempo_vulneravel = TEMPO_VULNERAVEL;

                        computador_aberto = false;
                        mostrar_dica = false;

                        memset(keys, 0, sizeof(keys));

                        printf("ESCUDO DESATIVADO!\n");
                    }
                    else
                    {
                        erro_resposta_boss = true;
                        printf("RESPOSTA INCORRETA!\n");
                    }

                    scratch_length = 0;
                    scratchpad[0] = '\0';
                }

                // Apagar o ultimo caractere
                else if (key == ALLEGRO_KEY_BACKSPACE)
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
                    strchr("0123456789+-*/%=xX().,^ ", character)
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
            if (telaAtual == CONFIGURACOES)
            {
                if (evento.keyboard.keycode == ALLEGRO_KEY_LEFT)
                    audio_definir_volume(audio_obter_volume() - 0.1f);
                if (evento.keyboard.keycode == ALLEGRO_KEY_RIGHT)
                    audio_definir_volume(audio_obter_volume() + 0.1f);
                redesenhar = true;
            }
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
                            printf("AVISO: usando menu alternativo.\n");

                        liberar_bitmap(&bitmap_Jogador);
                        liberar_bitmap(&bitmap_Asteroide);
                        liberar_bitmap(&bitmap_Inimigo);
                        liberar_bitmap(&bitmap_Boss);
                        computador_aberto = false;
                        pausado = false;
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

        // Reinicializacao compartilhada pelo botao Jogar e pela tecla R.
        if (reiniciar_partida)
        {
            liberar_bitmap(&bitmap_Boss);
            frameAtualBoss = 0;
            contadorAnimacaoBoss = 0;
            resultado_registrado = false;
            memset(&boss, 0, sizeof(boss));
            estado_combate = COMBATE_NORMAL;
            memset(keys, 0, sizeof(keys));

            score = 0;
            lives = 3;
            game_over = false;
            campanha_concluida = false;
            avancou_fase = false;
            transicao_timer = 0;
            invulnerabilidade = 0;
            nivel = 1;
            fase_atual = 1;
            acertos_fase = 0;
            multiplicador_velocidade = 1.0f;

            // Reiniciar a nave
            ship_x = SHIP_NOSE_X;
            ship_y = ALTURA / 2.0f;

            // Reiniciar o asteroide
            reset_asteroides(asteroides);
            reset_itens(itens);
            reset_particulas(particulas);
            reset_projeteis(projeteis);
            reset_inimigos(inimigos);
            reset_projeteis_inimigos(projeteisInimigos);

            feedback_timer = 0;
            tempo_feedback_item = 0;
            mensagem_item = "";
            feedback_correto = false;
            computador_aberto = false;
            pausado = false;
            mostrar_dica = false;
            erro_resposta_boss = false;
            contador_spawn = 0;
            cooldown_tiro = 0;
            calor_arma = 0.0f;
            superaquecida = false;

            scratch_length = 0;
            scratchpad[0] = '\0';
            new_question(question, fase_atual, inimigos);
            redesenhar = true;
        }
        // Atualizacao do timer
        if (evento.type == ALLEGRO_EVENT_TIMER)
        {
            redesenhar = true;

            if (telaAtual == JOGO && !pausado && transicao_timer > 0)
            {
                transicao_timer--;
            }

            // Atualizar animacao da nave (idle) a cada 8 ticks

            if (telaAtual == JOGO && !pausado && !computador_aberto && !campanha_concluida) {

                if (!game_over && boss.ativo && ++contadorAnimacaoBoss >= 8)
                {
                    frameAtualBoss = (frameAtualBoss + 1) % FRAMES_SPRITE;
                    contadorAnimacaoBoss = 0;
                }

                atualizar_particulas(particulas);
                atualizar_estrelas(estrelas, multiplicador_velocidade);
                if (transicao_timer == 0 && !game_over && estado_combate != ENTRADA_BOSS)
                {
                    atualizar_projeteis(projeteis);
                    atualizar_projeteis_inimigos(projeteisInimigos);
                }

                contadorAnimacaoIni++;

                if (contadorAnimacaoIni >= 6)
                {
                    frameAtualIni = (frameAtualIni + 1) % FRAMES_SPRITE;
                    contadorAnimacaoIni = 0;
                }

                contadorAnimacaoAst++;

                if (contadorAnimacaoAst >= 6)
                {
                    frameAtualAst = (frameAtualAst + 1) % FRAMES_SPRITE;
                    contadorAnimacaoAst = 0;
                }

                contadorAnimacao++;
                if (contadorAnimacao >= 8) {
                    frameAtual = (frameAtual + 1) % FRAMES_SPRITE;
                    contadorAnimacao = 0;
                }
            }

            // Durante a entrada, apenas o chefe se move; o combate fica suspenso.
            if (telaAtual == JOGO && !game_over && !campanha_concluida &&
                !pausado && !computador_aberto && transicao_timer == 0 && estado_combate == ENTRADA_BOSS)
            {
                if (atualizar_boss(&boss))
                {
                    estado_combate = COMBATE_BOSS;
                    memset(keys, 0, sizeof(keys));
                }
            }
            else if (telaAtual == JOGO && !game_over &&
                !campanha_concluida && !pausado && !computador_aberto && transicao_timer == 0)
            {
                if (estado_combate == COMBATE_NORMAL && !existem_inimigos_ativos(inimigos))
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

                // Ataques e escudo do chefao
                if (estado_combate == COMBATE_BOSS)
                {
                    atacar_boss(
                        &boss,
                        projeteisInimigos,
                        ship_x,
                        ship_y
                    );

                    // Atualizar o escudo
                    if (atualizar_escudo_boss(&boss, fase_atual))
                    {
                        scratch_length = 0;
                        scratchpad[0] = '\0';

                        mostrar_dica = false;
                        erro_resposta_boss = false;

                        printf("ESCUDO REGENERADO!\n");
                    }
                }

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
                if (tempo_feedback_item > 0)
                    tempo_feedback_item--;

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
                    audio_tocar(SOM_TIRO);

                    cooldown_tiro = COOLDOWN_TIRO;

                    calor_arma += CALOR_POR_TIRO;

                    if (calor_arma >= CALOR_MAXIMO)
                    {
                        calor_arma = CALOR_MAXIMO;
                        superaquecida = true;
                    }
                }

                // Movimentacao do asteroide
                int asteroides_ativos = estado_combate == COMBATE_NORMAL
                    ? quantidade_asteroides(fase_atual) : 0;
                for (int i = 0; i < asteroides_ativos; ++i)
                {
                    asteroides[i].x -= asteroides[i].velocidade * multiplicador_velocidade;

                    if (asteroides[i].x + asteroides[i].raio < 0)
                    {
                        asteroides[i].x = LARGURA + asteroides[i].raio;
                        asteroides[i].y = random_between(420, 850);
                        asteroides[i].especial = random_between(1, 5) == 1;
                    }
                }
                // Colisao com todos os asteroides

                for (int i = 0; i < MAX_PROJETEIS; i++)
                {
                    if (projeteis[i].ativo)
                    {
                        for (int j = 0; j < asteroides_ativos; j++)
                        {
                            float dx = projeteis[i].x - asteroides[j].x;
                            float dy = projeteis[i].y - asteroides[j].y;

                            float raio = asteroides[j].raio;

                            if (dx * dx + dy * dy <= raio * raio)
                            {
                                projeteis[i].ativo = false;
                                if (asteroides[j].especial)
                                {
                                    score += 50;
                                    criar_item(itens, asteroides[j].x, asteroides[j].y);
                                }

                                criar_explosao(particulas,
                                    asteroides[j].x,
                                    asteroides[j].y);

                                asteroides[j].x = LARGURA + asteroides[j].raio;
                                asteroides[j].y = random_between(420, 850);
                                asteroides[j].especial = random_between(1, 5) == 1;

                                break;
                            }
                        }
                    }
                }

                // Os itens flutuam para a esquerda e somem apos dez segundos.
                for (int i = 0; i < MAX_ITENS; i++)
                {
                    if (!itens[i].ativo) continue;
                    itens[i].x -= 2.5f;
                    itens[i].tempo--;
                    if (itens[i].tempo <= 0 || itens[i].x < -20.0f)
                    {
                        itens[i].ativo = false;
                        continue;
                    }
                    float dx = itens[i].x - ship_x;
                    float dy = itens[i].y - ship_y;
                    float alcance = SHIP_RADIUS + 20.0f;
                    if (dx * dx + dy * dy <= alcance * alcance)
                    {
                        mensagem_item = aplicar_item(itens[i].tipo, &lives, &score,
                            &calor_arma, &superaquecida);
                        itens[i].ativo = false;
                        tempo_feedback_item = 180;
                        audio_tocar(SOM_ACERTO);
                    }
                }

                // O escudo bloqueia disparos; sem ele, o chefao recebe dano.
                if (estado_combate == COMBATE_BOSS && boss.ativo)
                {
                    for (int i = 0; i < MAX_PROJETEIS; i++)
                    {
                        if (!projeteis[i].ativo) continue;
                        float dx = projeteis[i].x - boss.x;
                        float dy = projeteis[i].y - boss.y;
                        float raio = boss.raio + (boss.escudo_ativo ? 15.0f : 0.0f);
                        if (dx * dx + dy * dy > raio * raio) continue;

                        projeteis[i].ativo = false;
                        if (!boss.escudo_ativo)
                        {
                            boss.vida -= 10;
                            audio_tocar(SOM_IMPACTO);
                            criar_explosao(particulas, projeteis[i].x, projeteis[i].y);
                            if (boss.vida <= 0)
                            {
                                boss.vida = 0;
                                boss.ativo = false;
                                liberar_bitmap(&bitmap_Boss);
                                score += 500;
                                reset_projeteis(projeteis);
                                reset_projeteis_inimigos(projeteisInimigos);
                                if (fase_atual == MAX_FASES)
                                {
                                    campanha_concluida = true;
                                    audio_tocar(SOM_VITORIA);
                                }
                                else
                                {
                                    fase_atual++;
                                    acertos_fase = 0;
                                    estado_combate = COMBATE_NORMAL;
                                    transicao_timer = TEMPO_TRANSICAO;
                                    contador_spawn = 0;
                                    reset_inimigos(inimigos);
                                    reset_asteroides(asteroides);
                                    new_question(question, fase_atual, inimigos);
                                }
                                memset(keys, 0, sizeof(keys));
                                break;
                            }
                        }
                    }
                }

                // Colisao dos projeteis com os inimigos comuns
                for (int i = 0; i < MAX_PROJETEIS && estado_combate == COMBATE_NORMAL; i++)
                {
                    if (projeteis[i].ativo)
                    {
                        for (int j = 0; j < MAX_INIMIGOS; j++)
                        {
                            if (inimigos[j].ativo)
                            {
                                float dx = projeteis[i].x - inimigos[j].x;
                                float dy = projeteis[i].y - inimigos[j].y;

                                float raio = inimigos[j].raio;

                                if (dx * dx + dy * dy <= raio * raio)
                                {
                                    projeteis[i].ativo = false;

                                    inimigos[j].vida--;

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
                                            audio_tocar(SOM_ACERTO);
                                            bool objetivo_concluido = registrar_acerto(&acertos_fase);

                                            feedback_timer = 180;
                                            feedback_correto = true;
                                            avancou_fase = false;

                                            printf("RESPOSTA CORRETA! Pontos: %d\n", score);
                                            reset_inimigos(inimigos);
                                            contador_spawn = 0;
                                            scratch_length = 0;
                                            scratchpad[0] = '\0';
                                            mostrar_dica = false;

                                            if (objetivo_concluido)
                                            {
                                                // Nao levar tiros do combate normal para o chefe.
                                                reset_projeteis(projeteis);
                                                reset_projeteis_inimigos(projeteisInimigos);
                                                reset_itens(itens);
                                                inicializar_boss(&boss, fase_atual);
                                                liberar_bitmap(&bitmap_Boss);
                                                al_stop_timer(timer);
                                                bitmap_Boss = carregar_sprite_boss(fase_atual);
                                                al_start_timer(timer);
                                                frameAtualBoss = 0;
                                                contadorAnimacaoBoss = 0;
                                                gerar_desafio_boss(&boss, fase_atual);
                                                estado_combate = ENTRADA_BOSS;
                                                memset(keys, 0, sizeof(keys));
                                                feedback_timer = 0;
                                                printf("CHEFAO DESBLOQUEADO!\n");
                                            }
                                            else
                                            {
                                                new_question(question, fase_atual, inimigos);
                                            }
                                        }
                                        else
                                        {
                                            score -= PENALIDADE_ERRO;
                                            audio_tocar(SOM_ERRO);
                                            feedback_timer = 180;
                                            feedback_correto = false;
                                            avancou_fase = false;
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

                for (int i = 0; i < asteroides_ativos && estado_combate == COMBATE_NORMAL &&
                    !game_over && !campanha_concluida && transicao_timer == 0; i++)
                {
                    float distanciaX = asteroides[i].x - ship_x;
                    float distanciaY = asteroides[i].y - ship_y;

                    float raio = SHIP_RADIUS + asteroides[i].raio;

                    if (invulnerabilidade == 0 &&
                        distanciaX * distanciaX + distanciaY * distanciaY <= raio * raio)
                    {
                        lives--;
                        audio_tocar(SOM_IMPACTO);

                        invulnerabilidade = INVULNERABILITY_TIME;

                        criar_explosao(particulas, ship_x, ship_y);

                        printf("COLISAO! Asteroide: %d | Vidas: %d\n",
                            i, lives);

                        asteroides[i].x = LARGURA + asteroides[i].raio;
                        asteroides[i].y = random_between(420, 850);
                        asteroides[i].especial = random_between(1, 5) == 1;

                        if (lives <= 0)
                        {
                            game_over = true;
                        }

                        break;
                    }
                }

                // Colisao dos projeteis inimigos com o jogador
                for (int i = 0; i < MAX_PROJETEIS_INIMIGOS &&
                    !game_over && !campanha_concluida && transicao_timer == 0 &&
                    estado_combate != ENTRADA_BOSS; i++)
                {
                    if (projeteisInimigos[i].ativo)
                    {
                        float dx = projeteisInimigos[i].x - ship_x;
                        float dy = projeteisInimigos[i].y - ship_y;

                        float raio = SHIP_RADIUS + 8.0f;

                        if (dx * dx + dy * dy <= raio * raio)
                        {
                            projeteisInimigos[i].ativo = false;

                            if (invulnerabilidade == 0 && !game_over)
                            {
                                lives--;
                                audio_tocar(SOM_IMPACTO);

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
                    if (game_over || campanha_concluida || transicao_timer > 0 ||
                        estado_combate != COMBATE_NORMAL)
                        break;

                    if (inimigos[i].ativo)
                    {
                        float dx = inimigos[i].x - ship_x;
                        float dy = inimigos[i].y - ship_y;

                        float raio = SHIP_RADIUS + inimigos[i].raio;

                        if (invulnerabilidade == 0 &&
                            dx * dx + dy * dy <= raio * raio)
                        {
                            lives--;
                            audio_tocar(SOM_IMPACTO);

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

        if ((game_over || campanha_concluida) && !resultado_registrado)
        {
            resultado_registrado = true;
            if (ranking_disponivel && !ranking_registrar(&ranking,
                al_path_cstr(caminho_ranking, ALLEGRO_NATIVE_PATH_SEP), score))
            {
                ranking_disponivel = false;
                printf("AVISO: nao foi possivel salvar o ranking.\n");
            }
        }

        if (redesenhar && al_is_event_queue_empty(fila))
        {
            redesenhar = false;

            // =================================
            // MENU PRINCIPAL
            // =================================

            if (telaAtual == MENU)
            {
                if (bitmap_Tela1) al_draw_scaled_bitmap(
                    bitmap_Tela1,
                    0, 0,
                    al_get_bitmap_width(bitmap_Tela1),
                    al_get_bitmap_height(bitmap_Tela1),
                    0, 0,
                    LARGURA, ALTURA,
                    0
                );
                else
                {
                    al_clear_to_color(al_map_rgb(8, 16, 40));
                    al_draw_text(font, al_map_rgb(100, 220, 255), LARGURA / 2, 300, ALLEGRO_ALIGN_CENTRE, "ASTROMATH");
                    al_draw_text(font, al_map_rgb(255, 255, 255), LARGURA / 2, 530, ALLEGRO_ALIGN_CENTRE, "JOGAR");
                    al_draw_text(font, al_map_rgb(255, 255, 255), LARGURA / 2, 630, ALLEGRO_ALIGN_CENTRE, "CONFIGURACOES");
                    al_draw_text(font, al_map_rgb(255, 255, 255), LARGURA / 2, 730, ALLEGRO_ALIGN_CENTRE, "RANKING");
                    al_draw_text(font, al_map_rgb(255, 255, 255), LARGURA / 2, 830, ALLEGRO_ALIGN_CENTRE, "SAIR");
                }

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
                desenhar_estrelas(estrelas, fase_atual);

                ALLEGRO_COLOR white = al_map_rgb(240, 245, 255);
                ALLEGRO_COLOR red = al_map_rgb(245, 65, 75);
                ALLEGRO_COLOR cyan = al_map_rgb(70, 220, 255);

                // Header HUD
                al_draw_textf(font, red, 55, 55, 0, "VIDAS: %d", lives);
                al_draw_textf(font, cyan, LARGURA - 55, 55, ALLEGRO_ALIGN_RIGHT, "PONTOS: %d", score);
                if (tempo_feedback_item > 0)
                    al_draw_text(font, al_map_rgb(255, 220, 100), 55, 215, 0, mensagem_item);
                al_draw_text(font, white, LARGURA / 2, 65, ALLEGRO_ALIGN_CENTRE, "ASTROMATH");
                const char* mensagem = question;
                if (estado_combate == ENTRADA_BOSS)
                    mensagem = "ATENCAO: CHEFAO SE APROXIMANDO!";
                else if (estado_combate == COMBATE_BOSS)
                    mensagem = boss.escudo_ativo
                    ? "ESCUDO ATIVO - TAB PARA DESBLOQUEAR"
                    : "CHEFAO VULNERAVEL!";
                al_draw_text(font, white, LARGURA / 2, 190, ALLEGRO_ALIGN_CENTRE, mensagem);
                al_draw_text(font, cyan, LARGURA / 2, 230,
                    ALLEGRO_ALIGN_CENTRE, nome_fase(fase_atual));
                al_draw_textf(font, cyan, LARGURA - 55, 100,
                    ALLEGRO_ALIGN_RIGHT, "NIVEL: %d", nivel);
                al_draw_textf(
                    font, cyan,
                    LARGURA - 55, 150,
                    ALLEGRO_ALIGN_RIGHT,
                    "FASE: %d/%d",
                    fase_atual, MAX_FASES
                );

                al_draw_textf(
                    font, white,
                    LARGURA - 55, 200,
                    ALLEGRO_ALIGN_RIGHT,
                    "ACERTOS: %d/%d",
                    acertos_fase, ACERTOS_POR_FASE
                );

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
                            avancou_fase ? "NOVA FASE! +100" : "RESPOSTA CORRETA! +100"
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

                al_draw_textf(font, cor_calor, 55, 105, 0,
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
                    al_draw_text(font, cor_calor, 375, 105, 0,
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
                    estado_combate == ENTRADA_BOSS ? "CHEFAO SE APROXIMANDO" :
                    "[ TAB ] COMPUTADOR DE BORDO"
                );


                // Desenhar somente os asteroides ativos do combate normal.
                int quantidade_visivel = estado_combate == COMBATE_NORMAL
                    ? quantidade_asteroides(fase_atual) : 0;
                for (int i = 0; i < quantidade_visivel; ++i)
                {
                    if (asteroides[i].especial)
                        al_draw_circle(asteroides[i].x, asteroides[i].y,
                            asteroides[i].raio + 8, al_map_rgb(255, 205, 60), 4);
                    if (bitmap_Asteroide)
                    {
                        int larguraFrameAst =
                            al_get_bitmap_width(bitmap_Asteroide) / FRAMES_SPRITE;
                        int alturaFrameAst = al_get_bitmap_height(bitmap_Asteroide);

                        float escala = (asteroides[i].raio * 2.0f) /
                            (larguraFrameAst * 0.60f);

                        float largura = larguraFrameAst * escala;
                        float altura = alturaFrameAst * escala;
                        int frameIndividual = (frameAtualAst + i) % FRAMES_SPRITE;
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

                // Vida = verde, resfriamento = azul e pontos = dourado.
                for (int i = 0; i < MAX_ITENS; i++)
                {
                    if (!itens[i].ativo) continue;
                    ALLEGRO_COLOR cor = itens[i].tipo == ITEM_VIDA
                        ? al_map_rgb(75, 230, 110)
                        : (itens[i].tipo == ITEM_RESFRIAMENTO
                            ? al_map_rgb(70, 190, 255) : al_map_rgb(255, 210, 55));
                    al_draw_filled_circle(itens[i].x, itens[i].y, 20.0f, cor);
                    al_draw_circle(itens[i].x, itens[i].y, 20.0f, al_map_rgb(255, 255, 255), 2.0f);
                    if (itens[i].tipo == ITEM_VIDA)
                    {
                        al_draw_line(itens[i].x - 9, itens[i].y, itens[i].x + 9, itens[i].y, al_map_rgb(15, 40, 35), 4);
                        al_draw_line(itens[i].x, itens[i].y - 9, itens[i].x, itens[i].y + 9, al_map_rgb(15, 40, 35), 4);
                    }
                    else if (itens[i].tipo == ITEM_RESFRIAMENTO)
                    {
                        al_draw_line(itens[i].x - 9, itens[i].y, itens[i].x + 9, itens[i].y, al_map_rgb(15, 40, 60), 3);
                        al_draw_line(itens[i].x, itens[i].y - 9, itens[i].x, itens[i].y + 9, al_map_rgb(15, 40, 60), 3);
                        al_draw_line(itens[i].x - 7, itens[i].y - 7, itens[i].x + 7, itens[i].y + 7, al_map_rgb(15, 40, 60), 2);
                    }
                    else
                        al_draw_filled_circle(itens[i].x, itens[i].y, 7, al_map_rgb(110, 70, 0));
                }

                // DESENHAR O JOGADOR
                if (game_over || campanha_concluida || invulnerabilidade == 0 ||
                    (invulnerabilidade / 10) % 2 == 0)
                {
                    if (bitmap_Jogador)
                    {
                    int larguraFrame = al_get_bitmap_width(bitmap_Jogador) / FRAMES_SPRITE;
                    int alturaFrame = al_get_bitmap_height(bitmap_Jogador);
                    al_draw_scaled_bitmap(
                        bitmap_Jogador,
                        frameAtual * larguraFrame, 0,
                        larguraFrame, alturaFrame,
                        ship_x - 82.5f,
                        ship_y - 110.0f,
                        165.0f, 220.0f,
                        0
                    );
                    }
                    else
                        al_draw_filled_triangle(ship_x + 45, ship_y, ship_x - 35, ship_y - 30,
                            ship_x - 35, ship_y + 30, al_map_rgb(90, 210, 255));

                }

                // Desenhar inimigos, projeteis e efeitos.
                if (estado_combate == COMBATE_NORMAL)
                    desenhar_inimigos(inimigos, bitmap_Inimigo, frameAtualIni, font);
                else
                    desenhar_boss(&boss, font, bitmap_Boss, frameAtualBoss);
                desenhar_projeteis(projeteis);
                desenhar_projeteis_inimigos(projeteisInimigos);
                desenhar_particulas(particulas);

                if (computador_aberto && !game_over && !campanha_concluida &&
                    estado_combate != ENTRADA_BOSS)
                {
                    desenhar_computador_bordo(
                        font,
                        estado_combate == COMBATE_BOSS
                        ? (boss.escudo_ativo ? boss.desafio : "ESCUDO DESATIVADO - RETORNE AO COMBATE")
                        : question,
                        scratchpad,
                        lives,
                        score,
                        nivel,
                        calor_arma,
                        mostrar_dica && (estado_combate != COMBATE_BOSS || boss.escudo_ativo),
                        fase_atual,
                        estado_combate == COMBATE_BOSS && boss.escudo_ativo,
                        erro_resposta_boss
                    );
                    if (pausado)
                        al_draw_text(font, cyan, LARGURA / 2, 925,
                            ALLEGRO_ALIGN_CENTRE, "PAUSADO - P PARA CONTINUAR");
                }

                // Tela de transicao entre fases
                if (transicao_timer > 0 && !game_over &&
                    !campanha_concluida)
                {
                    ALLEGRO_COLOR cor_transicao =
                        al_map_rgb(70, 220, 255);

                    // Escurecer o cenario
                    al_draw_filled_rectangle(
                        0, 0, LARGURA, ALTURA,
                        al_map_rgba(0, 0, 0, 180)
                    );

                    // Painel principal
                    al_draw_filled_rounded_rectangle(
                        360, 300, 1560, 780,
                        25, 25,
                        al_map_rgb(12, 25, 42)
                    );

                    al_draw_rounded_rectangle(
                        360, 300, 1560, 780,
                        25, 25, cor_transicao, 3.0f
                    );

                    al_draw_text(
                        font, al_map_rgb(50, 255, 120),
                        LARGURA / 2, 350,
                        ALLEGRO_ALIGN_CENTRE,
                        "FASE ANTERIOR CONCLUIDA!"
                    );

                    al_draw_textf(
                        font, cor_transicao,
                        LARGURA / 2, 430,
                        ALLEGRO_ALIGN_CENTRE,
                        "FASE %02d", fase_atual
                    );

                    al_draw_text(
                        font, white,
                        LARGURA / 2, 500,
                        ALLEGRO_ALIGN_CENTRE,
                        nome_fase(fase_atual)
                    );

                    al_draw_text(
                        font, white,
                        LARGURA / 2, 570,
                        ALLEGRO_ALIGN_CENTRE,
                        "Prepare-se para o proximo desafio"
                    );

                    // Barra do temporizador
                    float progresso =
                        (float)transicao_timer / TEMPO_TRANSICAO;

                    al_draw_filled_rectangle(
                        560, 650, 1360, 665,
                        al_map_rgb(35, 45, 60)
                    );

                    al_draw_filled_rectangle(
                        560, 650,
                        560 + 800.0f * progresso,
                        665, cor_transicao
                    );

                    // Contagem regressiva
                    al_draw_textf(
                        font, white,
                        LARGURA / 2, 700,
                        ALLEGRO_ALIGN_CENTRE,
                        "Iniciando em %d...",
                        (transicao_timer + 59) / 60
                    );
                }


                if (pausado && !computador_aberto && !game_over && !campanha_concluida)
                {
                    al_draw_filled_rounded_rectangle(610, 470, 1310, 620,
                        20, 20, al_map_rgb(12, 25, 42));
                    al_draw_text(font, cyan, LARGURA / 2, 495,
                        ALLEGRO_ALIGN_CENTRE, "JOGO PAUSADO");
                    al_draw_text(font, white, LARGURA / 2, 550,
                        ALLEGRO_ALIGN_CENTRE, "P - CONTINUAR | ESC - MENU");
                }

                // Resultado da campanha.
                if (campanha_concluida)
                {
                    al_draw_filled_rounded_rectangle(410, 350, 1510, 690,
                        24, 24, al_map_rgb(16, 20, 48));
                    al_draw_text(font, al_map_rgb(50, 255, 120),
                        LARGURA / 2, 395, ALLEGRO_ALIGN_CENTRE, "CAMPANHA CONCLUIDA!");
                    al_draw_textf(font, white, LARGURA / 2, 470,
                        ALLEGRO_ALIGN_CENTRE, "Pontuacao final: %d", score);
                    al_draw_textf(font, cyan, LARGURA / 2, 530,
                        ALLEGRO_ALIGN_CENTRE, "Questoes certas: %d/%d",
                        MAX_FASES * ACERTOS_POR_FASE, MAX_FASES * ACERTOS_POR_FASE);
                    al_draw_text(font, white, LARGURA / 2, 615,
                        ALLEGRO_ALIGN_CENTRE, "R - Reiniciar | ESC - Menu");
                }
                else if (game_over) {
                    al_draw_filled_rounded_rectangle(560, 390, 1360, 650, 24, 24, al_map_rgb(16, 20, 48));
                    al_draw_text(font, red, LARGURA / 2, 425, ALLEGRO_ALIGN_CENTRE, "FIM DE JOGO");
                    al_draw_textf(font, white, LARGURA / 2, 500, ALLEGRO_ALIGN_CENTRE, "Pontuacao final: %d", score);
                    al_draw_text(font, white, LARGURA / 2, 570, ALLEGRO_ALIGN_CENTRE, "Pressione R para jogar novamente ou ESC para o Menu");
                }
            }

            // CONFIGURACOES
            else if (telaAtual == CONFIGURACOES)
            {
                al_clear_to_color(al_map_rgb(0, 0, 30));
                al_draw_textf(font, al_map_rgb(255, 255, 255), LARGURA / 2, ALTURA / 2 - 30, ALLEGRO_ALIGN_CENTRE, "VOLUME: %d%%  (SETAS ESQUERDA / DIREITA)", (int)(audio_obter_volume() * 100 + 0.5f));
                al_draw_text(font, al_map_rgb(150, 150, 150), LARGURA / 2, ALTURA / 2 + 30, ALLEGRO_ALIGN_CENTRE, "Pressione ESC para voltar ao menu");
            }

            // RANKING
            else if (telaAtual == RANKING)
            {
                al_clear_to_color(al_map_rgb(0, 0, 30));
                al_draw_text(font, al_map_rgb(255, 255, 255), LARGURA / 2, 130, ALLEGRO_ALIGN_CENTRE, "RANKING - MELHORES PONTUACOES");
                if (!ranking_disponivel)
                    al_draw_text(font, al_map_rgb(255, 130, 100), LARGURA / 2, 220, ALLEGRO_ALIGN_CENTRE, "Ranking indisponivel");
                else if (ranking.quantidade == 0)
                    al_draw_text(font, al_map_rgb(180, 180, 200), LARGURA / 2, 220, ALLEGRO_ALIGN_CENTRE, "Nenhuma partida registrada");
                for (int i = 0; i < ranking.quantidade; i++)
                    al_draw_textf(font, al_map_rgb(255, 255, 255), LARGURA / 2, 220 + 50 * i, ALLEGRO_ALIGN_CENTRE, "%d.  %d pontos", i + 1, ranking.pontos[i]);
                al_draw_text(font, al_map_rgb(150, 150, 150), LARGURA / 2, 900, ALLEGRO_ALIGN_CENTRE, "Pressione ESC para voltar ao menu");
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

    audio_encerrar();
    if (caminho_ranking) al_destroy_path(caminho_ranking);
    liberar_bitmap(&bitmap_Tela1);
    liberar_bitmap(&bitmap_Asteroide);
    liberar_bitmap(&bitmap_Inimigo);
    liberar_bitmap(&bitmap_Boss);
    liberar_bitmap(&bitmap_Jogador);
    if (font) al_destroy_font(font);

    al_destroy_timer(timer);
    al_destroy_event_queue(fila);
    al_destroy_display(janela);

    return 0;
}
