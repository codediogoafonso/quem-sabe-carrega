# Quem sabe, carrega!

Concurso de perguntas para dois jogadores, para Xbox (Developer Mode) e Windows.

| Pasta | O que tem |
| --- | --- |
| `src/jogo.cpp` | Regras, rondas, ecrãs e câmaras |
| `src/pessoa.h` | Personagens, poses e personalização |
| `src/som.h` | Efeitos e música, feitos por síntese |
| `ferramentas/voz.py` | Gera a voz do Tony com o Piper (corre no GitHub) |
| `src/dx11.h`, `src/sombras.hlsl` | Desenho em DirectX 11 |
| `src/uwp.cpp`, `xbox/` | Aplicação para a Xbox |
| `src/win32.cpp` | Aplicação para Windows |
| `src/gl_sdl.cpp` | Versão Linux/macOS (SDL2 e OpenGL), usada nos testes |
| `dados/` | Modelos, letras, perguntas (codificadas, sem spoilers) e falas do Tony |

## Comandos

| Ação | Comando da Xbox | Teclado: jogador 1 | Teclado: jogador 2 |
| --- | --- | --- | --- |
| Respostas X, Y, A, B | X, Y, A, B | 1, 2, 3, 4 | 7, 8, 9, 0 |
| Buzzer | RT ou LT | Espaço | Enter |
| Navegar | Direcional ou manípulo | W, A, S, D | Setas |
| Anular uma pergunta duvidosa | View | Backspace | Backspace |
| Pausa | Menu | Esc | Esc |

No Windows, F11 alterna o ecrã inteiro.

## Instalar na Xbox

**Ativar o Developer Mode (só uma vez)**

1. Cria uma conta de programador individual em <https://storedeveloper.microsoft.com>.
2. Na Xbox, instala a app **Xbox Dev Mode** da Microsoft Store e abre-a. Aparece um código.
3. No site indicado no ecrã, entra com a conta de programador e escreve o código. A consola reinicia em Developer Mode.
4. No Dev Home, abre **Remote Access Settings**, liga **Enable Xbox Device Portal** e escolhe um utilizador e uma palavra-passe. Fica no ecrã um endereço parecido com `https://192.168.1.20:11443`.

**Instalar o jogo (e cada versão nova)**

1. No telemóvel ou no computador, na mesma rede da Xbox, descarrega `QuemSabeCarrega-Xbox.zip` da [última versão](https://github.com/codediogoafonso/quem-sabe-carrega/releases/latest) e extrai-o.
2. Abre no browser o endereço que a Xbox mostra. O aviso do certificado é normal: continua.
3. Em **My games & apps**, carrega em **Add** e escolhe `1-QuemSabeCarrega.msix`.
4. Em **Next**, junta `2-Dependencia-1.appx` e carrega em **Start**.
5. No Dev Home, seleciona o jogo, carrega em **View**, abre **View details** e muda **App type** para **Game**.
6. Abre o jogo. Para voltares aos teus outros jogos, usa **Leave developer mode**.

## Compilar em Linux

    g++ -std=c++17 -O2 src/jogo.cpp src/gl_sdl.cpp -o jogo -lSDL2 -lGL
    ./jogo                 # jogar
    ./jogo --simula 10     # dez partidas automáticas, para apanhar erros
