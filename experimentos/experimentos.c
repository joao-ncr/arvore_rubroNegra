// Experimentos obrigatorios do enunciado (secao 7), comparando a arvore
// rubro-negra (RN) com uma ABB simples, para N = 10^3, 10^4 e 10^5 chaves
// inseridas em ordem crescente e decrescente:
//
//   1. Altura da RN vs. ABB.
//   2. Tempo medio de insercao, busca e remocao (us por operacao).
//   3. Numero de rotacoes por insercao (ver "Contador de rotacoes" abaixo).
//   4. Verificacao das 5 propriedades apos as operacoes (taxa de sucesso).
//   5. Persistencia: salvar e carregar uma arvore com 10^4 nos e conferir
//      que a carregada e identica a original.
//
// Decisoes de medicao:
// - Cada instancia e repetida varias vezes e o tempo e a media das repeticoes,
//   porque com N pequeno o tempo total fica abaixo da resolucao do clock().
// - A busca e a remocao usam uma ordem aleatoria (sempre a mesma, semente fixa)
//   nas duas arvores. Remover na mesma ordem da insercao faria a ABB degenerada
//   remover sempre a raiz, em tempo constante, o que esconderia o custo O(n).
// - A verificacao das propriedades nao entra no tempo medido.
//
// Contador de rotacoes: depende do rb.c (Frente 1). Quando o rb.h definir
// RB_CONTA_ROTACOES e declarar zeraRotacoes() e obtemRotacoes(), este programa
// passa a medir e gravar as rotacoes automaticamente, sem nenhuma outra mudanca.
//
// Executar a partir da raiz do repositorio (o CSV e gravado em
// experimentos/resultados/experimentos.csv).

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../src/rb.h"
#include "../src/operacoes.h"
#include "../src/verifica.h"
#include "../src/persistencia.h"
#include "../src/abb.h"

#define TAMANHO_MOTIVO 128
#define CAMINHO_CSV "experimentos/resultados/experimentos.csv"
#define ARQUIVO_PERSISTENCIA "experimento_persistencia.bin"

typedef struct {
    int repeticoes;
    int altura;
    double insercaoUs;          // us por insercao (media)
    double buscaUs;             // us por busca (media)
    double remocaoUs;           // us por remocao (media)
    double rotacoesPorInsercao; // -1 quando nao ha contador de rotacoes
    int verificacoesOk;         // -1 para a ABB, que nao tem propriedades a verificar
    int verificacoesTotal;
} Resultado;

// ---------------------------------------------------------------------------
// Gerador de numeros aleatorios proprio (xorshift32): o rand() do Windows so
// vai ate 32767, o que nao basta para embaralhar 10^5 chaves.
static unsigned int estadoAleatorio = 2026u;

static unsigned int proximoAleatorio(void) {
    estadoAleatorio ^= estadoAleatorio << 13;
    estadoAleatorio ^= estadoAleatorio >> 17;
    estadoAleatorio ^= estadoAleatorio << 5;
    return estadoAleatorio;
}

// Embaralhamento de Fisher-Yates.
static void embaralha(int* vetor, int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = (int)(proximoAleatorio() % (unsigned int)(i + 1));
        int temp = vetor[i];
        vetor[i] = vetor[j];
        vetor[j] = temp;
    }
}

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

// Mais repeticoes para N pequeno, para o tempo total ficar mensuravel.
static int repeticoesPara(int n) {
    if (n <= 1000) {
        return 100;
    }
    if (n <= 10000) {
        return 10;
    }
    return 1;
}

static double microssegundosPorOperacao(clock_t clocksTotais, long operacoes) {
    double segundos = (double)clocksTotais / CLOCKS_PER_SEC;
    return segundos * 1e6 / (double)operacoes;
}

// Conta uma verificacao: a arvore tem que satisfazer as propriedades e ter o
// numero de nos esperado.
static void registraVerificacao(NoFLA* raiz, int nosEsperados, Resultado* r) {
    char motivo[TAMANHO_MOTIVO];
    r->verificacoesTotal++;
    if (verificaPropriedades(raiz, motivo, TAMANHO_MOTIVO) && contaNos(raiz) == nosEsperados) {
        r->verificacoesOk++;
    } else {
        printf("  [falha na verificacao] %s\n", motivo);
    }
}

