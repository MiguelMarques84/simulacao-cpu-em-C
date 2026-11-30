#include "tp2.h"

#define PALAVRAS_POR_BLOCO 4

// Em C, estouro de int com sinal e indefinido; via unsigned o valor da a volta como no Java.
// Converte um endereco linear em endereco de bloco e palavra.
Endereco converterEndereco(int endereco) {
    Endereco e;

    e.endBloco = endereco / PALAVRAS_POR_BLOCO;
    e.endPalavra = endereco % PALAVRAS_POR_BLOCO;

    return e;
}


// Inicializa uma cache.
BlocoMemoria *iniciarCache(int tamanho) {
    if (tamanho <= 0) {
        return NULL;
    }

    BlocoMemoria *cache = calloc(tamanho, sizeof(BlocoMemoria));

    if (cache == NULL) {
        return NULL;
    }

    for (int i = 0; i < tamanho; i++) {
        cache[i].tamanhoBloco = PALAVRAS_POR_BLOCO;
        cache[i].endBloco = -1;
        cache[i].valido = false;
        cache[i].atualizado = false;
        cache[i].custo = 0;
        cache[i].cacheHit = 0;
    }

    return cache;
}


// Inicializa a CPU e suas tres caches.
CPU iniciarCPU(int tam1, int tam2, int tam3) {
    CPU cpu = {0};

    if (tam1 <= 0 || tam2 <= 0 || tam3 <= 0) {
        fprintf(stderr, "Erro: tamanho de cache invalido.\n");
        return cpu;
    }

    cpu.registrador1.tamanhoBloco = PALAVRAS_POR_BLOCO;
    cpu.registrador2.tamanhoBloco = PALAVRAS_POR_BLOCO;
    cpu.registrador3.tamanhoBloco = PALAVRAS_POR_BLOCO;

    cpu.tamanhoCache1 = tam1;
    cpu.tamanhoCache2 = tam2;
    cpu.tamanhoCache3 = tam3;

    cpu.cache1 = iniciarCache(tam1);
    cpu.cache2 = iniciarCache(tam2);
    cpu.cache3 = iniciarCache(tam3);

    if (cpu.cache1 == NULL || cpu.cache2 == NULL || cpu.cache3 == NULL) {
        fprintf(stderr, "Erro ao inicializar as caches.\n");

        free(cpu.cache1);
        free(cpu.cache2);
        free(cpu.cache3);

        cpu.cache1 = NULL;
        cpu.cache2 = NULL;
        cpu.cache3 = NULL;

        return cpu;
    }

    return cpu;
}


// Define o programa que sera executado.
void setPrograma(Instrucao *programaAux, CPU *self) {
    if (self == NULL) {
        return;
    }

    self->programa = programaAux;
}


// Retorna o valor armazenado no registrador 1.
int getRegistrador1(CPU *self) {
    if (self == NULL) {
        return 0;
    }

    return self->registrador1.palavras[0];
}


// Define o valor do registrador 1.
void setRegistrador1(int valor, CPU *self) {
    if (self == NULL) {
        return;
    }

    self->registrador1.palavras[0] = valor;
}


// Retorna o valor armazenado no registrador 2.
int getRegistrador2(CPU *self) {
    if (self == NULL) {
        return 0;
    }

    return self->registrador2.palavras[0];
}


// Define o valor do registrador 2.
void setRegistrador2(int valor, CPU *self) {
    if (self == NULL) {
        return;
    }

    self->registrador2.palavras[0] = valor;
}


// Atualiza os contadores de hit e miss.
void atualizarEstatisticas(CPU *self, BlocoMemoria *bloco) {
    if (self == NULL || bloco == NULL) {
        return;
    }

    switch (bloco->cacheHit) {
        case 1:
            self->hitC1++;
            break;

        case 2:
            self->missC1++;
            self->hitC2++;
            break;

        case 3:
            self->missC1++;
            self->missC2++;
            self->hitC3++;
            break;

        case 4:
            self->missC1++;
            self->missC2++;
            self->missC3++;
            break;
    }

    self->custo += bloco->custo;
}


// Busca um bloco atraves da MMU.
BlocoMemoria *acessarMemoria(int endereco, RAM *ram, CPU *self) {
    if (ram == NULL || self == NULL || endereco < 0 ||
        endereco >= ram->tamanho * PALAVRAS_POR_BLOCO) {
        fprintf(stderr, "Erro: endereco invalido durante acesso a memoria.\n");
        return NULL;
    }

    Endereco e = converterEndereco(endereco);

    BlocoMemoria *bloco = buscarNasMemorias(e, ram, self);

    if (bloco != NULL) {
        atualizarEstatisticas(self, bloco);
    }

    return bloco;
}


