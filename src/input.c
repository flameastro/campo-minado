#include <stdio.h>

void limpa_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}
