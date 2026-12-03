# AstroMath — guia do projeto

> Documento de trabalho. Revise este guia depois de integrar as alterações e antes de apresentar o jogo: recursos em desenvolvimento podem mudar.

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

## Organização e conceitos

- `MainCodes/PI/PI.c`: lógica principal, eventos, entidades, geração de questões e desenho.
- `MainCodes/PI/audio.c` e `audio.h`: geração e reprodução da música e dos efeitos; veja também `AUDIO.md` para origem e limitações.
- `MainCodes/PI/ranking.c` e `ranking.h`: armazenamento e ordenação das melhores pontuações.
- `MainCodes/AstroMath/`: projeto do Visual Studio e declaração dos pacotes.
- `Assets/`: imagens usadas pelo jogo. Os nomes e caminhos precisam acompanhar o executável ou o diretório de trabalho configurado.
- A lógica usa um temporizador configurado para 60 atualizações por segundo. Isso é uma **meta de funcionamento**, não uma medição de desempenho.
- Colisões circulares comparam o quadrado da distância entre centros ao quadrado da soma ou do raio usado, evitando uma raiz quadrada para cada comparação.
- O escudo do chefão é desativado por uma resposta correta; o contador de vulnerabilidade é expresso em atualizações. Na configuração de 60 atualizações por segundo, 300 atualizações correspondem a cinco segundos de jogo não pausado.
- Os confrontos são Órbita, Cometa, Nebulosa, Pulsar e Supernova; variam em vida, movimento e disparos. O equilíbrio e a campanha completa ainda precisam ser testados.
- Cada chefão possui uma imagem `Assets/boss1.png` a `boss5.png`, gerada com auxílio de IA, com quatro quadros horizontais. O jogo carrega apenas o sprite da batalha atual, alterna os quadros e usa um desenho alternativo se a imagem faltar ou for inválida. A animação para durante a pausa.
- Asteroides especiais aparecem com um círculo dourado e concedem 50 pontos quando destruídos.

O código limita quantidades como projéteis e partículas por constantes. Essas escolhas ajudam a controlar recursos, mas não demonstram, por si só, que a memória permanece abaixo de 100 MB. Meça no computador de apresentação, incluindo momentos com muitos objetos, antes de afirmar esse resultado.

## Verificação antes da entrega

O usuário informou que a cópia intermediária para teste compilou, abriu e que os itens solicitados funcionaram; o registro e seus limites estão em `TESTES_MANUAIS.md`. Use essa lista para conferir a versão final, registre o commit e anote resultados e falhas reais. Campanha completa, recursos opcionais, imagens ausentes e desempenho permanecem sem confirmação nesta versão.
