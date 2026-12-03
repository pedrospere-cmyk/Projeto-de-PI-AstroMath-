#include <assert.h>
#include <string.h>
#define main static astromath_inactive_main
#include "../MainCodes/PI/PI.c"
#undef main

int main(void)
{
    Item itens[MAX_ITENS];
    int vidas = 2, pontos = 0;
    float calor = 80.0f;
    bool superaquecida = true;
    reset_itens(itens);
    for (int i = 0; i < MAX_ITENS; i++)
        assert(!itens[i].ativo);
    criar_item(itens, 120.0f, 300.0f);
    assert(itens[0].ativo && itens[0].x == 120.0f && itens[0].y == 300.0f);
    assert(itens[0].tempo == TEMPO_ITEM && itens[0].tipo >= ITEM_VIDA && itens[0].tipo <= ITEM_PONTOS);
    assert(strcmp(aplicar_item(ITEM_VIDA, &vidas, &pontos, &calor, &superaquecida), "ITEM: +1 VIDA") == 0);
    assert(vidas == VIDAS_MAXIMAS && pontos == 0);
    aplicar_item(ITEM_VIDA, &vidas, &pontos, &calor, &superaquecida);
    assert(vidas == VIDAS_MAXIMAS && pontos == 100);
    aplicar_item(ITEM_RESFRIAMENTO, &vidas, &pontos, &calor, &superaquecida);
    assert(calor == 0.0f && !superaquecida);
    aplicar_item(ITEM_PONTOS, &vidas, &pontos, &calor, &superaquecida);
    assert(pontos == 250);
    reset_itens(itens);
    for (int i = 0; i < MAX_ITENS; i++) criar_item(itens, (float)i, 0.0f);
    criar_item(itens, 999.0f, 0.0f);
    for (int i = 0; i < MAX_ITENS; i++) assert(itens[i].ativo && itens[i].x == (float)i);
    puts("itens: ok");
    return 0;
}
