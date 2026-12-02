// Compara a arvore rubro-negra com uma ABB simples: altura e tempo de operacao,
// para N = 10^3, 10^4, 10^5, em ordem crescente e decrescente.
//
// Nao mede numero de rotacoes por insercao: isso exigiria um contador global
// dentro de rb.c (arquivo da Pessoa 1, que este modulo nao altera). Pedir a ela
// para adicionar esse contador e expor uma funcao tipo "int getRotacoes()".
//
// Para N=10^5 em ordem crescente/decrescente, a ABB sem balanceamento degenera
// numa lista ligada: buscas e remocoes ficam O(n), entao o tempo total de cada
// bloco de teste pode levar alguns segundos (isso e o resultado esperado, nao
// um bug: e exatamente o que o experimento deve mostrar).

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../src/rb.h"
#include "../src/operacoes.h"
#include "../src/verifica.h"
#include "../src/persistencia.h"
#include "../src/abb.h"

#define TAMANHO_MOTIVO 128

static void preencheCrescente(int* vetor, int n) {
    for (int i = 0; i < n; i++) {
        vetor[i] = i + 1;
    }
}

static void preencheDecrescente(int* vetor, int n) {
    for (int i = 0; i < n; i++) {
        vetor[i] = n - i;
    }
}

// Devolve microssegundos por operacao, dado o tempo total em clocks.
static double microssegundosPorOperacao(clock_t inicio, clock_t fim, int n) {
    double segundosTotais = (double)(fim - inicio) / CLOCKS_PER_SEC;
    return (segundosTotais * 1e6) / n;
}

static void escreveLinhaCsv(FILE* csv, int n, const char* ordem, const char* arvore, int alturaValor,
                             double tempoInsercao, double tempoBusca, double tempoRemocao) {
    if (csv == NULL) {
        return;
    }
    fprintf(csv, "%d,%s,%s,%d,%.3f,%.3f,%.3f\n",
            n, ordem, arvore, alturaValor, tempoInsercao, tempoBusca, tempoRemocao);
}

static void rodaInstancia(int n, const char* ordem, int* chaves, FILE* csv) {
    clock_t inicio, fim;
    char motivo[TAMANHO_MOTIVO];

    // ---- Arvore Rubro-Negra ----
    NoFLA* raizRN = criaArv();

    inicio = clock();
    for (int i = 0; i < n; i++) {
        insert(&raizRN, chaves[i]);
    }
    fim = clock();
    double tempoInsercaoRN = microssegundosPorOperacao(inicio, fim, n);

    int alturaRN = altura(raizRN);

    inicio = clock();
    for (int i = 0; i < n; i++) {
        buscaChave(raizRN, chaves[i]);
    }
    fim = clock();
    double tempoBuscaRN = microssegundosPorOperacao(inicio, fim, n);

    int validaRN = verificaPropriedades(raizRN, motivo, TAMANHO_MOTIVO);

    inicio = clock();
    for (int i = 0; i < n; i++) {
        removeChave(&raizRN, chaves[i]);
    }
    fim = clock();
    double tempoRemocaoRN = microssegundosPorOperacao(inicio, fim, n);

    liberaArvore(raizRN);

    // ---- ABB simples ----
    NoABB* raizABB = criaArvABB();

    inicio = clock();
    for (int i = 0; i < n; i++) {
        insertABB(&raizABB, chaves[i]);
    }
    fim = clock();
    double tempoInsercaoABB = microssegundosPorOperacao(inicio, fim, n);

    int alturaABBValor = alturaABB(raizABB);

    inicio = clock();
    for (int i = 0; i < n; i++) {
        buscaABB(raizABB, chaves[i]);
    }
    fim = clock();
    double tempoBuscaABB = microssegundosPorOperacao(inicio, fim, n);

    inicio = clock();
    for (int i = 0; i < n; i++) {
        removeABB(&raizABB, chaves[i]);
    }
    fim = clock();
    double tempoRemocaoABB = microssegundosPorOperacao(inicio, fim, n);

    liberaArvABB(raizABB);

    printf("N=%-7d  ordem=%-11s | RN: altura=%-4d valida=%-3s ins=%8.3f us  busca=%8.3f us  rem=%8.3f us\n",
           n, ordem, alturaRN, validaRN ? "sim" : "nao",
           tempoInsercaoRN, tempoBuscaRN, tempoRemocaoRN);
    printf("%*s| ABB: altura=%-4d              ins=%8.3f us  busca=%8.3f us  rem=%8.3f us\n",
           34, "", alturaABBValor, tempoInsercaoABB, tempoBuscaABB, tempoRemocaoABB);

    escreveLinhaCsv(csv, n, ordem, "RN", alturaRN, tempoInsercaoRN, tempoBuscaRN, tempoRemocaoRN);
    escreveLinhaCsv(csv, n, ordem, "ABB", alturaABBValor, tempoInsercaoABB, tempoBuscaABB, tempoRemocaoABB);
}

