# Resultados dos experimentos (RN vs. ABB simples)

Gerados por `experimentos/experimentos.c` (dados em
`experimentos/resultados/experimentos.csv`).

Medição de referência: Intel Xeon 2,3 GHz, gcc 13, compilado sem otimização com o
comando do README. **Os tempos absolutos mudam de máquina para máquina**; o que
importa para a análise é a tendência e a diferença de ordem de grandeza entre as
duas árvores. Para a apresentação, vale rodar de novo na máquina usada.

## Como os dados foram medidos

- N = 10³, 10⁴ e 10⁵ chaves, inseridas em ordem crescente e decrescente
  (pior caso da ABB).
- Cada instância foi repetida (100× para N = 10³, 10× para 10⁴, 1× para 10⁵) e o
  tempo é a média por operação, em µs. Sem repetição, o tempo de N pequeno fica
  abaixo da resolução do `clock()`.
- Busca e remoção usam a mesma ordem aleatória (semente fixa) nas duas árvores.
  Remover na ordem de inserção faria a ABB degenerada remover sempre a raiz, em
  tempo constante, e esconderia o custo O(n).
- A verificação das propriedades não entra no tempo medido.

## 1. Altura

| N | Altura RN | Limite 2·log₂(N+1) | Altura ABB |
|---:|---:|---:|---:|
| 1.000 | 17 | 19,9 | 1.000 |
| 10.000 | 24 | 26,6 | 10.000 |
| 100.000 | 31 | 33,2 | 100.000 |

Os valores são iguais em ordem crescente e decrescente. A ABB vira uma lista
ligada (altura = N), porque cada chave nova só tem um lado para onde ir. A
rubro-negra cresce em O(log n) e fica sempre abaixo do limite teórico.

## 2. Tempo por operação (µs, ordem crescente)

| N | Árvore | Inserção | Busca | Remoção |
|---:|---|---:|---:|---:|
| 1.000 | RN | 0,270 | 0,050 | 0,150 |
| 1.000 | ABB | 2,560 | 2,430 | 1,350 |
| 10.000 | RN | 0,270 | 0,250 | 0,340 |
| 10.000 | ABB | 28,880 | 26,160 | 14,380 |
| 100.000 | RN | 0,250 | 0,380 | 0,660 |
| 100.000 | ABB | 327,260 | 299,310 | 202,970 |

Ordem decrescente: mesmos padrões (tabela completa no CSV).

- **RN:** o tempo por operação quase não muda quando N cresce 100× (fica em torno
  de 0,25–0,66 µs), comportamento O(log n).
- **ABB:** o tempo por operação cresce junto com N (O(n) por operação). Com
  N = 10⁵, a RN é cerca de **1300× mais rápida na inserção** e **790× na busca**.
- A remoção na ABB custa menos que a busca porque, à medida que as chaves
  saem na ordem aleatória, a lista (degenerada) fica mais curta a cada remoção.

## 3. Rotações por inserção

| N | Rotações por inserção (RN) |
|---:|---:|
| 1.000 | 0,983 |
| 10.000 | 0,998 |
| 100.000 | 1,000 |

Contador adicionado em `rb.c` (`zeraRotacoes`/`obtemRotacoes`, incrementado em
`rotacao_esquerda`/`rotacao_direita`) e somado por `experimentos.c` entre
`zeraRotacoes()` e `obtemRotacoes()` em cada rodada de inserção, antes de
dividir pelo número de inserções. O valor fica estável e próximo de 1 rotação
por inserção, bem abaixo do pior caso teórico (até 2 rotações por inserção na
correção de inserção da árvore rubro-negra) — a maior parte das correções de
inserção é resolvida só recolorindo, sem precisar rotacionar. O resultado é
igual em ordem crescente e decrescente.

## 4. Verificação das propriedades

| Momento da verificação | Verificações | Sucesso |
|---|---:|---:|
| Após todas as inserções | 222 | 100% |
| Após remover metade das chaves | 222 | 100% |
| Após remover todas as chaves | 222 | 100% |
| **Total** | **666** | **100%** |

Cada verificação confere as propriedades 2, 4 e 5 (as propriedades 1 e 3 valem
pela própria estrutura), a ordem de árvore de busca, os ponteiros `pai` e se o
número de nós é o esperado. Em todas as 6 instâncias e em todas as repetições, a
árvore continuou válida.

## 5. Persistência

Árvore com 10.000 nós (chaves em ordem aleatória, para ter cores variadas),
salva e recarregada do arquivo binário:

| Conferência | Resultado |
|---|---|
| Mesma forma, mesmas chaves e mesmas cores em cada posição | sim |
| Mesma em-ordem (consequência da linha acima) | sim |
| Mesma altura | sim |
| Mesmo número de nós | sim |
| Árvore carregada satisfaz as propriedades | sim |
