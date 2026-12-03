#include <stdlib.h>
#include "abb.h"

// Todas as funcoes aqui sao iterativas de proposito: com N=10^5 chaves em ordem
// crescente, uma ABB sem balanceamento degenera numa lista ligada de profundidade
// 10^5, e uma versao recursiva estouraria a pilha de chamadas.

NoABB* criaArvABB(void) {
    return NULL;
}

void insertABB(NoABB** raiz, int chave) {
    NoABB* novo = (NoABB*)malloc(sizeof(NoABB));
    novo->chave = chave;
    novo->esq = NULL;
    novo->dir = NULL;

    if (*raiz == NULL) {
        *raiz = novo;
        return;
    }

    NoABB* atual = *raiz;
    while (1) {
        if (chave == atual->chave) {
            free(novo); // Chave repetida: nao insere
            return;
        } else if (chave < atual->chave) {
            if (atual->esq == NULL) {
                atual->esq = novo;
                return;
            }
            atual = atual->esq;
        } else {
            if (atual->dir == NULL) {
                atual->dir = novo;
                return;
            }
            atual = atual->dir;
        }
    }
}

NoABB* buscaABB(NoABB* raiz, int chave) {
    NoABB* atual = raiz;
    while (atual != NULL && atual->chave != chave) {
        atual = (chave < atual->chave) ? atual->esq : atual->dir;
    }
    return atual;
}

int removeABB(NoABB** raiz, int chave) {
    NoABB* atual = *raiz;
    NoABB* pai = NULL;
    while (atual != NULL && atual->chave != chave) {
        pai = atual;
        atual = (chave < atual->chave) ? atual->esq : atual->dir;
    }
    if (atual == NULL) {
        return 0; // Chave nao existe
    }

    // Caso de dois filhos: copia a chave do sucessor (minimo da subarvore direita)
    // e remove o sucessor fisico no lugar, que tem no maximo um filho.
    if (atual->esq != NULL && atual->dir != NULL) {
        NoABB* paiSucessor = atual;
        NoABB* sucessor = atual->dir;
        while (sucessor->esq != NULL) {
            paiSucessor = sucessor;
            sucessor = sucessor->esq;
        }
        atual->chave = sucessor->chave;
        pai = paiSucessor;
        atual = sucessor;
    }

    NoABB* filho = (atual->esq != NULL) ? atual->esq : atual->dir;
    if (pai == NULL) {
        *raiz = filho;
    } else if (pai->esq == atual) {
        pai->esq = filho;
    } else {
        pai->dir = filho;
    }
    free(atual);
    return 1;
}

// Pilha dinamica (vetor que cresce por realloc) usada para altura e liberacao,
// no lugar de recursao, por causa da degeneracao mencionada acima.
typedef struct {
    NoABB* no;
    int profundidade;
} ItemPilha;

int alturaABB(NoABB* raiz) {
    if (raiz == NULL) {
        return 0;
    }

    int capacidade = 1024, topo = 0;
    ItemPilha* pilha = (ItemPilha*)malloc(sizeof(ItemPilha) * capacidade);
    int maiorProfundidade = 0;

    pilha[topo].no = raiz;
    pilha[topo].profundidade = 1;
    topo++;

    while (topo > 0) {
        topo--;
        NoABB* no = pilha[topo].no;
        int profundidade = pilha[topo].profundidade;
        if (profundidade > maiorProfundidade) {
            maiorProfundidade = profundidade;
        }
        if (no->esq != NULL || no->dir != NULL) {
            if (topo + 2 > capacidade) {
                capacidade *= 2;
                pilha = (ItemPilha*)realloc(pilha, sizeof(ItemPilha) * capacidade);
            }
            if (no->esq != NULL) {
                pilha[topo].no = no->esq;
                pilha[topo].profundidade = profundidade + 1;
                topo++;
            }
            if (no->dir != NULL) {
                pilha[topo].no = no->dir;
                pilha[topo].profundidade = profundidade + 1;
                topo++;
            }
        }
    }

    free(pilha);
    return maiorProfundidade;
}

void liberaArvABB(NoABB* raiz) {
    if (raiz == NULL) {
        return;
    }

    int capacidade = 1024, topo = 0;
    NoABB** pilha = (NoABB**)malloc(sizeof(NoABB*) * capacidade);
    pilha[topo++] = raiz;

    while (topo > 0) {
        topo--;
        NoABB* no = pilha[topo];
        if (topo + 2 > capacidade) {
            capacidade *= 2;
            pilha = (NoABB**)realloc(pilha, sizeof(NoABB*) * capacidade);
        }
        if (no->esq != NULL) {
            pilha[topo++] = no->esq;
        }
        if (no->dir != NULL) {
            pilha[topo++] = no->dir;
        }
        free(no);
    }

    free(pilha);
}
