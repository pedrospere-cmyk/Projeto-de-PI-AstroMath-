#define _CRT_SECURE_NO_WARNINGS
#include "../MainCodes/PI/ranking.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#include <wchar.h>
#include <direct.h>
#else
#include <sys/stat.h>
#include <unistd.h>
#endif

int main(void)
{
    Ranking atual, relido, antes;
    FILE* arquivo;
#ifdef _WIN32
    /* Um nome fora das paginas de codigo Windows ocidentais. */
    const wchar_t* pasta = L"ranking_test_\x6f22\x5b57";
    wchar_t caminho_w[128];
    char caminho[512];
    assert(CreateDirectoryW(pasta, NULL));
    swprintf(caminho_w, sizeof(caminho_w) / sizeof(caminho_w[0]), L"%ls\\ranking.txt", pasta);
    assert(WideCharToMultiByte(CP_UTF8, 0, caminho_w, -1, caminho, sizeof(caminho), NULL, NULL));
#else
    const char* pasta = "ranking_test_temp";
    const char* caminho = "ranking_test_temp/ranking.txt";
    assert(mkdir(pasta, 0700) == 0);
#endif
    assert(ranking_carregar(&atual, caminho) && atual.quantidade == 0);
    for (int i = 0; i < 12; i++) assert(ranking_registrar(&atual, caminho, i * 10));
    assert(ranking_carregar(&relido, caminho));
    assert(relido.quantidade == RANKING_MAX);
    for (int i = 0; i < RANKING_MAX; i++) assert(relido.pontos[i] == 110 - 10 * i);
    antes = relido;
    assert(!ranking_registrar(&relido, "pasta_que_nao_existe/ranking.txt", 999));
    assert(memcmp(&antes, &relido, sizeof(antes)) == 0);
    assert(!ranking_registrar(&relido, caminho, -1));
#ifdef _WIN32
    assert(!ranking_carregar(&relido, "\xff"));
    arquivo = _wfopen(caminho_w, L"w");
#else
    arquivo = fopen(caminho, "w");
#endif
    assert(arquivo);
    assert(fputs("invalido\n", arquivo) >= 0);
    assert(fclose(arquivo) == 0);
    assert(!ranking_carregar(&relido, caminho));
#ifdef _WIN32
    arquivo = _wfopen(caminho_w, L"wb");
#else
    arquivo = fopen(caminho, "wb");
#endif
    assert(arquivo);
    assert(fputs("123\rlixo\n", arquivo) >= 0);
    assert(fclose(arquivo) == 0);
    assert(!ranking_carregar(&relido, caminho));
#ifdef _WIN32
    assert(_wremove(caminho_w) == 0);
    assert(RemoveDirectoryW(pasta));
#else
    assert(remove(caminho) == 0);
    assert(rmdir(pasta) == 0);
#endif
    puts("Ranking: testes aprovados");
    return 0;
}
