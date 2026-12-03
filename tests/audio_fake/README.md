# Teste isolado do áudio sem dispositivo

Este teste compila `audio.c` com funções substitutas que simulam falhas do
Allegro. Ele verifica se a inicialização falha de forma segura, se recursos
são liberados ao falhar a reserva de canais, se amostras ausentes não são
tocadas e se o volume é limitado entre zero e um. Não testa a reprodução real
de áudio, as bibliotecas Allegro reais nem o jogo em execução.

No **Prompt de Comando do Desenvolvedor para Visual Studio**, na raiz do
projeto, use:

```cmd
cl /nologo /W4 /TC /Itests\audio_fake tests\audio_fake\test_audio.c MainCodes\PI\audio.c /Fe:teste_audio.exe
teste_audio.exe
```

O resultado esperado é `audio fallback: ok`. Os arquivos `.obj` e `.exe`
gerados são temporários de compilação e não fazem parte do código-fonte.
