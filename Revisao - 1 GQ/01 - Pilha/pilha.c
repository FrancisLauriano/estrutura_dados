#include <stdlib.h>
#include "pilha.h"

// pilha
struct pilha{
    int dados[TAM];
    int topo;
};


// criar
Pilha criarPilha(){
    Pilha p = malloc(sizeof(struct pilha));

    if(p != NULL){
        p -> topo = 0;
    }

    return p;
}


// empilhar - push
int empilhar(Pilha p, int valor){
    if(p != NULL && p -> topo < TAM){
        p -> dados[p -> topo] = valor;
        p -> topo += 1;
        return 1;
    }
    return 0;
}

// desempilha - pop
int desempilha(Pilha p){
    if(p != NULL && p -> topo > 0){
        p -> topo -= 1;
        return 1;
    }
    return 0;
}


// ver topo pilha - peek
int verTopo(Pilha p){
    if(p != NULL && p -> topo > 0){
        return p -> dados[p -> topo - 1];
    }
    return 0;
}


// tamanho pilha
int TamanhoPilha(Pilha p){
    if(p != NULL){
        return p -> topo;
    }
    return -1;
}

// destruir pilha
void destruirPilha(Pilha p){
    if(p != NULL){
        free(p);
    }

}