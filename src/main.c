#include <stdio.h>
#include "rb.h"
#include "menu.h"

int main(void) {
    NoFLA* raiz = criaArv();
    int opcao;

    do {
        exibeMenu();
        if (!leInteiro(&opcao)) {
            printf("Entrada invalida, tente novamente.\n");
            opcao = -1;
            continue;
        }
        executaOpcao(&raiz, opcao);
    } while (opcao != 0);

    return 0;
}
