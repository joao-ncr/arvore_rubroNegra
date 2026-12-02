#ifndef RB_H
#define RB_H

typedef struct NoFLA NoFLA;

NoFLA* criaArv();
int ehVermelho(NoFLA* no);
void rotacao_esquerda(NoFLA** raiz, NoFLA* x);
void rotacao_direita(NoFLA** raiz, NoFLA* y);
void insereFixup(NoFLA** raiz, NoFLA* z);
int insert(NoFLA** raiz, int valor);
void liberaArv(NoFLA* raiz);

#endif // RB_H