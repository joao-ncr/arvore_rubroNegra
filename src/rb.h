#ifndef RB_H
#define RB_H
#define RB_CONTA_ROTACOES
#include "no.h"

NoFLA* criaArv();
int ehVermelho(NoFLA* no);
void rotacao_esquerda(NoFLA** raiz, NoFLA* x);
void rotacao_direita(NoFLA** raiz, NoFLA* y);
void insertFixup(NoFLA** raiz, NoFLA* z);
int insert(NoFLA** raiz, int valor);
void imprimeArvore(NoFLA* raiz);
void removerFixup(NoFLA** raiz, NoFLA* x, NoFLA* xPai);
void delete(NoFLA** raiz, NoFLA* z);
NoFLA* arvoreMinima(NoFLA* raiz);
void rbTransplant(NoFLA** raiz, NoFLA* u, NoFLA* v);
void liberaArvore(NoFLA* raiz);
void zeraRotacoes(void);
long obtemRotacoes(void);
#endif // RB_H