#ifndef VERIFICA_H
#define VERIFICA_H
#include "no.h"

// Retorna 1 se a arvore e valida, 0 caso contrario.
// Sempre escreve em "motivo" uma mensagem dizendo qual verificacao passou ou falhou.
int verificaPropriedades(NoFLA* raiz, char* motivo, int tamanhoMotivo);

#endif // VERIFICA_H
