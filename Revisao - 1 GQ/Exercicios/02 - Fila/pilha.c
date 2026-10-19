#include <stdlib.h>
#include "pilha.h"

// pilha
struct pilha{
    char dados[TAM];
    int topo;
};

Pilha criarPilha(){
    Pilha p = malloc(sizeof(struct pilha));

    if(p != NULL){
        p -> topo = 0;
    }

    return p;
}

int empilhar(Pilha p, char valor){
    if(p != NULL && p -> topo < TAM){
        p -> dados[p -> topo] = valor;
        p -> topo += 1;
        return 1;
    }

    return 0;
}

int desempilhar(Pilha p){
    if(p != NULL && p -> topo > 0){
        p -> topo -= 1;
        return 1;
    }

    return 0;
}

char verTopo(Pilha p){
    if(p != NULL && p -> topo > 0){
        return p -> dados[p -> topo - 1];
    }
    return '0';
}

int tamanhoPilha(Pilha p){
    if(p != NULL){
        return p -> topo;
    }
    return -1;
}

void destruirPilha(Pilha p){
    if(p != NULL){
        free(p);
    }
}