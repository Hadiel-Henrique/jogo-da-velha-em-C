#include <stdio.h>
#include <stdlib.h>

// Função para imprimir o tabuleiro
void imprimirTabuleiro(char tabuleiro[3][3]) {
     //Limpa a tela do terminal
    system("clear");

    printf("--- JOGO DA VELHA ---\n");
    printf("\n");

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf(" %c ", tabuleiro[i][j]);

            // Adiciona a divisória vertical entre as colunas
            if (j < 2) {
                printf("|");
            }
        }

        printf("\n");

        // Adiciona a divisória horizontal entre as linhas
        if (i < 2) {
            printf("-----------\n");
        }
    }

    printf("\n");
}

// Função para verificar vitória
int verificarVitoria(char jogador, char tabuleiro[3][3]) {

    for (int i = 0; i < 3; i++) {

        if ((tabuleiro[i][0] == jogador && tabuleiro[i][1] == jogador && tabuleiro[i][2] == jogador) ||
            (tabuleiro[0][i] == jogador && tabuleiro[1][i] == jogador && tabuleiro[2][i] == jogador)) {

            return 1;
        }
    }
    // Verifica as duas diagonais possíveis
    if ((tabuleiro[0][0] == jogador && tabuleiro[1][1] == jogador && tabuleiro[2][2] == jogador) ||
        (tabuleiro[0][2] == jogador && tabuleiro[1][1] == jogador && tabuleiro[2][0] == jogador)) {

        return 1;
    }

    return 0;
}

int main() {
    // Inicializa o tabuleiro com os números das posições
    char tabuleiro[3][3] = {
        {'1','2','3'},
        {'4','5','6'},
        {'7','8','9'}
    };

    char jogadorAtual = 'X';
    int escolha;
    int linha;
    int coluna;
    int contadorJogadas = 0;
    int venceu = 0;

    // Loop principal: continua até atingir o máximo de jogadas (9)
    while (contadorJogadas < 9 && !venceu) {

        imprimirTabuleiro(tabuleiro);

        printf("Rodada %d - Jogador %c, escolha uma posição (1-9): ", contadorJogadas + 1, jogadorAtual);

        if (scanf("%d", &escolha) != 1) {

            printf("Erro: Digite um número!\n");

            while(getchar() != '\n');

            continue;
        }
        //Conversão do numero para a posição
        linha = (escolha - 1) / 3;
        coluna = (escolha - 1) % 3;
        //Verifica se a posição é valida
        if (escolha < 1 || escolha > 9 || tabuleiro[linha][coluna] == 'X' || tabuleiro[linha][coluna] == 'O') {

            printf("Posição inválida! Pressione Enter para tentar novamente...");

            while(getchar() != '\n');
            getchar();

            continue;
        }

        tabuleiro[linha][coluna] = jogadorAtual;

        contadorJogadas++;

        if (verificarVitoria(jogadorAtual, tabuleiro)) {

            venceu = 1;
        // Alterna o turno entre os jogadores
        } else {

            if (jogadorAtual == 'X') {
                jogadorAtual = 'O';
            } else {
                jogadorAtual = 'X';
            }
        }
    }

    imprimirTabuleiro(tabuleiro);

    if (venceu) {

        printf("FIM DE JOGO! O Jogador %c venceu na rodada %d!\n", jogadorAtual, contadorJogadas);

    } else {

        printf("EMPATE! Deu velha.\n");
    }

    return 0;
}