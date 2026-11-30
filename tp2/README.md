# TP2 – Hierarquia de memória: MMU e caches

Estende o TP1 com uma **MMU** e **três níveis de cache** entre a CPU e a RAM. O simulador conta hits, misses e o custo de cada acesso, para comparar cinco configurações de máquina.

## Modelo

- **Endereços e blocos:** a RAM tem 1.000 blocos de 4 palavras. Um endereço `a` vira `bloco = a / 4` e `palavra = a % 4`. A memória é movida em blocos, não em palavras.
- **Instrução:** `opcode (0 soma, 1 subtração, -1 halt) + 3 endereços`, ou seja, 3 acessos por instrução.
- **Caches C1, C2 e C3:** mapeamento **associativo por conjunto**, com **2 vias** por conjunto (`#define VIAS 2`) e substituição **LRU**.
  - `conjuntos = tamanho / VIAS`; o conjunto de um bloco é `bloco % conjuntos`.
- **Hierarquia exclusiva e nível a nível:** o bloco existe em um só nível. Vindo da RAM, ele passa por C3 → C2 → C1; a vítima de cada nível desce para o seguinte, até a RAM.
- **Escrita (write-back):** a CPU escreve na C1 e marca o bloco como `atualizado`. A RAM só é gravada quando um bloco `atualizado` é expulso da C3 (`escreverNaRAM`).
- **Custo acumulado por acesso:**

| Onde achou | Custo |
| --- | --- |
| C1 | 10 |
| C2 | 110 |
| C3 | 1.110 |
| RAM | 11.110 |

Melhor caso: 30.000 × 10 = 300.000. Pior caso: 30.000 × 11.110 = 333.300.000 (todo acesso vai até a RAM).

## Arquivos

| Arquivo | Conteúdo |
| --- | --- |
| `tp2.h` | Tipos (`BlocoMemoria`, `CPU`, `RAM`, `Instrucao`) e protótipos |
| `mmu.c` | MMU: busca em C1/C2/C3/RAM (`buscarNasMemorias`), escolha de via LRU, movimentação entre níveis, write-back |
| `cpu.c` | CPU: executa as instruções e acumula as estatísticas |
| `ram.c` | RAM organizada em blocos |
| `geradorInstrucoes.c` | Gera programas aleatórios com um trecho repetido (probabilidade `PROB_FOR`) |
| `programaRepeticoes.c` | Carrega o programa de um arquivo de texto |
| `linguagemAltoNivel.c` | Funções de apoio herdadas do TP1 |
| `main.c` | Monta as máquinas, roda o programa e imprime a tabela de resultados |

## Máquinas testadas

| Máquina | C1 / C2 / C3 (linhas) |
| --- | --- |
| M1 | 8 / 16 / 32 |
| M2 | 32 / 64 / 128 |
| M3 | 16 / 64 / 256 |
| M4 | 8 / 32 / 128 |
| M5 | 16 / 32 / 64 |

Cada máquina é executada com `PROB_FOR` de 50 %, 75 % e 90 % (probabilidade de repetir um trecho de 10 instruções). Programas de 10.000 instruções, média de 10 programas por caso.

## Resultados (resumo)

- Custo médio com `PROB_FOR` 75 %: M2 ≈ 13,7 milhões (a melhor), M3 ≈ 15,5, M5 ≈ 24,3, M4 ≈ 26,8 e M1 ≈ 89,1.
- Mais repetição reduz o custo.
- A C1 pequena (8 linhas) quase nunca tem hit: o trecho repetido usa cerca de 30 blocos e o LRU o expulsa antes da volta.
- Dobrar as caches rende cada vez menos: abaixo de 4 % depois de ×16, e o custo se aproxima do piso quando as caches chegam ao tamanho da RAM.
- Passar de 1 para 4 vias reduz o custo em 44 % a 72 %.

Detalhes, tabelas e gráficos estão no relatório do trabalho.

## Como compilar e executar

```bash
gcc -O2 -Wall -o tp2 *.c
./tp2
```

## Observação

Os tamanhos, os custos e o gerador seguem o enunciado e o gerador fornecidos pelo professor. A coluna "taxa de disco" da tabela do enunciado não é reportada, porque o enunciado não a define.