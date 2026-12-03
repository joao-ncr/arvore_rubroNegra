#ifndef PERSISTENCIA_H
#define PERSISTENCIA_H
#include "no.h"

// Retorna 1 em sucesso, 0 se o arquivo nao pode ser aberto para escrita.
int salvarArvore(NoFLA* raiz, const char* caminho);

// Retorna 1 em sucesso, 0 se o arquivo nao existe ou esta truncado/corrompido.
// Em qualquer caso de erro, nao deixa nos alocados pela metade (sem vazamento).
int carregarArvore(NoFLA** raiz, const char* caminho);

#endif // PERSISTENCIA_H
