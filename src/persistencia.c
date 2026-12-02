#include <stdio.h>
#include <stdlib.h>
#include "persistencia.h"
#include "rb.h"

// Grava um no em pre-ordem: chave, depois cor. Um no vazio vira so o marcador -1.
static void salvarNo(FILE* arquivo, NoFLA* no) {
    if (no == NULL) {
        int marcadorNulo = -1;
        fwrite(&marcadorNulo, sizeof(int), 1, arquivo);
        return;
    }
    fwrite(&no->chave, sizeof(int), 1, arquivo);
    int cor = (int)no->cor;
    fwrite(&cor, sizeof(int), 1, arquivo);
    salvarNo(arquivo, no->esq);
    salvarNo(arquivo, no->dir);
}

int salvarArvore(NoFLA* raiz, const char* caminho) {
    FILE* arquivo = fopen(caminho, "wb");
    if (arquivo == NULL) {
        return 0;
    }
    salvarNo(arquivo, raiz);
    fclose(arquivo);
    return 1;
}

// Le um no em pre-ordem e recalcula o ponteiro pai a partir do no que chamou a leitura.
// Se o arquivo estiver truncado, marca erro e devolve NULL sem travar.
static NoFLA* carregarNo(FILE* arquivo, NoFLA* pai, int* erro) {
    if (*erro) {
        return NULL;
    }
    int chave;
    if (fread(&chave, sizeof(int), 1, arquivo) != 1) {
        *erro = 1;
        return NULL;
    }
    if (chave == -1) {
        return NULL; // Marcador de folha NULL
    }
    int cor;
    if (fread(&cor, sizeof(int), 1, arquivo) != 1) {
        *erro = 1;
        return NULL;
    }
    NoFLA* no = (NoFLA*)malloc(sizeof(NoFLA));
    if (no == NULL) {
        *erro = 1;
        return NULL;
    }
    no->chave = chave;
    no->cor = (Cor)cor;
    no->pai = pai;
    no->esq = carregarNo(arquivo, no, erro);
    no->dir = carregarNo(arquivo, no, erro);
    return no;
}

int carregarArvore(NoFLA** raiz, const char* caminho) {
    FILE* arquivo = fopen(caminho, "rb");
    if (arquivo == NULL) {
        return 0;
    }
    int erro = 0;
    NoFLA* nova = carregarNo(arquivo, NULL, &erro);
    fclose(arquivo);
    if (erro) {
        liberaArvore(nova);
        return 0;
    }
    *raiz = nova;
    return 1;
}
