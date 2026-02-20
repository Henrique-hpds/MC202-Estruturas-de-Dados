
typedef struct {
    int ** valor;
    int linhas, colunas;
    int max_linhas, max_colunas;
}Matriz;

typedef Matriz *p_matriz;

p_matriz le_matriz(int linhas, int colunas);

void printa_matriz(p_matriz matriz);

void free_matriz(p_matriz matriz);

void verifica_tamanho(p_matriz matriz);

void poe_linha(p_matriz matriz);

void tira_linha(p_matriz matriz);

void poe_coluna(p_matriz matriz);

void tira_coluna(p_matriz matriz);