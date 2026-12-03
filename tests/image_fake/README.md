# Teste isolado do carregamento de imagens

Este teste simula retornos da biblioteca para imagem ausente, quadro muito
estreito e dimensões inválidas do sprite de chefão. Ele verifica o retorno
das funções de carregamento e a liberação dos bitmaps inválidos; não abre uma
janela e não verifica o desenho alternativo em execução.

Também verifica que os sprites comuns são descartados se a largura for menor
que quatro, se ela não for divisível por quatro ou se a altura for zero.

Depois de restaurar os pacotes NuGet do projeto, abra o **Prompt de Comando
do Desenvolvedor para Visual Studio** na raiz do projeto e execute:

```cmd
cl /nologo /W3 /TC /O2 /Gy /IMainCodes\AstroMath\packages\Allegro.5.2.11.3\build\native\include tests\image_fake\test_images.c /Fe:teste_imagens.exe /link /OPT:REF
teste_imagens.exe
```

São esperados avisos de imagens ausentes, seguidos de `image fallback: ok`.
O teste inclui o código principal, mas substitui as funções de imagem e não
inicia o jogo; a otimização retira o restante não utilizado na compilação.
Os arquivos `.obj` e `.exe` gerados são temporários e não são o jogo.
