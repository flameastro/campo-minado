#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>

// TODO: adicionar dificuldades
// TODO: adicionar cores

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
int valida_posicao(int pos[2]);
void jogar(void);
void abre_espaco(int pos[2]);

int main(void) {
    montar_tabuleiro();

    while (1) {
        ver_tabuleiro(1);
        jogar();
    }

    return 0;
}

void abre_espaco(int pos[2]) {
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

    // mostrando
    // for (int i = 0; i < quant_posicoes; i++) {
    //     printf("%d ", posicoes_disponiveis[i].esta_aberto);
    // }

    // incrementando a variável
    for (int i = 0; i < POSICOES; i++) {
        if ((!valida_posicao(posicoes_tabuleiro[i])) && (posicoes[i].eh_bomba)) {
            tot++;
        }
    }

    char ch = (char)(tot + '0');
    tabuleiro[pos[0]][pos[1]].caractere = ch;

    // printf("Bombas perto: %d\n", tot);
    // printf("Quantidade de posições disponíveis: %d\n", quant_posicoes);

    if (tot == 0) {
        for (int i = 0; i < quant_posicoes; i++) {
            abre_espaco(posicoes_disponiveis[i]);
        }
    }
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

int valida_posicao(int pos[2]) { return ((pos[0] < MIN) || (pos[0] > MAX)) || ((pos[1] < MIN) || (pos[1] > MAX)); }

void jogar(void) {
    int pos[2];
    quadrado item;

    do {
        // TODO: Verificar entrada (verificar se o user digitou char/char *)

        printf("Escolha uma posição válida (ex:0 1): ");
        scanf("%d %d", &pos[0], &pos[1]);
        item = tabuleiro[pos[0]][pos[1]];
    } while ((item.esta_aberto) || (valida_posicao(pos) == 1));

    if (item.eh_bomba) {
        printf("Você acertou uma bomba!\n");
        ver_tabuleiro(1);
        exit(0);
    }

    tabuleiro[pos[0]][pos[1]].esta_aberto = 1;
    tabuleiro[pos[0]][pos[1]].caractere = '0';
    abre_espaco(pos);
}
