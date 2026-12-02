#ifndef RB_H
#define RB_H

typedef struct NoFLA NoFLA;

NoFLA* criaArv();
int ehVermelho(NoFLA* no);
void rotacao_esquerda(NoFLA** raiz, NoFLA* x);
int insereArv(NoFLA** raiz, int valor);

#endif // RB_H