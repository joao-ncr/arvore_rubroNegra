#include <stdio.h>
#include "operacoes.h"
#include "rb.h"

// Busca iterativa: desce pela arvore seguindo a ordem das chaves.
NoFLA* buscaChave(NoFLA* raiz, int chave) {
    NoFLA* atual = raiz;
    while (atual != NULL && atual->chave != chave) {
        if (chave < atual->chave) {
            atual = atual->esq;
        } else {
            atual = atual->dir;
        }
    }
    return atual;
}

// Imprime as chaves em ordem crescente, separadas por espaco.
void emOrdem(NoFLA* raiz) {
    if (raiz == NULL) {
        return;
    }
    emOrdem(raiz->esq);
    printf("%d ", raiz->chave);
    emOrdem(raiz->dir);
}

// Retorna NULL se a arvore estiver vazia (diferente de arvoreMinima, que nao trata esse caso).
NoFLA* minimo(NoFLA* raiz) {
    if (raiz == NULL) {
        return NULL;
    }
    while (raiz->esq != NULL) {
        raiz = raiz->esq;
    }
    return raiz;
}

NoFLA* maximo(NoFLA* raiz) {
    if (raiz == NULL) {
        return NULL;
    }
    while (raiz->dir != NULL) {
        raiz = raiz->dir;
    }
    return raiz;
}

// Convencao: arvore vazia tem altura 0, arvore com so a raiz tem altura 1.
int altura(NoFLA* raiz) {
    if (raiz == NULL) {
        return 0;
    }
    int alturaEsq = altura(raiz->esq);
    int alturaDir = altura(raiz->dir);
    return 1 + (alturaEsq > alturaDir ? alturaEsq : alturaDir);
}

int contaNos(NoFLA* raiz) {
    if (raiz == NULL) {
        return 0;
    }
    return 1 + contaNos(raiz->esq) + contaNos(raiz->dir);
}

// Busca a chave e delega a remocao para o "motor" da arvore (remover, em rb.c).
int removeChave(NoFLA** raiz, int chave) {
    NoFLA* no = buscaChave(*raiz, chave);
    if (no == NULL) {
        return 0; // Chave nao existe
    }
    remover(raiz, no);
    return 1;
}
