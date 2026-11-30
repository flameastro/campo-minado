#include "board.h"
#include "display.h"
#include "input.h"
#include <stdio.h>
#include <stdlib.h>

void adiciona_bandeira(int pos[2], quadrado tabuleiro[LINHAS][COLUNAS]) {
    quadrado item = tabuleiro[pos[0]][pos[1]];
    if (item.caractere == 'x') {
        tabuleiro[pos[0]][pos[1]].caractere = ' ';
    } else {
        tabuleiro[pos[0]][pos[1]].caractere = 'x';
    }
}

void abre_espaco(int pos[2], quadrado tabuleiro[LINHAS][COLUNAS]) {
    tabuleiro[pos[0]][pos[1]].esta_aberto = 1;

    int tot = 0; // quantidade de bombas ao redor (máximo de 8 quadrados podem ter a bomba)

    quadrado superior_esquerda = tabuleiro[pos[0] - 1][pos[1] - 1];
    quadrado superior = tabuleiro[pos[0]][pos[1] - 1];
    quadrado superior_direita = tabuleiro[pos[0] + 1][pos[1] - 1];
    quadrado direita = tabuleiro[pos[0] + 1][pos[1]];
    quadrado inferior_direita = tabuleiro[pos[0] + 1][pos[1] + 1];
    quadrado inferior = tabuleiro[pos[0]][pos[1] + 1];
    quadrado inferior_esquerda = tabuleiro[pos[0] - 1][pos[1] + 1];
    quadrado esquerda = tabuleiro[pos[0] - 1][pos[1]];

    quadrado posicoes[POSICOES] = {superior_esquerda, superior, superior_direita,  direita,
                                   inferior_direita,  inferior, inferior_esquerda, esquerda};

    int posicoes_tabuleiro[POSICOES][2] = {{pos[0] - 1, pos[1] - 1}, {pos[0], pos[1] - 1},     {pos[0] + 1, pos[1] - 1},
                                           {pos[0] + 1, pos[1]},     {pos[0] + 1, pos[1] + 1}, {pos[0], pos[1] + 1},
                                           {pos[0] - 1, pos[1] + 1}, {pos[0] - 1, pos[1]}};

    // Descobrir a quantidade de posições disponiveis
    int posicoes_disponiveis[POSICOES][2];

    int quant_posicoes = 0;
    for (int i = 0; i < POSICOES; i++) {
        if ((!valida_posicao(posicoes_tabuleiro[i])) && (!posicoes[i].eh_bomba) &&
            (!tabuleiro[posicoes_tabuleiro[i][0]][posicoes_tabuleiro[i][1]].esta_aberto)) {
            posicoes_disponiveis[quant_posicoes][0] = posicoes_tabuleiro[i][0];
            posicoes_disponiveis[quant_posicoes][1] = posicoes_tabuleiro[i][1];

            quant_posicoes++;
        }
    }

    // incrementando a variável
    for (int i = 0; i < POSICOES; i++) {
        if ((!valida_posicao(posicoes_tabuleiro[i])) && (posicoes[i].eh_bomba)) {
            tot++;
        }
    }

    char ch = (char)(tot + '0');
    tabuleiro[pos[0]][pos[1]].caractere = ch;

    if (tot == 0) {
        for (int i = 0; i < quant_posicoes; i++) {
            abre_espaco(posicoes_disponiveis[i], tabuleiro);
        }
    }
}

void jogar(quadrado tabuleiro[LINHAS][COLUNAS]) {
    char operacao = ' ';

    char pos1 = ' ';
    int pos2 = 0;
    int pos[2];

    quadrado item;
    int res;

    do {
        printf("\"c\" para cavar | \"b\" para colocar/remover bandeira: ");
        scanf("%c", &operacao);

        limpa_buffer();
    } while ((operacao != 'c') && (operacao != 'b'));

    do {
        printf("Escolha uma posição válida (ex:A0): ");
        res = scanf("%c%d", &pos1, &pos2);

        // convertendo pos1 para int
        pos1 -= 17; // modificando pelo ASCII
        pos1 -= '0';

        // adicionando pos1 e pos2 no array pos
        pos[0] = pos1;
        pos[1] = pos2;

        item = tabuleiro[pos[0]][pos[1]];
        if (item.esta_aberto) {
            printf("Esse quadrado já foi aberto!\n");
        }

        limpa_buffer();
    } while ((item.esta_aberto) || (valida_posicao(pos) == 1) || (res == 1));

    if (operacao == 'c') {
        if (item.eh_bomba) {
            printf("Você acertou uma bomba!\n");
            ver_tabuleiro(1, tabuleiro);
            exit(0);
        }

        tabuleiro[pos[0]][pos[1]].esta_aberto = 1;
        tabuleiro[pos[0]][pos[1]].caractere = '0';
        abre_espaco(pos, tabuleiro);
    } else {
        adiciona_bandeira(pos, tabuleiro);
    }
}
