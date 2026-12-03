#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../src/rb.h"

int main() {
    NoFLA* raiz = criaArv();
    int valores[] = {10, 20, 30, 15, 25, 5, 1, 8};
    int n = sizeof(valores) / sizeof(valores[0]);

    //clock_t ini = clock(); // verificando time de inserção

    for (int i = 0; i < n; i++) {
        insere(&raiz, valores[i]);
    }   

    //clock_t fim = clock();
    
    imprimeArvore(raiz);

    //printf("\n");
    //printf("Insercao: %f segundos\n", (double)(fim - ini) / CLOCKS_PER_SEC);

    printf("\n");

    
    liberaArvore(raiz);
    return 0;
}