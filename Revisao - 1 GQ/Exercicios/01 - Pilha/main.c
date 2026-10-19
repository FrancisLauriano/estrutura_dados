#include <stdio.h>
#include "pilha.h"
#include <stdlib.h>
#include <string.h>

// 4. Escreva um programa que utilize uma pilha para verificar se 
// expressões aritméticas estão com a parentização correta. 
// O programa deve verificar expressões para ver se cada "abre parênteses" tem um "fecha parênteses" correspondente. 
// Por exemplo:

//     Correto:  
//         - `( ( ) )`
//         - `( ( )( ) )`
//         – `( ) ( )`

//     Incorreto:  
//         - `)(` 
//         – `( ( ) (` 
//         – `) ) ( (`


int parentizacao(char expr[]){
    Pilha p = criarPilha();

    if(p != NULL){
        int tam = strlen(expr);
        int i;

        for(i = 0; i < tam; i += 1){

            if(expr[i] == '('){
                empilhar(p, '(');
            }else{
                if(tamanho(p) == 0){
                    destruir(p);
                    return 0;
                }
                desempilhar(p);
            }
        }

        if(tamanho(p) == 0){
            destruir(p);
            return 1;
        }

    }

    destruir(p);
    return 0;
}

// 5. Desenvolva uma função para inverter a posição dos elementos de uma pilha P.
int inverterPilha(Pilha p){
    Pilha aux1 = criarPilha();
    Pilha aux2 = criarPilha();
    int valor;

    if(aux1 != NULL && aux2 != NULL && p != NULL){
        while(tamanho(p) > 0){
            valor = acessarTopo(p);
            desempilhar(p);
            empilhar(aux1, valor);
        }
        
        while(tamanho(aux1) > 0){
            valor = acessarTopo(aux1);
            desempilhar(aux1);
            empilhar(aux2, valor);
        }

        while(tamanho(aux2) > 0){
            valor = acessarTopo(aux2);
            desempilhar(aux2);
            empilhar(p, valor);
        }

        destruirPilha(aux1);
        destruirPilha(aux2);
        return 1;
    }

    return 0;
}

// 6. Considere uma pilha que armazene caracteres. Escreva uma função que 
// verifique se uma palavra é um palíndromo.
int palindromo(char palavra[]){
    Pilha p = criarPilha();



    if(p != NULL){
        int tam = strlen(palavra);
        int i;

        for(i = 0; i < tam; i += 1){
            empilhar(p, palavra[i]);
        }

        for(i = 0; i < tam; i += 1){
            if(verTopo(p) != palavra[i]){
                destruirPilha(p);
                return 0;
            }

            desempilhar(p);
        }

        destruirPilha(p);

        return 1;

    }

    return 0;
}


