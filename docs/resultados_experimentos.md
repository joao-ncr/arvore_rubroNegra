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
| 1.000 | RN | 0,064 | 0,049 | 0,079 |
| 1.000 | ABB | 0,709 | 0,882 | 0,431 |
| 10.000 | RN | 0,082 | 0,090 | 0,139 |
| 10.000 | ABB | 19,115 | 19,904 | 9,571 |
| 100.000 | RN | 0,156 | 0,248 | 0,270 |
| 100.000 | ABB | 80,779 | 109,266 | 77,993 |

Ordem decrescente: mesmos padrões (tabela completa no CSV).

- **RN:** o tempo por operação quase não muda quando N cresce 100× (de ~0,06 para
  ~0,2 µs), comportamento O(log n).
- **ABB:** o tempo por operação cresce junto com N (O(n) por operação). Com
  N = 10⁵, a RN é cerca de **500× mais rápida na inserção** e **440× na busca**.
- A remoção na ABB custa cerca de metade da busca porque, à medida que as chaves
  saem, a lista fica mais curta.

## 3. Rotações por inserção

**Pendente da Frente 1.** O contador precisa ficar no `rb.c`. Quando ele
existir, o `experimentos.c` grava a coluna `rotacoes_por_insercao` sem nenhuma
outra mudança (ver "Pendências da Frente 1" no README).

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
