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

    printf("--- REGRAS ---\n");
    printf("Seu objetivo é cavar o tabuleiro todo a fim de não cavar uma bomba\n");
    printf("Você pode usar o prefixo c para cavar e b para colocar/remover uma bandeira\n");
    printf("Inserir bandeiras é totalmente opcional, e serve apenas para marcar onde você ACHA que tem uma bomba\n");
    printf("Lances válidos são: c A0, c E4, b G2\n");

    do {
        printf("--- ESCOLHA A DIFICULDADE (1-3) --- \n");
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

    int bombas = conta_bombas(tabuleiro);
    int abertos = conta_abertos(tabuleiro);
    int restantes = QUADRADOS_TOTAIS - bombas - abertos;

    while (restantes > 0) {
        system("clear");

        ver_tabuleiro(0, tabuleiro);

        jogar(tabuleiro);

        abertos = conta_abertos(tabuleiro);
        restantes = QUADRADOS_TOTAIS - bombas - abertos;

        system("clear");
    }

    ver_tabuleiro(1, tabuleiro);
    printf("Você ganhou!\n");

    return 0;
}
