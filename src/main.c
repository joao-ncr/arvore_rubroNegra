#include <stdio.h>
#include "rb.h"
#include "menu.h"

int main(void) {
    NoFLA* raiz = criaArv();
    int opcao;

    do {
        exibeMenu();
        int resultado = leInteiro(&opcao);
        if (resultado == -1) {
            opcao = 0; // Fim da entrada: encerra como a opcao 0, liberando a memoria
        } else if (resultado == 0) {
            printf("Entrada invalida, tente novamente.\n");
            opcao = -1;
            continue;
        }
        executaOpcao(&raiz, opcao);
    } while (opcao != 0);

    return 0;
}
