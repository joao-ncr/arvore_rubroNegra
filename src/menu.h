#ifndef MENU_H
#define MENU_H
#include "no.h"

void exibeMenu(void);

// Le um inteiro do teclado. Retorna 1 se leu, 0 se a entrada for invalida
// (o resto da linha e descartado) e -1 no fim da entrada (EOF / Ctrl+D / Ctrl+Z).
int leInteiro(int* valor);

// Executa a opcao escolhida. Recebe **raiz porque varias opcoes trocam a raiz
// (inserir, remover, carregar, sair).
void executaOpcao(NoFLA** raiz, int opcao);

#endif // MENU_H
