#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <unistd.h>

// COLORS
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

// MACROS
#define COLUNAS 10
#define LINHAS 10
#define MIN 0
#define MAX 9
#define POSICOES 8
#define QUADRADOS_TOTAIS (COLUNAS * LINHAS)

int frequencia_bombas = 0;

typedef struct {
    char caractere;
    int eh_bomba;
    int esta_aberto;
} quadrado;

quadrado tabuleiro[LINHAS][COLUNAS];

void montar_tabuleiro(void);
void ver_tabuleiro(int mostrar_bombas);
void adiciona_bandeira(int pos[2]);
void jogar(void);
void abre_espaco(int pos[2]);

int conta_quadrados(char *item);
int valida_posicao(int pos[2]);
void limpa_buffer(void);

int main(void) {
    int dificuldade = 0;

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

    montar_tabuleiro();

    int bombas = conta_quadrados("bomba");
    int abertos = conta_quadrados("aberto");
    int restantes = QUADRADOS_TOTAIS - bombas - abertos;

    while (restantes > 0) {
        system("clear");

        ver_tabuleiro(0);

        jogar();

        bombas = conta_quadrados("bomba");
        abertos = conta_quadrados("aberto");
        restantes = QUADRADOS_TOTAIS - bombas - abertos;

        system("clear");
    }

    ver_tabuleiro(1);
    printf("Você ganhou!\n");

    return 0;
}

void montar_tabuleiro(void) {
    // Gerando seed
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

void ver_tabuleiro(int mostrar_bombas) {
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

void adiciona_bandeira(int pos[2]) {
    quadrado item = tabuleiro[pos[0]][pos[1]];
    if (item.caractere == 'x') {
        tabuleiro[pos[0]][pos[1]].caractere = ' ';
    } else {
        tabuleiro[pos[0]][pos[1]].caractere = 'x';
    }
}

void jogar(void) {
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
            ver_tabuleiro(1);
            exit(0);
        }

        tabuleiro[pos[0]][pos[1]].esta_aberto = 1;
        tabuleiro[pos[0]][pos[1]].caractere = '0';
        abre_espaco(pos);
    } else {
        adiciona_bandeira(pos);
    }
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
            abre_espaco(posicoes_disponiveis[i]);
        }
    }
}

int conta_quadrados(char *item) {
    int total = 0;

    for (int i = 0; i < LINHAS; i++) {
        for (int j = 0; j < COLUNAS; j++) {
            if (strcmp(item, "bomba") == 0) {
                if (tabuleiro[i][j].eh_bomba) {
                    total++;
                }
            } else if (strcmp(item, "aberto") == 0) {
                if (tabuleiro[i][j].esta_aberto) {
                    total++;
                }
            }
        }
    }

    return total;
}

int valida_posicao(int pos[2]) { return ((pos[0] < MIN) || (pos[0] > MAX)) || ((pos[1] < MIN) || (pos[1] > MAX)); }

void limpa_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}
