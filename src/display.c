#include <stdio.h>

#define WHITE "\x1b[37m"
#define RED "\x1b[31m"
#define GREEN "\x1b[32m"
#define ORANGE "\x1b[38;2;255;165;0m"
#define YELLOW "\x1b[33m"
#define BLUE "\x1b[34m"
#define MAGENTA "\x1b[35m"
#define CYAN "\x1b[36m"
#define PINK "\x1b[38;2;255;105;180m"
#define SKY_BLUE "\x1b[38;2;135;206;235m"
#define TEAL "\x1b[38;2;0;128;128m"
#define DARK_GRAY "\x1b[90m"
#define RESET "\x1b[0m"

#define COLUNAS 10
#define LINHAS 10
#define MIN 0
#define MAX 9

typedef struct {
    char caractere;
    int eh_bomba;
    int esta_aberto;
} quadrado;

void ver_tabuleiro(int mostrar_bombas, quadrado tabuleiro[LINHAS][COLUNAS]) {
    char letras[] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J'};

    printf(" ");
    for (int k = 0; k < LINHAS; k++) {
        printf(DARK_GRAY "   %d" RESET, k);
    }

    printf("\n");

    for (int i = 0; i < LINHAS; i++) {
        printf("  -----------------------------------------\n");
        printf(DARK_GRAY "%c " RESET, letras[i]);
        for (int j = 0; j < COLUNAS; j++) {
            quadrado item = tabuleiro[i][j];

            if ((mostrar_bombas == 1) && (item.eh_bomba)) {
                printf("|💣︎ ");
            } else {
                char caracteres[] = {' ', '0', '1', '2', '3', '4', '5', '6', '7', '8', 'x'};
                char *cores[] = {WHITE, GREEN, YELLOW, ORANGE, RED, MAGENTA, CYAN, BLUE, PINK, SKY_BLUE, TEAL};
                int tamanho = 11;

                for (int k = 0; k < tamanho; k++) {
                    if (item.caractere == caracteres[k]) {
                        printf("|%s %c " RESET, cores[k], item.caractere);
                    }
                }
            }
        }

        printf("| \n");
    }

    printf("  -----------------------------------------\n");
}
