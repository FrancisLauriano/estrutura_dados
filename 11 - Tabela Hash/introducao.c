#include <stdlib.h>
#include "introducao.h"


// tabela hash que armazena numeros inteiros
struct hash{
    int qtd;
    int TABLE_SIZE;
    int **itens; // vetor de ponteiros para valores inteiros
};


// criar tabel hash
Hash criar(int TABLE_SIZE){
    if(TABLE_SIZE <= 0){
        return NULL;
    }

    Hash h = malloc(sizeof(struct hash));

    if(h != NULL){
        h -> itens = malloc(TABLE_SIZE * sizeof(int*));

        if(h -> itens == NULL){
            free(h);
            return NULL;
        }

        int i;
        for(i = 0; i < TABLE_SIZE; i += 1){
            h -> itens[i] = NULL;
        }

        h -> TABLE_SIZE = TABLE_SIZE;
        h -> qtd = 0;
    }

    return h;
}


// chave divisao
int chaveDivisao(int chave, int TABLE_SIZE){
    if(chave >= 0 && TABLE_SIZE > 0){
        return (chave & 0x7FFFFFFF) % TABLE_SIZE;
    }

    return -1;
}


// chave multiplicação
int chaveMultiplicacao(int chave, int TABLE_SIZE){
    if(chave >= 0 && TABLE_SIZE > 0){
        double A = 0.6180339887;
        double val = chave * A;
        val = val - (int)val;
        return (int)(val * TABLE_SIZE);

    }
    return -1;
}


// conveter chave string em inteiro
int valorString(char *string, int TABLE_SIZE){
    if(string != NULL && TABLE_SIZE > 0){
        int valor = 7;
        int i;

        for(i = 0; string[i] != '\0'; i += 1){
            valor = 31 * valor + (int)string[i];
        }

        return valor;
    }
    return -1;
}




// insserir sem tratamento de colisao - ignorar em caso de colisao
int insereHash_SemColisao_Rejeita(Hash h, int valor){
    if(h != NULL && h -> qtd < h -> TABLE_SIZE){
        int pos = chaveDivisao(valor, h -> TABLE_SIZE);

        if(pos == -1){
            return 0;
        }

        if(h -> itens[pos] != NULL){
            return 0;
        }

        int *novo = malloc(sizeof(int));

        if(novo == NULL){
            return 0;
        }

        *novo = valor;
        h -> itens[pos] = novo;
        h -> qtd += 1;
        return 1;

    }

    return 0;
}


// insserir sem tratamento de colisao - sobreescrever em caso de colisao
int insereHash_SemColisao_Sobrescreve(Hash h, int valor){
    if(h != NULL){
        int pos = chaveMultiplicacao(valor, h -> TABLE_SIZE);

        if(pos == -1){
            return 0;
        }

        int *novo = malloc(sizeof(int));
        
        if(novo != NULL){
            *novo = valor;

            if(h -> itens[pos] != NULL){
                free(h -> itens[pos]);
            }else{
                h -> qtd += 1;
            }

           h -> itens[pos] = novo; 
           return 1;
        }
        

    }

    return 0;
}

// buscar sem tratamento de colisao
int buscaHash_SemColisao(Hash h, int valor, int *out){
    if(h != NULL && h -> qtd > 0){
        int pos = chaveMultiplicacao(valor, h -> TABLE_SIZE);

        if(pos == -1){
            return 0;
        }

        if(h -> itens[pos] == NULL){
            return 0;
        }

        if(*(h -> itens[pos])!= valor){
            return 0;
        }

        *out = *(h -> itens[pos]);
        return 1;
    }
}

// destruir
void destruir(Hash h){
    if(h != NULL){
        int i;

        for(i = 0; i < h -> TABLE_SIZE; i += 1){
            if(h -> itens[i] != NULL){
                free(h -> itens[i]);
            }
        }

        free(h -> itens);
        free(h);
    }
}



// -------------------------------------------

// Endereçamento aberto

#define TAM 50

#define VAZIO 0
#define OCUPADO 1
#define REMOVIDO 2


// aluno
struct aluno{
    int matricula;
    char nome[TAM];
    double n1, n2, n3;
};

typedef struct aluno *Aluno;

// item da tabela hash
struct item{
    int estado;
    Aluno aluno;
};


typedef struct item *Item;

// tabela hash
struct hash2{
    int qtd;
    int TABLE_SIZE;
    struct item **itens;
};


