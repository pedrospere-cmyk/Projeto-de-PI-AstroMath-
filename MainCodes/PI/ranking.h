#ifndef ASTROMATH_RANKING_H
#define ASTROMATH_RANKING_H

#include <stdbool.h>

#define RANKING_MAX 10

typedef struct {
    int pontos[RANKING_MAX];
    int quantidade;
} Ranking;

/* Arquivo inexistente representa um ranking vazio. */
bool ranking_carregar(Ranking* ranking, const char* caminho);
/* Acrescenta uma partida e grava as dez maiores pontuacoes. */
bool ranking_registrar(Ranking* ranking, const char* caminho, int pontos);

#endif
