typedef struct Fila * p_fila;

struct Fila{
    char * vetor;
    int inicio, fim;
    int tam_total, tam_ocupado;
};

p_fila cria_fila();

void free_fila(p_fila fila);

void enfileirar(p_fila fila, char* string);

void desenfileirar(p_fila fila, int retirar, char * retorno);

void printa_fila(p_fila fila);

