#include <stdio.h>
#include <stdlib.h>
#include "../src/rb.h"

int main() {
    NoFLA* raiz = criaArv();
    int valores[] = {10, 20, 30, 15, 25, 5, 1, 8};
    int n = sizeof(valores) / sizeof(valores[0]);
    for (int i = 0; i < n; i++) {
        insert(&raiz, valores[i]);
    }   
    
    imprimeArvore(raiz);
    printf("\n");
    liberaArvore(raiz);
    return 0;
}