# define F_ESQ(i) (2*i+1)
# define F_DIR(i) (2*i+2)
# define PAI(i) ((i-1)/2)

typedef struct Heap * p_heap;

typedef struct
{
    int id, prioridade;
}Processo;

struct Heap{
    Processo *processos;
    int tam_total, tam_usado;
};

p_heap cria_heap(int tam_vet);

void remocao(p_heap heap, int n_remocoes, int * removidos);

void modifica_prioridade(p_heap heap, int n_processo, int nova_prioridade);

void free_heap(p_heap heap);