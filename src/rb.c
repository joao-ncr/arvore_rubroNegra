
#include <stdio.h>
#include <stdlib.h>
#include "rb.h"

typedef enum Cor {VERMELHO, PRETO} Cor;

struct NoFLA {
    int chave;
    Cor cor;
    struct NoFLA *esq;
    struct NoFLA *dir;
    struct NoFLA *pai;
};

NoFLA* criaArv() {
    return NULL;
}

int ehVermelho(NoFLA* no) {
     if (no != NULL && no->cor == VERMELHO) {
         return 1;
     }
     return 0 ;
}

void rotacao_esquerda(NoFLA** raiz, NoFLA* x) {

    NoFLA* y = x->dir;
    x->dir = y->esq;
    if (y->esq != NULL) {
        y->esq->pai = x;
    }
    y->pai = x->pai;
    if (x->pai == NULL) {
        *raiz = y;
    } else if (x == x->pai->esq) {
        x->pai->esq = y;
    } else {
        x->pai->dir = y;
    }
    y->esq = x;
    x->pai = y;
}

void rotacao_direita(NoFLA** raiz, NoFLA* y) {
    NoFLA* x = y->esq;
    y->esq = x->dir;
    if (x->dir != NULL) {
        x->dir->pai = y;
    }
    x->pai = y->pai;
    if (y->pai == NULL) {
        *raiz = x;
    } else if (y == y->pai->dir) {
        y->pai->dir = x;
    } else {
        y->pai->esq = x;
    }
    x->dir = y;
    y->pai = x;
}

void insertFixup(NoFLA** raiz, NoFLA* z) {
   NoFLA*y;
   while (z->pai != NULL && z->pai->cor == VERMELHO) {
       if (z->pai == z->pai->pai->esq) {
           y = z->pai->pai->dir;
           if (ehVermelho(y)) {
               z->pai->cor = PRETO;
               y->cor = PRETO;
               z->pai->pai->cor = VERMELHO;
               z = z->pai->pai;
           } else {
               if (z == z->pai->dir) {
                   z = z->pai;
                   rotacao_esquerda(raiz, z);
               }
               z->pai->cor = PRETO;
               z->pai->pai->cor = VERMELHO;
               rotacao_direita(raiz, z->pai->pai);
           }
       } else {
           y = z->pai->pai->esq;
           if (ehVermelho(y)) {
               z->pai->cor = PRETO;
               y->cor = PRETO;
               z->pai->pai->cor = VERMELHO;
               z = z->pai->pai;
           } else {
               if (z == z->pai->esq) {
                   z = z->pai;
                   rotacao_direita(raiz, z);    
               }
                z->pai->cor = PRETO;
                z->pai->pai->cor = VERMELHO;
                rotacao_esquerda(raiz, z->pai->pai);
            }
       }
   }
    (*raiz)->cor = PRETO;
}

int insert(NoFLA** raiz, int valor) {
    NoFLA* z = (NoFLA*)malloc(sizeof(NoFLA));

    if (z == NULL) {
        return 0; // Falha na alocação de memória
    }

    NoFLA* y = NULL;
    NoFLA* x = *raiz;

    while (x != NULL) {
        y = x;
        if (z->chave < x->chave) {
            x = x->esq;
        } else {
            x = x->dir;
        }
    }
    z->pai = y;
    if (y == NULL) {
        *raiz = z;
    } else if (z->chave < y->chave) {
        y->esq = z;
    } else {
        y->dir = z;
    }
    z->esq = NULL;
    z->dir = NULL;
    z->cor = VERMELHO;
    insereFixup(raiz, z);
    return 1; // Sucesso na inserção
}

void liberaArvore(NoFLA* raiz) {
    if (raiz == NULL) {
        return;
    } 

    liberaArvore(raiz->esq);
    liberaArvore(raiz->dir);
    free(raiz);

}