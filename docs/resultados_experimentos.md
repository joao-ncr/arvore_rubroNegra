# Resultados dos experimentos (RN vs. ABB simples)

Gerado por `experimentos/experimentos.c`, medido localmente com `clock()`.
CSV completo em `experimentos/resultados/experimentos.csv`.

## Altura e tempo por operação (µs/operação)

| N | Ordem | Árvore | Altura | Inserção | Busca | Remoção |
|---:|---|---|---:|---:|---:|---:|
| 1.000 | crescente | RN | 17 | 1.000 | 0.000 | 0.000 |
| 1.000 | crescente | ABB | 1.000 | 5.000 | 4.000 | 0.000 |
| 1.000 | decrescente | RN | 17 | 1.000 | 0.000 | 0.000 |
| 1.000 | decrescente | ABB | 1.000 | 3.000 | 3.000 | 0.000 |
| 10.000 | crescente | RN | 24 | 0.200 | 0.100 | 0.100 |
| 10.000 | crescente | ABB | 10.000 | 23.400 | 21.800 | 0.100 |
| 10.000 | decrescente | RN | 24 | 0.200 | 0.100 | 0.100 |
| 10.000 | decrescente | ABB | 10.000 | 24.000 | 35.600 | 0.100 |
| 100.000 | crescente | RN | 31 | 0.650 | 0.140 | 0.170 |
| 100.000 | crescente | ABB | 100.000 | 316.190 | 325.090 | 0.060 |
| 100.000 | decrescente | RN | 31 | 0.230 | 0.100 | 0.140 |
| 100.000 | decrescente | ABB | 100.000 | 277.650 | 304.290 | 0.040 |

Persistência: árvore com 10.000 nós salva e recarregada manteve a mesma altura,
o mesmo número de nós e as mesmas cores em todas as chaves conferidas.

## Leitura dos resultados

- **Altura**: a rubro-negra cresce em `O(log n)` (17 → 24 → 31 para N de 10³ a
  10⁵, consistente com `2·log₂(n+1)`). A ABB sem balanceamento degenera numa
  lista ligada tanto em ordem crescente quanto decrescente — a altura é
  sempre igual a N, porque cada chave só tem um lado possível para ir.
- **Tempo de inserção/busca**: segue a mesma relação da altura. Com N=10⁵, a
  rubro-negra insere e busca ~500-2000× mais rápido por chave do que a ABB
  degenerada.
- **Tempo de remoção na ABB**: parece baixo nesta tabela porque, após as
  inserções, a remoção das chaves na mesma ordem em que foram inseridas
  remove sempre o nó mais "raso" da lista degenerada primeiro — não é uma
  contradição com a análise de complexidade, é um efeito da ordem de remoção
  escolhida no experimento.
- **Remoção na rubro-negra**: fica O(log n) como esperado, igual à busca e à
  inserção.
- A árvore rubro-negra foi validada (`verificaPropriedades`) como correta em
  toda instância gerada neste experimento.

Uma versão com gráficos (altura e tempo por N, RN vs. ABB) está publicada
como artifact para apoiar a apresentação oral.
