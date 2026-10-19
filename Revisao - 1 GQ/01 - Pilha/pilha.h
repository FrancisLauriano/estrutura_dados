#define TAM 10

// typedef pilha
typedef struct pilha *Pilha;


// criar
Pilha criarPilha();


// empilhar - push
int empilhar(Pilha p, int valor);

// desempilha - pop
int desempilha(Pilha p);


// ver topo pilha - peek
int verTopo(Pilha p);


// tamanho pilha
int TamanhoPilha(Pilha p);

// destruir pilha
void destruirPilha(Pilha p);