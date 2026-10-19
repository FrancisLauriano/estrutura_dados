#include <stdlib.h>
#include "fila.h"

struct fila{
    int dados[TAM];
    int inicio;
    int final;
    int qtd;
};


Fila criarFila(){
    Fila f = malloc(sizeof(struct fila));

    if(f != NULL){
        f -> inicio = 0;
        f -> final = 0;
        f -> qtd = 0;
    }

    return f;
}

int enfileirar(Fila f, int valor){
    if(f != NULL && f -> qtd < TAM){
        f -> dados[f -> final] = valor;
        f -> final = (f -> final + 1) % TAM;
        f -> qtd += 1;
        return 1;
    }

    return 0;
}


int desenfileira(Fila f){
    if(f != NULL && f -> qtd > 0){
        f -> inicio = (f -> inicio + 1) % TAM;
        f -> qtd -= 1;
        return 1;
    }
    return 0;
}

int acessarInicio(Fila f){
    if(f != NULL){
        return f -> dados[f -> inicio];
    }
    return 0;
}

int tamanhoFila(Fila f){
    if(f != NULL){
        return f -> qtd;
    }
    return -1;
}

void destruirFila(Fila f){
    if(f != NULL){
        free(f);
    }
}