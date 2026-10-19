#include "lista.h"
#include <stdlib.h>

struct elem{
    int valor;
    struct elem *prox;
};

typedef struct elem *Elem;


struct lista{
    int qtd;
    Elem inicio;
};

// criar lista
Lista criar(){
    Lista l = malloc(sizeof(struct lista));

    if(l != NULL){
        l -> qtd = 0;
        l -> inicio = NULL;
    }

    return l;
}


// inserir no fim da lista
int inserirFim(Lista l, int valor){
    if(l != NULL){
        Elem no = malloc(sizeof(struct elem));

        if(no != NULL){

            if(l -> qtd == 0){
                no -> valor = valor;
                no -> prox = NULL;
                l -> inicio = no;
                l -> qtd +=1;
                return 1;
            }

            Elem aux = l -> inicio;

            while(aux -> prox != NULL){
                aux = aux -> prox;
            }

            aux -> prox = no;
            l -> qtd += 1;
            return 1;
        }

        
    }

    return 0;
}

// inserir no inicio da lista
int inserirInicio(Lista l, int valor){
    if(l != NULL){
        Elem no = malloc(sizeof(struct elem));

        if(no != NULL){
            no -> valor = valor;
            no -> prox = l -> inicio;

            l -> inicio = no;
            l -> qtd += 1;
            return 1;

        }
    }
    return 0;
}

// inserir numa posicao da lista
int inserirPosicao(Lista l, int valor, int pos){
    if(l != NULL && pos >= 0 && pos <= l -> qtd){
        Elem no = malloc(sizeof(struct elem));

        if(no != NULL){
            no -> valor = valor;
        }

        Elem aux = l -> inicio;
        int i = 0;

        if(pos == 0){
            no -> prox = l -> inicio;
            l -> inicio = no;
            l -> qtd += 1;
            return 1;
        }

        while(i < pos - 1){
            aux = aux -> prox;
            i += 1;
        }

        no -> prox = aux -> prox;
        aux -> prox = no;
        l -> qtd += 1;
        return 1;

    }
    return 0;
}


// remover no fim da lista
int removerFinal(Lista l){
    if(l != NULL && l -> qtd > 0){
        Elem no = l -> inicio;

        if(no -> prox == NULL){
            l -> inicio = NULL;
            l -> qtd -= 1;
            free(no);
            return 1;
        }

        Elem aux;

        while(no -> prox != NULL){
            aux = no;
            no = no -> prox;
        }

        aux -> prox = NULL;
        l -> qtd -= 1;
        free(no);
        return 1;

    }

    return 0;
}

// remover no inicio da lista
int removerInicio(Lista l){
    if(l != NULL && l -> qtd > 0){
        Elem no = l -> inicio;
        l -> inicio = no -> prox;
        l -> qtd -= 1;
        free(no);
        return 1;
    }

    return 0;
}

// remover numa posicao da lista
int removerPosicao(Lista l, int pos){
    if(l != NULL && l -> qtd > 0 && pos >= 0 && pos < l -> qtd){
        Elem no = l -> inicio;
        if(pos == 0){
            l -> inicio = no -> prox;
            l -> qtd -= 1;
            free(no);
            return 1;
        }


        int i = 0;
        while(i < pos - 1){
            no = no -> prox;
            i += 1;
        }

        Elem aux = no -> prox;
        no -> prox = aux -> prox;
        l -> qtd -= 1;
        free(aux);
        return 1;

    }

    return 0;
}

// ver inicio da lista
int verInicio(Lista l){
    if(l != NULL && l -> qtd > 0){
        return l -> inicio -> valor;
    }
    return 0;
}

// ver final da lista
int verFinal(Lista l){
    if(l != NULL && l -> qtd > 0){
        if(l -> inicio -> prox == NULL){
            return l -> inicio -> valor;
        }

        Elem no = l -> inicio;

        while(no -> prox != NULL){
            no = no -> prox;
        }

        return no -> valor;
    }

}

// ver numa posicao da lista
int verPosicao(Lista l , int pos){
    if(l != NULL && l -> qtd > 0 && pos >= 0 && pos < l -> qtd){
        if(pos == 0){
            return l -> inicio -> valor;
        }

        Elem aux = l -> inicio;
        int i = 0;

        while(i < pos){
            aux = aux -> prox;
            i += 1;
        }

        return aux -> valor;

    }
    return 0;
}

// ver tamanho da lista
int tamalhoLista(Lista l){
    if(l != NULL){
        return l -> qtd;
    }

    return -1;
}


// destruir  lista
void destruirLista(Lista l){
    if(l != NULL){
        while(l -> qtd > 0){
            removerInicio(l);
        }

        free(l);
    }

}

int modificarElem(Lista l, int pos, int novoValor){
    if(l != NULL && tamanhoLista(l) > 0  && pos >= 0 && pos < tamanhoLista(l)){
        Elem aux = l -> inicio;
        int i = 0;

        if(pos == 0){
            l -> inicio -> valor = novoValor;
        }

        while(i < pos){
            aux = aux -> prox;
            i += 1;
        }

        aux -> valor = novoValor;
        return 1;

    }

    return 0;
}

void imprimirTodosValores(Lista l){
    if(l != NULL){
        int valor, i = 0;
        while(i < tamanhoLista(l)){
            valor = verPosicao(l, i);
            printf("%d\n", valor);
            i += 1;
        }

    }
}