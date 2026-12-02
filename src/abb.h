#ifndef ABB_H
#define ABB_H

// ABB (arvore binaria de busca) simples, sem balanceamento, usada so para comparar
// com a rubro-negra nos experimentos. Nao usa NoFLA: tem a sua propria struct,
// para nao ficar presa as convencoes da arvore rubro-negra (cor, etc).
typedef struct NoABB {
    int chave;
    struct NoABB *esq;
    struct NoABB *dir;
} NoABB;

NoABB* criaArvABB(void);

// Versoes iterativas: evitam estourar a pilha com N grande e chaves ja ordenadas,
// caso em que a ABB sem balanceamento degenera numa lista ligada.
void insertABB(NoABB** raiz, int chave);
NoABB* buscaABB(NoABB* raiz, int chave);
int removeABB(NoABB** raiz, int chave);
int alturaABB(NoABB* raiz);
void liberaArvABB(NoABB* raiz);

#endif // ABB_H
