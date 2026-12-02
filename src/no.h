#ifndef NO_H
#define NO_H


typedef enum Cor {VERMELHO, PRETO} Cor;

typedef struct NoFLA {
    int chave;
    Cor cor;
    struct NoFLA *esq;
    struct NoFLA *dir;
    struct NoFLA *pai;
} NoFLA;



#endif // NO_H