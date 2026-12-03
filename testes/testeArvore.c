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
        insere(&raiz, valores[i]);
    }

    printf("Arvore base para testes:\n");
    imprimeArvore(raiz);

    return raiz;

}

int main() {
    NoFLA* raiz;

// Inserir 1 até 1000 em ordem crescente
    raiz = criaArv();


    for (int i = 1; i <= 1000; i++) {
        insere(&raiz, i);
        confere(raiz);
    }
    assert(contaNos(raiz) == 1000);
    liberaArvore(raiz);
    printf("OK: insercao crescente\n");

    // Inserir 1000 até 1 em ordem decrescente
    raiz = criaArv();
    for (int i = 1000; i >= 1; i--) {
        insere(&raiz, i);
        confere(raiz);
    }
    assert(contaNos(raiz) == 1000);
    liberaArvore(raiz);
    printf("OK: insercao decrescente\n");

// Verificando propridades com a arvore base

//Chave repetida
    raiz = arvoreBase();
    assert(insere(&raiz, 15) == 0);
    assert(contaNos(raiz) == 8);
    liberaArvore(raiz);
    printf("OK: chave repetida\n");

// Remover uma folha (15)
    raiz = arvoreBase();
    assert(removeChave(&raiz, 15) == 1);
    confere(raiz);
    liberaArvore(raiz);
    printf("OK: remocao de folha\n");

 // Remover nó com um filho (30 só tem o filho 25)
    raiz = arvoreBase();
    assert(removeChave(&raiz, 30) == 1);
    confere(raiz);
    liberaArvore(raiz);
    printf("OK: remocao de no com um filho\n");

 // Remover nó com dois filhos (10)
    raiz = arvoreBase();
    assert(removeChave(&raiz, 10) == 1);
    confere(raiz);
    liberaArvore(raiz);
    printf("OK: remocao de no com dois filhos\n");

// Remover a raiz (20)
    raiz = arvoreBase();
    assert(removeChave(&raiz, 20) == 1);
    confere(raiz);
    liberaArvore(raiz);
    printf("OK: remocao da raiz\n");

// Remover todas as chaves
    raiz = criaArv();
    for (int i = 1; i <= 1000; i++) {
        insere(&raiz, i);
    }
    for (int i = 1; i <= 1000; i++) {
        assert(removeChave(&raiz, i) == 1);
        confere(raiz);
    }
    assert(raiz == NULL);
    printf("OK: remover todas as chaves\n");

    printf("\nTodos os testes passaram.\n");
    return 0;
}