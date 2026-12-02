#ifndef OPERACOES_H
#define OPERACOES_H
#include "no.h"

NoFLA* buscaChave(NoFLA* raiz, int chave);
void emOrdem(NoFLA* raiz);
NoFLA* minimo(NoFLA* raiz);
NoFLA* maximo(NoFLA* raiz);
int altura(NoFLA* raiz);
int contaNos(NoFLA* raiz);
int removeChave(NoFLA** raiz, int chave);

#endif // OPERACOES_H
