# BCC266 – Organização de Computadores (UFOP)

Trabalhos práticos da disciplina, em C: um simulador de computador simples (CPU + memória) que evolui do TP1 para o TP2.

| Pasta | Tema | Resumo |
| --- | --- | --- |
| [`tp1/`](tp1/) | CPU e RAM | CPU com duas instruções (soma e subtração) e RAM em vetor. Programas como multiplicação, divisão, potência, PA, PG, fatorial e Fibonacci são montados só com essas instruções. |
| [`tp2/`](tp2/) | Hierarquia de memória | Acrescenta uma MMU e três níveis de cache (C1, C2, C3) entre a CPU e a RAM, com mapeamento associativo por conjunto, LRU e write-back. Mede hits, misses e custo de acesso. |

## Ideia geral

- A **CPU** executa instruções do tipo `opcode, end1, end2, end3`: lê `RAM[end1]` e `RAM[end2]`, opera e grava em `RAM[end3]`. O opcode `-1` encerra o programa.
- No **TP1**, a CPU acessa a RAM diretamente.
- No **TP2**, todo acesso passa pela **MMU**, que procura o bloco na C1, na C2, na C3 e, por fim, na RAM, e registra quanto custou.

## Como compilar

Cada pasta é independente. Dentro da pasta desejada:

```bash
gcc -O2 -Wall -o programa *.c
./programa
```

Veja o README de cada pasta para detalhes.

## Estrutura

```
.
├── README.md
├── tp1/
│   └── README.md
└── tp2/
    └── README.md
```