// ---------------------------------------------------------------------------
// Arvore rubro-negra
static Resultado rodaRN(const int* chaves, const int* ordemAleatoria, int n) {
    Resultado r = {0};
    r.repeticoes = repeticoesPara(n);
    r.rotacoesPorInsercao = -1;
    clock_t tInsercao = 0, tBusca = 0, tRemocao = 0;
    long encontradas = 0;
#ifdef RB_CONTA_ROTACOES
    long rotacoes = 0;
#endif

    for (int rep = 0; rep < r.repeticoes; rep++) {
        NoFLA* raiz = criaArv();
        int metade = n / 2;

#ifdef RB_CONTA_ROTACOES
        zeraRotacoes();
#endif
        clock_t inicio = clock();
        for (int i = 0; i < n; i++) {
            insert(&raiz, chaves[i]);
        }
        tInsercao += clock() - inicio;
#ifdef RB_CONTA_ROTACOES
        rotacoes += obtemRotacoes();
#endif

        if (rep == 0) {
            r.altura = altura(raiz);
        }
        registraVerificacao(raiz, n, &r);

        inicio = clock();
        for (int i = 0; i < n; i++) {
            if (buscaChave(raiz, ordemAleatoria[i]) != NULL) {
                encontradas++;
            }
        }
        tBusca += clock() - inicio;

        // Remove metade, verifica no meio do caminho e remove o resto.
        inicio = clock();
        for (int i = 0; i < metade; i++) {
            removeChave(&raiz, ordemAleatoria[i]);
        }
        tRemocao += clock() - inicio;
        registraVerificacao(raiz, n - metade, &r);

        inicio = clock();
        for (int i = metade; i < n; i++) {
            removeChave(&raiz, ordemAleatoria[i]);
        }
        tRemocao += clock() - inicio;
        registraVerificacao(raiz, 0, &r);

        liberaArvore(raiz);
    }

    long operacoes = (long)n * r.repeticoes;
    if (encontradas != operacoes) {
        printf("  [erro] RN: busca encontrou %ld de %ld chaves\n", encontradas, operacoes);
    }
    r.insercaoUs = microssegundosPorOperacao(tInsercao, operacoes);
    r.buscaUs = microssegundosPorOperacao(tBusca, operacoes);
    r.remocaoUs = microssegundosPorOperacao(tRemocao, operacoes);
#ifdef RB_CONTA_ROTACOES
    r.rotacoesPorInsercao = (double)rotacoes / (double)operacoes;
#endif
    return r;
}

// ---------------------------------------------------------------------------
// ABB simples (sem balanceamento)
static Resultado rodaABB(const int* chaves, const int* ordemAleatoria, int n) {
    Resultado r = {0};
    r.repeticoes = repeticoesPara(n);
    r.rotacoesPorInsercao = -1;
    r.verificacoesOk = -1;
    clock_t tInsercao = 0, tBusca = 0, tRemocao = 0;
    long encontradas = 0;

    for (int rep = 0; rep < r.repeticoes; rep++) {
        NoABB* raiz = criaArvABB();

        clock_t inicio = clock();
        for (int i = 0; i < n; i++) {
            insertABB(&raiz, chaves[i]);
        }
        tInsercao += clock() - inicio;

        if (rep == 0) {
            r.altura = alturaABB(raiz);
        }

        inicio = clock();
        for (int i = 0; i < n; i++) {
            if (buscaABB(raiz, ordemAleatoria[i]) != NULL) {
                encontradas++;
            }
        }
        tBusca += clock() - inicio;

        inicio = clock();
        for (int i = 0; i < n; i++) {
            removeABB(&raiz, ordemAleatoria[i]);
        }
        tRemocao += clock() - inicio;

        liberaArvABB(raiz);
    }

    long operacoes = (long)n * r.repeticoes;
    if (encontradas != operacoes) {
        printf("  [erro] ABB: busca encontrou %ld de %ld chaves\n", encontradas, operacoes);
    }
    r.insercaoUs = microssegundosPorOperacao(tInsercao, operacoes);
    r.buscaUs = microssegundosPorOperacao(tBusca, operacoes);
    r.remocaoUs = microssegundosPorOperacao(tRemocao, operacoes);
    return r;
}

// ---------------------------------------------------------------------------
// Saida: uma linha no terminal e uma no CSV para cada arvore.
static void imprimeResultado(int n, const char* ordem, const char* arvore, const Resultado* r) {
    printf("%-7d %-11s %-4s %4d rep  altura=%-6d ins=%9.3f us  busca=%9.3f us  rem=%9.3f us",
           n, ordem, arvore, r->repeticoes, r->altura, r->insercaoUs, r->buscaUs, r->remocaoUs);
    if (r->rotacoesPorInsercao >= 0) {
        printf("  rot/ins=%.3f", r->rotacoesPorInsercao);
    }
    if (r->verificacoesOk >= 0) {
        printf("  verificacoes=%d/%d", r->verificacoesOk, r->verificacoesTotal);
    }
    printf("\n");
}

static void escreveCsv(FILE* csv, int n, const char* ordem, const char* arvore, const Resultado* r) {
    if (csv == NULL) {
        return;
    }
    fprintf(csv, "%d,%s,%s,%d,%d,%.4f,%.4f,%.4f,", n, ordem, arvore, r->repeticoes, r->altura,
            r->insercaoUs, r->buscaUs, r->remocaoUs);
    if (r->rotacoesPorInsercao >= 0) {
        fprintf(csv, "%.4f", r->rotacoesPorInsercao);
    }
    fprintf(csv, ",");
    if (r->verificacoesOk >= 0) {
        fprintf(csv, "%d,%d", r->verificacoesOk, r->verificacoesTotal);
    } else {
        fprintf(csv, ",");
    }
    fprintf(csv, "\n");
}

