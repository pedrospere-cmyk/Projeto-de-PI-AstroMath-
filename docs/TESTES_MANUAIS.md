# Testes manuais para a versão final

## Registro recebido

Em resposta à solicitação de testar a cópia intermediária distribuída como `AstroMath-teste.zip`, o usuário informou que o jogo compilou e abriu e, após receber a lista abaixo, respondeu que funcionou. A lista solicitada abrangia música e volume, escudo e dano, passagem para a segunda fase e pontuação persistente após reiniciar o jogo. Trata-se de um relato geral do usuário, sem registro individual de cada passo, versão por hash, avisos, valores de FPS ou memória. Não equivale a uma validação completa da campanha nem das alterações posteriores à cópia testada.

Posteriormente, após receber `AstroMath-sprites-teste.zip`, o usuário informou que testou todas as fases e que funcionaram. Esse relato confirma o teste da campanha pelo usuário, mas não registra medições de FPS ou RAM, nem resultados específicos de cada caso da tabela.

## Roteiro para a versão final

Anote a data, o commit, a configuração (Debug ou Release, x64) e o computador utilizado. Se um teste falhar, descreva o resultado e os passos para reproduzi-lo. Os casos abaixo ainda devem ser verificados na versão final, em especial quando houver alterações após o teste intermediário.

| Área | Procedimento | Resultado a conferir |
| --- | --- | --- |
| Compilação | Restaurar os pacotes e compilar no Visual Studio em x64. | Compilação concluída sem erros; registrar avisos relevantes. |
| Recursos | Executar com o diretório de trabalho apontando para `Assets`. | Menu, jogador e demais imagens disponíveis aparecem. |
| Comandos | Mover com setas e WASD, disparar e voltar ao menu. | Nave responde, arma respeita o resfriamento e Esc retorna ao menu. |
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

No Windows, o Gerenciador de Tarefas pode ajudar a observar memória durante a execução; registre qual coluna utilizou e o maior valor observado. A saída de FPS existente no console pode auxiliar a observação, mas faça medições em condições representativas e registre variações.
