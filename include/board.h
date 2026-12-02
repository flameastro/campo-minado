#ifndef BOARD_H
#define BOARD_H

#define COLUNAS 10
#define LINHAS 10
#define MIN 0
#define MAX 9
#define POSICOES 8

typedef struct {
    char caractere;
    int eh_bomba;
    int esta_aberto;
} quadrado;

void montar_tabuleiro(int frequencia_bombas, quadrado tabuleiro[LINHAS][COLUNAS]);
int conta_bombas(quadrado tabuleiro[LINHAS][COLUNAS]);
int conta_abertos(quadrado tabuleiro[LINHAS][COLUNAS]);
int posicao_eh_valida(int pos[2]);

#endif // BOARD_H
