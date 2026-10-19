#include "lista.h"
#include <stdlib.h>

// 6. Faça um programa que possua uma lista que armazene números inteiros. 
// O programa deve executar os seguintes passos:

//    (a) Inserir os seguintes valores na lista: 1, 0, 5, -2, -5, 7.  
//    (b) Calcular a soma entre o primeiro, o segundo e o último elemento da lista.  
//    (c) Modificar um elemento da lista.  

//    (d) Imprimir todos os valores da lista.



// 7. Crie um programa que leia valores inteiros e armazene em uma lista encadeada. 
// Em seguida, mostre na tela os valores lidos.

// 8. Ler um conjunto de números reais, armazenando-os em uma lista encadeada 
// e calcular o quadrado de cada elemento, armazenando o resultado em outra lista. Imprimir ambas as listas.
void quadrado(Lista l1){
    Lista l2 = criarLista();

    if(l1 != NULL && l2 != NULL){
        int valor, valorQuadrado, i = 0;
        while(i < tamanhoLista(l1)){
            valor = verPosicao(l1, i);
            valorQuadrado = valor * valor;
            inserirPosicao(l2, valorQuadrado, i);
            i += 1;

        }
    }

}


// 9. Faça um programa que leia uma lista e, em seguida, leia duas posições X e Y. 
// Ao final, o programa deverá escrever a soma dos valores encontrados nessas posições.
void  soma(Lista l, int posX, int posY){
    if(l != NULL && tamanhoLista(l) > 0 && posX >= 0 && posX < tamanhoLista(l) && posY >= 0 && posY < tamanhoLista(l)){
        int soma;
        int valorX = verPosicao(l, posX);
        int valorY = verPosicao(l, posY);
        soma = valorX + valorY;
    }
}

// 10. Faça um programa que leia uma lista de valores inteiros. 
// Em seguida, deverá contar e escrever quantos valores negativos ela possui.
void negativos(Lista l){
    if(l != NULL){
        int valor, i = 0, qtd = 0;

        while(i < tamalhoLista(l)){
            valor = verPosicao(l, i);
            if(valor < 0){
                printf("%d\n", valor);
                qtd += 1;
            }
            i += 1;
        }

        printf("Lista tem %d valores negativos\n", qtd);
    }

}

// 11. Faça um programa que receba uma lista de inteiros. 
// Em seguida, deverá ser impresso o maior e o menor elemento da lista.
void maiorMenor(Lista l){
    if(l != NULL && tamanhoLista(l) > 0){
        int maior = verInicio(l);
        int menor = verInicio(l);

        int valor, i = 1;
        while(i < tamanhoLista(l)){
            valor = verPosicao(l, i);

            if(valor < menor){
                menor = valor;
            }

            if(valor > maior){
                maior = valor;
            }

            i += 1;
        }
        printf("Maior valor: %d\n", maior);
        printf("Menor valor: %d\n", menor);
        return;
    }

    printf("Erro na lista\n");
}


