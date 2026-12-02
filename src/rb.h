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
<<<<<<< Updated upstream
void imprimeArvore(NoFLA* raiz);
=======
void imprimearvore(NoFLA* raiz);
>>>>>>> Stashed changes

#endif // RB_H