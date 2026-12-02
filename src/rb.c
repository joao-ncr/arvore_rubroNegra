
#include <stdio.h>
#include <stdlib.h>
#include "rb.h"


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
    z->chave = valor;

    z->chave = valor;
    NoFLA* y = NULL;
    NoFLA* x = *raiz;

    while (x != NULL) {
        y = x;
        if (valor == x->chave) {
            free(z);
            return 0; // Chave repetida: nao insere
        } else if (valor < x->chave) {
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
    insertFixup(raiz, z);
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

<<<<<<< Updated upstream
static void imprimeNo(NoFLA* no, int nivel) {
    if (no == NULL) {
        return;
    }
    imprimeNo(no->dir, nivel + 1);
    for (int i = 0; i < nivel; i++) {
        printf("        ");
    }
    printf("%d[%c]\n", no->chave, no->cor == PRETO ? 'P' : 'V');
    imprimeNo(no->esq, nivel + 1);
}

// Imprime a arvore "deitada": raiz a esquerda, filhos da direita em cima.
void imprimeArvore(NoFLA* raiz) {
    if (raiz == NULL) {
        printf("(arvore vazia)\n");
        return;
    }
    imprimeNo(raiz, 0);
}
=======
void imprimeNivel(NoFLA* raiz, int nivel) {
    if (raiz == NULL) {
        return;
    }

    imprimeNivel(raiz->dir, nivel + 1);

    for (int i = 0; i < nivel; i++) {
        printf("  ");
    }
    printf("%d (%s)\n", raiz->chave, raiz->cor == VERMELHO ? "Vermelho" : "Preto");
    imprimeNivel(raiz->esq, nivel + 1);
    
}

void imprimearvore(NoFLA* raiz) {
    imprimeNivel(raiz, 0);
   
}


>>>>>>> Stashed changes
