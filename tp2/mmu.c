#include "tp2.h"

// Associativo por conjuntos, LRU, write-back.
// O bloco sobe nivel a nivel: RAM -> C3 -> C2 -> C1 (e C3 -> C2 -> C1, C2 -> C1).
#define VIAS 2

// Custos acumulados (cada nivel inclui o custo de passar pelos anteriores).
#define CUSTO_CACHE1 10
#define CUSTO_CACHE2 110
#define CUSTO_CACHE3 1110
#define CUSTO_RAM    11110

// Relogio do LRU: sobe a cada uso; quanto menor o ultimoUso, mais antigo.
int relogio = 0;


// Primeira linha do conjunto onde o bloco pode ficar.
int inicioDoConjunto(int endBloco, int tamanho) {
    int conjuntos = tamanho / VIAS;
    return (endBloco % conjuntos) * VIAS;
}


// Procura o bloco nas vias do seu conjunto. Retorna o indice ou -1.
int procurar(BlocoMemoria *cache, int tamanho, int endBloco) {
    int inicio = inicioDoConjunto(endBloco, tamanho);

    for (int v = 0; v < VIAS; v++) {
        if (cache[inicio + v].valido && cache[inicio + v].endBloco == endBloco) {
            return inicio + v;
        }
    }
    return -1;
}


// Escolhe a via onde o bloco vai entrar: uma livre, ou a menos recente (LRU).
int escolherVia(BlocoMemoria *cache, int tamanho, int endBloco) {
    int inicio = inicioDoConjunto(endBloco, tamanho);
    int escolhida = inicio;

    for (int v = 0; v < VIAS; v++) {
        if (!cache[inicio + v].valido) {
            return inicio + v;
        }
        if (cache[inicio + v].ultimoUso < cache[escolhida].ultimoUso) {
            escolhida = inicio + v;
        }
    }
    return escolhida;
}


// Escreve um bloco modificado de volta na RAM.
void escreverNaRAM(BlocoMemoria bloco, RAM *ram) {
    int e = bloco.endBloco;

    if (e < 0 || e >= ram->tamanho) {
        return;
    }

    ram->memoria[e] = bloco;
    ram->memoria[e].atualizado = false;
    ram->memoria[e].valido = true;
}


// Insere na Cache 3. O bloco expulso, se estiver sujo, vai para a RAM.
// Retorna a linha onde o bloco ficou.
int inserirCache3(BlocoMemoria bloco, RAM *ram, CPU *cpu) {
    int pos = escolherVia(cpu->cache3, cpu->tamanhoCache3, bloco.endBloco);

    if (cpu->cache3[pos].valido && cpu->cache3[pos].atualizado) {
        escreverNaRAM(cpu->cache3[pos], ram);
    }

    cpu->cache3[pos] = bloco;
    cpu->cache3[pos].valido = true;
    return pos;
}


// Insere na Cache 2. O bloco expulso desce para a Cache 3.
// Retorna a linha onde o bloco ficou.
int inserirCache2(BlocoMemoria bloco, RAM *ram, CPU *cpu) {
    int pos = escolherVia(cpu->cache2, cpu->tamanhoCache2, bloco.endBloco);

    if (cpu->cache2[pos].valido) {
        inserirCache3(cpu->cache2[pos], ram, cpu);
    }

    cpu->cache2[pos] = bloco;
    cpu->cache2[pos].valido = true;
    return pos;
}


// Insere na Cache 1. O bloco expulso desce para a Cache 2.
// Retorna um ponteiro para a linha onde o bloco ficou (e o que a CPU vai usar).
BlocoMemoria *inserirCache1(BlocoMemoria bloco, RAM *ram, CPU *cpu) {
    int pos = escolherVia(cpu->cache1, cpu->tamanhoCache1, bloco.endBloco);

    if (cpu->cache1[pos].valido) {
        inserirCache2(cpu->cache1[pos], ram, cpu);
    }

    cpu->cache1[pos] = bloco;
    cpu->cache1[pos].valido = true;
    cpu->cache1[pos].ultimoUso = ++relogio;

    return &cpu->cache1[pos];
}


// Sobe o bloco da linha 'idx' da Cache 3 para a Cache 2.
// Retorna a linha da Cache 2 onde o bloco ficou.
int subirC3paraC2(int idx, RAM *ram, CPU *cpu) {
    BlocoMemoria bloco = cpu->cache3[idx];
    cpu->cache3[idx].valido = false;   // o bloco deixa a Cache 3 (existe em um nivel so)
    return inserirCache2(bloco, ram, cpu);
}


// Sobe o bloco da linha 'idx' da Cache 2 para a Cache 1.
BlocoMemoria *subirC2paraC1(int idx, RAM *ram, CPU *cpu) {
    BlocoMemoria bloco = cpu->cache2[idx];
    cpu->cache2[idx].valido = false;   // o bloco deixa a Cache 2
    return inserirCache1(bloco, ram, cpu);
}


// Busca um bloco nas tres caches e na RAM. O bloco termina sempre na Cache 1,
// subindo um nivel de cada vez.
BlocoMemoria *buscarNasMemorias(Endereco endereco, RAM *ram, CPU *cpu) {
    if (ram == NULL || cpu == NULL || ram->memoria == NULL ||
        cpu->cache1 == NULL || cpu->cache2 == NULL || cpu->cache3 == NULL) {
        return NULL;
    }

    if (endereco.endBloco < 0 || endereco.endBloco >= ram->tamanho ||
        endereco.endPalavra < 0 || endereco.endPalavra >= 4) {
        return NULL;
    }

    if (cpu->tamanhoCache1 % VIAS != 0 || cpu->tamanhoCache2 % VIAS != 0 ||
        cpu->tamanhoCache3 % VIAS != 0) {
        fprintf(stderr, "Erro: tamanho de cache nao e multiplo de %d vias.\n", VIAS);
        return NULL;
    }

    int idx;

    // 1. Cache 1
    idx = procurar(cpu->cache1, cpu->tamanhoCache1, endereco.endBloco);
    if (idx >= 0) {
        cpu->cache1[idx].cacheHit = 1;
        cpu->cache1[idx].custo = CUSTO_CACHE1;
        cpu->cache1[idx].ultimoUso = ++relogio;
        return &cpu->cache1[idx];
    }

    // 2. Cache 2: sobe C2 -> C1
    idx = procurar(cpu->cache2, cpu->tamanhoCache2, endereco.endBloco);
    if (idx >= 0) {
        cpu->cache2[idx].cacheHit = 2;
        cpu->cache2[idx].custo = CUSTO_CACHE2;
        return subirC2paraC1(idx, ram, cpu);
    }

    // 3. Cache 3: sobe C3 -> C2 -> C1
    idx = procurar(cpu->cache3, cpu->tamanhoCache3, endereco.endBloco);
    if (idx >= 0) {
        cpu->cache3[idx].cacheHit = 3;
        cpu->cache3[idx].custo = CUSTO_CACHE3;
        int pos2 = subirC3paraC2(idx, ram, cpu);
        return subirC2paraC1(pos2, ram, cpu);
    }

    // 4. RAM: sobe RAM -> C3 -> C2 -> C1
    BlocoMemoria encontrado = ram->memoria[endereco.endBloco];
    encontrado.atualizado = false;
    encontrado.cacheHit = 4;
    encontrado.custo = CUSTO_RAM;

    int pos3 = inserirCache3(encontrado, ram, cpu);
    int pos2 = subirC3paraC2(pos3, ram, cpu);
    return subirC2paraC1(pos2, ram, cpu);
}