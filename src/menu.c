#include <stdio.h>
#include "menu.h"
#include "rb.h"
#include "operacoes.h"
#include "verifica.h"
#include "persistencia.h"

#define TAMANHO_MOTIVO 128
#define TAMANHO_NOME_ARQUIVO 256

void exibeMenu(void) {
    printf("===== ARVORE RUBRO-NEGRA =====\n");
    printf("1. Inserir chave\n");
    printf("2. Buscar chave\n");
    printf("3. Remover chave\n");
    printf("4. Exibir em-ordem\n");
    printf("5. Exibir arvore (indentada)\n");
    printf("6. Minimo e Maximo\n");
    printf("7. Altura e numero de nos\n");
    printf("8. Verificar propriedades\n");
    printf("9. Salvar em arquivo binario\n");
    printf("10. Carregar de arquivo binario\n");
    printf("0. Sair\n");
    printf("==============================\n");
    printf("Escolha uma opcao: ");
}

// Descarta o resto da linha atual, para a entrada invalida nao travar o menu em loop.
static void limpaBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        // Descarta
    }
}

int leInteiro(int* valor) {
    int lidos = scanf("%d", valor);
    if (lidos == 1) {
        return 1;
    }
    if (lidos == EOF) {
        return -1; // Fim da entrada: nao ha mais nada para ler
    }
    limpaBuffer();
    return 0;
}

static void opcaoInserir(NoFLA** raiz) {
    int chave;
    printf("Chave a inserir: ");
    if (leInteiro(&chave) != 1) {
        printf("Entrada invalida, tente novamente.\n");
        return;
    }
    if (chave == -1) {
        printf("A chave -1 e reservada como marcador de no vazio na persistencia; escolha outra chave.\n");
        return;
    }
    if (!insert(raiz, chave)) {
        printf("A chave %d ja existe na arvore.\n", chave);
        return;
    }
    printf("Chave %d inserida.\n", chave);
}

static void opcaoBuscar(NoFLA* raiz) {
    int chave;
    printf("Chave a buscar: ");
    if (leInteiro(&chave) != 1) {
        printf("Entrada invalida, tente novamente.\n");
        return;
    }
    if (buscaChave(raiz, chave) != NULL) {
        printf("Chave %d encontrada.\n", chave);
    } else {
        printf("Chave %d nao encontrada.\n", chave);
    }
}

static void opcaoRemover(NoFLA** raiz) {
    int chave;
    printf("Chave a remover: ");
    if (leInteiro(&chave) != 1) {
        printf("Entrada invalida, tente novamente.\n");
        return;
    }
    if (!removeChave(raiz, chave)) {
        printf("A chave %d nao existe na arvore.\n", chave);
        return;
    }
    printf("Chave %d removida.\n", chave);
}

static void opcaoEmOrdem(NoFLA* raiz) {
    if (raiz == NULL) {
        printf("(arvore vazia)\n");
        return;
    }
    emOrdem(raiz);
    printf("\n");
}

static void opcaoMinimoMaximo(NoFLA* raiz) {
    if (raiz == NULL) {
        printf("Arvore vazia: sem minimo ou maximo.\n");
        return;
    }
    printf("Minimo: %d\n", minimo(raiz)->chave);
    printf("Maximo: %d\n", maximo(raiz)->chave);
}

static void opcaoAlturaContagem(NoFLA* raiz) {
    printf("Altura: %d\n", altura(raiz));
    printf("Numero de nos: %d\n", contaNos(raiz));
}

static void opcaoVerificar(NoFLA* raiz) {
    char motivo[TAMANHO_MOTIVO];
    int valida = verificaPropriedades(raiz, motivo, TAMANHO_MOTIVO);
    printf("%s\n", motivo);
    printf("Arvore %s.\n", valida ? "valida" : "invalida");
}

static void opcaoSalvar(NoFLA* raiz) {
    char nomeArquivo[TAMANHO_NOME_ARQUIVO];
    printf("Nome do arquivo: ");
    if (scanf("%255s", nomeArquivo) != 1) {
        printf("Entrada invalida, tente novamente.\n");
        limpaBuffer();
        return;
    }
    if (salvarArvore(raiz, nomeArquivo)) {
        printf("Arvore salva em '%s'.\n", nomeArquivo);
    } else {
        printf("Nao foi possivel salvar em '%s'.\n", nomeArquivo);
    }
}

static void opcaoCarregar(NoFLA** raiz) {
    char nomeArquivo[TAMANHO_NOME_ARQUIVO];
    printf("Nome do arquivo: ");
    if (scanf("%255s", nomeArquivo) != 1) {
        printf("Entrada invalida, tente novamente.\n");
        limpaBuffer();
        return;
    }
    // Carrega numa arvore nova e so troca a atual se a leitura der certo:
    // um nome de arquivo errado nao pode apagar a arvore que ja estava na memoria.
    NoFLA* nova = NULL;
    if (!carregarArvore(&nova, nomeArquivo)) {
        printf("Nao foi possivel carregar '%s'. A arvore atual foi mantida.\n", nomeArquivo);
        return;
    }
    liberaArvore(*raiz);
    *raiz = nova;
    printf("Arvore carregada de '%s'.\n", nomeArquivo);
    opcaoVerificar(*raiz);
}

void executaOpcao(NoFLA** raiz, int opcao) {
    switch (opcao) {
        case 1: opcaoInserir(raiz); break;
        case 2: opcaoBuscar(*raiz); break;
        case 3: opcaoRemover(raiz); break;
        case 4: opcaoEmOrdem(*raiz); break;
        case 5: imprimeArvore(*raiz); break;
        case 6: opcaoMinimoMaximo(*raiz); break;
        case 7: opcaoAlturaContagem(*raiz); break;
        case 8: opcaoVerificar(*raiz); break;
        case 9: opcaoSalvar(*raiz); break;
        case 10: opcaoCarregar(raiz); break;
        case 0:
            liberaArvore(*raiz);
            *raiz = NULL;
            printf("Encerrando.\n");
            break;
        default:
            printf("Opcao invalida, tente novamente.\n");
            break;
    }
}
