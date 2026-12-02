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

O enunciado completo está em `docs/AVN_trabalho.pdf`.

## Dinâmica de trabalho em dupla

O projeto usa três branches: uma `main` protegida e uma branch de desenvolvimento para cada integrante. Cada pessoa trabalha isolada na sua branch e os merges para `main` acontecem em pontos de integração combinados (não a cada commit).

```
main                 (branch protegida/estável — só recebe merge, nunca commit direto)
 ├── dev-integrante1  (branch de trabalho da/do integrante 1)
 └── dev-integrante2  (branch de trabalho da/do integrante 2)
```

### Sugestão de divisão de trabalho

Para minimizar conflitos de merge, cada integrante deve ser "dono" de um conjunto de arquivos/módulos ao longo do desenvolvimento (ex.: uma pessoa fica com inserção/remoção/rotações, a outra com persistência/menu/experimentos). Combinem isso antes de começar a codar — ver `CLAUDE.md` para uma sugestão de estrutura de módulos.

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
├── docs/AVN_trabalho.pdf   # enunciado oficial do trabalho
├── README.md               # este arquivo
├── .gitignore
├── src/                    # código-fonte (.h / .c)
├── testes/                 # testes das operações
└── experimentos/           # comparação com ABB simples e roteiro de demo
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
```

Experimentos comparativos (rubro-negra vs. ABB simples):

```bash
gcc -Wall -Wextra -std=c11 experimentos/experimentos.c src/rb.c src/operacoes.c src/persistencia.c src/verifica.c src/abb.c -o experimentos/experimentos
./experimentos/experimentos
```

O caso N=10^5 em ordem decrescente para a ABB simples é lento de propósito: a
ABB sem balanceamento degenera numa lista ligada nesse cenário, então buscas e
remoções ficam O(n) — é exatamente o resultado que o experimento deve mostrar.
