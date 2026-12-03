# Testes manuais para a versão final

## Registro recebido

Em resposta à solicitação de testar a cópia intermediária distribuída como `AstroMath-teste.zip`, o usuário informou que o jogo compilou e abriu e, após receber a lista abaixo, respondeu que funcionou. A lista solicitada abrangia música e volume, escudo e dano, passagem para a segunda fase e pontuação persistente após reiniciar o jogo. Trata-se de um relato geral do usuário, sem registro individual de cada passo, versão por hash, avisos, valores de FPS ou memória. Não equivale a uma validação completa da campanha nem das alterações posteriores à cópia testada.

Posteriormente, após receber `AstroMath-sprites-teste.zip`, o usuário informou que testou todas as fases e que funcionaram. Esse relato confirma o teste da campanha pelo usuário, mas não registra separadamente cada caso da tabela.

Após esse relato, a nave principal e os itens coletáveis foram modificados. A confirmação anterior não abrange a versão com essas mudanças; seus testes de execução e de desempenho devem ser feitos separadamente.

O teste isolado de itens `tests/test_itens.c` foi compilado com MSVC e passou com saída `itens: ok`. Ele verifica criação, limite e efeitos dos itens; não verifica sua coleta em execução gráfica.

Em capturas posteriores de uma fase comum na configuração Release, o Gerenciador de Tarefas mostrou **46,8 MB de memória em um instante**, e o console mostrou aproximadamente **58,9 a 60,1 FPS** no trecho visível, com a maioria das leituras em torno de 60. A plataforma não foi informada. Os registros não mostram o maior consumo de memória, a duração da amostra nem o desempenho das cinco fases ou dos chefões. Não é possível concluir por eles que as metas foram mantidas durante toda a partida.

Foram executados testes isolados em C com MSVC: o ranking passou com `/W4 /WX`, inclusive em um diretório com caracteres `漢字`; as rotinas de áudio passaram com `/W4`, usando dublês para simular falhas de inicialização e limites de volume. Esses testes não substituem execução integrada no jogo após as alterações. Os desenhos alternativos na ausência de imagens ainda precisam de conferência em execução.

O carregamento de imagens também passou em teste isolado com funções simuladas para arquivos ausentes e dimensões inválidas. Esse teste não abriu uma janela e não confirmou a aparência do desenho alternativo.

## Roteiro para a versão final

Anote a data, o commit, a configuração (Debug ou Release, x64) e o computador utilizado. Se um teste falhar, descreva o resultado e os passos para reproduzi-lo. Os casos abaixo ainda devem ser verificados na versão final, em especial quando houver alterações após o teste intermediário.

| Área | Procedimento | Resultado a conferir |
| --- | --- | --- |
| Compilação | Restaurar os pacotes e compilar no Visual Studio em x64. | Compilação concluída sem erros; registrar avisos relevantes. |
| Recursos | Executar com o diretório de trabalho apontando para `Assets`. | Menu, jogador e demais imagens disponíveis aparecem. |
| Comandos | Mover com setas e WASD, disparar e voltar ao menu. | Nave responde, arma respeita o resfriamento e Esc retorna ao menu. |
| Itens | Destruir asteroides especiais e coletar os três tipos; testar pausa e entrada do chefão. | Cruz verde dá vida até três ou 100 pontos com vidas cheias; cristal azul resfria e libera arma; círculo dourado dá 150 pontos. Itens param na pausa e somem ao entrar no chefe. |
| Computador | Abrir com Tab, digitar, apagar, limpar e alternar a dica. | Texto e dica aparecem; combate fica suspenso e retoma ao fechar. |
| Pausa | Pressionar P durante combate, entrada de chefão e transição; abrir e fechar o computador durante a pausa. | Nave, projéteis e contadores permanecem parados até retomar. |
| Matemática | Resolver pelo menos uma questão de cada tipo, incluindo números negativos quando aparecerem. | A alternativa correta é identificada; erros e acertos têm o efeito previsto. |
| Chefão | Acertar cinco questões, abrir o computador, errar e depois acertar o desafio. | Chefão aparece e dispara; erro recebe aviso; acerto desativa o escudo. |
| Escudo e dano | Disparar com escudo ativo; após desativá-lo, disparar e aguardar. | Escudo bloqueia tiros, chefão recebe dano vulnerável e escudo retorna ao fim do tempo previsto. |
| Campanha | Vencer os cinco confrontos em uma partida. | Cada fase avança uma vez e o último chefão leva ao resultado de vitória. |
| Sprites dos chefões | Ver cada um dos cinco chefões e pausar durante a animação. | A imagem muda entre quatro quadros sem cortes e congela durante a pausa; ao faltar um arquivo, aparece um desenho alternativo. |
| Derrota e reinício | Perder todas as vidas, reiniciar e também retornar ao menu. | Resultado, reinício e limpeza da partida funcionam sem travar. |
| Imagens ausentes | Em uma cópia de teste, remover temporariamente cada imagem separadamente. | Registrar o comportamento e conferir os fallbacks efetivamente implementados; restaurar os arquivos depois. |
| Áudio | Ouvir música e efeitos, alterar volume e executar sem dispositivo de áudio. | Ouvir os sons esperados, conferir volume e execução silenciosa quando o dispositivo não estiver disponível. |
| Ranking | Concluir partidas, fechar e abrir novamente o jogo; testar arquivo ausente ou inválido em cópia de teste. | Pontuação persiste, ordenação está correta e arquivo ausente ou inválido não impede o jogo de abrir. |
| Desempenho | Testar uma partida completa, inclusive chefões, em Release x64. | Medir FPS e memória no computador; registrar método, valores e condições em vez de supor que as metas foram atingidas. |

Para observar desempenho no Windows:

1. Selecione **Release / x64** no Visual Studio, compile e execute o jogo. Registre a versão ou commit e o computador usado.
2. Abra o **Gerenciador de Tarefas** com Ctrl+Shift+Esc e localize `AstroMath.exe`; anote qual coluna de memória utilizou e seu valor. Faça observações no menu, em uma fase comum, em batalha com chefão e em uma cena com muitos objetos.
3. Consulte as linhas `FPS` no console e anote as leituras e os cenários. Para verificar o máximo de memória de toda a partida, use uma ferramenta que registre o pico durante a execução; um único valor do Gerenciador de Tarefas é apenas um instantâneo.
4. Registre o menor FPS observado, o pico de memória efetivamente medido, a duração e as condições. Se tiver apenas amostras, apresente-as como amostras, sem chamar o maior valor visualizado de pico comprovado.
