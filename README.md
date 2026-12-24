# Quem sabe, carrega!

Concurso de perguntas para dois jogadores, para Xbox (Developer Mode) e Windows.

| Pasta | O que tem |
| --- | --- |
| `src/jogo.cpp` | Regras, rondas, ecrãs e câmaras |
| `src/pessoa.h` | Personagens, poses e personalização |
| `src/som.h` | Efeitos e música, feitos por síntese |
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
| Pausa | Menu | Esc | Esc |

No Windows, F11 alterna o ecrã inteiro.

## Instalar na Xbox

1. Na Xbox, instala a app **Xbox Dev Mode** da loja e segue os passos para ativar o Developer Mode com a tua conta de programador.
2. Reinicia em Developer Mode. No Dev Home, ativa o acesso remoto (**Remote Access**) e define um utilizador e uma palavra-passe.
3. No GitHub, abre **Actions**, escolhe a última compilação com sucesso e descarrega **Xbox**. Extrai o ficheiro.
4. No browser do computador, abre o endereço que o Dev Home mostra e aceita o aviso do certificado.
5. Em **My games & apps**, escolhe **Add**. Junta o ficheiro `.msix` (ou `.appx`) e, quando pedir dependências, o ficheiro da pasta `Dependencies\x64`.
6. No Dev Home, seleciona o jogo, carrega em **View**, abre **View details** e muda **App type** para **Game**. Assim o jogo tem acesso a mais memória e potência.
7. Abre o jogo.

## Compilar em Linux

    g++ -std=c++17 -O2 src/jogo.cpp src/gl_sdl.cpp -o jogo -lSDL2 -lGL
    ./jogo                 # jogar
    ./jogo --simula 10     # dez partidas automáticas, para apanhar erros
