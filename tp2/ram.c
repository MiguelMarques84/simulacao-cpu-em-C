#include "tp2.h"

#define PALAVRAS_POR_BLOCO 4

void criarRAM_vazia(int tamanho, RAM *self) {
    if (self == NULL || tamanho <= 0) {
        fprintf(stderr, "Erro: tamanho ou endereco de RAM invalido.\n");
        return;
    }

    free(self->memoria);

    self->memoria = calloc(tamanho, sizeof(BlocoMemoria));

    if (self->memoria == NULL) {
        fprintf(stderr, "Erro: nao foi possivel alocar memoria para a RAM.\n");
        self->tamanho = 0;
        return;
    }

    self->tamanho = tamanho;

    for (int i = 0; i < tamanho; i++) {
        self->memoria[i].tamanhoBloco = PALAVRAS_POR_BLOCO;
        self->memoria[i].endBloco = i;
        self->memoria[i].atualizado = false;
        self->memoria[i].valido = true;
        self->memoria[i].custo = 0;
        self->memoria[i].cacheHit = 0;

        for (int j = 0; j < PALAVRAS_POR_BLOCO; j++) {
            self->memoria[i].palavras[j] = 0;
        }
    }
}

void criarRAM_aleatoria(int tamanho, RAM *self) {
    if (self == NULL || tamanho <= 0) {
        fprintf(stderr, "Erro: tamanho ou endereco de RAM invalido.\n");
        return;
    }

    free(self->memoria);

    self->memoria = calloc(tamanho, sizeof(BlocoMemoria));

    if (self->memoria == NULL) {
        fprintf(stderr, "Erro: nao foi possivel alocar memoria para a RAM.\n");
        self->tamanho = 0;
        return;
    }

    self->tamanho = tamanho;

    for (int i = 0; i < tamanho; i++) {
        self->memoria[i].tamanhoBloco = PALAVRAS_POR_BLOCO;
        self->memoria[i].endBloco = i;
        self->memoria[i].atualizado = false;
        self->memoria[i].valido = true;
        self->memoria[i].custo = 0;
        self->memoria[i].cacheHit = 0;

        for (int j = 0; j < PALAVRAS_POR_BLOCO; j++) {
            self->memoria[i].palavras[j] = rand();
        }
    }
}

void criarRAM(int tamanho, RAM *self) {
    criarRAM_vazia(tamanho, self);
}

void setDado(int endereco, int conteudo, RAM *self) {
    if (self == NULL || self->memoria == NULL ||
        endereco < 0 || endereco >= self->tamanho * PALAVRAS_POR_BLOCO) {
        fprintf(stderr, "Erro: endereco de escrita fora dos limites da RAM.\n");
        return;
    }

    int indiceBloco = endereco / PALAVRAS_POR_BLOCO;
    int indicePalavra = endereco % PALAVRAS_POR_BLOCO;

    self->memoria[indiceBloco].palavras[indicePalavra] = conteudo;
}

int getDado(int endereco, RAM *self) {
    if (self == NULL || self->memoria == NULL ||
        endereco < 0 || endereco >= self->tamanho * PALAVRAS_POR_BLOCO) {
        fprintf(stderr, "Erro: endereco de leitura fora dos limites da RAM.\n");
        return 0;
    }

    int indiceBloco = endereco / PALAVRAS_POR_BLOCO;
    int indicePalavra = endereco % PALAVRAS_POR_BLOCO;

    return self->memoria[indiceBloco].palavras[indicePalavra];
}

void imprimir(RAM *self) {
    if (self == NULL || self->memoria == NULL) {
        printf("RAM nao inicializada.\n");
        return;
    }

    printf("Conteudo da RAM:\n");

    for (int i = 0; i < self->tamanho; i++) {
        printf("Bloco %d: ", self->memoria[i].endBloco);

        for (int j = 0; j < PALAVRAS_POR_BLOCO; j++) {
            printf("%d", self->memoria[i].palavras[j]);

            if (j < PALAVRAS_POR_BLOCO - 1) {
                printf(", ");
            }
        }

        printf("\n");
    }
}

void imprimirUmBloco(BlocoMemoria bloco) {
    for (int i = 0; i < bloco.tamanhoBloco; i++) {
        printf("%d, ", bloco.palavras[i]);
    }
}

void destruirRAM(RAM *self) {
    if (self == NULL) {
        return;
    }

    free(self->memoria);
    self->memoria = NULL;
    self->tamanho = 0;
}