// Executa o programa armazenado na CPU.
void iniciar(RAM *ram, CPU *self) {
    if (ram == NULL || self == NULL ||
        self->programa == NULL ||
        self->cache1 == NULL ||
        self->cache2 == NULL ||
        self->cache3 == NULL) {
        fprintf(stderr, "Erro: CPU ou programa nao inicializado.\n");
        return;
    }

    self->PC = 0;
    self->opcode = 0;

    while (self->opcode != -1) {
        Instrucao inst = self->programa[self->PC];

        self->opcode = inst.opcode;

        switch (self->opcode) {

            // Finaliza a execucao.
            case -1:
                break;


            // Soma.
            case 0: {
                Endereco e1 = converterEndereco(inst.add1);
                Endereco e2 = converterEndereco(inst.add2);
                Endereco e3 = converterEndereco(inst.add3);

                // Le cada valor logo apos o seu acesso: um acesso posterior
                // pode ocupar a mesma linha da cache 1 e trocar o bloco.
                BlocoMemoria *bloco1 = acessarMemoria(inst.add1, ram, self);
                if (bloco1 == NULL) {
                    return;
                }
                int valor1 = bloco1->palavras[e1.endPalavra];

                BlocoMemoria *bloco2 = acessarMemoria(inst.add2, ram, self);
                if (bloco2 == NULL) {
                    return;
                }
                int valor2 = bloco2->palavras[e2.endPalavra];

                BlocoMemoria *bloco3 = acessarMemoria(inst.add3, ram, self);
                if (bloco3 == NULL) {
                    return;
                }

                bloco3->palavras[e3.endPalavra] = (int)((unsigned int)valor1 + (unsigned int)valor2);
                bloco3->atualizado = true;

                self->registrador1.palavras[0] = valor1;
                self->registrador2.palavras[0] = valor2;
                self->registrador3.palavras[0] =
                    bloco3->palavras[e3.endPalavra];

                break;
            }


            // Subtracao.
            case 1: {
                Endereco e1 = converterEndereco(inst.add1);
                Endereco e2 = converterEndereco(inst.add2);
                Endereco e3 = converterEndereco(inst.add3);

                // Le cada valor logo apos o seu acesso: um acesso posterior
                // pode ocupar a mesma linha da cache 1 e trocar o bloco.
                BlocoMemoria *bloco1 = acessarMemoria(inst.add1, ram, self);
                if (bloco1 == NULL) {
                    return;
                }
                int valor1 = bloco1->palavras[e1.endPalavra];

                BlocoMemoria *bloco2 = acessarMemoria(inst.add2, ram, self);
                if (bloco2 == NULL) {
                    return;
                }
                int valor2 = bloco2->palavras[e2.endPalavra];

                BlocoMemoria *bloco3 = acessarMemoria(inst.add3, ram, self);
                if (bloco3 == NULL) {
                    return;
                }

                bloco3->palavras[e3.endPalavra] = (int)((unsigned int)valor1 - (unsigned int)valor2);
                bloco3->atualizado = true;

                self->registrador1.palavras[0] = valor1;
                self->registrador2.palavras[0] = valor2;
                self->registrador3.palavras[0] =
                    bloco3->palavras[e3.endPalavra];

                break;
            }


            // Copia do registrador para a memoria.
            // add1: registrador
            // add2: endereco de memoria
            case 2: {
                BlocoMemoria *bloco = acessarMemoria(inst.add2, ram, self);

                if (bloco == NULL) {
                    return;
                }

                Endereco e = converterEndereco(inst.add2);

                if (inst.add1 == 1) {
                    bloco->palavras[e.endPalavra] =
                        self->registrador1.palavras[0];
                } else if (inst.add1 == 2) {
                    bloco->palavras[e.endPalavra] =
                        self->registrador2.palavras[0];
                } else {
                    fprintf(stderr, "Erro: registrador invalido.\n");
                    return;
                }

                bloco->atualizado = true;

                break;
            }


            // Copia da memoria para o registrador.
            // add1: registrador
            // add2: endereco de memoria
            case 3: {
                BlocoMemoria *bloco = acessarMemoria(inst.add2, ram, self);

                if (bloco == NULL) {
                    return;
                }

                Endereco e = converterEndereco(inst.add2);

                if (inst.add1 == 1) {
                    self->registrador1.palavras[0] =
                        bloco->palavras[e.endPalavra];
                } else if (inst.add1 == 2) {
                    self->registrador2.palavras[0] =
                        bloco->palavras[e.endPalavra];
                } else {
                    fprintf(stderr, "Erro: registrador invalido.\n");
                    return;
                }

                break;
            }


            default:
                fprintf(stderr, "Erro: opcode desconhecido (%d).\n", self->opcode);
                return;
        }

        self->PC++;
    }
}


// Libera as tres caches.
void destruirCPU(CPU *self) {
    if (self == NULL) {
        return;
    }

    free(self->cache1);
    free(self->cache2);
    free(self->cache3);

    self->cache1 = NULL;
    self->cache2 = NULL;
    self->cache3 = NULL;

    self->tamanhoCache1 = 0;
    self->tamanhoCache2 = 0;
    self->tamanhoCache3 = 0;

    self->programa = NULL;
}