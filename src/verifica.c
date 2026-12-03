#include <stdio.h>
#include <string.h>
#include "verifica.h"
#include "rb.h"

// Propriedades 1 e 3 (todo no e vermelho ou preto; toda folha NULL e preta) valem
// automaticamente pela propria estrutura: o enum Cor so tem 2 valores e as folhas
// sao NULL (tratadas como pretas por convencao em ehVermelho). So restam as
// propriedades 2, 4 e 5, mais duas checagens extras (ordem e ponteiros pai).

// Propriedade 2: a raiz e sempre preta.
static int raizEhPreta(NoFLA* raiz) {
    return raiz == NULL || raiz->cor == PRETO;
}

// Propriedade 4: um no vermelho nao pode ter filho vermelho.
static int semVermelhoComFilhoVermelho(NoFLA* no) {
    if (no == NULL) {
        return 1;
    }
    if (ehVermelho(no) && (ehVermelho(no->esq) || ehVermelho(no->dir))) {
        return 0;
    }
    return semVermelhoComFilhoVermelho(no->esq) && semVermelhoComFilhoVermelho(no->dir);
}

// Propriedade 5: todo caminho da raiz a uma folha tem o mesmo numero de nos pretos.
// Retorna a altura negra do no, ou -1 se os dois lados divergirem em algum ponto.
static int alturaNegra(NoFLA* no) {
    if (no == NULL) {
        return 0; // Folha NULL conta como preta e tem altura negra 0.
    }
    int esq = alturaNegra(no->esq);
    int dir = alturaNegra(no->dir);
    if (esq == -1 || dir == -1 || esq != dir) {
        return -1;
    }
    return esq + (no->cor == PRETO ? 1 : 0);
}

// Checagem extra: a arvore respeita a ordem de uma arvore binaria de busca.
// "ultimo" guarda a ultima chave visitada em ordem; comeca como NULL (nenhuma ainda).
static int respeitaOrdemBST(NoFLA* no, int* ultimo, int* temUltimo) {
    if (no == NULL) {
        return 1;
    }
    if (!respeitaOrdemBST(no->esq, ultimo, temUltimo)) {
        return 0;
    }
    if (*temUltimo && *ultimo >= no->chave) {
        return 0;
    }
    *ultimo = no->chave;
    *temUltimo = 1;
    return respeitaOrdemBST(no->dir, ultimo, temUltimo);
}

// Checagem extra: o ponteiro "pai" de cada filho aponta de volta para o no correto.
static int ponteirosPaiConsistentes(NoFLA* no) {
    if (no == NULL) {
        return 1;
    }
    if (no->esq != NULL && no->esq->pai != no) {
        return 0;
    }
    if (no->dir != NULL && no->dir->pai != no) {
        return 0;
    }
    return ponteirosPaiConsistentes(no->esq) && ponteirosPaiConsistentes(no->dir);
}

int verificaPropriedades(NoFLA* raiz, char* motivo, int tamanhoMotivo) {
    if (raiz != NULL && raiz->pai != NULL) {
        snprintf(motivo, tamanhoMotivo, "Ponteiro pai da raiz deveria ser NULL.");
        return 0;
    }
    if (!raizEhPreta(raiz)) {
        snprintf(motivo, tamanhoMotivo, "Propriedade 2 falhou: a raiz nao e preta.");
        return 0;
    }
    if (!semVermelhoComFilhoVermelho(raiz)) {
        snprintf(motivo, tamanhoMotivo, "Propriedade 4 falhou: existe no vermelho com filho vermelho.");
        return 0;
    }
    if (alturaNegra(raiz) == -1) {
        snprintf(motivo, tamanhoMotivo, "Propriedade 5 falhou: a altura negra difere entre caminhos.");
        return 0;
    }
    int ultimo = 0, temUltimo = 0;
    if (!respeitaOrdemBST(raiz, &ultimo, &temUltimo)) {
        snprintf(motivo, tamanhoMotivo, "Ordem de arvore de busca violada (chaves fora de ordem).");
        return 0;
    }
    if (!ponteirosPaiConsistentes(raiz)) {
        snprintf(motivo, tamanhoMotivo, "Ponteiro pai inconsistente em algum no.");
        return 0;
    }
    snprintf(motivo, tamanhoMotivo, "Arvore valida: todas as propriedades e checagens foram satisfeitas.");
    return 1;
}
