#ifndef RB_H
#define RB_H
#include "no.h"

NoFLA* criaArv();
int ehVermelho(NoFLA* no);
void rotacao_esquerda(NoFLA** raiz, NoFLA* x);
void rotacao_direita(NoFLA** raiz, NoFLA* y);
void insertFixup(NoFLA** raiz, NoFLA* z);
int insert(NoFLA** raiz, int valor);
void liberaArvore(NoFLA* raiz);
void imprimeArvore(NoFLA* raiz);
void deleteFixup(NoFLA** raiz, NoFLA* x);
void delete(NoFLA** raiz, NoFLA* z);
void arvoreMinima(NoFLA* raiz);
void rbTransplant(NoFLA** raiz, NoFLA* u, NoFLA* v);
void liberaArvore(NoFLA* raiz);
#endif // RB_H