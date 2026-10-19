#define TAM 10

// typedef fila
typedef struct fila *Fila;

// criar fila
Fila criarFila();

// enfileirar
int enfileirar(Fila f, int valor);

// desenfileirar
int desenfileirar(Fila f);

// ver inicio fila
int verInicio(Fila f);

// tamanho da fila
int tamanhoFila(Fila f);

// destruir fila
void destruirFila(Fila f);