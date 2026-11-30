#include "tp2.h"

// Equivalente ao programaAleatorioRepeticoes() do Programas.java.
// Le o arquivo gerado pelo gerador de instrucoes (opcode:bloco:palavra:bloco:palavra:bloco:palavra),
// monta o programa, acrescenta o halt no fim, cria a RAM aleatoria e entrega o programa a CPU.
// Retorna o vetor do programa (quem chamou da free) ou NULL em caso de erro.
Instrucao *programaAleatorioRepeticoes(RAM *ram, CPU *cpu, const char *arquivo, int tamanhoRam) {

    FILE *f = fopen(arquivo, "r");
    if (f == NULL) {
        fprintf(stderr, "Erro: nao foi possivel abrir %s\n", arquivo);
        return NULL;
    }

    int capacidade = 1024, n = 0;
    Instrucao *programa = malloc(capacidade * sizeof(Instrucao));
    if (programa == NULL) {
        fclose(f);
        return NULL;
    }

    char linha[256];
    int numeroLinha = 0;

    while (fgets(linha, sizeof(linha), f) != NULL) {
        numeroLinha++;

        int op, b1, p1, b2, p2, b3, p3;
        if (sscanf(linha, "%d:%d:%d:%d:%d:%d:%d", &op, &b1, &p1, &b2, &p2, &b3, &p3) != 7) {
            if (linha[0] == '\n' || linha[0] == '\r' || linha[0] == '\0') {
                continue; //linha em branco
            }
            fprintf(stderr, "Erro: linha %d de %s mal formada\n", numeroLinha, arquivo);
            free(programa);
            fclose(f);
            return NULL;
        }

        if ((op != 0 && op != 1) ||
            b1 < 0 || b1 >= tamanhoRam || b2 < 0 || b2 >= tamanhoRam || b3 < 0 || b3 >= tamanhoRam) {
            fprintf(stderr, "Erro: linha %d de %s com opcode ou bloco invalido\n", numeroLinha, arquivo);
            free(programa);
            fclose(f);
            return NULL;
        }

        if (n + 1 >= capacidade) { //sempre sobra 1 vaga para o halt
            capacidade *= 2;
            Instrucao *novo = realloc(programa, capacidade * sizeof(Instrucao));
            if (novo == NULL) {
                free(programa);
                fclose(f);
                return NULL;
            }
            programa = novo;
        }

        //endereco linear = bloco * 4 + palavra (palavra % 4, como no Java)
        programa[n].opcode = op;
        programa[n].add1 = b1 * 4 + p1 % 4;
        programa[n].add2 = b2 * 4 + p2 % 4;
        programa[n].add3 = b3 * 4 + p3 % 4;
        n++;
    }
    fclose(f);

    //ultima instrucao: halt
    programa[n].opcode = -1;
    programa[n].add1 = programa[n].add2 = programa[n].add3 = 0;

    criarRAM_aleatoria(tamanhoRam, ram);
    setPrograma(programa, cpu);
    return programa;
}