typedef struct hash2 *Hash2;

// criar Hash2
Hash2 criar2(int TABLE_SIZE){
    if(TABLE_SIZE <= 0){
        retutn NULL;
    }

    Hash2 h = malloc(sizeof(struct hash2));

    if(h == NULL){
        return NULL;
    }

    h -> qtd = 0;
    h -> TABLE_SIZE = TABLE_SIZE;

    h -> itens = malloc(TABLE_SIZE * sizeof(struct item*));


    if(h -> itens == NULL){
        free(h);
        return NULL;
    }
    
    int i;

    for(i = 0; i < h -> TABLE_SIZE; i += 1){
        h -> itens[i] = malloc(sizeof(struct item));

        int j;

        if(h -> itens[i] == NULL){
            for(j = 0; j < i; j += 1){
                free(h -> itens[j]);
            }

            free(h -> itens);
            free(h);
            return NULL;
        }

        h -> itens[i] -> estado = VAZIO;
        h -> itens[i] -> aluno = NULL;
    }

    return h;
}



// destruir Hash2
void destruir(Hash2 h){
    if(h != NULL){
        int i;

        for(i = 0; i < h -> TABLE_SIZE; i += 1){
            if(h -> itens[i] != NULL){
                free(h -> itens[i] -> aluno);
                free(h -> itens[i]);
            }
        }

        free(h -> itens);
        free(h);
    }
}


// funcao hash divisao - chave é a matricula
int hashDivisao(int chave, int TABLE_SIZE){
    if(chave < 0 || TABLE_SIZE <= 0){
        return -1;
    }

    return (int)(chave & 0x7FFFFFFF) % TABLE_SIZE;
}



// funcao hash multipicação
int hashMultiplicacao(int chave, int TABLE_SIZE){
    if(chave < 0 || TABLE_SIZE <= 0){
        return -1;
    }

    double A = 0.6107568;
    double valor = chave * A;

    valor = valor - (int)valor;

    return (int)(valor * TABLE_SIZE);

}

// valor string
int valorString(char *str){
    if(str == NULL){
        return -1;
    }

    int valor = 7;
    int i;

    for(i = 0; str[i] != '\0'; i += 1){
        valor = 31 * valor + (int)str[i];
    }

    return valor;
}



// sondagem linear
int sondagemLinear(int pos, int i, int TABLE_SIZE){
    return (int)((pos + i) % TABLE_SIZE);
}


// sondagem quadratica
int sondagemQuadratica(int pos, int i, int TABLE_SIZE){
    return (int)((pos + (i * i)) % TABLE_SIZE);
}


int inserirLinear(Hash2 h, Aluno aluno){

    if(h == NULL || aluno == NULL){
        return 0;
    }

    int pos = hashDivisao(aluno -> matricula, h -> TABLE_SIZE);

    if(pos == -1){
        return 0;
    }

    int novaPos;
    int removido = -1;
    int i;

    for(i = 0; i < h -> TABLE_SIZE; i += 1){
        novaPos = sondagemLinear(pos, i, h -> TABLE_SIZE);

        if(h -> itens[novaPos] -> estado == OCUPADO){

            if(h -> itens[novaPos] -> aluno -> matricula == aluno -> matricula){
                return 0;
            }
        }

        if(h -> itens[novaPos] -> estado == REMOVIDO){
            if(removido == -1){
                removido = novaPos;
            }
        }

        if(h -> itens[novaPos] -> estado == VAZIO){
            h -> itens[novaPos] -> estado = OCUPADO;
            h -> itens[novaPos] -> aluno = aluno;
            h -> qtd += 1;
            return 1;
        }

    }

    if(removido != -1){
        h -> itens[removido] -> estado = OCUPADO;
        h -> itens[removido] -> aluno = aluno;
        h -> qtd += 1;
        return 1;
    }

}


// busca linear
Aluno buscaLinear(Hash2 h, int chave){

    if(h == NULL || chave < 0){
        return NULL;
    }

    int pos = hashDivisao(chave, h -> TABLE_SIZE);

    if(pos == -1){
        return NULL;
    }

    int i;
    int novaPos;

    for(i = 0; i < h -> TABLE_SIZE; i += 1){
        novaPos = sondagemLinear(pos, i, h -> TABLE_SIZE);

        if(h -> itens[novaPos] -> estado == VAZIO){
            return NULL;
        }

        if(h -> itens[novaPos] -> estado == OCUPADO){
            if(h -> itens[novaPos] -> aluno -> matricula  == chave){
                return h -> itens[novaPos] -> aluno;
            }
        }
    }

    return NULL;

}

