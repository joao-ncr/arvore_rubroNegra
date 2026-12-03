#include <stdio.h>
#include <assert.h>
#include "../src/rb.h"
#include "../src/operacoes.h"
#include "../src/verifica.h"

//Testes com assert para verificar se a árvore rubro-negra mantém suas propriedades após inserções e deleções.

// Chama verificaPropriedades, se falhar, mostra o motivo e para.
void confere(NoFLA* raiz) {
    char motivo[200];
    int ok = verificaPropriedades(raiz, motivo, sizeof(motivo));
    if (!ok) {
        printf("FALHA: %s\n", motivo);
    }
    assert(ok);
}

//Árvore com 10, 20, 30, 15, 25, 5, 1, 8 (raiz = 20)
// Arvore base para os testes
NoFLA* arvoreBase() {
    NoFLA* raiz = criaArv();
    int valores[] = {10, 20, 30, 15, 25, 5, 1, 8};
    for (int i = 0; i < 8; i++) {
        insert(&raiz, valores[i]);
    }
    return raiz;
}

