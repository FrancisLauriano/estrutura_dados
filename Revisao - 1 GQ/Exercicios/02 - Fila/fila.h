#define TAM 10

typedef struct fila *Fila;


Fila criarFila();

int enfileirar(Fila f, int valor);

int desenfileira(Fila f);

int acessarInicio(Fila f);

int tamanhoFila(Fila f);

void destruirFila(Fila f);