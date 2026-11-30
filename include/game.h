#include "board.h"

#ifndef GAME_H
#define GAME_H

void adiciona_bandeira(int pos[2], quadrado tabuleiro[LINHAS][COLUNAS]);
void abre_espaco(int pos[2], quadrado tabuleiro[LINHAS][COLUNAS]);
void jogar(quadrado tabuleiro[LINHAS][COLUNAS]);

#endif // GAME_H
