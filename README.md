# Árvore Rubro-Negra (Red-Black Tree) em C/C++

Trabalho final da disciplina **Algoritmos e Programação I (STCO01)** — Bacharelado em Sistemas da Informação, 2º período/2026 (Prof. Sávio S. Dias).

Implementação de uma árvore rubro-negra completa, em dupla, com menu interativo e persistência em arquivo binário.

- **Entrega do código-fonte:** até 02/12 (via Moodle)
- **Apresentação:** 03–04/12 (10–15 min + 5 min de perguntas)
- **Peso:** até 40% da N2

## O que o trabalho exige

- Inserção, busca e remoção com rebalanceamento (rotações + recolorização).
- Percurso em-ordem, mínimo/máximo, altura, contagem de nós.
- Verificação das 5 propriedades da árvore rubro-negra.
- Menu interativo padronizado (texto exato definido no enunciado).
- Persistência em arquivo binário (salvar/carregar, formato pré-ordem).
- Comparação experimental com uma ABB simples (altura, tempo, nº de rotações).
- Código em C ou C++ puro, modularizado em `.h`/`.c` (ou `.cpp`), sem bibliotecas externas de estrutura de dados.

O enunciado completo é o PDF do trabalho final distribuído no Moodle (não versionado aqui, pois o repositório é público).

## Dinâmica de trabalho em dupla

O projeto usa três branches: uma `main` protegida e uma branch de desenvolvimento para cada integrante. Cada pessoa trabalha isolada na sua branch e os merges para `main` acontecem em pontos de integração combinados (não a cada commit).

```
main                 (branch protegida/estável — só recebe merge, nunca commit direto)
 ├── dev-integrante1  (branch de trabalho da/do integrante 1)
 └── dev-integrante2  (branch de trabalho da/do integrante 2)
```

### Sugestão de divisão de trabalho

Para minimizar conflitos de merge, cada integrante deve ser "dono" de um conjunto de arquivos/módulos ao longo do desenvolvimento (ex.: uma pessoa fica com inserção/remoção/rotações, a outra com persistência/menu/experimentos). Combinem isso antes de começar a codar — ver a seção "Estrutura do repositório" abaixo.

### Passo a passo

1. **Clonar o repositório e criar a própria branch a partir da `main`:**

   ```bash
   git clone <url-do-repositorio>
   cd Arvore_rubro_negra
   git checkout -b dev-seunome
   git push -u origin dev-seunome
   ```

2. **Trabalhar normalmente na sua branch**, com commits pequenos e descritivos:

   ```bash
   git add src/rbtree.c
   git commit -m "Implementa correcao de insercao (casos 1-3)"
   git push
   ```

3. **Manter a branch atualizada com a `main`** sempre que a outra pessoa integrar algo novo (evita conflitos grandes no fim):

   ```bash
   git checkout main
   git pull
   git checkout dev-seunome
   git merge main
   ```

4. **Ao concluir uma parte funcional** (ex.: inserção + remoção testadas, ou persistência funcionando), abrir um Pull Request de `dev-seunome` para `main`, ou fazer o merge localmente se estiverem trabalhando sem repositório remoto compartilhado:

   ```bash
   git checkout main
   git merge dev-seunome
   ```

5. **Resolver conflitos localmente**, de preferência conversando antes com quem fez as outras alterações — especialmente em arquivos compartilhados como `menu.c` ou `main.c`.

6. **Antes da apresentação (03–04/12)**, garantir que todo o trabalho das duas branches já esteja mergeado em `main` e que `main` seja a versão final, testada e funcional que será demonstrada ao vivo.

### Boas práticas combinadas

- Commits pequenos e frequentes, com mensagens claras do que foi feito.
- Não commitar direto em `main` — sempre via branch própria + merge/PR.
- Rodar os testes (`testes/`) antes de cada merge para `main`.
- Avisar a outra pessoa antes de alterar um arquivo que não é "seu" (ex.: `struct NoFLA` em `no.h`), já que mudanças de estrutura de dados afetam o código de ambos.
- Sincronizar com a `main` com frequência para evitar um merge final gigante e cheio de conflitos.

## Estrutura do repositório

```
.
├── README.md
├── .gitignore
├── src/                          # código-fonte do programa
│   ├── no.h                      # struct NoFLA e enum Cor (compartilhado)
│   ├── rb.h / rb.c               # núcleo: rotações, inserção, remoção, impressão
│   ├── operacoes.h / .c          # busca, em-ordem, mínimo/máximo, altura, contagem, remoção por chave
│   ├── verifica.h / .c           # verificação das 5 propriedades
│   ├── persistencia.h / .c       # salvar/carregar em arquivo binário (pré-ordem)
│   ├── menu.h / .c               # menu interativo padronizado
│   ├── main.c                    # ponto de entrada do programa
│   └── abb.h / abb.c             # ABB simples, usada só nos experimentos
├── testes/
│   ├── mainTest.c                # teste rápido do núcleo (inserção + impressão)
│   └── testeOperacoes.c          # testes com assert das operações, verificação e persistência
├── experimentos/
│   ├── experimentos.c            # RN vs. ABB: altura, tempo, rotações, verificação e persistência
│   └── resultados/               # saída gerada (experimentos.csv), fora do Git
└── docs/
    ├── resultados_experimentos.md  # tabelas e leitura dos resultados
    └── roteiro_demo.md             # roteiro da demonstração ao vivo e falas da apresentação
```

Regra de organização: código em `src/`, testes em `testes/`, programas de
experimento em `experimentos/` e todo texto de apoio (resultados, roteiro,
material da apresentação) em `docs/`.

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
```

Experimentos comparativos (rubro-negra vs. ABB simples), sempre a partir da raiz
do repositório, porque o CSV é gravado em `experimentos/resultados/`:

```bash
gcc -Wall -Wextra -std=c11 experimentos/experimentos.c src/rb.c src/operacoes.c src/persistencia.c src/verifica.c src/abb.c -o experimentos/experimentos
./experimentos/experimentos
```

Leva cerca de um minuto: com N=10^5 em ordem crescente ou decrescente, a ABB sem
balanceamento degenera numa lista ligada e cada operação fica O(n). É exatamente o
resultado que o experimento deve mostrar.

As tabelas e a leitura dos resultados estão em `docs/resultados_experimentos.md`.

## Pendências da Frente 1 (núcleo: `rb.h` / `rb.c`)

A Frente 2 (operações, verificação, persistência, menu, ABB e experimentos) está concluída. Falta o seguinte na Frente 1:

1. **Contador de rotações (obrigatório: experimento 3).** Em `rb.h`:

   ```c
   #define RB_CONTA_ROTACOES
   void zeraRotacoes(void);
   long obtemRotacoes(void);
   ```

   Em `rb.c`: um contador `static long` incrementado em `rotacao_esquerda` e
   `rotacao_direita`, mais as duas funções. Com isso, o `experimentos.c` passa a
   medir as rotações por inserção, sem nenhuma outra mudança.
2. **`testes/mainTest.c`:** o tempo medido para 8 inserções (microssegundos) não
   tem valor experimental; os tempos oficiais estão nos experimentos.
3. **Opcional:** renomear `delete` (palavra reservada em C++) para manter os nomes
   em português (por exemplo, `remover`). Exige trocar a chamada em
   `src/operacoes.c`.
