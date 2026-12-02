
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


