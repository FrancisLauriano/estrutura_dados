#include "fila.h"
#include "pilha.h"
#include <stdlib.h>

// 5. Implemente uma função reverso, que reposiciona os elementos na 
// fila de tal forma que o início da fila torna-se o fim, e vice-versa.
int inverso(Fila f){
    Pilha p = criarPilha();
    int valor;

    if(p != NULL && f != NULL){

    

        while(tamanhoFila(f) > 0){
            valor = acessarInicio(f);
            empilhar(p, valor);
            desenfileira(f);
        }

        while(tamanhoPilha(p) > 0){
            valor = acessarTopo(p);
            enfileira(f, valor);
            desempilhar(p);
        }

        destruirPilha(p);
        return 1;
    }
    return 0;
}

// 6. Escreva uma função que, dadas duas filas de inteiros F1 e F2, 
// concatene as duas filas. Retorne a fila concatenada em F1. A fila F2 deve ficar vazia após a operação.
Fila concatenar(Fila f1, Fila f2){

    if(f1 == NULL || f2 == NULL){
        return NULL;
    }

    int valor;

    while(tamanhoFila(f2) > 0){
        valor = acessarInicio(f2);
        enfileirar(f1, valor);
        desenfileira(f2);

    }

    return f1;
    
}

// 7. Escreva uma função que receba três filas F1, F2 e F3. 
// As filas F1 e F2 já estão ordenadas em ordem crescente. 
// A função deve preencher a fila F3 com os elementos de F1 e F2 também em ordem crescente.
int filaCrescente(Fila f1, Fila f2, Fila f3){
    if(f1 != NULL && f2 != NULL && f3 != NULL){

        int valor1, valor2;

        while(tamanhoFila(f1) > 0 && tamanhoFila(f2) > 0){
            valor1 = acessarInicio(f1);
            valor2 = acessarInicio(f2);

            if(valor1 < valor2){
                enfileirar(f3, valor1);
                desefileirar(f1);

            }else{
                enfileirar(f3, valor2);
                desefileirar(f2);
            }
        }

        while(tamanhoFila(f1) > 0){
            valor1 = acessarInicio(f1);
            enfileirar(f3, valor1);
            desenfileira(f1);
        }

        while(tamanhoFila(f2) > 0){
            valor2 = acessarInicio(f2);
            enfileirar(f3, valor2);
            desenfileirar(f2);
            
        }

        return 1;

    }
    return 0;
}