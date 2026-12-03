# AstroMath — guia do projeto

AstroMath é um jogo educacional em C com a biblioteca Allegro 5. A proposta é resolver questões de matemática enquanto o jogador controla uma nave, desvia de obstáculos e enfrenta inimigos. A campanha organiza os exercícios em cinco temas: operações básicas, equações de primeiro grau, porcentagem, potências e raízes, e equações de segundo grau.

## Abrir no Visual Studio

1. Abra `MainCodes/AstroMath/AstroMath.slnx` no Visual Studio com a carga de trabalho **Desenvolvimento para desktop com C++** e o conjunto de ferramentas MSVC exigido pelo projeto instalado.
2. Restaure os pacotes NuGet do projeto, se necessário. O arquivo `packages.config` declara Allegro 5.2.11.3 e AllegroDeps 1.16.0.
3. Selecione **Debug** e **x64**, compile e execute com F5. Use a lista de erros do Visual Studio caso a compilação falhe.
4. Os arquivos de imagem ficam em `Assets`. Se não forem encontrados durante a execução pelo Visual Studio, acesse **Propriedades do projeto > Depuração > Diretório de trabalho**, para a configuração escolhida, e configure `$(ProjectDir)..\..\Assets`.

As configurações de depuração podem ser específicas de cada usuário e não devem ser presumidas em outro computador. Esta orientação não garante que os pacotes, SDK ou bibliotecas estejam disponíveis em todas as máquinas.

## Controles principais

| Comando | Ação |
| --- | --- |
| Mouse | Selecionar uma opção no menu. |
| Setas ou W, A, S, D | Mover a nave. |
| Espaço | Disparar, sujeito ao resfriamento da arma. |
| P | Pausar ou continuar a partida, incluindo entrada de chefão e transições. |
| Tab | Abrir ou fechar o computador de bordo durante o combate. O combate fica suspenso enquanto ele está aberto. |
| H | Mostrar ou esconder a dica no computador de bordo. |
| Backspace / C | Apagar um caractere / limpar o terminal. |
| Enter | Enviar a resposta do desafio do escudo do chefão. |
| R | Reiniciar após derrota ou conclusão. |
| Esc | Retornar ao menu. |
| Setas esquerda / direita em Configurações | Ajustar o volume geral da música e dos efeitos. |

No combate comum, o jogador destrói a nave que apresenta a alternativa correta. O computador de bordo permite anotar cálculos; no desafio do chefão, recebe a resposta final.

## Como jogar e pontuar

Cada questão apresenta alternativas nas naves inimigas. Destruir a nave correta concede **100 pontos** e conta um acerto para a fase; destruir uma incorreta desconta **25 pontos**, sem deixar a pontuação negativa. Cinco acertos chamam o chefão. Disparar aquece a arma; se ela superaquecer, é preciso aguardar o resfriamento para voltar a atirar. Colisões com inimigos, asteroides ou disparos inimigos podem reduzir vidas; uma breve invulnerabilidade após o dano evita perda repetida imediata.

Abra o computador com **Tab** e resolva a questão. Contra o chefão com escudo ativo, digite somente o resultado inteiro e pressione **Enter**. Uma resposta correta desliga o escudo e devolve o jogador ao combate. Durante a janela de vulnerabilidade, acerte o chefão com disparos. Se o tempo acabar antes da derrota, o escudo retorna com uma nova questão. Cada vitória sobre um chefão concede **500 pontos**; a quinta encerra a campanha. Asteroides destacados por um círculo dourado concedem **50 pontos** quando destruídos.

Ao destruir um asteroide especial, além dos 50 pontos, surge um item aleatório. Encoste a nave no item para coletá-lo antes que desapareça: a cruz verde recupera uma vida até o limite de três (se já houver três, concede 100 pontos); o cristal azul resfria a arma e remove o bloqueio por superaquecimento; e o círculo dourado concede 150 pontos. Os itens duram até dez segundos, param durante a pausa e desaparecem na entrada do chefão.

O ranking guarda até dez pontuações, sem nomes, no diretório de dados do usuário indicado pelo Allegro. Uma partida encerrada por derrota ou vitória é registrada uma vez. Se a leitura ou a gravação falhar, o jogo informa a indisponibilidade no console e evita sobrescrever um arquivo inválido. O volume ajustado na tela de configurações vale para a sessão atual.

## Organização e conceitos

- `MainCodes/PI/PI.c`: lógica principal, eventos, entidades, geração de questões e desenho.
- `MainCodes/PI/audio.c` e `audio.h`: geração e reprodução da música e dos efeitos; veja também `AUDIO.md` para origem e limitações.
- `MainCodes/PI/ranking.c` e `ranking.h`: armazenamento e ordenação das melhores pontuações.
- `MainCodes/AstroMath/`: projeto do Visual Studio e declaração dos pacotes.
- `Assets/`: imagens usadas pelo jogo. Os nomes e caminhos precisam acompanhar o executável ou o diretório de trabalho configurado.
- A lógica usa um temporizador configurado para 60 atualizações por segundo. Isso é uma **meta de funcionamento**, não uma medição de desempenho.
- Colisões circulares comparam o quadrado da distância entre centros ao quadrado da soma ou do raio usado, evitando uma raiz quadrada para cada comparação.
- O escudo do chefão é desativado por uma resposta correta; o contador de vulnerabilidade é expresso em atualizações. Na configuração de 60 atualizações por segundo, 300 atualizações correspondem a cinco segundos de jogo não pausado.
- Os confrontos são Órbita, Cometa, Nebulosa, Pulsar e Supernova; variam em vida, movimento e disparos. O usuário informou ter testado todas as fases de uma versão anterior e que funcionaram; mudanças posteriores ainda precisam ser verificadas.
- Cada chefão possui uma imagem `Assets/boss1.png` a `boss5.png`, gerada com auxílio de IA, com quatro quadros horizontais. O jogo carrega apenas o sprite da batalha atual, alterna os quadros e usa um desenho alternativo se a imagem faltar ou for inválida. A animação para durante a pausa.
- A nave principal usa `Assets/jogador.png`, gerado com auxílio de IA em quatro quadros horizontais; o texto antes exibido abaixo dela foi removido.
- Asteroides especiais aparecem com um círculo dourado e concedem 50 pontos quando destruídos.

O código limita quantidades como projéteis e partículas por constantes. Essas escolhas ajudam a controlar recursos, mas não demonstram, por si só, que a memória permanece abaixo de 100 MB. Em imagens de uma fase comum na configuração Release fornecidas pelo usuário, o Gerenciador de Tarefas mostrou 46,8 MB em um instante, e a saída mostrou cerca de 58,9 a 60,1 FPS numa amostra, principalmente perto de 60. A plataforma não foi informada. Como não há pico de RAM nem duração registrados, essas observações não comprovam as metas durante toda a campanha. Meça no computador de apresentação, incluindo momentos com muitos objetos, antes de afirmar o resultado.

## Verificação antes da entrega

O usuário informou que executou uma cópia anterior e que todas as fases funcionaram; a nave e os itens acrescentados depois ainda precisam de teste em execução. O registro e seus limites estão em `TESTES_MANUAIS.md`. Use a lista para conferir casos de falha e desempenho, registrar o commit e anotar resultados reais. Para entender cada sistema e suas alterações, consulte `ALTERACOES.md`.
