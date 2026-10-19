#define TAM 10

typedef struct pilha *Pilha;

Pilha criarPilha();

int empilhar(Pilha p, char valor);

int desempilhar(Pilha p);

char verTopo(Pilha p);

int tamanhoPilha(Pilha p);

void destruirPilha(Pilha p);