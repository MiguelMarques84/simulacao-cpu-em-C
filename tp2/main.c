#include "tp2.h"

#define TAM_RAM 1000 // blocos; o gerador sorteia blocos de 0 a 999

typedef struct {
    const char *nome;
    int c1, c2, c3;
} Maquina;

int main(void) {
    Maquina maquinas[] = {
        {"M1",  8, 16,  32},
        {"M2", 32, 64, 128},
        {"M3", 16, 64, 256},
        {"M4",  8, 32, 128},
        {"M5", 16, 32,  64},
    };
    int probs[] = {50, 75, 90};
    char arquivo[64];

    printf("%-4s %-5s | %8s %8s | %8s %8s | %8s %8s | %12s\n", "Maq", "PROB", "hitC1", "missC1", "hitC2", "missC2", "hitC3", "missC3", "custo");

    for (int p = 0; p < 3; p++) {
        snprintf(arquivo, sizeof(arquivo), "programa%d.txt", probs[p]);

        for (int m = 0; m < 5; m++) {
            RAM ram = {0};
            CPU cpu = iniciarCPU(maquinas[m].c1, maquinas[m].c2, maquinas[m].c3);

            srand(1); // mesma RAM inicial em todas as execucoes, para comparar de forma justa
            Instrucao *programa = programaAleatorioRepeticoes(&ram, &cpu, arquivo, TAM_RAM);
            if (programa == NULL) {
                destruirCPU(&cpu);
                destruirRAM(&ram);
                return EXIT_FAILURE;
            }

            iniciar(&ram, &cpu);

            printf("%-4s %-5d | %8d %8d | %8d %8d | %8d %8d | %12d\n", maquinas[m].nome, probs[p], cpu.hitC1, cpu.missC1, cpu.hitC2, cpu.missC2, cpu.hitC3, cpu.missC3, cpu.custo);

            free(programa);
            destruirCPU(&cpu);
            destruirRAM(&ram);
        }
    }

    return 0;
}