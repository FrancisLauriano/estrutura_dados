typedef struct lista *Lista;


// criar lista
Lista criar();

// inserir no fim da lista
int inserirFim(Lista l, int valor);

// inserir no inicio da lista
int inserirInicio(Lista l, int valor);

// inserir numa posicao da lista
int inserirPosicao(Lista l, int valor, int pos);


// remover no fim da lista
int removerFinal(Lista l);

// remover no inicio da lista
int removerInicio(Lista l);

// remover numa posicao da lista
int removerPosicao(Lista l, int pos);

// ver inicio da lista
int verInicio(Lista l);

// ver final da lista
int verFinal(Lista l);

// ver numa posicao da lista
int verPosicao(Lista l , int pos);

// ver tamanho da lista
int tamalhoLista(Lista l);


// destruir  lista
void destruirLista(Lista l);