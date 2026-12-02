#ifndef MENU_H
#define MENU_H
#include "no.h"

void exibeMenu(void);

// Le um inteiro do teclado; se a entrada for invalida, limpa o buffer e retorna 0.
int leInteiro(int* valor);

// Executa a opcao escolhida. Recebe **raiz porque varias opcoes trocam a raiz
// (inserir, remover, carregar, sair).
void executaOpcao(NoFLA** raiz, int opcao);

#endif // MENU_H
