# Árvore Rubro-Negra (Red-Black Tree) em C

Trabalho final da disciplina **Algoritmos e Programação I (STCO01)** — Bacharelado em Sistemas da Informação, 2º período/2026 (Prof. Sávio S. Dias).

Implementação completa de uma árvore rubro-negra em C, em dupla, com menu interativo, persistência em arquivo binário e comparação experimental com uma ABB simples sem balanceamento.

## Estrutura do repositório

```
.
├── README.md
├── src/                 # código-fonte do programa
│   ├── no.h             # struct NoFLA e enum Cor
│   ├── rb.h / rb.c      # núcleo: rotações, inserção, remoção, impressão, contador de rotações
│   ├── operacoes.h/.c   # busca, em-ordem, mínimo/máximo, altura, contagem, remoção por chave
│   ├── verifica.h/.c    # verificação das 5 propriedades
│   ├── persistencia.h/.c# salvar/carregar em arquivo binário (pré-ordem)
│   ├── menu.h/.c        # menu interativo padronizado
│   ├── main.c           # ponto de entrada do programa
│   └── abb.h/abb.c      # ABB simples, usada só como referência nos experimentos
├── testes/
│   ├── mainTest.c       # teste rápido do núcleo
│   ├── testeArvore.c    # testes de estresse (1000 inserções, remoção dos 4 casos)
│   └── testeOperacoes.c # testes com assert das operações, verificação e persistência
├── experimentos/
│   └── experimentos.c   # RN vs. ABB: altura, tempo, rotações, verificação, persistência
└── docs/
    └── graficos/        # gráficos dos resultados experimentais (ver abaixo)
```

## Como compilar

Programa principal (menu interativo):

```bash
gcc -Wall -Wextra -std=c11 src/*.c -o arvore
./arvore
```

Testes das operações, verificação e persistência:

```bash
gcc -Wall -Wextra -std=c11 testes/testeOperacoes.c src/rb.c src/operacoes.c src/verifica.c src/persistencia.c -o testeOperacoes
./testeOperacoes
gcc -Wall -Wextra -std=c11 testes/testeArvore.c src/rb.c src/operacoes.c src/verifica.c -o testeArvore
./testeArvore
```

Experimentos comparativos (rubro-negra vs. ABB simples), a partir da raiz do repositório:

```bash
gcc -Wall -Wextra -std=c11 experimentos/experimentos.c src/rb.c src/operacoes.c src/persistencia.c src/verifica.c src/abb.c -o experimentos/experimentos
./experimentos/experimentos
```

Leva cerca de um minuto: com N=10⁵ em ordem crescente ou decrescente, a ABB sem
balanceamento degenera numa lista ligada e cada operação fica O(n) — é o próprio
resultado que o experimento deve mostrar, não um erro de medição.

## Menu interativo

```
===== ARVORE RUBRO-NEGRA =====
1. Inserir chave
2. Buscar chave
3. Remover chave
4. Exibir em-ordem
5. Exibir arvore (indentada)
6. Minimo e Maximo
7. Altura e numero de nos
8. Verificar propriedades
9. Salvar em arquivo binario
10. Carregar de arquivo binario
0. Sair
==============================
```

A árvore é serializada em pré-ordem: cada nó grava `chave` e `cor`; cada nó
vazio grava só `chave = -1` como marcador. Ao carregar, os ponteiros `pai` são
recalculados.

## Resultados experimentais

Metodologia: N = 10³, 10⁴ e 10⁵ chaves inseridas em ordem crescente e
decrescente (pior caso da ABB), tempos em µs medidos com `clock()` e divididos
pelo número de operações, cada instância repetida (100×/10×/1× conforme N) para
o tempo ficar acima da resolução do relógio. Busca e remoção usam a mesma ordem
aleatória (semente fixa) nas duas árvores.

**Altura (ordem crescente):**

![Altura: Rubro-Negra vs. ABB](docs/graficos/1_altura.png)

A ABB vira uma lista ligada (altura = N) porque cada chave nova só tem um lado
para onde ir; a rubro-negra cresce em O(log n).

**Tempo médio de inserção (ordem crescente):**

![Tempo de inserção: Rubro-Negra vs. ABB](docs/graficos/2_tempo_insercao.png)

Com N = 10⁵ a rubro-negra insere cerca de 1300× mais rápido que a ABB
degenerada.

**Tempo médio de busca (ordem crescente):**

![Tempo de busca: Rubro-Negra vs. ABB](docs/graficos/2_tempo_busca.png)

Com N = 10⁵ a rubro-negra busca cerca de 790× mais rápido que a ABB
degenerada.

**Tempo médio de remoção (ordem crescente):**

![Tempo de remoção: Rubro-Negra vs. ABB](docs/graficos/2_tempo_remocao.png)

Com N = 10⁵ a rubro-negra remove cerca de 300× mais rápido que a ABB
degenerada. A remoção na ABB custa menos que a busca porque, à medida que as
chaves saem, a lista degenerada fica mais curta.

**Rotações por inserção (rubro-negra):**

![Rotações por inserção](docs/graficos/3_rotacoes.png)

Fica estável perto de 1 rotação por inserção, bem abaixo do pior caso teórico
(2): a maior parte das correções é resolvida só recolorindo.

**Verificação das 5 propriedades:**

![Verificação das propriedades](docs/graficos/4_verificacao.png)

666/666 chamadas a `verificaPropriedades()` nos experimentos (depois de inserir
tudo, remover metade e remover o resto, em cada uma das 6 instâncias e
repetições) confirmaram a árvore válida. Os testes com `assert`
(`testeOperacoes.c`, `testeArvore.c`) também passam integralmente.

**Persistência:** uma árvore com 10.000 nós, salva e recarregada do arquivo
binário, resulta numa árvore idêntica em forma, chaves, cores, altura e número
de nós, e continua satisfazendo as 5 propriedades.
