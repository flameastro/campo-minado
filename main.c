#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>

#define COLUNAS 10
#define LINHAS 10
#define CHANCE_BOMBA 5
#define MIN 0
#define MAX 9
#define POSICOES 8

typedef struct {
    char caractere;
    int eh_bomba;
    int esta_aberto;
} quadrado;

quadrado tabuleiro[LINHAS][COLUNAS];

void montar_tabuleiro(void);
void ver_tabuleiro(int mostrar_bombas);

int main(void) {
    montar_tabuleiro();
    ver_tabuleiro(1);

    return 0;
}

void montar_tabuleiro(void) {
    struct timeval tv;

    gettimeofday(&tv, NULL);

    srand((unsigned int)tv.tv_usec);

    for (int i = 0; i < LINHAS; i++) {
        for (int j = 0; j < COLUNAS; j++) {
            tabuleiro[i][j].eh_bomba = (rand() % CHANCE_BOMBA == 0);
            tabuleiro[i][j].esta_aberto = 0;
            // strcpy(tabuleiro[i][j].caractere, " ");
            tabuleiro[i][j].caractere = ' ';
        }
    }
}

void ver_tabuleiro(int mostrar_bombas) {
    printf(" ");
    for (int k = 0; k < LINHAS; k++) {
        printf("   %d", k);
    }

    printf("\n");

    for (int i = 0; i < LINHAS; i++) {
        printf("  -----------------------------------------\n");
        printf("%d ", i);
        for (int j = 0; j < COLUNAS; j++) {
            quadrado item = tabuleiro[i][j];

            if ((mostrar_bombas == 1) && (item.eh_bomba)) {
                printf("|💣︎ ");
            } else {
                printf("| %c ", item.caractere);
            }
        }

        printf("| \n");
    }

    printf("  -----------------------------------------\n");
}
