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
    tabuleiro[pos[0]][pos[1]].esta_aberto = 1; // define o quadrado da posição atual como aberto
    int tot = 0; // quantidade de bombas ao redor (máximo de 8 quadrados podem ter a bomba)

    // cria quadrados individuais representando todas as posições possíveis
    quadrado superior_esquerda = tabuleiro[pos[0] - 1][pos[1] - 1];
    quadrado superior = tabuleiro[pos[0]][pos[1] - 1];
    quadrado superior_direita = tabuleiro[pos[0] + 1][pos[1] - 1];
    quadrado direita = tabuleiro[pos[0] + 1][pos[1]];
    quadrado inferior_direita = tabuleiro[pos[0] + 1][pos[1] + 1];
    quadrado inferior = tabuleiro[pos[0]][pos[1] + 1];
    quadrado inferior_esquerda = tabuleiro[pos[0] - 1][pos[1] + 1];
    quadrado esquerda = tabuleiro[pos[0] - 1][pos[1]];

    // coloca-as num array
    quadrado posicoes[POSICOES] = {superior_esquerda, superior, superior_direita,  direita,
                                   inferior_direita,  inferior, inferior_esquerda, esquerda};

    // cria um array para as posições de cada quadrado individual
    int posicoes_tabuleiro[POSICOES][2] = {{pos[0] - 1, pos[1] - 1}, {pos[0], pos[1] - 1},     {pos[0] + 1, pos[1] - 1},
                                           {pos[0] + 1, pos[1]},     {pos[0] + 1, pos[1] + 1}, {pos[0], pos[1] + 1},
                                           {pos[0] - 1, pos[1] + 1}, {pos[0] - 1, pos[1]}};

    int posicoes_disponiveis[POSICOES][2];

    int quant_posicoes = 0;
    for (int i = 0; i < POSICOES; i++) {
        if ((posicao_eh_valida(posicoes_tabuleiro[i])) && (!posicoes[i].eh_bomba) &&
            (!tabuleiro[posicoes_tabuleiro[i][0]][posicoes_tabuleiro[i][1]].esta_aberto)) {
            posicoes_disponiveis[quant_posicoes][0] = posicoes_tabuleiro[i][0];
            posicoes_disponiveis[quant_posicoes][1] = posicoes_tabuleiro[i][1];

            quant_posicoes++;
        }
    }

    // incrementando a variável
    for (int i = 0; i < POSICOES; i++) {
        if ((posicao_eh_valida(posicoes_tabuleiro[i])) && (posicoes[i].eh_bomba)) {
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
        printf("Escolha uma posição válida (ex:c A0 ou b A0): ");
        res = scanf("%c %c%d", &operacao, &pos1, &pos2);

        // convertendo pos1 para int
        pos1 -= 17; // modificando pelo ASCII
        pos1 -= '0';

        // adicionando pos1 e pos2 no array pos
        pos[0] = pos1;
        pos[1] = pos2;

        // atribui à variável item quadrado da tabuleiro na posição escolhida e verifica se está aberto
        item = tabuleiro[pos[0]][pos[1]];
        if (item.esta_aberto) {
            printf("Esse quadrado já foi aberto!\n");
        }

        limpa_buffer();
    } while ((item.esta_aberto) || (!posicao_eh_valida(pos)) || (res == 1) || ((operacao != 'c') && (operacao != 'b')));

    if (operacao == 'c') {
        if (item.eh_bomba) {
            ver_tabuleiro(1, tabuleiro);
            printf("Você perdeu, acertou uma bomba!\n");
            exit(0);
        }

        tabuleiro[pos[0]][pos[1]].esta_aberto = 1;
        tabuleiro[pos[0]][pos[1]].caractere = '0';
        abre_espaco(pos, tabuleiro);
    } else {
        adiciona_bandeira(pos, tabuleiro);
    }
}
