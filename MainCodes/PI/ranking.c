#define _CRT_SECURE_NO_WARNINGS
#include "ranking.h"
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#include <wchar.h>
#endif

/* O Allegro fornece caminhos em UTF-8. No Windows, a API de arquivos
   estreita usa outra codificacao; convertemos para UTF-16. */
#ifdef _WIN32
static wchar_t* caminho_largo(const char* caminho)
{
    int tamanho = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, caminho, -1, NULL, 0);
    wchar_t* resultado;
    if (tamanho == 0) { errno = EINVAL; return NULL; }
    resultado = malloc((size_t)tamanho * sizeof(*resultado));
    if (!resultado) { errno = ENOMEM; return NULL; }
    if (!MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, caminho, -1, resultado, tamanho))
    {
        free(resultado);
        errno = EINVAL;
        return NULL;
    }
    return resultado;
}
#endif

static FILE* abrir_arquivo(const char* caminho, bool escrita)
{
#ifdef _WIN32
    wchar_t* largo = caminho_largo(caminho);
    FILE* arquivo;
    if (!largo) return NULL;
    arquivo = _wfopen(largo, escrita ? L"w" : L"r");
    free(largo);
    return arquivo;
#else
    return fopen(caminho, escrita ? "w" : "r");
#endif
}

static bool substituir_arquivo(const char* origem, const char* destino)
{
#ifdef _WIN32
    wchar_t* origem_larga = caminho_largo(origem);
    wchar_t* destino_largo = caminho_largo(destino);
    bool sucesso = origem_larga && destino_largo &&
        MoveFileExW(origem_larga, destino_largo, MOVEFILE_REPLACE_EXISTING) != 0;
    free(origem_larga);
    free(destino_largo);
    return sucesso;
#else
    return rename(origem, destino) == 0;
#endif
}

static void remover_arquivo(const char* caminho)
{
#ifdef _WIN32
    wchar_t* largo = caminho_largo(caminho);
    if (largo) { _wremove(largo); free(largo); }
#else
    remove(caminho);
#endif
}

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
    arquivo = abrir_arquivo(caminho, false);
    if (!arquivo) return errno == ENOENT;
    while (fgets(linha, sizeof(linha), arquivo))
    {
        char* fim;
        long valor;
        bool final_valido;
        errno = 0;
        valor = strtol(linha, &fim, 10);
        final_valido = true;
        for (const char* p = fim; *p; p++)
            if (*p != '\n' && *p != '\r') final_valido = false;
        if (fim == linha || errno == ERANGE || valor < 0 || valor > INT_MAX || !final_valido)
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
    Ranking atualizado;
    if (!ranking || !caminho || pontos < 0) return false;
    atualizado = *ranking;
    inserir(&atualizado, pontos);
    temporario = malloc(strlen(caminho) + 5);
    if (!temporario) return false;
    strcpy(temporario, caminho);
    strcat(temporario, ".tmp");
    arquivo = abrir_arquivo(temporario, true);
    if (!arquivo) { free(temporario); return false; }
    for (int i = 0; i < atualizado.quantidade; i++)
        if (fprintf(arquivo, "%d\n", atualizado.pontos[i]) < 0)
        {
            gravado = false;
            break;
        }
    if (fclose(arquivo) != 0) gravado = false;
    if (gravado) gravado = substituir_arquivo(temporario, caminho);
    if (!gravado) remover_arquivo(temporario);
    else *ranking = atualizado;
    free(temporario);
    return gravado;
}
