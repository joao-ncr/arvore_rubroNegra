
#include <stdio.h>
#include <stdlib.h>
#include "rb.h"


static long contadorRotacoes = 0;

void zeraRotacoes(void) {
    contadorRotacoes = 0;
}

long obtemRotacoes(void) {
    return contadorRotacoes;
}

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

    contadorRotacoes++; // Incrementa o contador de rotações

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

    contadorRotacoes++; // Incrementa o contador de rotações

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


void rbTransplant(NoFLA** raiz, NoFLA* u, NoFLA* v) {
    if (u->pai == NULL) {
        *raiz = v;
    } else if (u == u->pai->esq) {
        u->pai->esq = v;
    } else {
        u->pai->dir = v;
    }
    if (v != NULL) {
        v->pai = u->pai;
    }
}

NoFLA* arvoreMinima(NoFLA* no) {
    while (no->esq != NULL) {
        no = no->esq;
    }
    return no;
}


//como x pode ser NULL, precisamos passar o pai de x como argumento para a função removerFixup
void removerFixup(NoFLA** raiz, NoFLA* x, NoFLA* xPai) {

    NoFLA*w;

    while (x != *raiz && !ehVermelho(x)) {
        if (x == xPai->esq) {
            w = xPai->dir;
            // Tratando caso 1: w é vermelho
            if (ehVermelho(w)) {
                w->cor = PRETO;
                xPai->cor = VERMELHO;
                rotacao_esquerda(raiz, xPai);
                w = xPai->dir;
            }

            // Tratando caso 2: w é preto e ambos os filhos de w são pretos

            if (!ehVermelho(w->esq) && !ehVermelho(w->dir)) {
                w->cor = VERMELHO;
                x = xPai;
                xPai = x->pai; // Atualiza o pai de x
            } else {

            // Trantando caso 3: w é preto e o filho direito de w é preto, mas o filho esquerdo de w é vermelho
                if (!ehVermelho(w->dir)) {
                    w->esq->cor = PRETO;
                    w->cor = VERMELHO;
                    rotacao_direita(raiz, w);
                    w = xPai->dir;
                }
            // Tratando caso 4: w é preto e o filho direito de w é vermelho
                w->cor = xPai->cor;
                xPai->cor = PRETO;
                w-> dir-> cor = PRETO;
                rotacao_esquerda(raiz, xPai);
                x = *raiz;
                xPai = NULL;
            }
        } else {
            // simetrico: (x é filho direito): mesmos casos 1 a 4 com esq e dir trocados
            w = xPai->esq;
            if (ehVermelho(w)) {
                w->cor = PRETO;
                xPai->cor = VERMELHO;
                rotacao_direita(raiz, xPai);
                w = xPai->esq;
            }
            if (!ehVermelho(w->dir) && !ehVermelho(w->esq)) {
                w->cor = VERMELHO;
                x = xPai;
                xPai = x->pai; // Atualiza o pai de x
            } else {
                if (!ehVermelho(w->esq)) {
                    w->dir->cor = PRETO;
                    w->cor = VERMELHO;
                    rotacao_esquerda(raiz, w);
                    w = xPai->esq;
                }
                w->cor = xPai->cor;
                xPai->cor = PRETO;
                w->esq->cor = PRETO;
                rotacao_direita(raiz, xPai);
                x = *raiz;
            }
        }
    }

    if (x != NULL) {
        x->cor = PRETO;
    }
}

void remover(NoFLA** raiz, NoFLA* z) {

    NoFLA*y = z;
    Cor yOriginalCor = y->cor;
    NoFLA*x;
    NoFLA*xPai; // Variável para armazenar o pai de x

    if (z->esq == NULL) {
        x = z->dir;
        xPai = z->pai; // Atualiza o pai de x
        rbTransplant(raiz, z, z->dir);
        } else if (z->dir == NULL) {
            x=z->esq;
            xPai = z->pai; // Atualiza o pai de x       
            rbTransplant(raiz, z, z->esq);
        } else {
            y = arvoreMinima(z->dir);
            yOriginalCor = y->cor;
            x = y->dir;
            if (y->pai == z) {
                xPai = y; // Atualiza o pai de x
            } else {
                xPai = y->pai; // Atualiza o pai de x
                rbTransplant(raiz, y, y->dir);
                y->dir = z->dir;
                y->dir->pai = y;    
        }

        rbTransplant(raiz, z, y);
            y->esq = z->esq;
            y->esq->pai = y;
            y->cor = z->cor;
        }
        
        if (yOriginalCor == PRETO) {
            removerFixup(raiz, x, xPai);
        }

        free(z);
    
}