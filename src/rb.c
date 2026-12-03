
#include <stdio.h>
#include <stdlib.h>
#include "rb.h"


static long contadorRotacoes = 0;
//conta rotacoes
void zeraRotacoes(void) {
    contadorRotacoes = 0;
}

long obtemRotacoes(void) {
    return contadorRotacoes;
}

NoFLA* criaArv() {
    return NULL;
}

// Devolve 1 se o nó é vermelho. NULL (folha) conta como preto, então devolve 0

int ehVermelho(NoFLA* no) {
     if (no != NULL && no->cor == VERMELHO) {
         return 1;
     }
     return 0 ;
}

// Rotação à esquerda em x, o filho direito y sobe e x vira filho esquerdo de y.

void rotacao_esquerda(NoFLA** raiz, NoFLA* x) {

    contadorRotacoes++; // Incrementa o contador de rotações

    NoFLA* y = x->dir;
    x->dir = y->esq;
    if (y->esq != NULL) {
        y->esq->pai = x; // a sub arvore  esq passa a ser dir de x
    }
    y->pai = x->pai; // liga o pai de x ao pai de y
    if (x->pai == NULL) {
        *raiz = y; // troca: y vura raiz 
    } else if (x == x->pai->esq) {
        x->pai->esq = y;
    } else {
        x->pai->dir = y;
    }
    y->esq = x;
    x->pai = y;
}

// Rotação à direita em y: simétrica da rotação à esquerda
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


//reconfigura  a arvore apos a rotacao
// y é tio de z, irmão do pai
void insereFixup(NoFLA** raiz, NoFLA* z) {
   NoFLA*y;
   while (z->pai != NULL && z->pai->cor == VERMELHO) {
       if (z->pai == z->pai->pai->esq) { // pai é filho da esquerda do avô
           y = z->pai->pai->dir;

           // caso 1: tio é vermelho
           // recolore e sobe a arvore
           if (ehVermelho(y)) {
               z->pai->cor = PRETO;
               y->cor = PRETO;
               z->pai->pai->cor = VERMELHO;
               z = z->pai->pai;
           } else {
               if (z == z->pai->dir) { // tio preto e z filho direito
                // viara caso 2
                   z = z->pai;
                   rotacao_esquerda(raiz, z);
               }
               // caso 3: tio preto e z filho esquerdo
               // recolore e gira
               z->pai->cor = PRETO;
               z->pai->pai->cor = VERMELHO;
               rotacao_direita(raiz, z->pai->pai);
           }
       } else {

           y = z->pai->pai->esq; // simetrico, pai é filho direito
           if (ehVermelho(y)) { // caso 1
               z->pai->cor = PRETO;
               y->cor = PRETO;
               z->pai->pai->cor = VERMELHO;
               z = z->pai->pai;
           } else {
               if (z == z->pai->esq) {
                // caso 2
                   z = z->pai;
                   rotacao_direita(raiz, z);    
               }
               //caso 3
                z->pai->cor = PRETO;
                z->pai->pai->cor = VERMELHO;
                rotacao_esquerda(raiz, z->pai->pai);
            }
       }
   }
    (*raiz)->cor = PRETO; // raiz é smp preta
}

// inserir chave
///1 se  inseriu e 0 se falhou ou se a chave já existe.

int insere(NoFLA** raiz, int valor) {

    NoFLA* z = (NoFLA*)malloc(sizeof(NoFLA));

    if (z == NULL) {
        return 0; // Falha na alocação de memória
    }

    z->chave = valor;
    NoFLA* y = NULL; // y sera pai do novo no
    NoFLA* x = *raiz;

    // Desce pela árvore até achar a posição como em uma ABB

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
        *raiz = z;// arvore vazia, z é a raiz
    } else if (z->chave < y->chave) {
        y->esq = z;
    } else {
        y->dir = z;
    }
    z->esq = NULL;
    z->dir = NULL;
    z->cor = VERMELHO; // no novo: sempre é vermelho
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

// Imprime um nó com recuo == nivel
// mostra primeiro o lado direito.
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

// troca subarvore u por v
void transplante(NoFLA** raiz, NoFLA* u, NoFLA* v) {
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

// Menor chave da subárvore (desce sempre pela esquerda).
NoFLA* arvoreMinima(NoFLA* no) {
    while (no->esq != NULL) {
        no = no->esq;
    }
    return no;
}

// Conserta a árvore depois da remoção de um nó preto
// x carrega um "preto extra". Como x pode ser NULL (que não tem pai)
// w é o irmão de x.
//como x pode ser NULL, precisamos passar o pai de x como argumento para a função removerFixup
void removerFixup(NoFLA** raiz, NoFLA* x, NoFLA* xPai) {

    NoFLA*w;

    while (x != *raiz && !ehVermelho(x)) {
        if (x == xPai->esq) { // x é filho esquerdo
            w = xPai->dir;
            // Tratando caso 1: w é vermelho
            // gira e vira caso 2, 3 ou 4
            if (ehVermelho(w)) {
                w->cor = PRETO;
                xPai->cor = VERMELHO;
                rotacao_esquerda(raiz, xPai);
                w = xPai->dir;
            }

            // Tratando caso 2: w é preto e ambos os filhos de w são pretos
            // Preto extra sobe

            if (!ehVermelho(w->esq) && !ehVermelho(w->dir)) {
                w->cor = VERMELHO;
                x = xPai;
                xPai = x->pai; // Atualiza o pai de x
            } else {

            // Trantando caso 3: w é preto e o filho direito de w é preto, mas o filho esquerdo de w é vermelho
            // Vira caso 4
                if (!ehVermelho(w->dir)) {
                    w->esq->cor = PRETO;
                    w->cor = VERMELHO;
                    rotacao_direita(raiz, w);
                    w = xPai->dir;
                }
            // Tratando caso 4: w é preto e o filho direito de w é vermelho
            // gira e termina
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

// Remove o nó z da árvore
// y é o nó que sai do lugar (ou se move) e x é quem ocupa o lugar de y
// Só precisa de conserto se o nó que saiu era preto (yOriginalCor)
void remover(NoFLA** raiz, NoFLA* z) {

    NoFLA*y = z;
    Cor yOriginalCor = y->cor;
    NoFLA*x;
    NoFLA*xPai; // Variável para armazenar o pai de x

    if (z->esq == NULL) { // z não tem filho esquerdo, o filho direito toma o lugar de z
        x = z->dir;
        xPai = z->pai; // Atualiza o pai de x
        transplante(raiz, z, z->dir);
        } else if (z->dir == NULL) { // z só tem filho esquerdo, ele toma o lugar de z
            x=z->esq;
            xPai = z->pai; // Atualiza o pai de x       
            transplante(raiz, z, z->esq);
        } else {
            // z tem dois filhos, o sucessor (menor da direita) toma o lugar de z
            y = arvoreMinima(z->dir);
            yOriginalCor = y->cor;
            x = y->dir;
            if (y->pai == z) {
                xPai = y; // Atualiza o pai de x
            } else {
                xPai = y->pai; // Atualiza o pai de x
                transplante(raiz, y, y->dir);
                y->dir = z->dir;
                y->dir->pai = y;    
        }

        transplante(raiz, z, y);
            y->esq = z->esq;
            y->esq->pai = y;
            y->cor = z->cor; // y herda a cor de z
        }
        
        if (yOriginalCor == PRETO) {
            removerFixup(raiz, x, xPai);
        }

        free(z);
    
}