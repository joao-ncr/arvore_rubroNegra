
#include <stdio.h>
#include <stdlib.h>
#include "rb.h"

typedef enum Cor {VERMELHO, PRETO} Cor;

struct noFLA {
    int chave;
    Cor cor;
    struct noFLA *esq;
    struct noFLA *dir;
    struct noFLA *pai;
};

