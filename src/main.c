#include "board.h"
#include "display.h"
#include "game.h"
#include "input.h"
#include <stdio.h>
#include <stdlib.h>

#define QUADRADOS_TOTAIS (COLUNAS * LINHAS)

quadrado tabuleiro[LINHAS][COLUNAS];

int main(void) {
    int dificuldade = 0, frequencia_bombas = 0;

    do {
        printf("Escolha a dificuldade (1-3)\n");
        printf("---------------------------\n");
        printf("1 - Fácil\n");
        printf("2 - Médio\n");
        printf("3 - Difícil\n");
        printf("---------------------------\n");

        scanf("%d", &dificuldade);
    } while ((dificuldade < 1) || (dificuldade > 3));

    if (dificuldade == 1) {
        frequencia_bombas = 15;
    } else if (dificuldade == 2) {
        frequencia_bombas = 10;
    } else {
        frequencia_bombas = 5;
    }

    limpa_buffer();

    montar_tabuleiro(frequencia_bombas, tabuleiro);

    int bombas = conta_quadrados("bomba", tabuleiro);
    int abertos = conta_quadrados("aberto", tabuleiro);
    int restantes = QUADRADOS_TOTAIS - bombas - abertos;

    while (restantes > 0) {
        system("clear");

        ver_tabuleiro(0, tabuleiro);

        jogar(tabuleiro);

        bombas = conta_quadrados("bomba", tabuleiro);
        abertos = conta_quadrados("aberto", tabuleiro);
        restantes = QUADRADOS_TOTAIS - bombas - abertos;

        system("clear");
    }

    ver_tabuleiro(1, tabuleiro);
    printf("Você ganhou!\n");

    return 0;
}
