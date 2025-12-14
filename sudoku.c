#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

#define TAM 9

// Função para imprimir o tabuleiro
void imprimir_tabuleiro(int tabuleiro[TAM][TAM]) {

    // Exibe o cabeçalho do jogo
    printf("_\n");
    printf("\n");
    printf("       SUDOKU       \n");
    printf("_\n");
    system("cls");
    printf("\n");
    for (int i = 0; i < TAM; i++) {
        if (i % 3 == 0 && i != 0) {
            printf("---------------------\n"); // Linha separadora horizontal
        }
        for (int j = 0; j < TAM; j++) {
            if (j % 3 == 0 && j != 0) {
                printf("| "); // Linha separadora vertical
            }
            if (tabuleiro[i][j] == 0)
                printf(". ");
            else
                printf("%d ", tabuleiro[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Função para verificar se o número pode ser colocado na posição (linha, coluna)
int verificar_posicao_valida(int tabuleiro[TAM][TAM], int linha, int coluna, int numero) {
    // Verificar se o número já existe na linha
    for (int i = 0; i < TAM; i++) {
        if (tabuleiro[linha][i] == numero) {
            return 0; // Número já existe na linha
        }
    }

    // Verificar se o número já existe na coluna
    for (int i = 0; i < TAM; i++) {
        if (tabuleiro[i][coluna] == numero) {
            return 0; // Número já existe na coluna
        }
    }

    // Verificar se o número já existe no bloco 3x3
    int inicio_linha = (linha / 3) * 3;
    int inicio_coluna = (coluna / 3) * 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (tabuleiro[inicio_linha + i][inicio_coluna + j] == numero) {
                return 0; // Número já existe no bloco
            }
        }
    }

    return 1; // Número pode ser colocado na posição
}

// Função para resolver o Sudoku (usando backtracking)
int resolver_sudoku(int tabuleiro[TAM][TAM], int linha, int coluna) {
    if (linha == TAM) {
        return 1; // Sudoku completo
    }

    // Se a coluna chegou no final, passe para a próxima linha
    if (coluna == TAM) {
        return resolver_sudoku(tabuleiro, linha + 1, 0);
    }

    // Se a posição já está preenchida, continue para a próxima célula
    if (tabuleiro[linha][coluna] != 0) {
        return resolver_sudoku(tabuleiro, linha, coluna + 1);
    }

    // Tente colocar números aleatórios de 1 a 9 na posição atual
    int numeros[TAM] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    for (int i = 0; i < TAM; i++) {
        int temp = numeros[i];
        int randomIndex = rand() % TAM;
        numeros[i] = numeros[randomIndex];
        numeros[randomIndex] = temp;
    }

    for (int k = 0; k < TAM; k++) {
        int numero = numeros[k];
        if (verificar_posicao_valida(tabuleiro, linha, coluna, numero)) {
            tabuleiro[linha][coluna] = numero;

            // Recursivamente tente resolver o próximo
            if (resolver_sudoku(tabuleiro, linha, coluna + 1)) {
                return 1;
            }

            // Se falhar, desfaz a tentativa
            tabuleiro[linha][coluna] = 0;
        }
    }

    return 0; // Não foi possível resolver
}

// Função para gerar o Sudoku completo
void gerar_sudoku_completo(int tabuleiro[TAM][TAM]) {
    // Zera o tabuleiro
    for (int i = 0; i < TAM; i++) {
        for (int j = 0; j < TAM; j++) {
            tabuleiro[i][j] = 0;
        }
    }

    // Preenche o Sudoku com backtracking
    resolver_sudoku(tabuleiro, 0, 0);
}

// Função para remover alguns números aleatoriamente do Sudoku
void esconder_numeros(int tabuleiro[TAM][TAM], int dificuldade) {
    int num_remover = dificuldade; // Quantidade de números a remover

    while (num_remover > 0) {
        int linha = rand() % TAM;
        int coluna = rand() % TAM;

        if (tabuleiro[linha][coluna] != 0) {
            tabuleiro[linha][coluna] = 0;
            num_remover--;
        }
    }
}

// Função para verificar se o tabuleiro está completo
int verificar_sucesso(int tabuleiro[TAM][TAM]) {
    for (int i = 0; i < TAM; i++) {
        for (int j = 0; j < TAM; j++) {
            if (tabuleiro[i][j] == 0) {
                return 0; // Ainda existem posições vazias
            }
        }
    }
    return 1; // Tabuleiro completo
}

int main() {
    // Definir o locale para Português
    setlocale(LC_ALL, "Portuguese");

    int tabuleiro[TAM][TAM];
    int linha, coluna, numero, dificuldade;
    int opcao;

    srand(time(NULL));

    // Primeiro menu
    printf("___________________\n");
    printf("       SUDOKU       \n");
    printf("____________________\n");
    printf("Digite 1 para continuar: ");
    scanf("%d", &opcao);

    if (opcao != 1) {
        printf("Opção inválida! Encerrando o programa.\n");
        return 0;
    }

    // Segundo menu
    printf("\nUm projeto feito por Ketlin, Joice, Inacio, Kailane, Kemily e Mateus.\n");
    printf("Digite 1 para começar o jogo: ");
    scanf("%d", &opcao);

    if (opcao != 1) {
        printf("Opcao invalida! Encerrando o programa.\n");
        return 0;
    }

    while (1) {
        gerar_sudoku_completo(tabuleiro);

        printf("Escolha a dificuldade (número de espaços vazios): ");
        scanf("%d", &dificuldade);

        esconder_numeros(tabuleiro, dificuldade);

        while (1) {
            imprimir_tabuleiro(tabuleiro);

            if (verificar_sucesso(tabuleiro)) {
                printf("Parabens! Voce completou o Sudoku!\n");
                break;
            }

            printf("Informe a linha (1-9) ou 0 para gerar um novo Sudoku: ");
            scanf("%d", &linha);

            if (linha == 0) {
                printf("Gerando novo tabuleiro...\n");
                break;
            }

            printf("Informe a coluna (1-9): ");
            scanf("%d", &coluna);

            printf("Informe o número (1-9): ");
            scanf("%d", &numero);

            if (linha < 1 || linha > 9 || coluna < 1 || coluna > 9 || !verificar_posicao_valida(tabuleiro, linha - 1, coluna - 1, numero)) {
                printf("Movimento invalido! Tente novamente.\n");
                continue;
            }

            tabuleiro[linha - 1][coluna - 1] = numero;
        }
    }

    return 0;
}