typedef struct No * p_no;
typedef struct Grafo * p_grafo;
typedef struct Item * p_item;
typedef struct FP * p_fp;

# define PAI(i) ((i-1) / 2)
# define F_ESQ(i) (2*i + 1)
# define F_DIR(i) (2*i + 2)

struct No{
    int numero;
    char tipo;
    p_no proximo;
};

struct Grafo{
    p_no * adjacencias;
    int tamanho_total, tamanho_usado;
};

struct Item{
    int prioridade;
    int vertice;
};

struct FP{
    p_item v;
    int *indice;
    int n, tamanho;
};

p_grafo CriaGrafo(int tamanho, int q_nos_p);

void InsereAresta(p_grafo grafo, int u, int v);

void RemoveAresta(p_grafo grafo, int u, int v);

int * dijkstra(p_grafo grafo, int s);

void DestroiGrafo(p_grafo grafo);
