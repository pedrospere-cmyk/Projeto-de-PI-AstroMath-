# Roteiro de apresentação — AstroMath

Adapte as falas ao tempo disponível e apresente os resultados efetivamente observados, sem transformar metas em medições completas.

## 1. Problema e proposta

Apresente o objetivo: praticar conteúdos de matemática por meio de um jogo espacial, combinando interpretação de questões, escolha de respostas e ação. Mostre o menu e explique qual público ou contexto motivou o projeto.

## 2. Demonstração

1. Inicie uma partida e mostre o movimento da nave e os disparos.
2. Leia uma questão em voz alta, explique o raciocínio e atire na alternativa correspondente.
3. Abra o computador de bordo com Tab, mostre o espaço para cálculos e a dica com H. Feche e retome a partida.
4. Depois de cinco respostas corretas, apresente o chefão. Mostre uma resposta incorreta e depois uma correta para desativar o escudo; explique a janela de vulnerabilidade.
5. Demonstre a progressão, o ranking e o controle de áudio. O usuário informou que testou todas as fases e que funcionaram. Uma gravação própria de uma partida pode ajudar se não houver tempo para concluir a campanha ao vivo.

## 3. Como funciona por dentro

Explique que o programa reage aos eventos de teclado, mouse e temporizador; em cada atualização, move entidades e verifica colisões. Mostre a estrutura `Boss`, o estado do escudo e o contador de vulnerabilidade. Exemplifique a comparação de distância ao quadrado e a geração de uma questão de uma fase. Mostre no código os pontos realmente presentes na versão apresentada.

## 4. Desafios e escolhas

Comente a ligação entre matemática e mecânica, a organização em fases e o uso de limites para projéteis e partículas. Explique que 60 FPS e menos de 100 MB são metas. Em uma fase comum na configuração Release, capturas fornecidas pelo usuário mostraram 46,8 MB em um instante e cerca de 58,9 a 60,1 FPS numa amostra. A plataforma não foi informada; essas capturas não mostram o pico de memória nem provam o desempenho da campanha inteira.

## 5. Fechamento

Mostre o repositório e explique o que cada integrante efetivamente fez, os recursos de terceiros e suas licenças, e o uso de ferramentas de assistência quando pertinente. Apresente limitações reais e melhorias futuras sem atribuir resultados ainda não verificados ao projeto.
