#include <assert.h>
#include <stdio.h>
#include "../src/rb.h"
#include "../src/operacoes.h"
#include "../src/verifica.h"
#include "../src/persistencia.h"

#define TAMANHO_MOTIVO 128

static void testaBuscaEMinMax(void) {
    NoFLA* raiz = criaArv();
    int valores[] = {10, 20, 30, 15, 25, 5, 1, 8};
    int n = sizeof(valores) / sizeof(valores[0]);
    for (int i = 0; i < n; i++) {
        insere(&raiz, valores[i]);
    }

    assert(buscaChave(raiz, 25) != NULL);
    assert(buscaChave(raiz, 25)->chave == 25);
    assert(buscaChave(raiz, 999) == NULL);
    assert(minimo(raiz)->chave == 1);
    assert(maximo(raiz)->chave == 30);

    liberaArvore(raiz);
}

static void testaAlturaEContagem(void) {
    NoFLA* raiz = criaArv();
    assert(altura(raiz) == 0);
    assert(contaNos(raiz) == 0);
    assert(minimo(raiz) == NULL);
    assert(maximo(raiz) == NULL);

    insere(&raiz, 42);
    assert(altura(raiz) == 1);
    assert(contaNos(raiz) == 1);

    for (int i = 1; i <= 15; i++) {
        insere(&raiz, i);
    }
    assert(contaNos(raiz) == 16);
    assert(altura(raiz) <= 2 * 5); // log2(16)=4, rubro-negra garante altura <= 2*log2(n+1)

    liberaArvore(raiz);
}

static void testaRemocaoPorChave(void) {
    NoFLA* raiz = criaArv();
    int valores[] = {10, 20, 30, 15, 25, 5, 1, 8};
    int n = sizeof(valores) / sizeof(valores[0]);
    for (int i = 0; i < n; i++) {
        insere(&raiz, valores[i]);
    }

    assert(removeChave(&raiz, 20) == 1);
    assert(buscaChave(raiz, 20) == NULL);
    assert(contaNos(raiz) == n - 1);
    assert(removeChave(&raiz, 999) == 0); // Chave inexistente

    liberaArvore(raiz);
}

static void testaVerificaArvoreValida(void) {
    NoFLA* raiz = criaArv();
    char motivo[TAMANHO_MOTIVO];
    for (int i = 1; i <= 20; i++) {
        insere(&raiz, i);
    }
    assert(verificaPropriedades(raiz, motivo, TAMANHO_MOTIVO) == 1);
    liberaArvore(raiz);
}

// Monta a mao uma arvore com a propriedade 4 violada (vermelho com filho vermelho),
// para garantir que a verificacao realmente detecta o problema.
static void testaVerificaDetectaViolacao(void) {
    NoFLA raiz, filho, neto;
    char motivo[TAMANHO_MOTIVO];

    raiz.chave = 10;
    raiz.cor = PRETO;
    raiz.pai = NULL;
    raiz.esq = NULL;
    raiz.dir = &filho;

    filho.chave = 20;
    filho.cor = VERMELHO;
    filho.pai = &raiz;
    filho.esq = NULL;
    filho.dir = &neto;

    neto.chave = 30;
    neto.cor = VERMELHO; // Vermelho com pai vermelho: viola a propriedade 4
    neto.pai = &filho;
    neto.esq = NULL;
    neto.dir = NULL;

    assert(verificaPropriedades(&raiz, motivo, TAMANHO_MOTIVO) == 0);
}

static void testaPersistenciaIdaEVolta(void) {
    NoFLA* original = criaArv();
    for (int i = 1; i <= 50; i++) {
        insere(&original, i * 7 % 97);
    }

    assert(salvarArvore(original, "teste_persistencia.bin") == 1);

    NoFLA* carregada = NULL;
    assert(carregarArvore(&carregada, "teste_persistencia.bin") == 1);

    assert(altura(carregada) == altura(original));
    assert(contaNos(carregada) == contaNos(original));

    char motivo[TAMANHO_MOTIVO];
    assert(verificaPropriedades(carregada, motivo, TAMANHO_MOTIVO) == 1);

    // Mesma em-ordem e mesmas cores: para cada chave possivel, confere presenca e cor
    // nas duas arvores (equivalente a comparar o em-ordem completo das duas).
    for (int i = 0; i < 97; i++) {
        NoFLA* noOriginal = buscaChave(original, i);
        NoFLA* noCarregado = buscaChave(carregada, i);
        assert((noOriginal == NULL) == (noCarregado == NULL));
        if (noOriginal != NULL) {
            assert(noOriginal->cor == noCarregado->cor);
        }
    }

    liberaArvore(original);
    liberaArvore(carregada);
    remove("teste_persistencia.bin");
}

static void testaCarregarArquivoInexistente(void) {
    NoFLA* raiz = NULL;
    assert(carregarArvore(&raiz, "arquivo_que_nao_existe.bin") == 0);
    assert(raiz == NULL);
}

// Grava um arquivo truncado de proposito (um no incompleto, sem cor e sem os
// marcadores de filho) e confere que carregarArvore detecta o erro, nao deixa
// nenhum no alocado pela metade e nao mexe na arvore do chamador.
static void testaCarregarArquivoTruncado(void) {
    FILE* arquivo = fopen("teste_truncado.bin", "wb");
    int chave = 5;
    fwrite(&chave, sizeof(int), 1, arquivo); // Grava so a chave, sem a cor
    fclose(arquivo);

    NoFLA* raiz = NULL;
    assert(carregarArvore(&raiz, "teste_truncado.bin") == 0);
    assert(raiz == NULL);

    remove("teste_truncado.bin");
}

int main(void) {
    testaBuscaEMinMax();
    testaAlturaEContagem();
    testaRemocaoPorChave();
    testaVerificaArvoreValida();
    testaVerificaDetectaViolacao();
    testaPersistenciaIdaEVolta();
    testaCarregarArquivoInexistente();
    testaCarregarArquivoTruncado();

    printf("Todos os testes de operacoes passaram.\n");
    return 0;
}
