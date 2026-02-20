typedef struct segm_pilha * p_s_pilha;
typedef struct Pilha * p_pilha;

struct segm_pilha{
    char *string;
    int tam_total, tam_usado;
    p_s_pilha down;
};


struct Pilha{
    p_s_pilha top; 
};

p_pilha cria_pilha();

void free_pilha(p_pilha pilha);

void empilhar(p_pilha pilha, char * string);

void desempilhar(p_pilha pilha, int remover);

void printa_pilha(p_pilha pilha);
