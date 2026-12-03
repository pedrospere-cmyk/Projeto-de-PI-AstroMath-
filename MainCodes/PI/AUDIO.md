# Áudio do AstroMath

Os efeitos e a melodia de fundo são gerados pelo próprio código de `audio.c`,
com formas de onda senoidais e uma sequência de notas criada para este projeto.
Não há arquivos de áudio de terceiros nem dependência de download de mídia.
As notas e timbres podem ser alterados no código. O áudio segue a mesma licença
que o projeto vier a adotar; a licença do próprio Allegro permanece separada.

`audio_iniciar` tenta instalar o dispositivo e reservar canais. Caso isso não
seja possível, o jogo pode continuar em silêncio. `audio_definir_volume` recebe
valores de 0 a 1 e altera a música e os próximos efeitos sonoros. Uma falha
ao gerar uma amostra individual desativa somente aquele som. Ao encerrar,
`audio_encerrar` libera as amostras e o dispositivo instalado pelo módulo.

Este módulo requer o addon de áudio do Allegro 5 e deve ser incluído na
compilação. Seu funcionamento, equilíbrio de volume e comportamento sem um
dispositivo precisam ser verificados em execução no computador do jogador.
