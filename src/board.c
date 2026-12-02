#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <unistd.h>

#define COLUNAS 10
#define LINHAS 10
#define MIN 0
#define MAX 9

typedef struct {
    char caractere;
    int eh_bomba;
    int esta_aberto;
} quadrado;

void montar_tabuleiro(int frequencia_bombas, quadrado tabuleiro[LINHAS][COLUNAS]) {
    struct timeval tv;
    gettimeofday(&tv, NULL);

    unsigned int seed = (unsigned int)(tv.tv_sec ^ (tv.tv_usec << 12) ^ getpid());
    srand(seed);

    for (int i = 0; i < LINHAS; i++) {
        for (int j = 0; j < COLUNAS; j++) {
            tabuleiro[i][j].eh_bomba = (rand() % frequencia_bombas == 0);
            tabuleiro[i][j].esta_aberto = 0;
            tabuleiro[i][j].caractere = ' ';
        }
    }
}

int conta_bombas(quadrado tabuleiro[LINHAS][COLUNAS]) {
    int total = 0;

    for (int i = 0; i < LINHAS; i++) {
        for (int j = 0; j < COLUNAS; j++) {
            if (tabuleiro[i][j].eh_bomba) {
                total++;
            }
        }
    }

    return total;
}

int conta_abertos(quadrado tabuleiro[LINHAS][COLUNAS]) {
    int total = 0;

    for (int i = 0; i < LINHAS; i++) {
        for (int j = 0; j < COLUNAS; j++) {
            if (tabuleiro[i][j].esta_aberto) {
                total++;
            }
        }
    }

    return total;
}

int posicao_eh_valida(int pos[2]) {
    return ((pos[0] >= MIN) && (pos[0] <= MAX)) && ((pos[1] >= MIN) && (pos[1] <= MAX));
}
