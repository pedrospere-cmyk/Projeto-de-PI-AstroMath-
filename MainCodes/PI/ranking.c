#define _CRT_SECURE_NO_WARNINGS
#include "ranking.h"
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#endif

static void inserir(Ranking* ranking, int pontos)
{
    int pos = 0;
    while (pos < ranking->quantidade && ranking->pontos[pos] >= pontos)
        pos++;
    if (pos >= RANKING_MAX) return;
    if (ranking->quantidade < RANKING_MAX) ranking->quantidade++;
    for (int i = ranking->quantidade - 1; i > pos; i--)
        ranking->pontos[i] = ranking->pontos[i - 1];
    ranking->pontos[pos] = pontos;
}

bool ranking_carregar(Ranking* ranking, const char* caminho)
{
    char linha[128];
    FILE* arquivo;
    if (!ranking || !caminho) return false;
    ranking->quantidade = 0;
    arquivo = fopen(caminho, "r");
    if (!arquivo) return errno == ENOENT;
    while (fgets(linha, sizeof(linha), arquivo))
    {
        char* fim;
        long valor;
        errno = 0;
        valor = strtol(linha, &fim, 10);
        if (fim == linha || errno == ERANGE || valor < 0 || valor > INT_MAX ||
            (*fim != '\n' && *fim != '\r' && *fim != '\0'))
        {
            fclose(arquivo);
            ranking->quantidade = 0;
            return false;
        }
        inserir(ranking, (int)valor);
    }
    if (ferror(arquivo)) { fclose(arquivo); ranking->quantidade = 0; return false; }
    return fclose(arquivo) == 0;
}

bool ranking_registrar(Ranking* ranking, const char* caminho, int pontos)
{
    FILE* arquivo;
    char* temporario;
    bool gravado = true;
    if (!ranking || !caminho || pontos < 0) return false;
    inserir(ranking, pontos);
    temporario = malloc(strlen(caminho) + 5);
    if (!temporario) return false;
    strcpy(temporario, caminho);
    strcat(temporario, ".tmp");
    arquivo = fopen(temporario, "w");
    if (!arquivo) { free(temporario); return false; }
    for (int i = 0; i < ranking->quantidade; i++)
        if (fprintf(arquivo, "%d\n", ranking->pontos[i]) < 0)
        {
            gravado = false;
            break;
        }
    if (fclose(arquivo) != 0) gravado = false;
    if (gravado)
    {
#ifdef _WIN32
        gravado = MoveFileExA(temporario, caminho, MOVEFILE_REPLACE_EXISTING) != 0;
#else
        gravado = rename(temporario, caminho) == 0;
#endif
    }
    if (!gravado) remove(temporario);
    free(temporario);
    return gravado;
}
