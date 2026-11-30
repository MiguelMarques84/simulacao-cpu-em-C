# TP1 – Simulador de CPU e RAM

Simulador em C de uma CPU que executa programas sobre uma RAM. A CPU só tem **duas instruções**, e todos os programas são construídos a partir delas.

## Modelo

- **RAM** (`ram.c`): vetor de inteiros, com funções para criar (vazia ou aleatória), ler, gravar e imprimir.
- **CPU** (`cpu.c`): dois registradores, contador de programa (`PC`) e o programa carregado. A função `iniciar` executa as instruções até encontrar o halt.
- **Instrução**: `{ opcode, add1, add2, add3 }`.

| Opcode | Operação |
| --- | --- |
| `0` | `RAM[add3] = RAM[add1] + RAM[add2]` |
| `1` | `RAM[add3] = RAM[add1] - RAM[add2]` |
| `-1` | fim do programa |

## Arquivos

| Arquivo | Conteúdo |
| --- | --- |
| `tp1.h` | Tipos (`Instrucao`, `CPU`, `RAM`) e protótipos |
| `ram.c` | Memória RAM |
| `cpu.c` | CPU, registradores e laço de execução (`iniciar`) |
| `linguagemAltoNivel.c` | Funções de apoio: `somar`, `subtrair`, `salvarValor`, `obterValor`, que montam e executam trechos pequenos |
| `programas.c` | Programas montados com soma e subtração |
| `main.c` | Escolhe qual programa executar |

## Programas

- Gerador de programa aleatório (`programaAleatorio`)
- Multiplicação, divisão, resto, parte decimal e divisão com sinal
- Potência, PA e PG (cálculo e impressão)
- Fatorial, Fibonacci, raiz quadrada, MDC e Bhaskara

Operações como multiplicação e divisão são feitas por **somas e subtrações repetidas**. A repetição usa um laço escrito no próprio programa: um trecho que o programa executa várias vezes, controlado por uma condição sobre valores da RAM.

## Como compilar e executar

```bash
gcc -O2 -Wall -o tp1 *.c
./tp1
```

Para trocar o programa executado, edite o `main.c` e deixe ativa a chamada desejada, por exemplo:

```c
programaFat(&ram, &cpu, 5);      // fatorial de 5
// programaDiv(&ram, &cpu, 10, 3);
```