// Experimento 5 do enunciado: salva e carrega uma arvore com 10^4 nos e confere
// que a carregada e identica a original (mesma em-ordem, mesma altura, mesmas cores).
static void testaPersistencia10mil(void) {
    const int n = 10000;
    NoFLA* raiz = criaArv();
    for (int i = 0; i < n; i++) {
        insert(&raiz, i);
    }

    int alturaOriginal = altura(raiz);
    int nosOriginal = contaNos(raiz);
    salvarArvore(raiz, "experimento_persistencia.bin");

    NoFLA* carregada = NULL;
    carregarArvore(&carregada, "experimento_persistencia.bin");

    int alturaIgual = (altura(carregada) == alturaOriginal);
    int nosIgual = (contaNos(carregada) == nosOriginal);

    int emOrdemIgual = 1;
    for (int i = 0; i < n; i++) {
        NoFLA* a = buscaChave(raiz, i);
        NoFLA* b = buscaChave(carregada, i);
        if (a == NULL || b == NULL || a->cor != b->cor) {
            emOrdemIgual = 0;
            break;
        }
    }

    printf("\nPersistencia com %d nos: altura igual=%s, numero de nos igual=%s, chaves/cores identicas=%s\n",
           n, alturaIgual ? "sim" : "nao", nosIgual ? "sim" : "nao", emOrdemIgual ? "sim" : "nao");

    liberaArvore(raiz);
    liberaArvore(carregada);
    remove("experimento_persistencia.bin");
}

int main(void) {
    int tamanhos[] = {1000, 10000, 100000};
    int numTamanhos = sizeof(tamanhos) / sizeof(tamanhos[0]);

    printf("Altura da arvore vs. ABB comum, e tempo de insercao/busca/remocao (em microssegundos por operacao)\n");
    printf("---------------------------------------------------------------------------------------------------\n");

    // CSV para alimentar tabelas/graficos (experimentos/resultados/ e *.csv ficam fora do git,
    // de proposito, ja que sao saida gerada e nao codigo-fonte).
    FILE* csv = fopen("experimentos/resultados/experimentos.csv", "w");
    if (csv != NULL) {
        fprintf(csv, "n,ordem,arvore,altura,tempo_insercao_us,tempo_busca_us,tempo_remocao_us\n");
    } else {
        fprintf(stderr, "Aviso: nao foi possivel abrir experimentos/resultados/experimentos.csv para escrita.\n");
    }

    for (int t = 0; t < numTamanhos; t++) {
        int n = tamanhos[t];
        int* chaves = (int*)malloc(sizeof(int) * n);

        preencheCrescente(chaves, n);
        rodaInstancia(n, "crescente", chaves, csv);

        preencheDecrescente(chaves, n);
        rodaInstancia(n, "decrescente", chaves, csv);

        free(chaves);
    }

    if (csv != NULL) {
        fclose(csv);
    }

    testaPersistencia10mil();

    return 0;
}
