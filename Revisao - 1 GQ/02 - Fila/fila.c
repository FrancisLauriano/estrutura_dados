#include <stdlib.h>
#include "fila.h"

// fila
struct fila{
    int dados[TAM];
    int inicio;
    int fim;
    int qtd;

};

// criar fila
Fila criarFila(){
    Fila f = malloc(sizeof(struct fila));

    if(f != NULL){
        f -> inicio = 0;
        f -> fim = 0;
        f -> qtd = 0;
    }

    return f;
}

// enfileirar
int enfileirar(Fila f, int valor){
    if(f != NULL && f -> qtd < TAM){
        f -> dados[f -> fim] = valor;
        f -> fim = (f -> fim + 1) % TAM;
        f -> qtd += 1;
        return 1;
    }
    return 0;
}

// desenfileirar
int desenfileirar(Fila f){
    if(f != NULL && f -> qtd > 0){
        f -> inicio = (f -> inicio + 1) % TAM;
        f -> qtd -= 1;
        return 1;

    }

    return 0;
}

// ver inicio fila
int verInicio(Fila f){
    if(f != NULL && f -> qtd > 0){
        return f -> dados[f -> inicio];
    }
    return 0;
}


// tamanho da fila
int tamanhoFila(Fila f){
    if(f != NULL){
        return f -> qtd;
    }
    return -1;
}

// destruir fila
void destruirFila(Fila f){
    if(f != NULL){
        free(f);
    }
}