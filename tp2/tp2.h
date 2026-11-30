#ifndef TP2_H
#define TP2_H

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

// Instrucao
typedef struct {
    int add1;
    int add2;
    int add3;
    int opcode;
} Instrucao;


// Bloco de memoria
typedef struct {
    int tamanhoBloco;
    int palavras[4];
    int endBloco;

    bool atualizado;
    bool valido;

    int ultimoUso;   // usado pelo LRU da MMU

    int custo;
    int cacheHit;
} BlocoMemoria;


// CPU
typedef struct {
    BlocoMemoria registrador1;
    BlocoMemoria registrador2;
    BlocoMemoria registrador3;

    int PC;
    Instrucao *programa;
    int opcode;

    int custo;

    int missC1;
    int hitC1;

    int missC2;
    int hitC2;

    int missC3;
    int hitC3;

    int tamanhoCache1;
    int tamanhoCache2;
    int tamanhoCache3;

    BlocoMemoria *cache1;
    BlocoMemoria *cache2;
    BlocoMemoria *cache3;

} CPU;


// RAM
typedef struct {
    BlocoMemoria *memoria;
    int tamanho;
} RAM;


// Endereco
typedef struct {
    int endBloco;
    int endPalavra;
} Endereco;


// ---------------- RAM ----------------

void criarRAM(int tamanho, RAM *self);
void criarRAM_vazia(int tamanho, RAM *self);
void criarRAM_aleatoria(int tamanho, RAM *self);

void setDado(int endereco, int conteudo, RAM *self);
int getDado(int endereco, RAM *self);

void imprimir(RAM *self);
void imprimirUmBloco(BlocoMemoria bloco);
void destruirRAM(RAM *self);


// ---------------- CPU ----------------

CPU iniciarCPU(int tamCache1, int tamCache2, int tamCache3);

void setPrograma(Instrucao *programaAux, CPU *self);

int getRegistrador1(CPU *self);
void setRegistrador1(int registrador1, CPU *self);

int getRegistrador2(CPU *self);
void setRegistrador2(int registrador2, CPU *self);

void iniciar(RAM *ram, CPU *self);

void destruirCPU(CPU *self);


// ---------------- MMU ----------------

BlocoMemoria *buscarNasMemorias(Endereco endereco, RAM *ram, CPU *cpu);


// ---------------- PROGRAMAS ----------------

// Le o arquivo do gerador de instrucoes (programaRepeticoes.c)
Instrucao *programaAleatorioRepeticoes(RAM *ram, CPU *cpu, const char *arquivo, int tamanhoRam);
Instrucao *programaAleatorio(RAM *ram, CPU *cpu, int qdeInstrucoes);

// ---------------- LINGUAGEM DE ALTO NIVEL ----------------

void somar(CPU *cpu, RAM *ram, int end1, int end2);
void subtrair(CPU *cpu, RAM *ram, int end1, int end2);

void salvarValor(CPU *cpu, RAM *ram, int valor, int endereco);
int obterValor(CPU *cpu, RAM *ram, int endereco);

#endif