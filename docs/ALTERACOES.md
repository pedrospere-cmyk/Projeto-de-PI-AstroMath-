# Alterações e funcionamento do AstroMath

Este documento explica as partes acrescentadas ou desenvolvidas na campanha para que quem apresenta o projeto consiga localizar e explicar o código. O programa continua escrito em **C**, usando a biblioteca **Allegro 5** para janela, imagens, entrada, texto, desenho e áudio.

## Fases e questões

`question_result` cria uma questão e retorna sua resposta inteira. O conteúdo depende da fase: operações básicas; equação do primeiro grau; porcentagem; potências ou raízes; e a maior raiz de uma equação do segundo grau. Na última, o programa gera duas raízes inteiras distintas e usa soma e produto para montar a equação. Em `new_question`, a resposta correta e três alternativas diferentes ficam nos dados das naves inimigas.

Ao destruir a nave certa, o jogador ganha 100 pontos e um acerto. Uma resposta errada desconta 25 pontos, com mínimo zero. Depois de cinco acertos, os projéteis anteriores são limpos e o chefão entra. Vencer concede 500 pontos, inicia a transição para a próxima fase e cria a próxima questão. A vitória do quinto encerra a campanha. Um asteroide com círculo dourado vale 50 pontos quando destruído.

Asteroides especiais também geram um item aleatório. Para receber o efeito, a nave deve tocá-lo antes de ele desaparecer: vida recupera uma vida até o limite de três ou rende 100 pontos quando as vidas estão cheias; resfriamento zera o calor e desbloqueia a arma; pontos concede 150 pontos. Os itens deslocam-se para a esquerda, duram até dez segundos e têm um limite de oito ativos. Eles param durante a pausa e são removidos na entrada do chefão. Os tipos e valores foram definidos para esta implementação porque o histórico consultado não especificava quais itens cairiam.

## Chefões e escudo

`Boss` reúne posição, vida, tempo do escudo, desafio e estado. Os chefões Órbita, Cometa, Nebulosa, Pulsar e Supernova diferem em cores, vida, movimento e padrões de disparo. Com o escudo ativo, o jogador usa Tab para abrir o computador, digita uma resposta inteira e pressiona Enter. `validar_resposta_boss` usa `strtol` para recusar uma entrada sem número, fora do intervalo ou com caracteres extras; erros geram aviso visual.

Uma resposta correta desativa o escudo e inicia `TEMPO_VULNERAVEL`, de 300 atualizações. A 60 atualizações por segundo, isso corresponde a cinco segundos de jogo não pausado. Durante esse período, os tiros causam dano; quando o contador termina, `atualizar_escudo_boss` ativa o escudo e gera outro desafio. A barra indica o tempo restante. A comparação de colisão usa `dx * dx + dy * dy <= raio * raio`, evitando calcular a raiz quadrada em cada verificação.

## Sprites e alternativas visuais

Cada arquivo `Assets/boss1.png` a `boss5.png` contém quatro quadros horizontais do respectivo chefão. O jogo carrega o sprite do confronto atual, avança um quadro a cada oito atualizações e o libera ao terminar. `Assets/jogador.png` também contém quatro quadros da nova nave principal. A animação para com a pausa ou com o computador aberto. Se o arquivo faltar ou não tiver dimensões adequadas, o jogo desenha o chefão com formas geométricas. Há alternativas de desenho para o menu, o jogador, inimigos e asteroides quando suas imagens não são carregadas. Os sprites da nave e dos chefões foram gerados com auxílio de IA; o uso dessa ferramenta não deve ser omitido na apresentação.

## Controles e computador de bordo

O teclado controla movimento e disparo; o mouse seleciona itens no menu. **P** pausa e retoma; **Tab** abre ou fecha o computador e também suspende o combate enquanto ele está aberto. Dentro do computador, H alterna dicas, Backspace apaga o último caractere e C limpa o texto. O terminal ajuda a anotar contas, mas não é descrito aqui como uma calculadora automática. Enter envia a resposta durante o desafio do escudo. O jogo também mostra vidas, pontos, fase, acertos e aquecimento da arma.

## Áudio

`audio.c` gera em memória efeitos curtos e uma melodia usando ondas senoidais; não há arquivos de áudio de terceiros. O Allegro reproduz a música em repetição e os efeitos em eventos como disparos, acertos e impactos. Nas configurações, as setas esquerda e direita ajustam o volume geral para a sessão atual. Se a inicialização de áudio falhar, o jogo pode continuar em silêncio. O módulo libera amostras e dispositivo na saída. Detalhes de origem e dependência estão em `MainCodes/PI/AUDIO.md`.

## Ranking

`ranking.c` mantém as dez maiores pontuações, sem nomes, e grava o resultado uma vez ao fim de cada partida. Os dados ficam no diretório de usuário obtido pelo Allegro; a atualização usa arquivo temporário antes de substituir o anterior. Falhas de leitura ou gravação são indicadas no console. Um ranking inválido não deve ser sobrescrito automaticamente. A correção para caminhos Unicode foi testada isoladamente no Windows, inclusive com caracteres fora da página de código comum; ainda é necessário conferir a integração na máquina final.

## Organização, desempenho e testes

`PI.c` mantém o ciclo de eventos, objetos, matemática, colisões e desenho; `audio.c/.h` reúne a geração e reprodução de sons; `ranking.c/.h` cuida da persistência; `MainCodes/AstroMath` contém a solução, projeto e pacotes declarados. Vetores têm tamanhos máximos, e o sprite de um único chefão é carregado por vez. O temporizador é configurado para 60 atualizações por segundo, mas isso não garante FPS real ou limite de RAM: o resultado precisa ser observado em execução.

O usuário informou ter jogado todas as fases de uma versão anterior e que funcionaram. Em uma fase comum dessa versão na configuração Release, imagens fornecidas pelo usuário mostraram 46,8 MB em um instante e cerca de 58,9 a 60,1 FPS em uma amostra; a plataforma e o pico de memória não foram informados. Foram realizados testes isolados do ranking e do áudio, que não substituem um teste integrado após as alterações posteriores. Consulte `TESTES_MANUAIS.md` para os casos e as condições de medição.
