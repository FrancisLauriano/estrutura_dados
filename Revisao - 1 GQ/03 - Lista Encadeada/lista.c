#include <stdlib.h>
#include "lista.h"

// elemento
struct elem{
    int valor;
    struct elem *prox;
};

// typdef elem
typedef struct elem *Elem;


// lista encadeada
struct lista{
    Elem inicio;
    int qtd;
};

// criar lista
Lista criarLista(){
    Lista l = malloc(sizeof(struct lista));

    if(l != NULL){
        l -> qtd = 0;
        l -> inicio = NULL;
    }

    return l;
}

// inserir no fim da lista
int inserirFimLista(Lista l, int valor){
    if(l != NULL){
        Elem no = malloc(sizeof(struct elem));

        if(no != NULL){
            no -> valor = valor;
            no -> prox = NULL;

            if(l -> qtd == 0){
                l -> inicio = no;
                l -> qtd += 1;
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
int inserirInicioLista(Lista l, int valor){
    if(l != NULL){
        Elem no = malloc(sizeof(struct elem));

        if(no != NULL){
            no -> valor = valor;
            no -> prox = l -> inicio;
            l -> qtd += 1;
            l -> inicio = no;
            return 1;
        }
    }

    return 0;
}

// inserir numa posicao da lista
int inserirPosicaoLista(Lista l, int valor, int pos){
    if(l != NULL && pos >= 0 && pos <= l -> qtd){
        Elem no = malloc(sizeof(struct elem));

        if(no != NULL){
            no -> valor = valor;


            if(pos == 0){
                no -> prox = l -> inicio;
                l -> inicio = no;
                l -> qtd += 1;
                return 1;
            }

            Elem aux = l -> inicio;

            int i = 0;

            while( i < pos - 1){
                aux = aux -> prox;
                i += 1;
            }

            no -> prox = aux -> prox;
            aux -> prox = no;
            l -> qtd += 1;
            return 1;

        }

        
    }

    return 0;
}


// remover no fim da lista
int removerFimLista(Lista l){
    if(l != NULL && l -> qtd > 0){
        Elem no = l -> inicio;
        Elem aux;

        if(no -> prox == NULL){
            l -> inicio = NULL;
            l -> qtd -= 1;
            free(no);
            return 1;
        }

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
int removerInicioLista(Lista l){
    if(l != NULL && l -> qtd > 0){
        Elem aux = l -> inicio;
        l -> inicio = aux -> prox;
        l -> qtd -= 1;
        free(aux);
        return 1;
    }

    return 0;
}

// remover numa posicao da lista
int removerPosLista(Lista l, int pos){
    if(l != NULL && pos >= 0 && pos < l -> qtd && l -> qtd > 0){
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
        free(aux);
        l -> qtd -= 1;

        return 1;
    }



    return 0;
}

// ver inicio da lista
int verInicioLista(Lista l){
    if(l != NULL && l -> qtd > 0){
        return l -> inicio -> valor;

    }
    return 0;
}

// ver final da lista
int verFinalLista(Lista l){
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
    return 0;
}


// ver numa posicao da lista
int verPosLista(Lista l, int pos){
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
int tamanhoLista(Lista l){
    if(l != NULL){
        return l -> qtd;
    }

    return -1;
}


// destruir  lista
void destruirLista(Lista l){
    if(l != NULL){
            while(l -> qtd > 0){
                removerInicioLista(l);
            }

        free(l);
    }
}