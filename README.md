# AstroMath

AstroMath é um jogo educacional em C com Allegro 5. Em uma aventura espacial de cinco fases, o jogador pratica matemática, enfrenta naves que representam alternativas de resposta e resolve desafios para desativar o escudo de cada chefão.

## Executar no Visual Studio

1. Instale o Visual Studio com **Desenvolvimento para desktop com C++** e o conjunto de ferramentas MSVC exigido pelo projeto. A carga de trabalho tem esse nome, mas o jogo é escrito em **C**.
2. Abra `MainCodes/AstroMath/AstroMath.slnx` e restaure os pacotes NuGet, se necessário. O projeto declara Allegro 5.2.11.3 e AllegroDeps 1.16.0 em `packages.config`.
3. Selecione **Debug / x64** e execute com **F5**. Também é possível compilar em Release / x64 para a medição de desempenho.
4. Se as imagens não aparecerem, abra **Propriedades do projeto > Depuração > Diretório de trabalho** e configure `$(ProjectDir)..\..\Assets` para a configuração escolhida. Esse ajuste é individual e pode não acompanhar o repositório.

Use o mouse no menu, setas ou WASD para mover, Espaço para disparar, P para pausar e Tab para abrir o computador de bordo. Os demais comandos e o funcionamento das fases estão no [guia completo](docs/GUIA.md).

## Documentação

- [Guia do jogador e do código](docs/GUIA.md)
- [Alterações e funcionamento](docs/ALTERACOES.md)
- [Roteiro de apresentação](docs/ROTEIRO_APRESENTACAO.md)
- [Registro e roteiro de testes](docs/TESTES_MANUAIS.md)
- [Origem e funcionamento do áudio](MainCodes/PI/AUDIO.md)

## Estado das verificações

O usuário informou que executou uma versão anterior no Visual Studio e que todas as fases funcionaram. As alterações posteriores na nave e nos itens precisam ser verificadas em execução. Na versão anterior, em imagens do teste em **Release, numa fase comum**, o Gerenciador de Tarefas mostrou **46,8 MB em um instante**, e a saída do jogo mostrou aproximadamente **58,9 a 60,1 FPS em uma amostra**, majoritariamente perto de 60. A plataforma não foi informada. Essas imagens não estabelecem o pico de memória nem o desempenho da versão alterada ou de toda a campanha. A meta de 60 FPS e de uso abaixo de 100 MB deve ser verificada no computador de apresentação com o roteiro de testes.

Os sprites da nave principal e dos cinco chefões foram criados com auxílio de IA. A música e os efeitos são sintetizados pelo código do jogo; a biblioteca Allegro tem sua própria licença.