static void rodaInstancia(int n, const char* ordem, const int* chaves, FILE* csv) {
    // Mesma ordem aleatoria de busca/remocao para as duas arvores.
    int* ordemAleatoria = (int*)malloc(sizeof(int) * n);
    for (int i = 0; i < n; i++) {
        ordemAleatoria[i] = chaves[i];
    }
    embaralha(ordemAleatoria, n);

    Resultado rn = rodaRN(chaves, ordemAleatoria, n);
    imprimeResultado(n, ordem, "RN", &rn);
    escreveCsv(csv, n, ordem, "RN", &rn);

    Resultado abb = rodaABB(chaves, ordemAleatoria, n);
    imprimeResultado(n, ordem, "ABB", &abb);
    escreveCsv(csv, n, ordem, "ABB", &abb);

    if (csv != NULL) {
        fflush(csv); // Garante os dados no arquivo mesmo se a execucao for interrompida
    }
    free(ordemAleatoria);
}

// ---------------------------------------------------------------------------
// Experimento 5: persistencia.
// Duas arvores sao identicas se tem a mesma forma, as mesmas chaves e as mesmas
// cores em cada posicao (isso implica mesma em-ordem e mesma altura).
static int arvoresIdenticas(NoFLA* a, NoFLA* b) {
    if (a == NULL || b == NULL) {
        return a == b;
    }
    return a->chave == b->chave && a->cor == b->cor &&
           arvoresIdenticas(a->esq, b->esq) && arvoresIdenticas(a->dir, b->dir);
}

static int testaPersistencia(int n) {
    // Chaves em ordem aleatoria, para a arvore ter cores variadas.
    int* chaves = (int*)malloc(sizeof(int) * n);
    preencheCrescente(chaves, n);
    embaralha(chaves, n);

    NoFLA* original = criaArv();
    for (int i = 0; i < n; i++) {
        insert(&original, chaves[i]);
    }
    free(chaves);

    NoFLA* carregada = NULL;
    int salvou = salvarArvore(original, ARQUIVO_PERSISTENCIA);
    int carregou = salvou && carregarArvore(&carregada, ARQUIVO_PERSISTENCIA);

    char motivo[TAMANHO_MOTIVO];
    int identicas = carregou && arvoresIdenticas(original, carregada);
    int mesmaAltura = carregou && altura(original) == altura(carregada);
    int mesmosNos = carregou && contaNos(original) == contaNos(carregada);
    int valida = carregou && verificaPropriedades(carregada, motivo, TAMANHO_MOTIVO);

    printf("\nPersistencia com %d nos:\n", n);
    printf("  salvou=%s  carregou=%s\n", salvou ? "sim" : "nao", carregou ? "sim" : "nao");
    printf("  mesma forma, chaves e cores (logo mesma em-ordem)=%s\n", identicas ? "sim" : "nao");
    printf("  mesma altura=%s  mesmo numero de nos=%s  carregada valida=%s\n",
           mesmaAltura ? "sim" : "nao", mesmosNos ? "sim" : "nao", valida ? "sim" : "nao");

    liberaArvore(original);
    liberaArvore(carregada);
    remove(ARQUIVO_PERSISTENCIA);
    return identicas && mesmaAltura && mesmosNos && valida;
}

int main(void) {
    int tamanhos[] = {1000, 10000, 100000};
    int numTamanhos = sizeof(tamanhos) / sizeof(tamanhos[0]);

    FILE* csv = fopen(CAMINHO_CSV, "w");
    if (csv != NULL) {
        fprintf(csv, "n,ordem,arvore,repeticoes,altura,tempo_insercao_us,tempo_busca_us,"
                     "tempo_remocao_us,rotacoes_por_insercao,verificacoes_ok,verificacoes_total\n");
    } else {
        fprintf(stderr, "Aviso: nao foi possivel abrir %s (rode a partir da raiz do repositorio).\n",
                CAMINHO_CSV);
    }

#ifndef RB_CONTA_ROTACOES
    printf("Contador de rotacoes ainda nao disponivel no rb.h: coluna de rotacoes fica vazia.\n");
#endif
    printf("RN vs. ABB: altura e tempo medio por operacao (us); busca e remocao em ordem aleatoria.\n");
    printf("Atencao: a ABB com N=100000 degenera numa lista e leva cerca de um minuto.\n");
    printf("----------------------------------------------------------------------------------\n");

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
        printf("\nCSV gravado em %s\n", CAMINHO_CSV);
    }

    int persistenciaOk = testaPersistencia(10000);
    return persistenciaOk ? 0 : 1;
}
