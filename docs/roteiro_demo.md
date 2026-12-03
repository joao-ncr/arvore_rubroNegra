# Roteiro de demonstração ao vivo (~3 min)

Sequência para mostrar o menu funcionando de ponta a ponta. Gere o `.bin` de
reserva antes da apresentação (veja o final deste arquivo) — se algo der
errado ao vivo, carregue o `.bin` de reserva e continue a partir dele.

1. **Inserir e ver a rotação**
   - Opção 1 → inserir `10`
   - Opção 1 → inserir `20`
   - Opção 1 → inserir `30`
   - Opção 5 → exibir a árvore indentada (mostra a rotação esquerda em `20`,
     que vira a raiz preta com `10` e `30` vermelhos como filhos).

2. **Mais chaves, em-ordem e verificação**
   - Opção 1 → inserir `5`, `15`, `25`, `1`
   - Opção 4 → exibir em-ordem (confirma que está tudo ordenado)
   - Opção 8 → verificar propriedades (deve dizer "Arvore valida")

3. **Remover uma chave preta e verificar de novo**
   - Opção 5 → observar qual chave está `[P]` (preta) e não é a raiz
   - Opção 3 → remover essa chave
   - Opção 8 → verificar propriedades de novo (continua válida: o
     `removerFixup` corrigiu o rebalanceamento)

4. **Salvar, sair, reabrir, carregar**
   - Opção 9 → salvar em `demo.bin`
   - Opção 0 → sair do programa
   - Rodar o programa de novo
   - Opção 10 → carregar `demo.bin` (o menu já roda a verificação automática
     e mostra que a árvore carregada é válida)
   - Opção 4 → exibir em-ordem (confirma que é a mesma árvore de antes)

5. **Casos de erro tratados**
   - Opção 1 → inserir uma chave que já existe (mostra o aviso)
   - Opção 2 → buscar uma chave inexistente (mostra "nao encontrada")
   - Na pergunta "Escolha uma opcao", digitar uma letra (ex.: `x`) → mostra
     "Entrada invalida, tente novamente." sem travar o programa
   - Opção 1 → tentar inserir `-1` (mostra que é recusada, por ser o
     marcador de nó vazio na persistência)

## Arquivo `.bin` de reserva

`*.bin` está no `.gitignore`, então não vai para o repositório. Gere um antes
da apresentação, rodando o programa e usando a opção 9 para salvar uma árvore
pronta (por exemplo, com as chaves do passo 1–2 acima) em um arquivo como
`demo_reserva.bin`, guardado localmente na máquina de quem for apresentar.

## Frases sobre as decisões de projeto (persistência, menu, verificação)

- "Serializamos em pré-ordem porque é a ordem mais simples de reconstruir
  recursivamente: ao ler, o primeiro valor é sempre a raiz da subárvore atual,
  e os dois próximos blocos lidos são as subárvores esquerda e direita dela."
- "Cada nó grava dois inteiros — chave e cor — e cada posição vazia grava só
  um `-1`, que nunca é uma chave válida de verdade: por isso o menu recusa
  inserir `-1`, para esse marcador nunca colidir com uma chave real."
- "Os ponteiros de pai não são salvos no arquivo; eles são recalculados na
  leitura, passando o nó-pai como parâmetro em cada chamada recursiva de
  carregamento — é mais simples e mais robusto do que gravar e validar
  ponteiros, que não fazem sentido fora da memória do processo que os criou."
- "O enunciado não fixa uma convenção de altura; adotamos altura 0 para a
  árvore vazia e 1 para um único nó (altura = número de nós no caminho mais
  longo). Com ela, a altura medida fica sempre abaixo do limite teórico
  2·log₂(n+1) da rubro-negra."
- "Carregar um arquivo inexistente ou corrompido não apaga a árvore atual: a
  leitura é feita numa árvore nova, que só substitui a atual se der certo."
- "A verificação não só diz se a árvore é válida ou não: ela conta qual das
  cinco propriedades (ou qual checagem extra, como a ordem de busca) falhou
  primeiro, o que ajuda a depurar caso a inserção ou remoção quebre alguma
  invariante."