int removerLinear(Hash2 h, int chave){
    if(h == NULL || chave < 0){
        return -1;
    }

    int pos = hashDivisao(chave, h -> TABLE_SIZE);

    if(pos == -1){
        return -1;
    }


    int i;
    int novaPos;

    for(i = 0; i < h -> TABLE_SIZE; i += 1){
        novaPos = sondagemLinear(pos, i, h -> TABLE_SIZE);

        if(h -> itens[novaPos] -> estado == REMOVIDO || h -> itens[novaPos] -> estado == VAZIO){
            return 0;
        }

        if(h -> itens[novaPos] -> estado == OCUPADO && h -> itens[novaPos] -> aluno -> matricula == chave){
            free(h -> itens[novaPos] -> aluno);
            h -> itens[novaPos] -> estado = REMOVIDO;
            h -> qtd -= 1;
            return 1;
        }
    }

    return 0;
}



// aluno
// struct aluno{
//     int matricula;
//     char nome[TAM];
//     double n1, n2, n3;
// };

// typedef struct aluno *Aluno;


// tabela hash encadeamento separado
struct item2{
    Aluno aluno;
    struct item2 *prox;
};

struct hash3{
    int qtd;
    int TABLE_SIZE;
    struct item2 **itens;
};

// typedef struct hash3*Hash3;

Hash3 criar3(int TABLE_SIZE){
    if(TABLE_SIZE <= 0){
        return NULL;
    }

    Hash3 h = malloc(sizeof(struct hash3));

    if(h == NULL){
        return NULL;
    }

    h -> TABLE_SIZE = TABLE_SIZE;
    h -> qtd = 0;
    h -> itens = malloc(TABLE_SIZE * sizeof(struct item2*));

    if(h -> itens == NULL){
        free(h);
        return NULL;
    }

    int i;
    for(i = 0; i < h -> TABLE_SIZE; i += 1){
        h -> itens[i] = NULL;
    }

    return h;
}

int inserir3(Hash3 h, Aluno aluno){
    if(h == NULL || aluno == NULL){
        return 0;
    }

    int pos = hashDivisao(aluno -> matricula, h -> TABLE_SIZE);


    // verifica se ja existe aluno com a mesma matricula
    Item2 aux = h -> itens[pos];

    while(aux != NULL){
        if(aux -> aluno -> matricula == aluno -> matricula){
            return 0;
        }

        aux = aux -> prox;
    }

    Item2 no = malloc(sizeof(struct item2));

    if(no == NULL){
        return 0;
    }

    no -> aluno = aluno;
    no -> prox = h -> itens[pos];
    h -> itens[pos] = no;

    h -> qtd += 1;
    return 1;

}


Aluno busca3(Hash3 h, int chave){
    if(h == NULL || chave < 0){
        return NULL;
    }

    int pos = hashDivisao(chave, h -> TABLE_SIZE);

    if(pos == -1){
        return NULL;
    }

    Item2 aux = h -> itens[pos];
    
    while(aux != NULL){
        if(aux -> aluno -> matricula == chave){
            return aux -> aluno;
        }

        aux = aux -> prox;
    }    

    return NULL;
}


int remover3(Hash3 h, int chave){
    if(h == NULL || chave < 0){
        return NULL;
    }

    int pos = hashDivisao(chave, h -> TABLE_SIZE);

    if(pos == -1){
        return NULL;
    }

    Item2 aux = h -> itens[pos];
    Item2 ant =  NULL;

    while(aux != NULL){
        if(aux -> aluno -> matricula == chave){
            if(ant == NULL){
                h -> itens[pos] = aux -> prox;
            }else{
                ant -> prox = aux -> prox;
            }

            free(aux -> aluno);
            free(aux);

            h -> qtd -= 1;
            return 1;
        }

        ant = aux;
        aux = aux -> prox;
    }

    return 0;
}



void destruir3(Hash3 h){
    if(h != NULL){
        int i;

        for(i = 0; i < h -> TABLE_SIZE; i += 1){
            Item2 no = h -> itens[i];
        
            while(no != NULL){
                Item2 aux = no;
                no = no -> prox;

                free(aux -> aluno);
                free(aux);
            }

        }

        free(h -> itens);
        free(h);
    }

}