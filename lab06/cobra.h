typedef struct segm_cobra *p_s_cobra;
typedef struct Mapa *p_mapa;

struct segm_cobra
{
    p_s_cobra prox, ant;
    int x, y;
};

typedef struct {
    p_s_cobra inicio, fim;
    int tamanho;
}Cobra;

struct Mapa
{
    char ** matriz;
    int linhas, colunas;
    int x_fruta, y_fruta;
};

p_mapa inicializa_mapa(int m, int n, int x_fruta, int y_fruta);

Cobra * inicializa_cobra(int xi_cobra, int yi_cobra);

void move_cobra(Cobra * cobra, char movimento, p_mapa mapa, char * vida, char ** matriz_aux);

char estado_jogo(Cobra * cobra, p_mapa mapa);

void free_mapa(p_mapa mapa);

void free_cobra(Cobra * cobra);

char printa_mapa(p_mapa mapa, Cobra * cobra, char ** matriz_aux);