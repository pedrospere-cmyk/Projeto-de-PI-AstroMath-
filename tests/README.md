# Testes isolados

No Prompt de Comando do Desenvolvedor para Visual Studio, a partir da raiz do projeto:

```cmd
cl /nologo /W4 /WX /TC tests\test_ranking.c MainCodes\PI\ranking.c /Fe:teste_ranking.exe
teste_ranking.exe
```

O teste cobre persistência, ordenação, entradas inválidas, falhas de gravação e caminho Unicode no Windows. Ele cria e remove uma pasta temporária no diretório atual; execute-o em uma pasta gravável.

Para os testes de falha de áudio, consulte [audio_fake/README.md](audio_fake/README.md). São testes isolados, que não substituem a execução do jogo inteiro.

O teste de carregamento de imagens com funções simuladas está descrito em [image_fake/README.md](image_fake/README.md); ele não verifica a renderização em uma janela real.

## Itens dos asteroides

Após restaurar os pacotes NuGet do projeto, execute no Prompt de Comando do Desenvolvedor para Visual Studio, a partir da raiz do projeto:

```cmd
cl /nologo /W3 /TC /O2 /Gy /IMainCodes\AstroMath\packages\Allegro.5.2.11.3\build\native\include tests\test_itens.c /Fe:teste_itens.exe /link /OPT:REF
teste_itens.exe
```

O resultado esperado é `itens: ok`. O teste verifica criação e limite de itens, recuperação de vida, conversão em pontos com vidas cheias, resfriamento e recompensa de pontos. Ele testa funções isoladas e não executa colisões durante uma partida nem verifica a aparência dos ícones.
